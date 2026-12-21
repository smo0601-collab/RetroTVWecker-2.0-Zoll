**Firmware 2026.12.21-1** (RetroCYD unverändert 4.0.3) – Absturz-Abbild im Protokoll, stärkster WLAN-Zugangspunkt.

### Aus dem Protokoll vom 17.–21.12. (CYD, 2026.12.19-1)
- **Absturz am 21.12. gegen 00:16** (PANIC, im Standby, während der Wetter-Abfrage): Die bisherige Spur reicht nicht, um die Stelle zu finden. Bei jedem Absturz legt das System aber ein Absturz-Abbild im Flash ab. Neu wird es beim nächsten Start ausgewertet und als Zeile **„Absturz-Abbild“** ins Protokoll geschrieben: Task, Programmadresse, Ursache, Rücksprung-Adressen und Kennung der Firmware. Das Abbild vom 21.12. liegt noch in der Uhr und erscheint nach diesem Update im Protokoll. Die passenden .elf-Dateien zum Übersetzen der Adressen liegen im Ordner [`debug/`](../../debug).
- **Schwaches WLAN nach dem Neustart** (−76 bis −84 dBm statt vorher −46 dBm): Gibt es mehrere Zugangspunkte mit gleichem Namen (Mesh, Repeater), nahm die Uhr den ersten gefundenen. Jetzt sucht sie alle Kanäle ab und nimmt den stärksten. Die Zeile „WLAN ok“ nennt Zugangspunkt, Kanal und Signal.
- **„Design 62“ in der Zustandszeile:** Das war die 20-Sekunden-Feiertags-Einblendung zum 4. Advent, die zufällig genau zur Zeit der Zustandszeile lief. Jetzt steht dort das eigentliche Design mit dem Zusatz „(gerade Feiertags-Einblendung)“.

### Einspielen
- CYD: `WetterUhr_2026.12.21-1_CYD_update.bin`
- ESP32-C3: `WetterUhr_2026.12.21-1_update.bin`

### Dateien
| Datei | Wofür |
|---|---|
| `WetterUhr_2026.12.21-1_CYD_update.bin` | CYD: Uhr-Update |
| `RetroCYD_4.0.3_update.bin` | CYD: Spiele (unverändert) |
| `WetterUhr_2026.12.21-1_CYD_mitSpielen_erstinstallation.bin` | CYD: Uhr + RetroCYD 4.0.3 per USB an `0x0` |
| `WetterUhr_2026.12.21-1_CYD_erstinstallation.bin` | CYD: nur Uhr per USB an `0x0` (löscht auch das Absturz-Abbild) |
| `WetterUhr_2026.12.21-1_update.bin` / `_erstinstallation.bin` | ESP32-C3 |
| `WetterUhr_2026.12.21-1_komplett.zip`, `RetroCYD_4.0.3_komplett.zip` | Quellcode |

Nicht auf echter Hardware getestet.
