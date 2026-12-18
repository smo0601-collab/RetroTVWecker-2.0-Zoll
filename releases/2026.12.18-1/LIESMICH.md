**Firmware 2026.12.18-1** (RetroCYD unverändert 4.0.3) – neues Info-Design „Spritpreise“ (Super E5 und E10).

### Spritpreise (Design 29)
- **Karten oben:** Der günstigste Preis für **Super E5** und **Super E10** im Umkreis, mit hochgestellter letzter Ziffer wie an der Tankstelle. Dazu Marke, Entfernung, Straße und das Mittel aller offenen Tankstellen.
- **Liste darunter:** Die vier nächsten offenen Tankstellen mit beiden Preisen; der günstigste ist grün.
- **Unterste Zeile:** Stand, Anzahl offener Tankstellen und Quelle. Ist der Stand älter als 40 Minuten oder ist der letzte Abruf gescheitert, steht sie in Orange.
- **Daten:** Markttransparenzstelle für Kraftstoffe (MTS-K) über Tankerkönig, Lizenz CC BY 4.0. Nur Deutschland.

### Einrichten
1. Kostenlosen API-Schlüssel bei [creativecommons.tankerkoenig.de](https://creativecommons.tankerkoenig.de) beantragen (Reiter „API-Key“, kommt per Mail).
2. Im Browser unter **Zeit & Wetter > Spritpreise** den Schlüssel eintragen, den Umkreis wählen (1–25 km, Standard 5 km) und speichern. Als Standort gelten die Koordinaten des Wetters.
3. Das Design „Spritpreise“ wählen oder in den automatischen Wechsel aufnehmen.

Ob der Abruf klappt, zeigt die Status-Seite in der neuen Zeile „Spritpreise“. Dort steht auch die Meldung des Dienstes, z. B. „apikey nicht gefunden“.

**Abruf:** alle 10 Minuten (plus zufällig bis zu 1 Minute), solange das Design zu sehen ist. Steht es nur im automatischen Wechsel, alle 30 Minuten. Das hält die Regeln von Tankerkönig ein.

### Einspielen
- CYD: `WetterUhr_2026.12.18-1_CYD_update.bin`
- ESP32-C3: `WetterUhr_2026.12.18-1_update.bin`

### Dateien
| Datei | Wofür |
|---|---|
| `WetterUhr_2026.12.18-1_CYD_update.bin` | CYD: Uhr-Update |
| `RetroCYD_4.0.3_update.bin` | CYD: Spiele (unverändert) |
| `WetterUhr_2026.12.18-1_CYD_mitSpielen_erstinstallation.bin` | CYD: Uhr + RetroCYD 4.0.3 per USB an `0x0` |
| `WetterUhr_2026.12.18-1_CYD_erstinstallation.bin` | CYD: nur Uhr per USB an `0x0` |
| `WetterUhr_2026.12.18-1_update.bin` / `_erstinstallation.bin` | ESP32-C3 |
| `WetterUhr_2026.12.18-1_komplett.zip`, `RetroCYD_4.0.3_komplett.zip` | Quellcode |

Nicht auf echter Hardware getestet. Am PC getestet: die Auswertung einer Beispielantwort von Tankerkönig (mit geschlossenen Tankstellen, fehlenden Preisen, Umlauten, leerer Liste und Fehlermeldung) und das Bild des Designs. Gegen den echten Dienst konnte ich nicht testen, weil er vom Build-Rechner aus nicht erreichbar ist.
