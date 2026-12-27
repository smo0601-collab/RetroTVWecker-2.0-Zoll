#pragma once
/*
  face_bau.h - Zifferblatt "Baustelle"
  Grosse 7-Segment-Uhr an einer Baustellenwand. Aendert sich eine Ziffer, kommt ein kleiner Bauarbeiter mit
  Ausziehleiter, stellt sie unter die Ziffer, klettert hoch, haengt die ueberfluessigen Segmente ab, nimmt sie auf die
  Schulter und haengt sie dort wieder auf, wo eines fehlt (fehlt mehr, als frei wird, bringt er neue mit). Neue Segmente
  flackern kurz und leuchten dann. Je Ziffer ein Arbeiter, zur vollen Stunde also bis zu vier gleichzeitig.
  Weil der Umbau einige Sekunden dauert (hoechstens rund 11), steht die genaue Uhrzeit immer klein in der unteren Zeile.

  Dazwischen, etwa einmal pro Minute: Wackelkontakt (ein Segment flackert, ein Arbeiter klopft es mit dem Hammer fest),
  Schubkarre, Kaffeepause am Kabeltrommel-Tisch oder der Polier mit Klemmbrett.
  Uebergang: gelb-schwarzes Baustellenrollo.
*/
#include "faces_fx.h"

namespace f_bau {
using namespace fc;

enum : uint8_t { Z_SKY = 1, Z_WALL, Z_WALL2, Z_POLE, Z_GROUND, Z_GROUND2, Z_OFF, Z_ON, Z_ON2, Z_ONC, Z_DEAD, Z_DEAD2,
                 Z_SKIN, Z_VEST, Z_STRIPE, Z_PANTS, Z_BOOT, Z_H0, Z_H1, Z_H2, Z_H3, Z_LAD, Z_LAD2, Z_TXT, Z_TXT2, Z_BAR,
                 Z_YEL, Z_BLK, Z_WOOD, Z_WOOD2, Z_STEEL, Z_SPARK, Z_SAND, Z_WIN };

static const int GY = 104;                               // Boden (Fussohlen)
static const int DX[4] = {8, 43, 87, 122}, DY = 12;      // Ziffern: linke obere Ecke
static const int DW = 30, DH = 66, TH = 5;               // Breite, Hoehe, Segmentdicke
// Segmente: Bit 0 a oben, 1 b rechts oben, 2 c rechts unten, 3 d unten, 4 e links unten, 5 f links oben, 6 g Mitte
static const uint8_t SEG[11] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F, 0x40};
static const uint8_t ORDER[7] = {3, 4, 2, 6, 5, 1, 0};   // Arbeitsreihenfolge von unten nach oben

static const float WALK = 28.0f, CLIMB = 30.0f;          // px/s
static const float T_RAISE = 0.7f, T_WORK = 0.95f, T_FIX = 1.6f, T_LOWER = 0.45f;

enum : uint8_t { S_IDLE, S_WAIT, S_IN, S_RAISE, S_CLIMB, S_WORK, S_DOWN, S_LOWER, S_OUT };
struct Worker {
  uint8_t st;
  float   t;                // Sekunden im aktuellen Zustand
  float   x, y;             // Fuesse
  int8_t  side;             // -1 kommt von links, 1 von rechts
  uint8_t jobs[7], n, k;    // Segmente in Arbeitsreihenfolge
  uint8_t goal;             // Segmente, die am Ende leuchten sollen
  int8_t  carry;            // Segmente auf der Schulter
  bool    fix, done;        // Wackelkontakt; Handgriff schon ausgefuehrt
  float   top;              // oberes Leiterende
};
enum : uint8_t { X_NONE, X_BARROW, X_COFFEE, X_BOSS };
struct State {
  Worker  w[4];
  uint8_t shown[4];         // gerade haengende Segmente
  float   fl[4][7];         // Restzeit Flackern je Segment
  uint8_t ex; float exT; int8_t exDir;
  int8_t  lastMin; uint8_t exSec; bool exDone;
  int8_t  looseD, looseS;   // Wackelkontakt: Ziffer, Segment (-1 = keiner)
  uint32_t lastT;
  bool    init;
  Sparks<24> sp;
};
FC_POOL_STATE(State);

