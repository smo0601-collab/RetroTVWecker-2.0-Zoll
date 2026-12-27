# Aenderungen

Jede Version nennt die geaenderten Dateien. Fuer ein Update genuegt es, genau diese Dateien im Sketch-Ordner
zu ersetzen (neue hinzufuegen, entfernte loeschen), die Binaerdatei zu exportieren und per WLAN einzuspielen
(README, "Update ueber WLAN"). Die installierte Version steht im Browser unter Status > Firmware.

## 2026.12.27-1 - Neues Design "Baustelle" (Nummer 30)

- 7-Segment-Uhr an einer Baustellenwand. Aendert sich eine Ziffer, kommt ein kleiner Bauarbeiter mit Leiter, haengt die
  ueberfluessigen Segmente ab und haengt sie dort wieder auf, wo eines fehlt. Neue Segmente bringt er mit, uebrige nimmt
  er wieder mit. Je geaenderter Ziffer ein Arbeiter, um 10:00 Uhr also vier gleichzeitig.
- Die neue Zeit haengt nach durchschnittlich 7, hoechstens rund 11 Sekunden. Solange steht die genaue Uhrzeit unten.
- Etwa einmal pro Minute passiert etwas: Wackelkontakt (wird mit dem Hammer behoben), Schubkarre, Kaffeepause, Polier.
- Uebergang: gelb-schwarzes Rollo.
- Das Design ist in der Liste fuer den automatischen Wechsel nicht von selbst angehakt.

Dateien: face_bau.h (neu), faces.h, WetterUhr.ino, config.h, webui.h, lang_web.h, README.md

## 2026.12.23-1 - Grosse Durchsicht: Speicher, Dauerbetrieb, Schutz, Online-Update, Sicherung

Stabilitaet
- Speicher-Tiefstaende (152 bis 1424 Bytes) an der Ursache behoben: Arduino erlaubt dem WLAN-Treiber bis zu 32
  Empfangspuffer (je rund 2,3 KB, zusammen 74 KB). Kamen viele Pakete, waehrend eine verschluesselte Verbindung offen
  war, blieb fast nichts frei. Die Uhr startet den Treiber jetzt selbst mit 12 Puffern (hoechstens 28 KB). Der Absturz
  vom 21.12. (waehrend der Wetter-Abfrage) passt zu diesem Bild, bewiesen ist der Zusammenhang nicht.
- Dauerbetrieb: Nach 24,8 Tagen ohne Neustart waere der automatische Design-Wechsel stehen geblieben (Ueberlauf der
  Zeitvergleiche). Die Uhr startet jetzt nach 20 Tagen nachts zwischen 3 und 5 Uhr kurz neu (rund 3 s), nicht wenn
  gleich der Wecker klingelt.
- Notbetrieb: Nach drei Abstuerzen kurz nach dem Start laufen eine Stunde nur Uhr und Browser. So laesst sich immer
  noch ein Update einspielen, statt dass die Uhr endlos neu startet.
- Flugradar: Dienste, die Fehler melden, pausieren (30 s bis 8 min). Bisher wurden bei einer Stoerung alle drei Dienste
  alle 15 s gefragt (720 Anfragen pro Stunde).

Browser
- Online-Update: Knopf "Online nach Update suchen" (System). Der Browser laedt die Datei von GitHub und schickt sie an
  die Uhr; bei installierten Spielen wie gewohnt ueber RetroCYD.
- Einstellungen als Datei sichern und einspielen (System), auch fuer eine zweite Uhr. Ohne WLAN-Daten und
  Browser-Passwort.
- Schutz: Formulare fremder Webseiten werden abgelehnt (Origin-Pruefung). Nach 5 falschen Passwoertern ist die
  Absender-Adresse 60 s gesperrt.

Anzeige und Protokoll
- Spritpreise: Pfeil mit der letzten Aenderung in Cent (gruen billiger, orange teurer).
- Protokoll: im Standby nur noch eine Zustandszeile pro Stunde (reicht dadurch laenger zurueck); neu: freier Stapel
  der Hauptschleife und des Netz-Tasks.

Geaenderte Dateien: `WetterUhr.ino`, `webui.h`, `backup.h` (neu), `fuel.h`, `fuel_types.h`, `lang_web.h`, `config.h`,
`README.md`, `CHANGELOG.md`

## 2026.12.21-1 - Absturz-Abbild im Protokoll, staerkster WLAN-Zugangspunkt

Auswertung des Protokolls vom 17.-21.12. (CYD, 2026.12.19-1):
- 21.12. gegen 00:16 ein Absturz (PANIC) im Standby, waehrend der Wetter-Abfrage (Netz-Schritt 11). Die Spur reicht
  nicht, um die Stelle zu finden. Neu: Das Absturz-Abbild (Core Dump), das das System bei jedem Absturz im Flash
  ablegt, wird beim naechsten Start ausgewertet und als Zeile "Absturz-Abbild" ins Protokoll geschrieben (Task,
  Programmadresse, Ursache, Ruecksprung-Adressen, Kennung der Firmware) und einmal auf der Status-Seite gezeigt.
  Das Abbild vom 21.12. liegt noch im Flash der Uhr und wird nach diesem Update gemeldet. Die zugehoerigen
  .elf-Dateien (zum Uebersetzen der Adressen in Quelltext-Zeilen) liegen auf GitHub im Ordner debug/.
- Nach dem Neustart verband sich die Uhr mit -76 bis -84 dBm statt vorher -46 dBm: Bei mehreren Zugangspunkten mit
  gleichem Namen (Mesh/Repeater) nahm sie den ersten gefundenen. Jetzt werden alle Kanaele abgesucht und der
  staerkste genommen. "WLAN ok" im Protokoll nennt Zugangspunkt (MAC), Kanal und Signal.
- Zustandszeile: "Design 62" war die 20-Sekunden-Feiertags-Einblendung (4. Advent), die zufaellig genau zur Zeit der
  Zustandszeile lief. Jetzt steht dort das eigentliche Design mit dem Zusatz "(gerade Feiertags-Einblendung)".
- Weiterhin: Waehrend das Flugradar laeuft, scheitern gelegentlich Speicheranforderungen des WLAN-Treibers
  (Tiefstand 260 Bytes am 18.12.); die Uhr hat sich jedes Mal erholt.

Geaenderte Dateien: `WetterUhr.ino`, `webui.h`, `lang_web.h`, `config.h`, `CHANGELOG.md`

## 2026.12.19-1 - Spritpreise nur abrufen, wenn das Design zu sehen ist

- Spritpreise werden nur noch abgerufen, solange das Design auf dem Display zu sehen ist (bisher zusaetzlich alle
  30 Minuten im Hintergrund, wenn es im automatischen Wechsel stand). Beim Erscheinen sofort, wenn die Preise
  aelter als 15 Minuten sind; bei dauerhafter Anzeige alle 15 Minuten (bisher 10) plus zufaellig 0-90 Sekunden.
  Nach Fehlern 2, 5, 10, 15 Minuten.

Geaenderte Dateien: `fuel.h`, `lang_web.h`, `README.md`, `config.h`, `CHANGELOG.md`

## 2026.12.18-1 - Neues Info-Design "Spritpreise" (Super E5 und E10)

