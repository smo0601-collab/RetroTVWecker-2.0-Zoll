#pragma once
// Datentypen fuer die Spritpreise (fuel.h); frueh eingebunden, weil die Arduino-IDE Prototypen an den Anfang setzt
#include <time.h>

struct FuelSt {
  char     name[20] = "";     // Marke (sonst Name), ASCII
  char     street[22] = "";   // Strasse, ASCII
  uint16_t e5 = 0, e10 = 0;   // Preis in Zehntel-Cent (1749 = 1,749 EUR), 0 = keiner
  uint16_t dist10 = 0;        // Entfernung in 0,1 km
};
static const int FUEL_NEAR = 4;
struct FuelData {
  uint8_t  status = 0;        // 0 noch nichts, 1 ok, 2 Fehler (alte Preise bleiben), 3 kein Schluessel
  FuelSt   best5, best10;     // guenstigste offene Tankstelle je Sorte
  FuelSt   near[FUEL_NEAR];   // die naechsten offenen Tankstellen
  uint8_t  nNear = 0;
  uint16_t nOpen = 0, nAll = 0;
  uint16_t avg5 = 0, avg10 = 0;   // Durchschnitt der offenen (Zehntel-Cent)
  int16_t  d5 = 0, d10 = 0;   // letzte Aenderung des guenstigsten Preises (Zehntel-Cent, + teurer, - billiger)
  time_t   at = 0;            // Zeitpunkt des Abrufs
  uint8_t  rad = 0;           // Umkreis dieses Abrufs
  uint32_t fetchedMs = 0;
  char     err[40] = "";
};