static uint8_t target(const FaceCtx& c, int d) {
  if (!c.timeOk) return SEG[10];
  const int v = d == 0 ? c.hh / 10 : d == 1 ? c.hh % 10 : d == 2 ? c.mm / 10 : c.mm % 10;
  return SEG[v];
}

static void enter(uint32_t now) {
  pal(Z_SKY, 14, 20, 40);     pal(Z_WALL, 26, 32, 52);    pal(Z_WALL2, 34, 42, 66);  pal(Z_POLE, 58, 68, 96);
  pal(Z_GROUND, 88, 72, 54);  pal(Z_GROUND2, 62, 50, 38); pal(Z_OFF, 44, 38, 56);
  pal(Z_ON, 255, 64, 40);     pal(Z_ON2, 176, 24, 20);    pal(Z_ONC, 255, 170, 120);
  pal(Z_DEAD, 150, 70, 64);   pal(Z_DEAD2, 96, 40, 40);
  pal(Z_SKIN, 246, 196, 150); pal(Z_VEST, 255, 130, 20);  pal(Z_STRIPE, 250, 250, 170);
  pal(Z_PANTS, 50, 90, 180);  pal(Z_BOOT, 70, 46, 30);
  pal(Z_H0, 255, 214, 40);    pal(Z_H1, 240, 240, 240);   pal(Z_H2, 90, 200, 255);   pal(Z_H3, 120, 230, 90);
  pal(Z_LAD, 214, 220, 232);  pal(Z_LAD2, 130, 138, 156);
  pal(Z_TXT, 236, 236, 240);  pal(Z_TXT2, 255, 206, 70);  pal(Z_BAR, 12, 14, 24);
  pal(Z_YEL, 255, 206, 30);   pal(Z_BLK, 22, 22, 26);
  pal(Z_WOOD, 176, 122, 66);  pal(Z_WOOD2, 116, 76, 38);  pal(Z_STEEL, 150, 160, 176);
  pal(Z_SPARK, 255, 240, 150); pal(Z_SAND, 226, 190, 110); pal(Z_WIN, 255, 220, 120);
  memset(&S_, 0, sizeof(State));
  S_.looseD = S_.looseS = -1;
  S_.lastMin = -1;
  S_.lastT = now;
}