- Neues Design 29 "Spritpreise": guenstigster Preis fuer Super E5 und E10 im Umkreis (Marke, Entfernung, Strasse,
  Mittel aller offenen Tankstellen), darunter die vier naechsten offenen Tankstellen mit beiden Preisen. Daten:
  Tankerkoenig / MTS-K (CC BY 4.0). Braucht einen eigenen, kostenlosen API-Schluessel; Einstellung im Browser unter
  Zeit & Wetter > Spritpreise (Schluessel, Umkreis 1-25 km). Abruf alle 10 Minuten, solange das Design zu sehen ist,
  sonst alle 30 Minuten, wenn es im automatischen Wechsel steht.
- Status-Seite: neue Zeile "Spritpreise" (guenstigste Preise, offene Tankstellen, Alter oder Fehlermeldung des
  Dienstes, z. B. "apikey nicht gefunden").
- Am PC getestet: Auswertung einer Beispielantwort (geschlossene Tankstellen, fehlende Preise, Umlaute, leere Liste,
  Fehlermeldung) und das Bild des Designs. Gegen den echten Dienst nicht getestet (vom Build-Rechner nicht erreichbar).

Geaenderte Dateien: `fuel.h` (neu), `fuel_types.h` (neu), `WetterUhr.ino`, `settings.h`, `webui.h`, `lang.h`, `lang_web.h`,
`README.md`, `config.h`, `CHANGELOG.md`

## 2026.12.08-1 - Aquarium: ruhigere Fische, Hai und Taucher; Kurz-Einschalten bei "Display aus"

- Aquarium: Fische wendeten bei jedem kleinen Richtungswechsel (z. B. kurz vor dem Ziel oder beim Fressen) und
  zappelten so auf der Stelle mehrmals nach links und rechts. Jetzt wenden sie nur bei deutlicher Bewegung in die
  andere Richtung und hoechstens alle 0,7 s (auf der Flucht 0,35 s). Am PC nachgezaehlt (10 Minuten, 6 Fische):
  statt 8409 Richtungswechseln der Zeichnung noch 583.
- Aquarium: zwei neue Besucher. Ein Hai gleitet mit schlagender Schwanzflosse durchs Becken (die Fische fliehen,
  der Kugelfisch blaest sich auf). Ein Taucher mit Flossen, Pressluftflasche und Blasenspur haelt in der Mitte an
  und fotografiert zweimal mit Blitz; die Fische kommen neugierig naeher. Reihenfolge: Seeschlange, U-Boot, Hai,
  Taucher; der Browser-Knopf "Besuch" holt den naechsten sofort.
- Zeitfenster "Display aus": Eine Beruehrung schaltet das Display jetzt nur fuer 10 Sekunden mit 5-10 % Helligkeit
  ein (Browser > Helligkeit > Zeitplan-Dimmung, Standard 5 %), danach geht es wieder aus. Eine zweite Beruehrung in
  diesen 10 Sekunden laesst es bis zum naechsten Fenster an (wie bisher die erste). Der Wecker schaltet es wie
  bisher normal ein.

Geaenderte Dateien: `face_aqua.h`, `WetterUhr.ino`, `settings.h`, `webui.h`, `lang_web.h`, `README.md`, `config.h`, `CHANGELOG.md`

## 2026.12.03-1 - Badminton: neue Zaehlweise 3x15

Das Design "Badminton" zaehlt jetzt nach der neuen Zaehlweise des Weltverbands (3x15):
- weiterhin zwei Gewinnsaetze im Rallye-Punkt-System, ein Satz geht aber nur bis 15 Punkte
- ab 14:14 gewinnt, wer zuerst 2 Punkte Vorsprung hat; bei 20:20 entscheidet der naechste Punkt (hoechstens 21)
- die Pause in der Satzmitte kommt bei 8 Punkten (bisher 11), im dritten Satz wird dort die Seite gewechselt
- "VERLAENGERUNG" erscheint ab 14:14 (bisher 20:20)
- unveraendert: Seitenwechsel nach jedem Satz, der Satzgewinner schlaegt im naechsten Satz zuerst auf
Ein gesichertes Match nach alter Zaehlung laeuft weiter; steht dort schon ein Satzgewinn nach neuer Zaehlung
(z. B. 16:12), wird der Satz beim naechsten Anzeigen abgeschlossen.

Geaenderte Dateien: `face_badminton.h`, `lang.h`, `README.md`, `config.h`, `CHANGELOG.md`

## 2026.11.28-1 - Zeitplan-Dimmung je Wochentag

- Neu (Browser > Helligkeit > Zeitplan-Dimmung): "Fuer jeden Wochentag einzeln einstellen". Fuer jeden Tag waehlbar:
  nichts, dimmen oder Display aus, jeweils mit eigener Beginn- und Endzeit. Ein Fenster ueber Mitternacht gehoert zum
  Tag, an dem es beginnt (Fr 23:00-08:00 gilt bis Samstag frueh). Helligkeit und Testbild gelten fuer alle Tage.
- Ohne das Haekchen bleibt alles wie bisher (ein Fenster fuer alle Tage). Beim ersten Einschalten uebernimmt die
  Tabelle die bisherigen Zeiten und die Einstellung "Display aus".
- Status-Seite: zeigt bei "je Wochentag" alle Tage, heute zuerst (fett).

Geaenderte Dateien: `WetterUhr.ino`, `settings.h`, `webui.h`, `lang_web.h`, `config.h`, `CHANGELOG.md`

## 2026.11.19-1 - Display im Zeitfenster ausschalten, Netz-Task auf Kern 0

- Neu (Browser > Helligkeit > Zeitplan-Dimmung): "Display im Zeitfenster ganz ausschalten (statt dimmen)". Zu Beginn
  des Fensters geht das Display aus, am Ende wieder an. Eine Beruehrung, der Browser oder der Wecker schalten es
  zwischendurch ein; es bleibt dann bis zum naechsten Fenster an. Wetter, Wecker und Browser laufen weiter.
- Protokoll 2026.11.18-1: Jedes "Langsame Bild" (rund 0,64 s) fiel in einen TLS-Verbindungsaufbau (Netz-Schritt 11
  = Wetter, 24 = Flugradar). Der Netz-Task durfte bisher auf beiden Kernen laufen; er ist jetzt fest auf Kern 0
  (wie das WLAN), Kern 1 bleibt der Anzeige. Ob das die Haenger beseitigt, zeigt das naechste Protokoll.
- Protokoll 2026.11.18-1: Die beiden Speicher-Engpaesse (Tiefstand 3972 und 988 Bytes) entstanden im WLAN-Treiber
  (Task "wifi", gescheiterte Anforderungen von 2308 Bytes), nicht in der Uhr selbst. Die Tiefstand-Meldung nennt
  jetzt zusaetzlich den freien Speicher im Moment der Meldung.

Geaenderte Dateien: `WetterUhr.ino`, `settings.h`, `webui.h`, `lang_web.h`, `config.h`, `CHANGELOG.md`

## 2026.11.18-1 - Protokoll-Fehler behoben, mehr Spuren fuer Speicher-Engpaesse

Auswertung des 22-Stunden-Protokolls (CYD, 2026.11.17-6): kein Absturz, Wetter durchgehend ok. Gefunden:
- Zustandszeilen waren laenger als der Zeilenpuffer (200 Zeichen) und wurden abgeschnitten - samt Zeilenende,
  dadurch klebte die naechste Zeile dran ("ISS-Aussetz18.11. ..."). Puffer vergroessert, Zeilenende bleibt immer.
