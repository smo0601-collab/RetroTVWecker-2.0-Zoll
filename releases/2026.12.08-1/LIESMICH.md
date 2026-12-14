**Firmware 2026.12.08-1** (RetroCYD unverändert 4.0.3) – Aquarium: ruhigere Fische, Hai und Taucher; Kurz-Einschalten bei „Display aus“.

### Aquarium
- **Kein Zappeln mehr:** Die Fische haben bei jedem kleinen Richtungswechsel gewendet, etwa kurz vor dem Ziel oder beim Fressen. Jetzt wenden sie nur bei deutlicher Bewegung in die andere Richtung und höchstens alle 0,7 s. Am PC nachgezählt (10 Minuten, 6 Fische): statt 8409 Richtungswechseln der Zeichnung noch 583.
- **Hai:** Er gleitet mit schlagender Schwanzflosse durchs Becken. Die Fische fliehen, der Kugelfisch bläst sich auf.
- **Taucher:** Mit Flossen, Pressluftflasche und Blasenspur. Er hält in der Mitte an und fotografiert zweimal mit Blitz; die Fische kommen neugierig näher.
- **Reihenfolge der Besuche:** Seeschlange, U-Boot, Hai, Taucher. Der Browser-Knopf „Besuch“ holt den nächsten sofort.

### Zeitfenster „Display aus“
- **Kurz einschalten:** Eine Berührung schaltet das Display für 10 Sekunden mit 5–10 % Helligkeit ein, danach geht es wieder aus. Die Helligkeit stellst du im Browser unter Helligkeit > Zeitplan-Dimmung ein, Standard ist 5 %.
- **An lassen:** Eine zweite Berührung in diesen 10 Sekunden lässt das Display bis zum nächsten Fenster an.
- **Wecker:** Er schaltet das Display wie bisher normal ein.

### Einspielen
- CYD: `WetterUhr_2026.12.08-1_CYD_update.bin`
- ESP32-C3: `WetterUhr_2026.12.08-1_update.bin`

### Dateien
| Datei | Wofür |
|---|---|
| `WetterUhr_2026.12.08-1_CYD_update.bin` | CYD: Uhr-Update |
| `RetroCYD_4.0.3_update.bin` | CYD: Spiele (unverändert) |
| `WetterUhr_2026.12.08-1_CYD_mitSpielen_erstinstallation.bin` | CYD: Uhr + RetroCYD 4.0.3 per USB an `0x0` |
| `WetterUhr_2026.12.08-1_CYD_erstinstallation.bin` | CYD: nur Uhr per USB an `0x0` |
| `WetterUhr_2026.12.08-1_update.bin` / `_erstinstallation.bin` | ESP32-C3 |
| `WetterUhr_2026.12.08-1_komplett.zip`, `RetroCYD_4.0.3_komplett.zip` | Quellcode |

Nicht auf echter Hardware getestet. Die neuen Aquarium-Szenen wurden am PC gezeichnet und angesehen.