// ---------- Segmente ----------
static void segBox(int d, int s, int& x, int& y, bool& hor) {      // linke obere Ecke; waagerecht 24 x 5, senkrecht 5 x 27
  const int X = DX[d];
  hor = s == 0 || s == 3 || s == 6;
  if (hor) { x = X + 3; y = s == 0 ? DY : s == 6 ? DY + (DH - TH) / 2 : DY + DH - TH; }
  else {
    x = (s == 1 || s == 2) ? X + DW - TH : X;
    y = (s == 1 || s == 5) ? DY + 3 : DY + (DH - TH) / 2 + 3;
  }
}
static void segMid(int d, int s, int& x, int& y) {
  bool h; segBox(d, s, x, y, h);
  if (h) { x += 12; y += 2; } else { x += 2; y += 13; }
}
static void tube(int x, int y, bool hor, uint8_t edge, uint8_t body, uint8_t core) {
  static const uint8_t IN[TH] = {2, 1, 0, 1, 2};                    // sechseckige Enden
  for (int i = 0; i < TH; i++) {
    const uint8_t c = (i == 0 || i == TH - 1) ? edge : i == 2 ? core : body;
    if (hor) fb->drawFastHLine(x + IN[i], y + i, 24 - 2 * IN[i], c);
    else     fb->drawFastVLine(x + i, y + IN[i], 27 - 2 * IN[i], c);
  }
}
static void drawDigit(int d, uint32_t now) {
  for (int s = 0; s < 7; s++) {
    int x, y; bool h;
    segBox(d, s, x, y, h);
    if (!(S_.shown[d] & (1 << s))) {                                // leere Halterung: nur die zwei Haken
      if (h) { fb->drawFastVLine(x + 4, y + 1, 3, Z_OFF); fb->drawFastVLine(x + 19, y + 1, 3, Z_OFF); fb->drawFastHLine(x + 5, y + 2, 14, Z_OFF); }
      else   { fb->drawFastHLine(x + 1, y + 4, 3, Z_OFF); fb->drawFastHLine(x + 1, y + 22, 3, Z_OFF); fb->drawFastVLine(x + 2, y + 5, 17, Z_OFF); }
      continue;
    }
    bool on = true;
    if (S_.fl[d][s] > 0) on = ((now / 60) * 7 + s * 3) % 5 > 1;
    if (S_.looseD == d && S_.looseS == s) on = ((now / 70) * 13 % 11) > 4;
    if (on) tube(x, y, h, Z_ON2, Z_ON, Z_ONC);
    else    tube(x, y, h, Z_DEAD2, Z_DEAD2, Z_DEAD);
  }
}

