**Firmware 2026.12.03-1** (RetroCYD unverändert 4.0.3) – Badminton: neue Zählweise 3x15.

### Badminton zählt nach der neuen Zählweise (3x15)
- **Satzlänge:** Weiterhin zwei Gewinnsätze im Rallye-Punkt-System, ein Satz geht aber nur bis 15 Punkte.
- **Verlängerung:** Ab 14:14 gewinnt, wer zuerst zwei Punkte Vorsprung hat. Bei 20:20 entscheidet der nächste Punkt, spätestens bei 21 ist Schluss. Die Anzeige „VERLÄNGERUNG“ erscheint jetzt ab 14:14.
- **Pause:** Sie kommt bei 8 Punkten (bisher 11). Im dritten Satz werden dort die Seiten gewechselt.
- **Unverändert:** Seitenwechsel nach jedem Satz. Wer einen Satz gewinnt, schlägt im nächsten zuerst auf.

Ein gesichertes Match nach alter Zählung läuft weiter. Ist ein Satz nach der neuen Zählung schon gewonnen (z. B. 16:12), wird er beim nächsten Anzeigen abgeschlossen.

### Einspielen
- CYD: `WetterUhr_2026.12.03-1_CYD_update.bin`
- ESP32-C3: `WetterUhr_2026.12.03-1_update.bin`

### Dateien
| Datei | Wofür |
|---|---|
| `WetterUhr_2026.12.03-1_CYD_update.bin` | CYD: Uhr-Update |
| `RetroCYD_4.0.3_update.bin` | CYD: Spiele (unverändert) |
| `WetterUhr_2026.12.03-1_CYD_mitSpielen_erstinstallation.bin` | CYD: Uhr + RetroCYD 4.0.3 per USB an `0x0` |
| `WetterUhr_2026.12.03-1_CYD_erstinstallation.bin` | CYD: nur Uhr per USB an `0x0` |
| `WetterUhr_2026.12.03-1_update.bin` / `_erstinstallation.bin` | ESP32-C3 |
| `WetterUhr_2026.12.03-1_komplett.zip`, `RetroCYD_4.0.3_komplett.zip` | Quellcode |

Nicht auf echter Hardware getestet.
