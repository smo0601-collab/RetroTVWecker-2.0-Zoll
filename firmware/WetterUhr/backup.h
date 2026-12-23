#pragma once
/*
  backup.h - Einstellungen als Datei sichern und wieder einspielen (Browser > System)

  Gelesen und geschrieben wird der ganze NVS-Bereich "wuhr" Eintrag fuer Eintrag. Neue Einstellungen sind damit
  automatisch dabei, ohne dass hier etwas ergaenzt werden muss. Beim naechsten Start prueft settingsLoad() wie immer
  alle Wertebereiche.

  Nicht in der Datei: WLAN-Name und -Passwort, Browser-Passwort (Datei darf herumliegen) sowie Dinge, die zum
  einzelnen Geraet gehoeren (Touch-Kalibrierung, Ferien-Zwischenspeicher). Beim Einspielen bleiben sie, wie sie sind.
  Drehung und Display-Anpassung werden nur uebernommen, wenn die Datei vom gleichen Board stammt.

  Format: {"app":"WetterUhr","fw":"...","board":"CYD","e":{"<Name>":["<Typ>",Wert],...}}
  Typen: u8 i8 u16 i16 u32 i32 (Zahl), u64 (Text), s (Text), b (Hex)
*/
#include <nvs.h>

namespace bak {

static const char* const BOARD_ID = BOARD_CYD ? "CYD" : "C3";

static bool inSet(const char* k, const char* const* list, int n) {
  for (int i = 0; i < n; i++) if (strcmp(k, list[i]) == 0) return true;
  return false;
}
static bool skipKey(const char* k) {
  static const char* const S[] = {"ssid", "pass", "webpw", "relay", "tcal", "pused", "calfer"};
  return inSet(k, S, 7);
}
static bool boardKey(const char* k) {
  static const char* const S[] = {"rot", "panel", "pflg"};
  return inSet(k, S, 3);
}

static bool save(String& out) {
  nvs_handle_t h;
  if (nvs_open("wuhr", NVS_READONLY, &h) != ESP_OK) return false;
  JsonDocument doc;
  doc["app"] = "WetterUhr"; doc["fw"] = FW_VERSION; doc["board"] = BOARD_ID;
  JsonObject e = doc["e"].to<JsonObject>();
  nvs_iterator_t it = nullptr;
  esp_err_t r = nvs_entry_find("nvs", "wuhr", NVS_TYPE_ANY, &it);
  while (r == ESP_OK && it) {
    nvs_entry_info_t in;
    nvs_entry_info(it, &in);
    if (!skipKey(in.key)) {
      JsonArray a = e[in.key].to<JsonArray>();
      switch (in.type) {
        case NVS_TYPE_U8:  { uint8_t v = 0;  nvs_get_u8(h, in.key, &v);  a.add("u8");  a.add(v); break; }
        case NVS_TYPE_I8:  { int8_t v = 0;   nvs_get_i8(h, in.key, &v);  a.add("i8");  a.add(v); break; }
        case NVS_TYPE_U16: { uint16_t v = 0; nvs_get_u16(h, in.key, &v); a.add("u16"); a.add(v); break; }
        case NVS_TYPE_I16: { int16_t v = 0;  nvs_get_i16(h, in.key, &v); a.add("i16"); a.add(v); break; }
        case NVS_TYPE_U32: { uint32_t v = 0; nvs_get_u32(h, in.key, &v); a.add("u32"); a.add(v); break; }
        case NVS_TYPE_I32: { int32_t v = 0;  nvs_get_i32(h, in.key, &v); a.add("i32"); a.add(v); break; }
        case NVS_TYPE_U64: {
          uint64_t v = 0; char b[24];
          nvs_get_u64(h, in.key, &v);
          snprintf(b, sizeof(b), "%llu", (unsigned long long)v);
          a.add("u64"); a.add(b); break;
        }
        case NVS_TYPE_STR: {
          char b[200]; size_t n = sizeof(b);
          if (nvs_get_str(h, in.key, b, &n) == ESP_OK) { a.add("s"); a.add(b); }
          break;
        }
        case NVS_TYPE_BLOB: {
          uint8_t b[128]; size_t n = sizeof(b);
          if (nvs_get_blob(h, in.key, b, &n) == ESP_OK) {
            char x[257];
            for (size_t i = 0; i < n; i++) snprintf(x + i * 2, 3, "%02x", b[i]);
            x[n * 2] = 0;
            a.add("b"); a.add(x);
          }
          break;
        }
        default: break;
      }
      if (a.size() != 2) e.remove(in.key);
    }
    r = nvs_entry_next(&it);
  }
  nvs_release_iterator(it);
  nvs_close(h);
  if (doc.overflowed() || !e.size()) return false;
  serializeJson(doc, out);
  return out.length() > 40;
}

static int hexv(char c) { return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1; }

// Anzahl uebernommener Einstellungen, 0 = keine gueltige Datei, < 0 = Schreibfehler
static int load(const String& in) {
  JsonDocument doc;
  if (deserializeJson(doc, in) || strcmp(doc["app"] | "", "WetterUhr") != 0) return 0;
  JsonObjectConst e = doc["e"].as<JsonObjectConst>();
  if (e.isNull() || !e.size()) return 0;
  const bool same = strcmp(doc["board"] | "", BOARD_ID) == 0;
  nvs_handle_t h;
  if (nvs_open("wuhr", NVS_READWRITE, &h) != ESP_OK) return -1;
  int n = 0, bad = 0;
  for (JsonPairConst kv : e) {
    const char* k = kv.key().c_str();
    if (!k[0] || strlen(k) > 15 || skipKey(k) || (!same && boardKey(k))) continue;
    const char* t = kv.value()[0] | "";
    JsonVariantConst v = kv.value()[1];
    const char* s = v | "";
    esp_err_t r = ESP_FAIL;
    if (!strcmp(t, "u8"))       r = nvs_set_u8(h, k, v.as<uint8_t>());
    else if (!strcmp(t, "i8"))  r = nvs_set_i8(h, k, v.as<int8_t>());
    else if (!strcmp(t, "u16")) r = nvs_set_u16(h, k, v.as<uint16_t>());
    else if (!strcmp(t, "i16")) r = nvs_set_i16(h, k, v.as<int16_t>());
    else if (!strcmp(t, "u32")) r = nvs_set_u32(h, k, v.as<uint32_t>());
    else if (!strcmp(t, "i32")) r = nvs_set_i32(h, k, v.as<int32_t>());
    else if (!strcmp(t, "u64")) r = nvs_set_u64(h, k, strtoull(s, nullptr, 10));
    else if (!strcmp(t, "s"))   r = strlen(s) < 200 ? nvs_set_str(h, k, s) : ESP_FAIL;
    else if (!strcmp(t, "b")) {
      uint8_t b[128];
      const size_t L = strlen(s);
      bool ok = L && L % 2 == 0 && L <= sizeof(b) * 2;
      for (size_t i = 0; ok && i < L; i += 2) {
        const int a = hexv(s[i]), c = hexv(s[i + 1]);
        if (a < 0 || c < 0) ok = false; else b[i / 2] = (uint8_t)(a << 4 | c);
      }
      if (ok) r = nvs_set_blob(h, k, b, L / 2);
    }
    if (r == ESP_OK) n++; else bad++;
  }
  const bool ok = nvs_commit(h) == ESP_OK;
  nvs_close(h);
  if (bad) LOGF("Einstellungen einspielen: %d Eintraege nicht uebernommen\n", bad);
  return ok ? n : -1;
}

}  // namespace bak