// ---------- Figuren ----------
static uint8_t helmet(int i) { return (uint8_t)(Z_H0 + (i & 3)); }
// Seitenansicht: Fuesse bei (x, y), dir 1 = nach rechts; step = Laufphase (-1 steht)
static void man(int x, int y, int dir, int step, uint8_t helm, bool armUp) {
  const int l = step < 0 ? 0 : (step & 3);
  if (step < 0 || l == 1 || l == 3) {                                // Beine zusammen
    fb->fillRect(x - 2, y - 5, 4, 4, Z_PANTS);
    fb->fillRect(x - 2, y - 1, 4, 1, Z_BOOT);
    fb->drawPixel(x + (dir > 0 ? 2 : -3), y - 1, Z_BOOT);
  } else {                                                           // Schritt
    fb->drawLine(x - 1, y - 5, x - 3, y - 2, Z_PANTS); fb->drawLine(x, y - 5, x - 2, y - 2, Z_PANTS);
    fb->drawLine(x, y - 5, x + 2, y - 2, Z_PANTS);     fb->drawLine(x - 1, y - 5, x + 1, y - 2, Z_PANTS);
    fb->drawFastHLine(x - 4, y - 1, 3, Z_BOOT); fb->drawFastHLine(x + 1, y - 1, 3, Z_BOOT);
  }
  fb->fillRect(x - 3, y - 10, 6, 5, Z_VEST);
  fb->drawFastHLine(x - 3, y - 7, 6, Z_STRIPE);
  fb->fillRect(x - 2, y - 13, 4, 3, Z_SKIN);
  fb->drawPixel(x + (dir > 0 ? 1 : -2), y - 12, Z_BLK);              // Auge
  fb->fillRect(x - 2, y - 15, 4, 2, helm);
  fb->drawFastHLine(dir > 0 ? x - 2 : x - 4, y - 14, 6, helm);       // Schirm nach vorn
  if (armUp) { fb->drawFastVLine(x + (dir > 0 ? 1 : -2), y - 14, 5, Z_VEST); fb->drawPixel(x + (dir > 0 ? 1 : -2), y - 15, Z_SKIN); }
  else       { fb->drawLine(x, y - 9, x + dir * 3, y - 6, Z_VEST); fb->drawPixel(x + dir * 4, y - 6, Z_SKIN); }
}
// Auf der Leiter, von hinten gesehen; Haende greifen nach (hx, hy) oder an die Holme
static void manBack(int x, int y, int step, uint8_t helm, bool reach, int hx, int hy) {
  const int a = step & 1;
  fb->fillRect(x - 3, y - 5 + a, 2, 4 - a, Z_PANTS); fb->fillRect(x + 1, y - 4 - a, 2, 3 + a, Z_PANTS);
  fb->drawFastHLine(x - 3, y - 1, 2, Z_BOOT);        fb->drawFastHLine(x + 1, y - 1 - a, 2, Z_BOOT);
  fb->fillRect(x - 3, y - 10, 6, 6, Z_VEST);
  fb->drawFastVLine(x - 2, y - 10, 5, Z_STRIPE); fb->drawFastVLine(x + 1, y - 10, 5, Z_STRIPE);
  fb->drawFastHLine(x - 3, y - 7, 6, Z_STRIPE);
  fb->fillRect(x - 2, y - 13, 4, 3, Z_SKIN);
  fb->fillRect(x - 3, y - 15, 6, 3, helm);
  if (reach) {
    const int sx = hx < x ? x - 3 : x + 2;
    fb->drawLine(sx, y - 9, hx, hy, Z_VEST); fb->drawLine(sx, y - 8, hx, hy + 1, Z_VEST);
    fb->fillRect(hx - 1, hy - 1, 2, 2, Z_SKIN);
    fb->drawFastVLine(hx < x ? x + 3 : x - 4, y - 10, 3, Z_VEST);    // andere Hand am Holm
  } else {
    fb->drawFastVLine(x - 4, y - 11 - a, 3, Z_VEST); fb->drawFastVLine(x + 3, y - 12 + a, 3, Z_VEST);
    fb->drawPixel(x - 4, y - 12 - a, Z_SKIN); fb->drawPixel(x + 3, y - 13 + a, Z_SKIN);
  }
}
static void ladder(int x, int top, int bot) {                        // steht: zwei Holme, Sprossen
  fb->drawFastVLine(x - 4, top, bot - top, Z_LAD); fb->drawFastVLine(x + 4, top, bot - top, Z_LAD);
  for (int y = bot - 3; y > top + 1; y -= 4) fb->drawFastHLine(x - 3, y, 7, Z_LAD2);
}
static void ladderCarried(int x, int y) {                            // zusammengeschoben, waagerecht ueber dem Kopf
  fb->drawFastHLine(x - 14, y, 28, Z_LAD); fb->drawFastHLine(x - 14, y + 4, 28, Z_LAD);
  for (int k = -12; k < 14; k += 4) fb->drawFastVLine(x + k, y + 1, 3, Z_LAD2);
}
static void bundle(int x, int y, int n) {                            // abgehaengte Segmente (dunkel) uebereinander
  for (int i = 0; i < n && i < 5; i++) {
    fb->drawFastHLine(x - 8, y - i * 2, 16, Z_DEAD); fb->drawFastHLine(x - 7, y - i * 2 + 1, 14, Z_DEAD2);
  }
}

// ---------- Arbeiter: Ablauf ----------
static float feetFor(int d, int s) { int x, y; segMid(d, s, x, y); const float f = (float)(y + 11); return f > GY ? GY : f; }
static float homeX(int side) { return side < 0 ? -18.0f : FB_W + 18.0f; }

static void startWork(int d, uint8_t goal, bool fix, int seg, float wait) {
  Worker& w = S_.w[d];
  memset(&w, 0, sizeof(w));
  w.side = d < 2 ? -1 : 1;
  w.goal = goal; w.fix = fix;
  if (fix) w.jobs[w.n++] = (uint8_t)seg;
  else {
    int have = 0, need = 0;                                          // so viele neue mitbringen, dass es immer reicht
    for (int i = 0; i < 7; i++) {
      const uint8_t s = ORDER[i], b = (uint8_t)(1 << s);
      if (!((S_.shown[d] ^ goal) & b)) continue;
      w.jobs[w.n++] = s;
      have += (S_.shown[d] & b) ? 1 : -1;
      if (-have > need) need = -have;
    }
    w.carry = (int8_t)need;
  }
  if (!w.n) return;
  w.top = GY;
  for (int i = 0; i < w.n; i++) { const float f = feetFor(d, w.jobs[i]) - 5.0f; if (f < w.top) w.top = f; }
  w.x = homeX(w.side); w.y = GY; w.t = -wait;
  w.st = S_WAIT;
}
static void setSt(Worker& w, uint8_t st) { w.st = st; w.t = 0; w.done = false; }
static float toward(float v, float to, float step) { return v < to ? (v + step > to ? to : v + step) : (v - step < to ? to : v - step); }