- Zeilen vor dem ersten NTP-Abgleich hatten ein falsches Datum ("20.05."). Bis zur Zeitsynchronisation steht
  jetzt die Zeit seit dem Start ("[+0:02]").
- ISS: "Dienst 7976 s nicht erreichbar" zaehlte auch die Stunden mit, in denen das ISS-Design gar nicht lief
  (dann wird nicht gefragt). Die Zaehlung beginnt jetzt bei jedem Erscheinen des Designs neu; ebenso die
  Meldung "seit 10 min keine Daten".
- Der kleinste freie Speicher fiel einmal (18.11. gegen 11 Uhr, Flugradar) auf 152 Bytes. Die Ursache steht
  nicht im Protokoll. Neu: gescheiterte Speicheranforderungen werden mit Groesse, Task und Netz-Schritt
  protokolliert; ebenso jeder neue Tiefstand unter 8 KB.
- Flugradar baut eine neue TLS-Verbindung nur noch auf, wenn ein Speicherblock von mindestens 36 KB frei ist
  (sonst naechster Versuch beim naechsten Abruf).
- Etwa einmal pro Stunde dauerte ein Bild rund 0,6 s (meist beim Flugradar). Bilder ueber 0,3 s werden jetzt
  mit Design, Kacheln und Netz-Schritt protokolliert, um die Ursache einzugrenzen.

Geaenderte Dateien: `WetterUhr.ino`, `config.h`, `CHANGELOG.md`

## 2026.11.17-6 - SD-Karte wieder entfernt (Stand wie 2026.11.17-4)

- Auf Wunsch zurueckgenommen: die Auslagerung auf die SD-Karte aus 2026.11.17-5 (Protokoll, Wetterverlauf,
  Messwerte, Einstellungs-Sicherung auf der Karte). Der Quellcode entspricht wieder 2026.11.17-4, nur die
  Versionsnummer ist neu. Das dauerhafte Protokoll im Flash (rund 5 Tage) bleibt.
- Dateien, die 2026.11.17-5 auf einer Karte angelegt hat (Ordner /wetteruhr), werden nicht mehr beschrieben und
  koennen geloescht werden.

Geaenderte Dateien: `sdcard.h` (entfernt), `WetterUhr.ino`, `settings.h`, `webui.h`, `lang_web.h`, `config.h`, `CHANGELOG.md`

## 2026.11.17-4 - Dauerhaftes Protokoll im Flash (mehrere Tage, uebersteht alles)

- Wunsch: mindestens 48 Stunden protokollieren, nichts loeschen bei Neustart oder anderem.
- Neues Protokoll im Flash (`plog.h`): Ringpuffer in den ersten 31 Sektoren des sonst ungenutzten Bereichs "spiffs"
  (124 KB, der letzte Sektor bleibt fuer die Einstellungs-Sicherung). Uebersteht Neustart, Absturz, Stromausfall
  und Firmware-Updates. Kein Dateisystem: ein Stromausfall kostet hoechstens die halbe letzte Zeile.
- Umfang: etwa 20 KB pro Tag -> rund 5 Tage, aelteste Zeilen werden erst danach ueberschrieben.
- Jede Zeile mit Datum und Uhrzeit. Alle 10 Minuten eine Zustandszeile (Speicher, WLAN, Wetter, Netz, Browser,
  Bilder/s, Bildzeit, Kacheln, Schleifen/s, Design, ISS-Aussetzer). Gleiche Meldungen kurz hintereinander werden
  gezaehlt ("vorige Meldung n-mal wiederholt"). Kurze ISS-Aussetzer nur gezaehlt, Ausfaelle ab 60 s mit Dauer.
- Zeilen warten im RTC-Speicher, bis die Hauptschleife sie alle 2 s ins Flash schreibt - nach einem Absturz werden
  sie beim naechsten Start gespeichert.
- /log zeigt das ganze Flash-Protokoll (aelteste zuerst); /log?rtc=1 die ausfuehrliche Ansicht der letzten zwei
  Sitzungen wie bisher.
- Am PC geprueft: 3000 Zeilen mit Neustart mittendrin - lueckenlos, richtige Reihenfolge, Sicherungs-Sektor unberuehrt.

Geaenderte Dateien: `plog.h` (neu), `WetterUhr.ino`, `webui.h`, `config.h`, `CHANGELOG.md`

## 2026.11.17-3 - Optimierung: weniger RAM, Flugradar mit konstantem Speicher, Messwerte im Protokoll

Ergebnis der Code-Analyse (Bericht: `docs/Optimierung_2026-11.md` im GitHub-Projekt).
- Flugradar: Die Antwort wird jetzt Flugzeug fuer Flugzeug gelesen statt als ein JSON-Dokument fuer die ganze Liste.
  Am PC gemessen (150 Flugzeuge, synthetische Antwort im adsb.lol-Format): JSON-Speicherspitze 65 263 B -> 2 675 B.
  Auf dem Geraet war der freie Speicher waehrend des Radars bis auf rund 2 KB gefallen.
- Gemeinsamer Arbeitsspeicher der Designs (`fc::pool`, 8 KB): Partikel, Sterne, Schneeflocken usw. von 11 Designs
  (Silvester, Asteroiden, Sandmann, Valentin, Weihnachten, Feiertag, Aquarium, Breakout, Frogger, Neon-Breakout,
  Badminton) belegten bisher jedes eigenen Speicher, auch wenn das Design nie lief. Statischer RAM laut Compiler:
  ESP32-C3 80 992 -> 71 560 B, CYD 93 416 -> 84 008 B (je rund 9,4 KB mehr freier Heap). Am PC geprueft: jedes
  umgestellte Design zeichnet mit vorher absichtlich verschmutztem Speicher Bild fuer Bild exakt dasselbe.
- Protokoll: alle 5 Minuten eine Zeile "Messung" (Bilder/s, mittlere und maximale Bildzeit, gesendete Kacheln je
  Bild, Schleifendurchlaeufe/s) - damit lassen sich Aenderungen auf dem Geraet nachmessen.
- Diag-Ausgaben alle 10 s nur noch mit DEBUG_SERIAL.

Geaenderte Dateien: `WetterUhr.ino`, `faces.h`, `faces_core.h`, `face_newyear.h`, `face_space.h`, `face_dream.h`,
`face_valentine.h`, `face_xmas.h`, `face_party.h`, `face_aqua.h`, `face_bricks.h`, `face_frog.h`, `face_neonbrk.h`,
`face_badminton.h`, `config.h`, `CHANGELOG.md`

## 2026.11.17-2 - Browser-Seite laedt schnell, Bild stockt nicht mehr

- Gemeldet: Beim Aufruf der Browser-Seite stockt das Bild, die Seite braucht etwa 10 s (bei jedem Design).
- Ursache: Die Seite ging in rund 40 kleinen Stuecken (je 1,2 KB) raus. Mit Nagle-Algorithmus und verzoegerter
  Bestaetigung des Browsers wartet jedes Stueck rund 200 ms - in der Zeit steht die Hauptschleife und damit das Bild.
- Jetzt: Verzoegerung aus (setNoDelay), Stuecke bis 5 KB. Formatvorlage und Programm der Seite (zusammen ~16 KB)
  kommen als /app.css und /app.js und bleiben im Browser-Speicher (Adresse mit Firmware-Version, nach einem Update
  automatisch neu geladen).

Geaenderte Dateien: `webui.h`, `config.h`, `CHANGELOG.md`

