#pragma once
/*
  fuel.h - Spritpreise in der Umgebung (Design "Spritpreise", FUEL_STYLE)

  Quelle: Tankerkoenig-API (creativecommons.tankerkoenig.de), Daten der Markttransparenzstelle fuer Kraftstoffe
  (MTS-K), Lizenz CC BY 4.0. Fuer den Abruf braucht man einen eigenen, kostenlosen API-Schluessel
  (Browser > Zeit & Wetter > Spritpreise). Abgefragt wird die Umkreissuche list.php (alle Sorten, nach Entfernung
  sortiert) um den Standort der Wetterdaten.

  Regeln von Tankerkoenig: hoechstens alle 5 Minuten, nicht zu runden Uhrzeiten, hoechstens 1 Anfrage pro Minute.
  Hier: nur abrufen, solange das Design auf dem Display zu sehen ist. Beim Erscheinen sofort, wenn die Preise
  aelter als 15 Minuten sind (oder noch keine da sind); bleibt es stehen, alle 15 Minuten plus zufaellig 0..90 s.
  Nach Fehlern 2, 5, 10, 15 Minuten.

  Die Antwort wird Tankstelle fuer Tankstelle gelesen (je ein kleines JSON-Dokument), damit auch bei 25 km Umkreis
  in einer Grossstadt (mehrere hundert Tankstellen) nur wenige hundert Bytes gleichzeitig im Speicher sind.
  Behalten werden: die guenstigste offene Tankstelle fuer E5 und fuer E10, die vier naechsten offenen, sowie
  Durchschnitt und Anzahl der offenen Tankstellen mit Preis.
*/

// Datentypen: fuel_types.h (frueh eingebunden, damit die Arduino-Prototypen sie kennen)
static FuelData          gFuel;                   // mit gMutex geschuetzt
static volatile uint16_t gFuelVer = 0;
static volatile uint32_t gFuelWantedAt = 0;       // Design sichtbar (millis, 0 = nie)
static volatile bool     gFuelNow = false;        // sofort abrufen (Einstellungen gespeichert)

static bool fuelKeyOk() {                          // UUID: 36 Zeichen mit Bindestrichen
  const char* k = gSet.fuelKey;
  if (strlen(k) != 36) return false;
  for (int i = 0; i < 36; i++) {
    const char c = k[i];
    if (i == 8 || i == 13 || i == 18 || i == 23) { if (c != '-') return false; }
    else if (!isxdigit((unsigned char)c)) return false;
  }
  return true;
}

