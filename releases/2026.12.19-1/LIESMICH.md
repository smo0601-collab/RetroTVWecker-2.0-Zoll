**Firmware 2026.12.19-1** (RetroCYD unverändert 4.0.3) – Spritpreise nur abrufen, wenn das Design zu sehen ist.

### Spritpreise
- **Nur bei Anzeige:** Die Preise werden nur noch abgerufen, solange das Design „Spritpreise“ auf dem Display zu sehen ist, also nicht im Hintergrund und nicht im Standby. Bisher kam alle 30 Minuten ein Abruf im Hintergrund dazu, wenn das Design im automatischen Wechsel stand.
- **Beim Erscheinen:** Sind die Preise älter als 15 Minuten oder noch keine da, wird sofort abgerufen. Sonst bleiben die vorhandenen stehen, bis sie 15 Minuten alt sind.
- **Bei dauerhafter Anzeige:** alle 15 Minuten (bisher 10), leicht zufällig um 0–90 Sekunden versetzt.
- **Nach Fehlern:** neuer Versuch nach 2, 5, 10, dann 15 Minuten.

### Einspielen
- CYD: `WetterUhr_2026.12.19-1_CYD_update.bin`
- ESP32-C3: `WetterUhr_2026.12.19-1_update.bin`

### Dateien
| Datei | Wofür |
|---|---|
| `WetterUhr_2026.12.19-1_CYD_update.bin` | CYD: Uhr-Update |
| `RetroCYD_4.0.3_update.bin` | CYD: Spiele (unverändert) |
| `WetterUhr_2026.12.19-1_CYD_mitSpielen_erstinstallation.bin` | CYD: Uhr + RetroCYD 4.0.3 per USB an `0x0` |
| `WetterUhr_2026.12.19-1_CYD_erstinstallation.bin` | CYD: nur Uhr per USB an `0x0` |
| `WetterUhr_2026.12.19-1_update.bin` / `_erstinstallation.bin` | ESP32-C3 |
| `WetterUhr_2026.12.19-1_komplett.zip`, `RetroCYD_4.0.3_komplett.zip` | Quellcode |

Nicht auf echter Hardware getestet.