## 2026.11.17 - Ursache des Task-Watchdogs beim Flugradar behoben

- Absturz-Spur vom Geraet: "Netz: Flugradar (Daten lesen), Watchdog: Kern 0 'net'". Der Netz-Task hing also beim
  Lesen der Radar-Antwort. Ursache: Die Lesefunktionen der Bibliothek (Stream::readStringUntil/readBytes, vom
  JSON-Leser benutzt) warten auf das naechste Byte in einer Schleife ohne Pause - bis zu 8 s. Stockt die Verbindung
  (kurz vorher "Radar: HTTP -1/403"), laeuft der Task durch und der Watchdog startet die Uhr nach 5 s neu.
- Neuer Leser `NetStream` fuer Radar, ISS und ISS-Besatzung: wartet mit Pause (2 ms), hat eine Gesamtfrist
  (Radar 10 s, ISS 6 s) und entpackt "chunked"-Antworten selbst. Der Rest der Antwort wird hoechstens 2 s gelesen;
  danach wird die Verbindung nicht wiederverwendet.
- Wetter, Schulferien und Ortssuche fordern Antworten ohne "chunked" an (HTTP/1.0): deren Blockkoepfe liest die
  Bibliothek ebenfalls ohne Pause.

Geaenderte Dateien: `WetterUhr.ino`, `cal.h`, `webui.h`, `config.h`, `CHANGELOG.md`

## 2026.11.16-9 - Task-Watchdog beim Flugradar: Netz-Task ohne Kernbindung, genauere Spur

- Gemeldet: auch mit 2026.11.16-8 nach rund einer Stunde Neustart durch den Task-Watchdog, wieder kurz nachdem das
  Flugradar seine Verbindung neu aufgebaut hatte.
- Der Netz-Task ist nicht mehr fest an Kern 0 gebunden (so lief frueher der Radar-Task, ohne Watchdog-Meldungen).
- Diagnose: Schlaegt der Watchdog zu, merkt sich die Uhr (im Watchdog-Interrupt), welche Tasks gerade auf Kern 0
  und 1 liefen; Anzeige in der Absturz-Spur und im Protokoll. Die Radar-Spur unterscheidet jetzt Verbindung/Anfrage,
  Daten lesen und Auswerten. Im Protokoll steht beim Start zusaetzlich die Spur der vorigen Sitzung.

Geaenderte Dateien: `WetterUhr.ino`, `webui.h`, `config.h`, `CHANGELOG.md`

## 2026.11.16-8 - Korrektur: Task-Watchdog beim Flugradar

- Gemeldet: Neustart "Task-Watchdog", Absturz-Spur "Netz: Flugradar", kurz nach "Radar: HTTP -11" (Zeitlimit beim
  Lesen). Beim Warten auf Daten dreht die HTTP-Bibliothek bis zu 8 s in einer Schleife ohne Pause. Seit
  2026.11.16-3 lief der gemeinsame Netz-Task mit Prioritaet 1 auf Kern 0 und hungerte dabei den Leerlauf-Task aus -
  nach 5 s schlug der Task-Watchdog zu. Jetzt Prioritaet 0 wie frueher beim Radar-Task.

Geaenderte Dateien: `WetterUhr.ino`, `config.h`, `CHANGELOG.md`

## 2026.11.16-7 - Wetter neben dem Flugradar, ISS-Aussetzer, Selbstheilung

Aus dem Protokoll vom Geraet:
- Waehrend das Flugradar lief, scheiterte der Wetterabruf jede Minute mit "TLS -32512 SSL - Memory allocation
  failed": die offene Radar-Verbindung belegt rund 40 KB. Jetzt wird sie vor jedem Wetter- und Ferienabruf
  geschlossen (beide laufen im selben Netz-Task) und danach neu aufgebaut.
- Die Selbstheilung loeste aus, obwohl 14 s vorher ein Abruf geklappt hatte: Rechenfehler, wenn der Netz-Task den
  Zeitstempel nach dem Zeitpunkt der Hauptschleife setzte (Unterlauf). Behoben.
- ISS-Tracker: Der Dienst open-notify faellt oft kurz aus; bisher alle 5 s ein neuer Versuch und eine Zeile
  "ISS: Fehler". Jetzt nach Fehlern seltener (10 s, 20 s, 40 s, dann jede Minute), im Protokoll nur der erste
  Fehler mit HTTP-Code und "wieder ok". Bei Aussetzern bis 2 Minuten rechnet die Anzeige die Bahn weiter.

Geaenderte Dateien: `WetterUhr.ino`, `cal.h`, `config.h`, `CHANGELOG.md`

## 2026.11.16-6 - Wetterabruf: Speicher fuer die verschluesselte Verbindung freimachen

- Protokoll vom Geraet: "Wetter: HTTP -1 (connection refused)", DNS in Ordnung, kleinster freier Speicher 40 Bytes.
  Der verschluesselte Abruf (TLS) braucht kurzzeitig rund 60-70 KB; seit 2026.11.16 war der Puffer der feinen
  Schrift (38 KB) dauerhaft belegt - damit reichte der Speicher nie mehr und das Wetter kam nicht.
- Jetzt gibt die Anzeige den Puffer der feinen Schrift fuer die Dauer eines TLS-Abrufs frei (Wetter, Schulferien,
  Ortssuche) und holt ihn danach wieder; die Schrift ist dabei 1-2 Sekunden grob. Beim Start wird er nicht mehr
  vorab belegt.
- Flugradar: feine Schrift aus (die offene TLS-Verbindung braucht den Speicher dauerhaft).
- Protokoll: genauer TLS-Fehler beim Wetterabruf; die Diag-Zeilen (alle 10 s) fuellen das Protokoll nicht mehr.

Geaenderte Dateien: `WetterUhr.ino`, `cal.h`, `webui.h`, `config.h`, `CHANGELOG.md`

## 2026.11.16-5 - Wetterabruf: Fehler sichtbar, Namensaufloesung abgesichert

- Gemeldet: Es werden keine Wetterdaten geladen (Browser-Seite erreichbar, Uhrzeit falsch).
- Status > Wetter zeigt jetzt den letzten Fehler des Abrufs und den DNS-Server; das Protokoll (/log) zusaetzlich
  Speicher und DNS zum Zeitpunkt des Fehlers.
- Namensaufloesung: Nach dem Verbinden (und nach dem Abschalten des Notfall-Access-Points) werden Ersatz-DNS-Server
  eingetragen (1.1.1.1, 8.8.8.8); fehlt der DNS-Server des Routers, wird der Router selbst eingetragen.

Geaenderte Dateien: `WetterUhr.ino`, `webui.h`, `config.h`, `CHANGELOG.md`

## 2026.11.16-4 - Protokoll ueber Neustarts hinweg, Selbstheilung des Netzes

- Gemeldet: Uhr im Browser nicht erreichbar, Designs laufen weiter, Wetter "noch keine Daten"; erst ein Neustart hilft.
- Neues Protokoll im RTC-Speicher (uebersteht Neustart und Absturz): http://<uhr>/log zeigt die vorige und die
  aktuelle Sitzung - Start mit Grund, WLAN, NTP-Zeit, Fehler bei Wetter/Radar/ISS und alle 5 Minuten den Zustand
  (Speicher, WLAN, Uhrzeit, Wetter, letzter erfolgreicher Abruf, Anzahl Browser-Anfragen).
