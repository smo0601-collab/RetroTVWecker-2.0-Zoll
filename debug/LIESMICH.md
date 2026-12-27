# Debug-Dateien (.elf) zum Auswerten von Abstürzen

Seit Firmware 2026.12.21-1 schreibt die Uhr nach einem Absturz eine Zeile „Absturz-Abbild“ ins Protokoll (`/log`):

```
Absturz-Abbild: Firmware-Kennung 2f4986a2, Task 'net', PC 400d1234, Ursache 28, Adresse 00000000, Spur 400d1234 400d5678 ...
```

Die **Firmware-Kennung** sind die ersten 8 Zeichen der SHA-256-Prüfsumme der .elf-Datei, aus der die Firmware gebaut wurde.
Mit der passenden Datei aus dieser Tabelle lassen sich die Adressen in Funktionen und Quelltext-Zeilen übersetzen:

| Datei | Firmware-Kennung |
|---|---|
| `WetterUhr_2026.12.19-1_C3.elf.xz` | `d62ea615` |
| `WetterUhr_2026.12.19-1_CYD.elf.xz` | `2f4986a2` |
| `WetterUhr_2026.12.21-1_C3.elf.xz` | `60badac7` |
| `WetterUhr_2026.12.21-1_CYD.elf.xz` | `b8a335b8` |
| `WetterUhr_2026.12.23-1_C3.elf.xz` | `0e6bd590` |
| `WetterUhr_2026.12.23-1_CYD.elf.xz` | `e4196970` |
| `WetterUhr_2026.12.27-1_C3.elf.xz` | `cb8bdd1e` |
| `WetterUhr_2026.12.27-1_CYD.elf.xz` | `0d1cb38a` |

Auspacken und übersetzen (Werkzeug aus dem ESP32-Arduino-Paket, CYD = Xtensa, C3 = RISC-V):

```
xz -d WetterUhr_2026.12.19-1_CYD.elf.xz
xtensa-esp32-elf-addr2line -pfiaC -e WetterUhr_2026.12.19-1_CYD.elf 400d1234 400d5678 ...
riscv32-esp-elf-addr2line  -pfiaC -e WetterUhr_2026.12.19-1_C3.elf  42001234 ...
```

Ältere Firmware-Stände haben hier keine .elf-Datei.