// Bis hinter "[" der Liste "stations" lesen; die ersten Zeichen der Antwort landen in head (fuer Fehlermeldungen)
static bool fuelFindList(Stream& s, char* head, size_t hn) {
  static const char* const K = "\"stations\"";
  int m = 0;
  bool key = false;
  size_t hl = 0;
  head[0] = 0;
  for (int n = 0; n < 2048; n++) {
    const int ch = s.read();
    if (ch < 0) return false;
    if (hl + 1 < hn) { head[hl++] = (char)ch; head[hl] = 0; }
    if (key) {
      if (ch == '[') return true;
      if (ch == ':' || ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t') continue;
      key = false;
    }
    m = (ch == K[m]) ? m + 1 : (ch == K[0] ? 1 : 0);
    if (!K[m]) { key = true; m = 0; }
  }
  return false;
}

static uint16_t fuelPrice(JsonVariantConst v) {   // Zahl in Euro, sonst (false/null) 0
  if (!v.is<float>()) return 0;
  const float p = v.as<float>();
  if (p < 0.3f || p > 9.0f) return 0;
  return (uint16_t)lroundf(p * 1000.0f);
}

static void fuelFill(FuelSt& d, JsonObjectConst a) {
  const char* br = a["brand"] | "";
  while (*br == ' ') br++;
  cal::ascii(d.name, *br ? br : (a["name"] | ""), sizeof(d.name));
  char st[48];
  snprintf(st, sizeof(st), "%s %s", a["street"] | "", a["houseNumber"] | "");
  cal::ascii(d.street, st, sizeof(d.street));
  for (int i = (int)strlen(d.street) - 1; i >= 0 && d.street[i] == ' '; i--) d.street[i] = 0;
  // Grossbuchstaben-Marken wie "ARAL" lesbarer schreiben ("Aral"), kurze wie "BFT", "JET" bleiben
  const size_t L = strlen(d.name);
  bool allUp = L > 3;
  for (size_t i = 0; i < L; i++) if (islower((unsigned char)d.name[i])) allUp = false;
  if (allUp) for (size_t i = 1; i < L; i++) if (d.name[i - 1] != ' ' && d.name[i - 1] != '-') d.name[i] = tolower((unsigned char)d.name[i]);
  d.e5 = fuelPrice(a["e5"]); d.e10 = fuelPrice(a["e10"]);
  const float km = a["dist"] | 0.0f;
  d.dist10 = (uint16_t)lroundf(km * 10.0f);
}

// Antwort von list.php lesen, Tankstelle fuer Tankstelle; false = keine vollstaendige Liste (out.err gesetzt)
template <typename S> static bool fuelParse(S& ns, FuelData& out) {
  JsonDocument filter;
  static const char* const KEYS[] = {"name", "brand", "street", "houseNumber", "dist", "e5", "e10", "isOpen"};
  for (const char* k : KEYS) filter[k] = true;
  FuelData d;
  uint32_t s5 = 0, s10 = 0;
  uint16_t n5 = 0, n10 = 0;
  bool listOk = false;
  char head[200];
  if (fuelFindList(ns, head, sizeof(head))) {
    BackReader br{ns};
    JsonDocument item;
    int ch = br.nextNonSpace();
    if (ch == ']') listOk = true;                    // keine Tankstelle im Umkreis
    else br.pb = ch;
    while (!listOk && ch >= 0) {
      const DeserializationError e = deserializeJson(item, br, DeserializationOption::Filter(filter));
      if (e) { snprintf(out.err, sizeof(out.err), "JSON %s", e.c_str()); break; }
      JsonObjectConst a = item.as<JsonObjectConst>();
      if (!a.isNull()) {
        d.nAll++;
        FuelSt st;
        fuelFill(st, a);
        if ((a["isOpen"] | false) && (st.e5 || st.e10)) {
          d.nOpen++;
          if (st.e5)  { s5 += st.e5;   n5++;  if (!d.best5.e5   || st.e5  < d.best5.e5)   d.best5 = st; }
          if (st.e10) { s10 += st.e10; n10++; if (!d.best10.e10 || st.e10 < d.best10.e10) d.best10 = st; }
          if (d.nNear < FUEL_NEAR) d.near[d.nNear++] = st;   // Liste ist nach Entfernung sortiert
        }
      }
      ch = br.nextNonSpace();
      if (ch == ']') listOk = true;
      else if (ch != ',') break;
    }
  } else {
    // keine Liste: Meldung des Dienstes uebernehmen, z. B. {"ok":false,"message":"apikey nicht gefunden"}
    const char* m = strstr(head, "\"message\"");
    if (m && (m = strchr(m + 9, '"')) != nullptr) {
      char msg[64];
      size_t k = 0;
      for (m++; *m && *m != '"' && k + 1 < sizeof(msg); m++) msg[k++] = *m;
      msg[k] = 0;
      cal::ascii(out.err, msg, sizeof(out.err));
    } else strlcpy(out.err, "keine Tankstellenliste", sizeof(out.err));
  }
  if (!listOk) return false;
  d.avg5 = n5 ? (uint16_t)(s5 / n5) : 0;
  d.avg10 = n10 ? (uint16_t)(s10 / n10) : 0;
  d.status = 1;
  out = d;
  return true;
}

static int gFuelCode = 0;
static bool fetchFuel(FuelData& out) {
  char url[200];
  snprintf(url, sizeof(url),
           "https://creativecommons.tankerkoenig.de/json/list.php?lat=%.4f&lng=%.4f&rad=%u&sort=dist&type=all&apikey=%s",
           (double)gSet.lat, (double)gSet.lon, (unsigned)gSet.fuelRad, gSet.fuelKey);
  WiFiClientSecure client;
  client.setInsecure();                              // wie beim Wetter: Zertifikat wird nicht geprueft
  HTTPClient http;
  http.setConnectTimeout(8000);
  http.setTimeout(8000);
  http.useHTTP10(true);
  http.setUserAgent("WetterUhr/1.0");
  gFuelCode = 0;
  if (!http.begin(client, url)) { strlcpy(out.err, "begin", sizeof(out.err)); return false; }
  gFuelCode = http.GET();
  if (gFuelCode != HTTP_CODE_OK) {
    snprintf(out.err, sizeof(out.err), "HTTP %d", gFuelCode);
    http.end();
    return false;
  }
  NetStream ns(client, false, http.getSize(), 12000);
  ns.setTimeout(0);
  const bool listOk = fuelParse(ns, out);
  http.end();
  if (!listOk) return false;
  out.rad = gSet.fuelRad;
  out.at = time(nullptr);
  out.fetchedMs = millis() | 1;
  return true;
}

// Aenderung gegenueber dem vorigen Abruf; bleibt der Preis gleich, gilt die letzte Aenderung weiter
static void fuelTrend(FuelData& n, const FuelData& o) {
  n.d5 = n.d10 = 0;
  if (!o.at || n.at - o.at > 6 * 3600 || o.rad != n.rad) return;
  if (n.best5.e5 && o.best5.e5)     n.d5  = n.best5.e5 != o.best5.e5     ? (int16_t)(n.best5.e5 - o.best5.e5)     : o.d5;
  if (n.best10.e10 && o.best10.e10) n.d10 = n.best10.e10 != o.best10.e10 ? (int16_t)(n.best10.e10 - o.best10.e10) : o.d10;
}

static void fuelStep() {
  static uint32_t lastTry = 0, nextGap = 0;
  static bool have = false;
  static uint8_t fails = 0;
  const uint32_t now = millis();
  const uint32_t wa = gFuelWantedAt;
  const bool visible = wa != 0 && now - wa < 4000;
  if (!visible) { gFuelNow = false; return; }        // nur abrufen, solange das Design zu sehen ist
  if (!fuelKeyOk()) {
    if (gFuel.status != 3) { xSemaphoreTake(gMutex, portMAX_DELAY); gFuel.status = 3; gFuelVer++; xSemaphoreGive(gMutex); }
    return;
  }
  if (gFuel.status == 3) { xSemaphoreTake(gMutex, portMAX_DELAY); gFuel.status = 0; gFuelVer++; xSemaphoreGive(gMutex); have = false; }
  if (WiFi.status() != WL_CONNECTED || !timeValid()) return;
  if (webBusy() && !gFuelNow) return;
  // Abstand: 15 min plus zufaellig 0..90 s (beim Erscheinen nur, wenn die Preise aelter sind);
  // nach Fehlern 2/5/10/15 min; nie unter 1 min
  static const uint32_t BACK[] = {120000UL, 300000UL, 600000UL, 900000UL};
  uint32_t every = fails ? BACK[min<uint8_t>(fails, 4) - 1] : 900000UL;
  every += nextGap;
  const bool due = !have || now - lastTry >= every;
  const bool force = gFuelNow && (!have || now - lastTry >= 60000UL);
  if (!due && !force) return;
  gFuelNow = false;
  lastTry = now; have = true;
  nextGap = (uint32_t)(esp_random() % 90000UL);      // leicht zufaellig versetzt, nicht im festen Takt
  static FuelData nd;                                // statisch: schont den Task-Stack
  nd.err[0] = 0;
  xSemaphoreTake(gNetMutex, portMAX_DELAY);
  gCrumbNet = 41;
  radarDrop();
  netMem(true);
  const bool ok = fetchFuel(nd);
  netMem(false);
  gCrumbNet = 42;
  xSemaphoreGive(gNetMutex);
  xSemaphoreTake(gMutex, portMAX_DELAY);
  if (ok) {                                          // Trend: letzte Aenderung merken (nur wenn der alte Stand frisch ist)
    fuelTrend(nd, gFuel);
    gFuel = nd;
  }
  else { gFuel.status = 2; strlcpy(gFuel.err, nd.err, sizeof(gFuel.err)); }
  gFuelVer++;
  xSemaphoreGive(gMutex);
  if (ok) {
    gNetOkAt = millis() | 1;
    if (fails) LOGF("Spritpreise: wieder ok (%u Tankstellen, %u offen)\n", (unsigned)nd.nAll, (unsigned)nd.nOpen);
    fails = 0;
    LOGR("Spritpreise: %u Tankstellen, %u offen, E5 %u, E10 %u\n", (unsigned)nd.nAll, (unsigned)nd.nOpen,
         (unsigned)nd.best5.e5, (unsigned)nd.best10.e10);
  } else {
    if (fails < 4) fails++;
    LOGF("Spritpreise: %s\n", nd.err);
  }
}