- Selbstheilung: Gilt das WLAN als verbunden, klappt aber 20 Minuten lang kein einziger Abruf (Wetter, Radar, ISS,
  Zeit), verbindet die Uhr das WLAN neu.
- Status: "Absturz-Spur" wird immer angezeigt (auch "kein Absturz"), mit Link zum Protokoll.
- Radar- und ISS-Abrufe schreiben nur noch Fehler ins Protokoll (sonst alle paar Sekunden eine Zeile).

Geaenderte Dateien: `WetterUhr.ino`, `webui.h`, `lang_web.h`, `config.h`, `CHANGELOG.md`

## 2026.11.16-3 - Mehr freier Speicher, Absturz-Spur im Status

- Wetter, Kalender, Flugradar und ISS holen ihre Daten jetzt in einem gemeinsamen Netz-Task (Kern 0) statt in drei
  Tasks mit zusammen 30 KB Stack. Die Abrufe liefen ohnehin nacheinander. Spart rund 18 KB Arbeitsspeicher
  (gemeldet: nur noch 53 KB frei, 32 KB am Stueck, Absturz beim ISS-Tracker).
- Absturz-Spur: Was gerade lief (Hauptschleife: Zeichnen mit Design-Nummer, Browser-Seite, Ton ...; Netz: Wetter,
  Radar, ISS ...), der kleinste freie Speicher und die Laufzeit werden im RTC-Speicher mitgeschrieben und nach
  einem Absturz unter Status > "Absturz-Spur" angezeigt.
- Ton-Task wieder mit 3 KB Stack.

Geaenderte Dateien: `WetterUhr.ino`, `webui.h`, `lang_web.h`, `sfx_core.h`, `config.h`, `CHANGELOG.md`

## 2026.11.16-2 - Browser-Seite auch bei Flugradar und ISS-Tracker erreichbar

- Flugradar und ISS-Tracker holen staendig Daten aus dem Internet; das Radar haelt dazu eine TLS-Verbindung offen
  (rund 40 KB) und braucht beim Auswerten weiteren Speicher. Kam dann eine Browser-Anfrage, fehlte dem Netz der
  Speicher: die Seite kam nur tropfenweise an, die Uhr stand bis zu einer Minute still.
- Jetzt: Solange der Browser die Uhr benutzt (6 s nach jeder Anfrage), pausieren Radar-, ISS- und Wetterabruf,
  und die offene Radar-Verbindung wird geschlossen. Danach laeuft alles normal weiter.

Geaenderte Dateien: `WetterUhr.ino`, `webui.h`, `config.h`, `CHANGELOG.md`

## 2026.11.16 - Uhr bleibt nach langer Laufzeit im Browser erreichbar

- Ursache (sehr wahrscheinlich): Bei jedem Designwechsel wurden die Bildpuffer der Designs (19 KB, mit feiner Schrift
  zusaetzlich 38 KB) freigegeben und neu geholt, dazwischen TLS-Abrufe (Wetter, Radar). Mit der Zeit zerstueckelte
  der Speicher; nach Stunden fehlte ein grosser Block fuer Netz und Browser-Seite.
  Jetzt werden die Puffer einmal beim Start (vor dem WLAN) geholt und behalten. Auch der Puffer der Laufschrift
  bleibt fest (960 x 8).
- Browser-Seite: Haengt die Verbindung, wird sofort abgebrochen (vorher wartete jedes der rund 15 Stuecke bis zu
  10 s - die Uhr stand dann fast eine Minute still).
- Notbremse: Bleibt der groesste freie Speicherblock 10 Minuten unter 16 KB, startet die Uhr in einem ruhigen Moment
  neu (nicht waehrend der Wecker klingelt). Status zeigt dann "Software (Neustart)".

Geaenderte Dateien: `faces.h`, `ticker.h`, `webui.h`, `WetterUhr.ino`, `config.h`, `CHANGELOG.md`

## 2026.11.13-4 - Keine Stoergeraeusche mehr im Lautsprecher (CYD)

- Hintergrundbeleuchtung (PWM 2 kHz) und RGB-LED (5 kHz) wurden mit hoerbaren Frequenzen gedimmt. Der Strom
  dafuer koppelt in den Lautsprecher-Verstaerker ein: dauerndes Pfeifen/Brummen, sobald ein Lautsprecher steckt
  und die Helligkeit unter 100 % liegt oder die LED leuchtet. Jetzt beide mit 25 kHz (unhoerbar).
- RetroCYD 4.0.3: RGB-LED ebenfalls mit 25 kHz (die Hintergrundbeleuchtung lief dort schon mit 44 kHz).

Geaenderte Dateien: `config.h`, `led.h`, `CHANGELOG.md`

## 2026.11.13-4 - Weniger Stoergeraeusche im Lautsprecher (CYD)

- In Ruhe wird der Lautsprecher-Ausgang (GPIO 26) jetzt abgeschaltet (hochohmig mit schwachem Pull-down) statt
  aktiv auf 0 V gehalten. Ein aktiv getriebener Pin koppelt Stoerungen von WLAN und Display in den Verstaerker -
  das war als dauerndes Brummen/Zirpen zu hoeren. Beim naechsten Klang wird er wieder eingeschaltet (kein Knacken,
  gleiche Spannung).
- Abschaltbar unter "Summer & Wecker" (Lautsprecher-Ausgang in Ruhe abschalten), zum Vergleichen.
- RetroCYD 4.0.3 mit derselben Aenderung.

Geaenderte Dateien: `sfx_core.h`, `buzzer.h`, `webui.h`, `lang_web.h`, `WetterUhr.ino`, `config.h`, `CHANGELOG.md`

## 2026.11.13-3 - Browser-Seite bleibt erreichbar (Speicher)

- Die Browser-Seite wird im neuen Ton-Bereich in kleinen Stuecken gesendet (vorher ein grosser Block von mehreren
  KB, der bei knappem Speicher fehlschlagen konnte).
- Flugradar: Bei wenig freiem Speicher wird die dauerhaft offene TLS-Verbindung nach jedem Abruf geschlossen
  (gibt rund 40 KB frei), damit die Uhr im Browser erreichbar bleibt.
- Ton-Task wieder mit kleinerem Stack (2,5 KB reichen ohne Treiberaufrufe).
- Status: freier Speicher zusaetzlich mit dem groessten zusammenhaengenden Block.
- RetroCYD 4.0.2: gleiche Ton-Engine (kleinerer Stack).

Geaenderte Dateien: `webui.h`, `WetterUhr.ino`, `sfx_core.h`, `config.h`, `CHANGELOG.md`

## 2026.11.13-2 - Korrektur: Absturz und Knacken beim Abspielen von Klaengen (CYD)

- Die Tonhoehe wurde bisher mit `ledcChangeFrequency` umgestellt. Das konfiguriert den LEDC-Zeitgeber jedes Mal
  komplett neu und setzt ihn zurueck - bei Gleittoenen und Rauschen bis zu 1000-mal pro Sekunde. Folge: Knacken
  und (sehr wahrscheinlich) die Abstuerze, auch bei Klaengen, die ein Wetterwechsel oder das UFO ausloest.
  Jetzt wird nur noch der Teiler des eigenen Zeitgebers im Register umgestellt (kein Treiberaufruf, kein Reset).
