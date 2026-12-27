**Firmware 2026.12.27-1** (RetroCYD unverändert 4.0.3) – neues Design **Baustelle** (Nummer 30).

- **7-Segment-Uhr mit Bauarbeitern:** Ändert sich eine Ziffer, kommt ein kleiner Arbeiter mit Leiter, hängt überflüssige Segmente ab und hängt sie dort wieder auf, wo eines fehlt. Je geänderter Ziffer einer, um 10:00 Uhr also vier gleichzeitig.
- Der Umbau dauert im Schnitt 7, höchstens rund 11 Sekunden. Die genaue Uhrzeit steht immer in der unteren Zeile.
- Etwa einmal pro Minute passiert etwas: Wackelkontakt, Schubkarre, Kaffeepause oder der Polier.
- Für den automatischen Design-Wechsel muss das Design im Browser angehakt werden.

### Einspielen
- Ab 2026.12.23-1: Browser → *System* → *Online nach Update suchen*
- CYD: `WetterUhr_2026.12.27-1_CYD_update.bin`
- ESP32-C3: `WetterUhr_2026.12.27-1_update.bin`

### Dateien
| Datei | Wofür |
|---|---|
| `WetterUhr_2026.12.27-1_CYD_update.bin` | CYD: Uhr-Update |
| `RetroCYD_4.0.3_update.bin` | CYD: Spiele (unverändert) |
| `WetterUhr_2026.12.27-1_CYD_mitSpielen_erstinstallation.bin` | CYD: Uhr + RetroCYD 4.0.3 per USB an `0x0` |
| `WetterUhr_2026.12.27-1_CYD_erstinstallation.bin` | CYD: nur Uhr per USB an `0x0` (löscht auch das Absturz-Abbild) |
| `WetterUhr_2026.12.27-1_update.bin` / `_erstinstallation.bin` | ESP32-C3 |
| `WetterUhr_2026.12.27-1_komplett.zip`, `RetroCYD_4.0.3_komplett.zip` | Quellcode |

Nicht auf echter Hardware getestet. Am PC getestet: alle 1440 Minutenwechsel eines Tages (Endstand immer richtig), Bilder der Szene, Zuordnung der Design-Nummern.
