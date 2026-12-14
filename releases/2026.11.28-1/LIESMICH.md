**Firmware 2026.11.28-1** (RetroCYD unverändert 4.0.3) – Zeitplan-Dimmung je Wochentag.

### Neu
- **Dimmen oder Display aus je Wochentag:** Browser > Helligkeit > Zeitplan-Dimmung, Häkchen „Für jeden Wochentag einzeln einstellen“. Für Montag bis Sonntag lässt sich jeweils wählen:
  - nichts, dimmen oder Display aus
  - mit eigener Beginn- und Endzeit
- **Fenster über Mitternacht:** Es gehört zum Tag, an dem es beginnt. „Fr 23:00–08:00“ gilt also bis Samstag früh.
- **Für alle Tage gleich:** Helligkeit beim Dimmen und Testbild.
- **Ohne das Häkchen** bleibt alles wie bisher, also ein Fenster für alle Tage. Die Tabelle übernimmt beim ersten Mal die bisherigen Zeiten und die Einstellung „Display aus“.
- **Status-Seite:** Bei „je Wochentag“ stehen dort alle Tage, heute zuerst.

### Einspielen
- CYD: `WetterUhr_2026.11.28-1_CYD_update.bin`
- ESP32-C3: `WetterUhr_2026.11.28-1_update.bin`

### Dateien
| Datei | Wofür |
|---|---|
| `WetterUhr_2026.11.28-1_CYD_update.bin` | CYD: Uhr-Update |
| `RetroCYD_4.0.3_update.bin` | CYD: Spiele (unverändert) |
| `WetterUhr_2026.11.28-1_CYD_mitSpielen_erstinstallation.bin` | CYD: Uhr + RetroCYD 4.0.3 per USB an `0x0` |
| `WetterUhr_2026.11.28-1_CYD_erstinstallation.bin` | CYD: nur Uhr per USB an `0x0` |
| `WetterUhr_2026.11.28-1_update.bin` / `_erstinstallation.bin` | ESP32-C3 |
| `WetterUhr_2026.11.28-1_komplett.zip`, `RetroCYD_4.0.3_komplett.zip` | Quellcode |

Nicht auf echter Hardware getestet.