static void stepWorker(int d, float dt) {
  Worker& w = S_.w[d];
  if (w.st == S_IDLE) return;
  w.t += dt;
  const float cx = (float)(DX[d] + DW / 2);
  switch (w.st) {
    case S_WAIT:  if (w.t >= 0) setSt(w, S_IN); break;
    case S_IN:    w.x = toward(w.x, cx, WALK * dt); if (w.x == cx) setSt(w, S_RAISE); break;
    case S_RAISE: if (w.t >= T_RAISE) setSt(w, S_CLIMB); break;
    case S_CLIMB: {
      const float f = feetFor(d, w.jobs[w.k]);
      w.y = toward(w.y, f, CLIMB * dt);
      if (w.y == f) setSt(w, S_WORK);
      break;
    }
    case S_WORK: {
      const uint8_t s = w.jobs[w.k], b = (uint8_t)(1 << s);
      const float T = w.fix ? T_FIX : T_WORK;
      if (w.fix) {
        const int hit = (int)(w.t / 0.4f);                           // Hammerschlaege: Funken am Segment
        if (w.t - hit * 0.4f < dt && hit > 0) { int x, y; segMid(d, s, x, y); S_.sp.burst((float)x, (float)y, 5, 30.0f, Z_SPARK); }
      } else if (!w.done && w.t >= T * 0.55f) {
        w.done = true;
        if (S_.shown[d] & b) { S_.shown[d] &= (uint8_t)~b; w.carry++; }
        else                 { S_.shown[d] |= b; w.carry--; S_.fl[d][s] = 0.7f; }
      }
      if (w.t >= T) {
        if (w.fix) { S_.looseD = S_.looseS = -1; }
        setSt(w, ++w.k < w.n ? S_CLIMB : S_DOWN);
      }
      break;
    }
    case S_DOWN:  w.y = toward(w.y, GY, CLIMB * 1.25f * dt); if (w.y == GY) setSt(w, S_LOWER); break;
    case S_LOWER: if (w.t >= T_LOWER) setSt(w, S_OUT); break;
    case S_OUT:   w.x = toward(w.x, homeX(w.side), WALK * 1.15f * dt); if (w.x == homeX(w.side)) w.st = S_IDLE; break;
    default: w.st = S_IDLE;
  }
}