- Ton-Task mit mehr Stack (4 KB) und niedrigerem Vorrang.
- Hoechstens 35 % Tastverhaeltnis: weniger Spitzenstrom fuer den Verstaerker (kaum leiser).
- Status: neue Zeile "Letzter Neustart" mit dem Grund (z. B. PANIC = Absturz, BROWNOUT = Spannungseinbruch)
  und Laufzeit - hilft bei der Fehlersuche.
- RetroCYD 4.0.1 mit derselben Ton-Korrektur.

Geaenderte Dateien: `sfx_core.h`, `webui.h`, `lang_web.h`, `config.h`, `CHANGELOG.md`

## 2026.11.13 - Klaenge fuer den CYD-Lautsprecher, mit Test im Browser

- CYD mit Lautsprecher an "SPEAK": neue Ton-Engine (`sfx_core.h`) mit Melodien, Gleittoenen, Rauschen und
  Ausklingen; spielt in einer eigenen kleinen Task, damit Melodien auch beim Zeichnen sauber bleiben.
- **Lautstaerke** einstellbar, **Weckton** waehlbar (9 Klaenge), **Stundengong** waehlbar (6, Kuckuck und
  Glockenschlag zaehlen die Stunde).
- **Klang-Effekte**: Feiertags-Einblendung mit passender Melodie, Silvester-Countdown und Feuerwerk, UFO im
  Flugradar, Designwechsel, Wetterwechsel (Regen, Schnee, Gewitter). Einzeln abschaltbar.
- Browser > "Summer & Wecker": jeder Klang mit Knopf zum Anhoeren (Reglerstellung, ohne Speichern) und "Klang stoppen".
- ESP32-C3 mit aktivem Summer: unveraendert.
- RetroCYD 4.0: Spiel-Sounds in allen 20 Spielen (siehe RetroCYD).

Geaenderte Dateien: `buzzer.h`, `sfx_core.h` (neu), `settings.h`, `webui.h`, `lang_web.h`, `WetterUhr.ino`,
`dualboot.h`, `face_radar.h`, `config.h`, `README.md`, `CHANGELOG.md`

## 2026.11.11-5 - Korrektur: Drehung um 180 Grad beim ESP32-C3

- Seit 2026.11.08 (Display-Anpassung) waren beim ESP32-C3 mit 2,0-Zoll-Display "Normal" und "180 Grad gedreht"
  vertauscht: das Bild stand bei "Normal" auf dem Kopf, die Einstellung schien nicht zu wirken. Jetzt wieder
  wie bis 2026.11.07. Wer zum Ausgleich "180 Grad" gewaehlt hatte, stellt wieder auf "Normal". CYD unveraendert.

Geaenderte Dateien: `board.h`, `config.h`, `CHANGELOG.md`

## 2026.11.11-4 - Korrektur: automatischer Design-Wechsel blieb stehen

- An Feier- und besonderen Tagen (z. B. 11.11.) setzte jede Feiertags-Einblendung (alle 15 min) das Design auf das
  gespeicherte zurueck und startete den Wechsel-Timer neu - der automatische Wechsel kam so nie weiter.
  Jetzt haelt die Einblendung Design und Timer nur an; danach geht es mit dem vorherigen Design weiter.
- Tippen auf das Display waehrend der Einblendung beendet sie (statt das gespeicherte Design zu aendern).
- Auswahl im Browser waehrend der Einblendung gilt danach.

Geaenderte Dateien: `WetterUhr.ino`, `config.h`, `CHANGELOG.md`

## 2026.11.11-3 - Korrektur: richtige Update-Datei wurde abgelehnt

- Fehler aus 2026.11.11-2 / RetroCYD 3.9 behoben: Eine korrekte `*_update.bin` wurde mit "Erstinstallations-Datei
  (mit Bootloader)" abgelehnt. Die Pruefung des Dateianfangs lief nicht nur beim ersten, sondern auch bei den
  folgenden Uebertragungs-Bloecken (das Update-Modul meldet erst nach 4 KB Fortschritt). Jetzt wird nur der
  allererste Block geprueft.
- RetroCYD 3.9.1 mit derselben Korrektur.

Geaenderte Dateien: `webui.h`, `config.h`, `CHANGELOG.md`

## 2026.11.11-2 - Firmware-Update: nur passende Dateien, richtiges Programm automatisch

- Der Browser prueft die gewaehlte Datei am **Inhalt** (nicht mehr am Namen), bevor etwas uebertragen wird:
  Erstinstallations-Dateien (mit Bootloader), Dateien fuer das andere Board (CYD / ESP32-C3), alte Versionen ohne
  Kennung und fremde Dateien werden mit Erklaerung abgelehnt.
- Uhr-Datei -> Uhr-Update (bei installierten Spielen automatisch ueber RetroCYD), RetroCYD-Datei -> wird neben der
  Uhr installiert, danach auf Wunsch die Spiele starten. Der Dateiname spielt keine Rolle mehr.
- Die Uhr prueft zusaetzlich selbst den ersten Block (Programm-Kennung, Chip) und am Ende die Programm-Kennung.
- RetroCYD 3.9: gleiche Pruefung; eine RetroCYD-Datei im RetroCYD-Browser startet die Uhr und wird dort eingespielt,
  danach starten die Spiele wieder.

Geaenderte Dateien: `webui.h`, `lang_web.h`, `config.h`, `CHANGELOG.md`

## 2026.11.11 - Kalender mit Feiertagen, besonderen Tagen und Schulferien

- Neuer Reiter **Kalender** im Browser: Bundesland waehlen, gesetzliche Feiertage, besondere Tage und Schulferien
  einzeln ein-/ausschalten, Jahresuebersicht (12 Monatsblaetter und Liste), Einblendungen zum Ansehen.
- Gesetzliche Feiertage je Bundesland (auch Fronleichnam, Reformationstag, Buss- und Bettag, Frauentag,
  Weltkindertag, Mariae Himmelfahrt, Oster-/Pfingstsonntag in Brandenburg) werden in der Uhr berechnet.
- Besondere Tage: Valentinstag, Weiberfastnacht, Rosenmontag, Faschingsdienstag, Muttertag, Vatertag, Erntedank,
  Halloween, Sankt Martin, Nikolaus, 1.-4. Advent, Heiligabend, Silvester; dazu Ferienbeginn und letzter Schultag.
- Schulferien kommen von openholidaysapi.org (frei, ohne Schluessel), werden gespeichert und woechentlich erneuert.
- Neues klassisches Design 28 **Kalender**: Monatsblatt (Feiertage rot, besondere Tage mit Punkt, Ferien blau),
  daneben heute / demnaechst / Schulferien mit Countdown und das Wetter.
- Am Feier- oder besonderen Tag erscheint regelmaessig (Standard alle 15 Minuten, 7-22 Uhr, nicht im Dimm-Fenster)
  fuer 20 Sekunden ein eigenes lustiges, animiertes Bild mit Uhrzeit (37 Szenen) und ein passender Spruch als
  Laufschrift.
