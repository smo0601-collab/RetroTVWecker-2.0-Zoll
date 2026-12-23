**Firmware 2026.12.23-1** (RetroCYD unverändert 4.0.3) – große Durchsicht: Speicher, Dauerbetrieb, Schutz, Online-Update, Sicherung.

### Stabilität
- **Speicher-Tiefstände an der Ursache behoben:** Der WLAN-Treiber durfte bis zu 32 Empfangspuffer holen, zusammen 74 KB. Jetzt sind es 12, höchstens 28 KB. Der Absturz vom 21.12. passt zu diesem Bild, bewiesen ist der Zusammenhang nicht.
- **Dauerbetrieb:** Nach 24,8 Tagen ohne Neustart wäre der automatische Design-Wechsel stehen geblieben. Die Uhr startet jetzt nach 20 Tagen nachts zwischen 3 und 5 Uhr kurz neu.
- **Notbetrieb:** Nach drei Abstürzen kurz nach dem Start laufen eine Stunde nur Uhr und Browser, damit sich noch ein Update einspielen lässt.
- **Flugradar:** Gestörte Dienste pausieren 30 s bis 8 min, statt alle 15 s gefragt zu werden.

### Browser (System)
- **Online nach Update suchen:** Der Browser lädt die Datei von GitHub und schickt sie an die Uhr. Das klappt ab dieser Version, also erstmals beim nächsten Update.
- **Einstellungen sichern** und wieder einspielen, auch für eine zweite Uhr. WLAN-Daten und Browser-Passwort sind nicht enthalten.
- **Schutz:** Formulare fremder Webseiten werden abgelehnt. Nach 5 falschen Passwörtern ist die Absender-Adresse 60 s gesperrt.

### Anzeige und Protokoll
- **Spritpreise:** Pfeil mit der letzten Änderung in Cent (grün billiger, orange teurer).
- **Protokoll:** im Standby nur noch eine Zustandszeile pro Stunde, dadurch reicht es länger zurück.

### Einspielen
- CYD: `WetterUhr_2026.12.23-1_CYD_update.bin`
- ESP32-C3: `WetterUhr_2026.12.23-1_update.bin`

### Dateien
| Datei | Wofür |
|---|---|
| `WetterUhr_2026.12.23-1_CYD_update.bin` | CYD: Uhr-Update |
| `RetroCYD_4.0.3_update.bin` | CYD: Spiele (unverändert) |
| `WetterUhr_2026.12.23-1_CYD_mitSpielen_erstinstallation.bin` | CYD: Uhr + RetroCYD 4.0.3 per USB an `0x0` |
| `WetterUhr_2026.12.23-1_CYD_erstinstallation.bin` | CYD: nur Uhr per USB an `0x0` (löscht auch das Absturz-Abbild) |
| `WetterUhr_2026.12.23-1_update.bin` / `_erstinstallation.bin` | ESP32-C3 |
| `WetterUhr_2026.12.23-1_komplett.zip`, `RetroCYD_4.0.3_komplett.zip` | Quellcode |

Nicht auf echter Hardware getestet. Am PC getestet: Sicherung hin und zurück, Online-Update im Browser-JavaScript (mit nachgestellten Antworten), Preistrend und Bild der Spritpreise, Zeitlogik von Neustart, Notbetrieb und Radar-Pausen.