static void drawWorker(int d) {
  const Worker& w = S_.w[d];
  if (w.st == S_IDLE || w.st == S_WAIT) return;
  const int x = (int)lroundf(w.x), y = (int)lroundf(w.y), cx = DX[d] + DW / 2;
  const uint8_t h = helmet(d);
  if (w.st == S_IN || w.st == S_OUT) {
    const int dir = w.st == S_IN ? -w.side : w.side;
    const int st = (int)(w.x * 0.22f + 400.0f);
    man(x, y, dir, st, h, true);
    ladderCarried(x, y - 21 + (st & 1));
    bundle(x, y - 24 + (st & 1), w.carry);
    return;
  }
  // Leiter: wird ausgezogen bzw. zusammengeschoben
  float k = 1.0f;
  if (w.st == S_RAISE) k = w.t / T_RAISE;
  if (w.st == S_LOWER) k = 1.0f - w.t / T_LOWER;
  k = fcl(k, 0.0f, 1.0f);
  const float shortTop = GY - 28.0f;
  const float top = w.top < shortTop ? shortTop + (w.top - shortTop) * k : shortTop;
  ladder(cx, (int)top, GY);
  if (w.st == S_RAISE || w.st == S_LOWER) {
    man(cx + w.side * 9, GY, -w.side, -1, h, true);                    // steht aussen neben der Leiter
    bundle(cx + w.side * 9, GY - 18, w.carry);
    return;
  }
  const bool work = w.st == S_WORK;
  int hx = 0, hy = 0, lean = 0;
  if (work) {
    segMid(d, w.jobs[w.k], hx, hy);
    lean = hx < cx - 3 ? -3 : hx > cx + 3 ? 3 : 0;
    if (w.fix) { const float p = fmodf(w.t, 0.4f) / 0.4f; hy += p > 0.75f ? 0 : -4; }      // ausholen, zuschlagen
  }
  manBack(cx + lean, y, (int)(w.y * 0.25f), h, work, hx, hy);
  if (work && w.fix) { fb->drawFastVLine(hx, hy - 3, 5, Z_WOOD); fb->fillRect(hx - 2, hy - 4, 5, 2, Z_STEEL); }
  const int show = w.carry;
  if (show > 0) bundle(cx + lean, y - 17, show);                      // Stapel auf der Schulter
}

// ---------- Zwischendurch ----------
static void barrow(int x, int dir) {                                  // Schubkarre vor dem Mann
  const int bx = x + dir * 13;
  fb->drawLine(x + dir * 4, GY - 6, bx, GY - 5, Z_WOOD2);
  fb->fillTriangle(bx - 7, GY - 9, bx + 7, GY - 9, bx, GY - 3, Z_STEEL);
  fb->fillTriangle(bx - 5, GY - 10, bx + 5, GY - 10, bx, GY - 14, Z_SAND);
  fb->fillCircle(bx + dir * 4, GY - 2, 1, Z_BLK);
  fb->drawPixel(bx + dir * 4, GY - 2, Z_STEEL);
}
static void bubble(int x, int y, const char* s) {
  const int w = txtw(s) + 6;
  x = icl(x, w / 2 + 1, FB_W - w / 2 - 1);
  fb->fillRoundRect(x - w / 2, y, w, 11, 2, Z_TXT);
  fb->fillTriangle(x - 2, y + 10, x + 2, y + 10, x, y + 13, Z_TXT);
  txtc(x, y + 2, s, Z_BLK);
}
static void drawExtra(float dt) {
  if (S_.ex == X_NONE) return;
  S_.exT += dt;
  const float t = S_.exT;
  const int dir = S_.exDir;
  if (S_.ex == X_BARROW) {
    const float p = -24.0f + t * 24.0f, x = dir > 0 ? p : FB_W - p;
    man((int)x, GY, dir, (int)(t * 6.0f), Z_H3, false);
    barrow((int)x, dir);
    if (p > FB_W + 24) S_.ex = X_NONE;
  } else if (S_.ex == X_COFFEE) {
    // zwei Mann treffen sich an der Kabeltrommel in der Mitte
    const float in = 2.2f, stay = 7.5f;
    for (int i = 0; i < 2; i++) {
      const int sd = i ? 1 : -1;
      const float to = 80.0f + sd * 13.0f, home = homeX(sd);
      float x = to; bool walk = false; int face = -sd;
      if (t < in) { x = home + (to - home) * t / in; walk = true; }
      else if (t > in + stay) { x = to + (home - to) * (t - in - stay) / in; walk = true; face = sd; }
      const bool sip = !walk && fmodf(t + i * 1.3f, 2.6f) < 0.8f;
      man((int)x, GY, face, walk ? (int)(t * 7.0f) : -1, i ? Z_H1 : Z_H0, sip);
      if (!walk) {
        const int mx = (int)x - sd * (sip ? 3 : 6), my = sip ? GY - 14 : GY - 9;
        fb->fillRect(mx - 1, my, 3, 3, Z_TXT);                        // Becher, Dampf
        if (!sip) fb->drawPixel(mx + ((int)(t * 4) & 1), my - 2 - ((int)(t * 3) % 3), Z_LAD2);
      }
    }
    if (t > 2 * in + stay) S_.ex = X_NONE;
  } else {                                                            // Polier: kommt, schaut hoch, nickt
    const float in = 2.6f, stay = 4.0f, to = dir > 0 ? 66.0f : 94.0f, home = homeX(-dir);
    float x = to; bool walk = false; int face = dir;
    if (t < in) { x = home + (to - home) * t / in; walk = true; }
    else if (t > in + stay) { x = to + (home - to) * (t - in - stay) / in; walk = true; face = -dir; }
    man((int)x, GY, face, walk ? (int)(t * 6.0f) : -1, Z_H1, false);
    const int bx = (int)x + face * 5;
    fb->fillRect(bx - 2, GY - 11, 4, 6, Z_WOOD); fb->fillRect(bx - 1, GY - 10, 2, 4, Z_TXT);   // Klemmbrett
    if (!walk && t > in + 1.4f) bubble((int)x, GY - 31, "OK!");
    if (t > 2 * in + stay) S_.ex = X_NONE;
  }
}