- Laufschrift mit Countdown ("Morgen ist ...", "Noch 12 Tage bis zu den Herbstferien", "Herbstferien: noch 4 Tage
  frei!"), Standard alle 30 Minuten.

Geaenderte Dateien: `cal.h`, `cal_text.h`, `face_party.h` (neu), `faces.h`, `WetterUhr.ino`, `settings.h`, `webui.h`,
`lang_web.h`, `config.h`, `README.md`, `CHANGELOG.md`

## 2026.11.10-5 - Fortschrittsbalken beim Update

- Browser: Firmware-Update zeigt jetzt neben der Prozentzahl einen Balken.
- RetroCYD 3.8.1: Im Update-Modus fuer die Uhr ("UHR-UPDATE") blieb der Balken am Display leer und ohne Prozent,
  weil die Fortschrittsanzeige in diesem Modus nicht angemeldet war. Behoben.

Geaenderte Dateien: `webui.h`, `config.h`, `CHANGELOG.md`

## 2026.11.10-4 - Menue ohne Reste des Uhrbilds

- CYD: Beim Oeffnen des Halte-Menues (Spiele / Standby / Zurueck) wurde im selben Durchlauf noch einmal das Uhrbild
  aktualisiert - geaenderte Teile (Sekunden, Animationen) lagen dann ueber dem Menue. Jetzt wird in diesem Moment
  nicht mehr gezeichnet.

Geaenderte Dateien: `WetterUhr.ino`, `config.h`, `CHANGELOG.md`

## 2026.11.10-3 - RGB-LED des CYD steuern

- Browser: Helligkeit > RGB-LED (nur CYD). Modi: aus, feste Farbe, Wetter-Farbe, Temperatur-Farbe, Farbwechsel,
  Atmen, Sekundenpuls. Farbe, Helligkeit, "wann" (immer / nur nachts als Nachtlicht / nachts aus).
- Hinweise blinken zusaetzlich (einzeln abschaltbar): Wecker rot (wie bisher), Update blau, kein WLAN orange,
  Gewitter violett, Frost eisblau.
- Aenderungen sind sofort 8 Sekunden lang als Vorschau zu sehen (neue Adresse /ledprev).
- Im Standby bleibt die LED aus (ausser Wecker und Update).
- RetroCYD 3.8: LED-Effekte in den Spielen (siehe RetroCYD.ino).

Geaenderte Dateien: `led.h` (neu), `WetterUhr.ino`, `settings.h`, `webui.h`, `lang_web.h`, `config.h`, `README.md`, `CHANGELOG.md`

## 2026.11.10 - Ortssuche fuer den Standort

- Reiter "Wetter": neues Feld "Ort suchen" ueber Breiten- und Laengengrad. Ort oder Postleitzahl eingeben, Enter oder
  "Suchen", Treffer (Name, PLZ, Kreis, Land, Koordinaten, Hoehe) antippen - die Koordinaten werden eingetragen.
- Suche ueber die Ortssuche von Open-Meteo (gleicher Dienst wie das Wetter, ohne Schluessel), in der eingestellten
  Sprache. Der Browser fragt direkt; klappt das nicht, fragt die Uhr selbst (neue Adresse /geo).
- Koordinaten koennen weiterhin von Hand eingetragen werden.

Geaenderte Dateien: `webui.h`, `lang_web.h`, `config.h`, `README.md`, `CHANGELOG.md`

## 2026.11.09-6 - Feinere Darstellung, Grossanzeige (fuer das CYD 2,8 Zoll)

- Themen-Designs: Kanten glaetten (Scale2x beim Vergroessern) und Schrift in voller Aufloesung (Texte, Datum, Zahlen
  fein darueber gezeichnet). Im Browser unter Anzeige > Darstellung; CYD: an, ESP32-C3: aus.
- Neues klassisches Design 27 "Grossanzeige": Uhrzeit als 7-Segment ueber die ganze Breite, Sekundenbalken,
  grosse Temperatur mit Wettersymbol, Datum und Wochentag - aus der Ferne lesbar.
- RetroCYD 3.6: Spiele per Touch spielbar (ohne Controller), siehe RetroCYD.ino.

Geaenderte Dateien: `faces_hires.h` (neu), `font5x7.h` (neu), `faces.h`, `faces_core.h`, `WetterUhr.ino`, `webui.h`,
`settings.h`, `config.h`, `lang_web.h`, `README.md`, `CHANGELOG.md`

## 2026.11.09-5 - Uhr-Update direkt im Browser der Uhr (CYD mit Spielen)

- Ein Uhr-Update laesst sich jetzt auch bei installierten Spielen ganz normal unter System > Firmware-Update einspielen.
  Die Uhr startet dafuer kurz RetroCYD im Update-Modus (WLAN der Uhr, gleiche IP, Einmal-Schluessel), die Seite
  schickt die Datei automatisch dorthin, RetroCYD schreibt die neue Uhr und startet sie. Kein Umweg ueber das
  RetroCYD-Setup mehr.
- RetroCYD 3.5: Update-Modus fuer die Uhr (ohne Bluetooth/Spiele, nach 3 Minuten ohne Datei zurueck zur Uhr).
- Einmalig: Diese Version selbst muss noch ueber das RetroCYD-Setup (oder per USB) auf die Uhr, weil die alte Uhr den
  neuen Ablauf noch nicht kennt.

Geaenderte Dateien: `webui.h`, `dualboot.h`, `lang_web.h`, `config.h`, `README.md`, `CHANGELOG.md`

## 2026.11.09-4 - WLAN bleibt beim Wechsel Uhr/Spiele erhalten (CYD)

- Uhr und RetroCYD teilen sich den kleinen Einstellungsspeicher (NVS, 20 KB). Wird er voll oder unlesbar, loescht der
  Start ihn komplett - dann waren WLAN und Einstellungen weg. Neu: Die Uhr sichert WLAN, Einstellungen und
  Touch-Kalibrierung zusaetzlich ausserhalb des NVS (ungenutzter Bereich "spiffs") und stellt sie beim naechsten Start
  selbst wieder her.
- Der WLAN-Treiber schreibt nichts mehr ins NVS (`WiFi.persistent(false)` vor dem ersten WLAN-Aufruf); das entlastet
  den gemeinsamen Speicher.
- Status zeigt die Belegung des Einstellungsspeichers und ob aus der Sicherung wiederhergestellt wurde.
- RetroCYD 3.4: nutzt im Setup automatisch das WLAN der Uhr (auch aus der Sicherung), wenn das eigene fehlt oder nicht
  erreichbar ist.

Geaenderte Dateien: `cyd_shared.h`, `settings.h`, `WetterUhr.ino`, `webui.h`, `lang_web.h`, `config.h`, `CHANGELOG.md`

## 2026.11.09-3 - Sechs Designs entfernt

- Entfernt: Labyrinth, Zahnrad-Werk, Blockwelt, Familie, Weihnachtself, Squishy Dumpling (jetzt 27 Designs:
  2 klassische + 25 Themen). Die Nummern ab 4 sind nachgerueckt; gespeicherte Auswahl und Wechsel-Liste werden beim
  ersten Start umgerechnet, ein entferntes Design wird durch ein aehnliches ersetzt.
- Weihnachten kommt im Feiertags-Wechsel jetzt allein (ohne Elf). Kategorie "Heimat & Familie" entfaellt.
- Programm rund 35 KB kleiner.

Geaenderte Dateien: `faces.h`, `config.h`, `settings.h`, `webui.h`, `lang.h`, `lang_web.h`, `WetterUhr.ino`, `README.md`,
`CHANGELOG.md`; entfernt: `face_maze.h`, `face_works.h`, `face_voxel.h`, `face_family.h`, `face_elf.h`, `face_dumpling.h`

## 2026.11.09 - Spiele (RetroCYD) als zweites Programm auf dem CYD

- Nur CYD: RetroCYD 3.2 kann als zweites Programm neben der Uhr liegen. Beim Einschalten Auswahl "Uhr" oder "Spiele"
  am Touchscreen (sonst nach 6 s die Uhr), langes Halten oeffnet ein Menue mit "Spiele", "Standby", "Zurueck".
- Touchscreen mit Koordinaten und Kalibrierung (3 Kreuze; beim ersten Start mit Spielen automatisch, sonst im Browser).
- Browser: System > Spiele (RetroCYD) mit "Spiele starten" und "Touch kalibrieren"; Status zeigt RetroCYD.
- Firmware-Update erkennt RetroCYD-Dateien und installiert sie neben der Uhr; ein Uhr-Update, das die Spiele
  ueberschreiben wuerde, wird abgelehnt (dann ueber RetroCYD einspielen). Inhalt der Datei wird geprueft.
- Neue Datei fuer die Erstinstallation mit Uhr und Spielen: `..._CYD_mitSpielen_erstinstallation.bin`.
- ESP32-C3: unveraendert (nur neue Texte).

Geaenderte Dateien: `cyd_shared.h` (neu), `dualboot.h` (neu), `board.h`, `WetterUhr.ino`, `webui.h`, `lang.h`,
`lang_web.h`, `config.h`, `README.md`, `CHANGELOG.md`

## 2026.11.08 - Display-Anpassung im Browser

- Neu unter *System > Display-Anpassung*: Display-Controller (automatisch, ILI9341, ST7789), Achsen tauschen,
  links/rechts und oben/unten spiegeln, Rot und Blau tauschen, Farben invertieren. Wirkt sofort nach "Speichern".
- CYD: Der Controller wird beim Start automatisch erkannt (ILI9341 oder ST7789); Status zeigt Controller und Kennung.
- Die Compile-Optionen `CYD_ST7789` und `TFT_FORCE_INVERT` entfallen (jetzt im Browser).

Geaenderte Dateien: `board.h`, `config.h`, `settings.h`, `WetterUhr.ino`, `webui.h`, `lang_web.h`, `README.md`, `CHANGELOG.md`

## 2026.11.07 - CYD 2,8 Zoll

- Laeuft jetzt auch auf dem **CYD 2,8 Zoll** (ESP32-2432S028R, "Cheap Yellow Display"): ILI9341 320 x 240,
  Touchscreen statt Touch-Taster, Ton ueber den Lautsprecher-Anschluss, echte Helligkeitsregelung ueber das Backlight,
  RGB-LED blinkt rot beim Wecken. Gleicher Quellcode wie fuer den ESP32-C3; das Board wird automatisch erkannt.
- Option `CYD_ST7789` fuer die CYD-Variante mit ST7789.
- Firmware-Update ueber WLAN prueft, ob die Datei zum Board passt.
- Status-Seite zeigt die Hardware.
- Release-Dateien fuer beide Boards (CYD-Dateien mit `CYD` im Namen).

Geaenderte Dateien: `board.h` (neu), `config.h`, `WetterUhr.ino`, `webui.h`, `buzzer.h`, `lang_web.h`, `faces.h`,
`README.md`, `CHANGELOG.md`

## 2026.10.31-3 - Sprachen

- Sprache waehlbar unter Anzeige > Darstellung: Deutsch, English, Francais, Espanol, Italiano.
- Uebersetzt sind das Display (alle Designs, Wochentage, Datum, Wettertexte, Feiertags-Gruesse, Badminton-Ansagen,
  Flugradar, ISS, Sonne und Mond, Update-Anzeige) und die komplette Browser-Seite inkl. Design-Namen.
- Datum ausserhalb von Deutsch als `31/10`; lange Ueberschriften werden automatisch kleiner, damit sie passen.
- ISS-Tracker: "Lade ISS-Daten" ueberdeckt nicht mehr das Datum.

Geaenderte Dateien: `lang.h` (neu), `lang_web.h` (neu), `WetterUhr.ino`, `webui.h`, `settings.h`, `config.h`, `icons.h`,
`faces_core.h`, `faces_fx.h`, `pet.h`, alle `face_*.h` mit Text oder Datum, `README.md`, `CHANGELOG.md`

## 2026.10.31-2 - Weihnachtself im Feiertags-Wechsel

- Der Weihnachtself kommt zusammen mit Weihnachten vom 14. bis 26.12. automatisch in den Design-Wechsel.

Geaenderte Dateien: `WetterUhr.ino`, `faces.h`, `webui.h`, `config.h`, `README.md`, `CHANGELOG.md`

## 2026.10.31 - Feiertage automatisch im Design-Wechsel

- Weihnachten, Silvester, Valentinstag, Halloween und Ostern kommen jeweils 10 Tage vor dem Termin automatisch in den
  Design-Wechsel und fallen nach dem Fest wieder heraus (Weihnachten 14.-26.12., Silvester 21.12.-1.1.,
  Valentinstag 4.-14.2., Halloween 21.-31.10., Ostern 10 Tage vor Ostersonntag bis Ostermontag).
- Die eigene Liste bleibt unveraendert; abschaltbar unter Anzeige > Extras. Die Status-Seite zeigt, welche
  Feiertags-Designs gerade dazugekommen sind.

Geaenderte Dateien: `WetterUhr.ino`, `webui.h`, `settings.h`, `config.h`, `faces.h`, `README.md`, `CHANGELOG.md`

## 2026.10.30 - Update ueber WLAN

- Firmware-Update im Browser (System > Firmware-Update ueber WLAN): Fortschritt im Browser und auf dem Display,
  die Datei wird geprueft, Neustart nur bei Erfolg, sonst laeuft die alte Firmware weiter.
- Update direkt aus der Arduino IDE ueber den Netzwerk-Port (Passwort = Web-Passwort), abschaltbar mit `ARDUINO_OTA 0`.
- Firmware-Version und Bauzeit unter Status und System (`FW_VERSION` in `config.h`).
- Hinweis auf der Web-Seite, wenn das Partitionsschema kein Update erlaubt.
- Empfohlenes Partitionsschema jetzt *Minimal SPIFFS (1.9MB APP with OTA)*.

Geaenderte Dateien: `WetterUhr.ino`, `webui.h`, `config.h`, `README.md`, `CHANGELOG.md` (neu)

**Einmalig:** Wer bisher *Huge APP (No OTA)* verwendet, laedt diese Version einmal per USB mit dem neuen
Partitionsschema hoch. Danach gehen alle weiteren Updates per WLAN.

## 2026.10.29 - Aquarium, Badminton-Spielstand

- Aquarium neu gestaltet (Korallenriff, neue Fischarten, Schwarm, Qualle), Besuch von Seeschlange oder U-Boot,
  Knoepfe "Fische fuettern" und "Besuch" unter Anzeige > Extras.
- Badminton: spannenderer Spielverlauf ueber drei Saetze; Spielstand bleibt bei Designwechsel und Neustart erhalten.

Dateien: `face_aqua.h`, `face_badminton.h`, `faces.h`, `webui.h`, `README.md`

## 2026.10.28

- Squishy Dumpling, Feiertags-Designs (Weihnachten, Elf, Halloween, Ostern, Valentinstag, Silvester), UFO im
  Flugradar, Weihnachtsschlitten im ISS-Tracker, Silvester-Automatik; Designs entfernt und Nummern umgerechnet;
  Nachtmodus mit Testbild, manuelle Uhrzeit, Summer und Wecker, Touch-Taster.