static bool allIdle() { for (int d = 0; d < 4; d++) if (S_.w[d].st != S_IDLE) return false; return true; }

static void scene(uint32_t now) {
  fb->fillScreen(Z_WALL);
  for (int y = 6; y < GY; y += 12) {                                  // Mauerwerk
    fb->drawFastHLine(0, y, FB_W, Z_WALL2);
    for (int x = ((y / 12) & 1) ? 10 : 22; x < FB_W; x += 24) fb->drawFastVLine(x, y, 12, Z_WALL2);
  }
  // Geruest: Stangen und Laufbohle ueber den Ziffern
  for (int i = 0; i < 3; i++) fb->fillRect(i == 0 ? 2 : i == 1 ? 79 : 156, 4, 2, GY - 4, Z_POLE);
  fb->fillRect(0, 4, FB_W, 2, Z_POLE);
  for (int d = 0; d < 4; d++) { fb->drawFastVLine(DX[d] + 7, 6, 6, Z_POLE); fb->drawFastVLine(DX[d] + 22, 6, 6, Z_POLE); }   // Aufhaengung
  // Boden, Kabeltrommel, Absperrung mit Blinklicht
  fb->fillRect(0, GY, FB_W, 6, Z_GROUND);
  for (int x = 3; x < FB_W; x += 11) fb->drawPixel(x, GY + 2 + (x & 1), Z_GROUND2);
  fb->fillRect(74, GY - 7, 13, 2, Z_WOOD); fb->fillRect(76, GY - 5, 9, 3, Z_WOOD2); fb->fillRect(74, GY - 2, 13, 2, Z_WOOD);
  const bool bl = (now / 600) & 1;
  fb->fillRect(79, GY - 10, 3, 3, bl ? Z_YEL : Z_WOOD2);
}

static void draw(const FaceCtx& c) {
  const float dt = frameDt(c.now, S_.lastT);
  if (!S_.init) {                                                     // beim Erscheinen haengt gleich die richtige Zeit
    for (int d = 0; d < 4; d++) S_.shown[d] = target(c, d);
    S_.init = true; S_.lastMin = (int8_t)c.mm; S_.exDone = true;
    S_.exSec = 0;
  }
  // Ziffern geaendert? Je Ziffer ein Arbeiter; die innere Ziffer zuerst, damit sich zwei von einer Seite nicht ueberholen
  for (int d = 0; d < 4; d++) {
    if (S_.w[d].st != S_IDLE) continue;
    const uint8_t g = target(c, d);
    if (g != S_.shown[d]) {
      if (S_.looseD == d) S_.looseD = S_.looseS = -1;
      startWork(d, g, false, 0, (d == 0 || d == 3) && target(c, d == 0 ? 1 : 2) != S_.shown[d == 0 ? 1 : 2] ? 1.1f : 0.0f);
    }
  }
  if (c.timeOk && S_.lastMin != (int8_t)c.mm) { S_.lastMin = (int8_t)c.mm; S_.exDone = false; S_.exSec = (uint8_t)(20 + rn(14)); }
  if (c.timeOk && !S_.exDone && c.ss >= S_.exSec && c.ss < 42 && S_.ex == X_NONE && allIdle()) {
    S_.exDone = true;
    S_.exT = 0; S_.exDir = rn(2) ? 1 : -1;
    const int k = rn(5);
    if (k < 2) {                                                      // Wackelkontakt
      const int d = rn(4);
      int s = rn(7);
      while (!(S_.shown[d] & (1 << s))) s = (s + 1) % 7;
      S_.looseD = (int8_t)d; S_.looseS = (int8_t)s;
      startWork(d, S_.shown[d], true, s, 1.5f);
    } else S_.ex = (uint8_t)(X_BARROW + k - 2);
  }
  for (int d = 0; d < 4; d++) {
    stepWorker(d, dt);
    for (int s = 0; s < 7; s++) if (S_.fl[d][s] > 0) S_.fl[d][s] -= dt;
  }
  S_.sp.step(dt, 60.0f);

  scene(c.now);
  for (int d = 0; d < 4; d++) drawDigit(d, c.now);
  const bool col = !c.timeOk || !(c.ss & 1);                          // Doppelpunkt: zwei Lampen am mittleren Mast
  for (int i = 0; i < 2; i++) {
    const int y = DY + 20 + i * 24;
    fb->fillRect(77, y, 6, 6, Z_ON2); fb->fillRect(78, y + 1, 4, 4, col ? Z_ON : Z_DEAD2);
    if (col) fb->fillRect(79, y + 2, 2, 2, Z_ONC);
  }
  for (int d = 0; d < 4; d++) drawWorker(d);
  drawExtra(dt);
  S_.sp.draw();

  // untere Zeile: Datum, genaue Uhrzeit, Temperatur
  fb->fillRect(0, GY + 6, FB_W, FB_H - GY - 6, Z_BAR);
  char b[20];
  if (c.timeOk) {
    char wd[8];
    upper(wd, WD_SHORT[c.wday % 7], sizeof(wd));
    snprintf(b, sizeof(b), "%s %d.%d.", wd, c.mday, c.mon);
    txt(3, FB_H - 9, b, Z_TXT);
    if (c.showSec) snprintf(b, sizeof(b), "%02d:%02d:%02d", c.hh, c.mm, c.ss);
    else           snprintf(b, sizeof(b), "%02d:%02d", c.hh, c.mm);
    txtc(86, FB_H - 9, b, Z_TXT2);
  }
  if (c.hasWx) tempTxt(FB_W - 3 - tempW(c.temp, 1), FB_H - 9, c.temp, Z_TXT);
}

// Uebergang: gelb-schwarz gestreiftes Rollo faehrt herunter
static void cover(float p, bool in, uint32_t now) {
  (void)in; (void)now;
  const int h = (int)(p * (FB_H + 3));
  uint8_t* b = buf();
  for (int y = 0; y < h && y < FB_H; y++) {
    const int sy = y - h;                                             // Streifen wandern mit
    for (int x = 0; x < FB_W; x++) b[y * FB_W + x] = (((x + sy + 480) / 10) & 1) ? Z_YEL : Z_BLK;
  }
  if (h > 0 && h <= FB_H) fb->drawFastHLine(0, h - 1, FB_W, Z_STEEL);
}

}  // namespace f_bau
