# Wetteruhr / RetroTV-Wecker

Ein Bildschirm mit Uhr und Wetter (Open-Meteo). Einstellungen per Browser. Laeuft auf zwei Boards aus demselben
Quellcode; welches gebaut wird, ergibt sich automatisch aus der Board-Wahl in der Arduino IDE:

| Board | Display | Bedienung | Ton | Arduino IDE |
|---|---|---|---|---|
| **CYD 2,8 Zoll** (ESP32-2432S028R) | ILI9341, 320 x 240, eingebaut | Touchscreen | Lautsprecher am Anschluss "SPEAK" | *ESP32 Dev Module* |
| ESP32-C3 SuperMini | GMT020-02-7P (ST7789, 2,0 Zoll) | Touch-Taster TTP223 | aktiver Summer | *ESP32C3 Dev Module* |

Beide zeigen dasselbe Bild (320 x 240) und haben dieselben Funktionen. Siehe "CYD 2,8 Zoll" weiter unten.

**Status:** Der Code wird mit arduino-cli und dem ESP32-Core 3.3.12 fehlerfrei kompiliert (ca. 1,65 MB, passt in das
OTA-Partitionsschema). Auf echter Hardware ist nicht jede Funktion durchgetestet; Auffaelligkeiten bitte melden.

## Bildschirm (320 x 240, Querformat)

- Statusleiste: WLAN-Symbol, IP-Adresse (oder Einrichtungshinweis), Hinweis "Wetter veraltet"
- Grosse Uhrzeit HH:MM mit Sekunden, darunter Wochentag und Datum
- Aktuelles Wetter: Symbol, Temperatur, Zustand, gefuehlte Temperatur, Feuchte, Wind
- Vorhersage fuer heute und die naechsten zwei Tage

## Bedienung

Alles wird im Browser eingestellt. Optional: ein Touch-Taster (TTP223) zum Blaettern durch die Designs, fuer
Laufschrift und Standby, und ein aktiver Summer fuer Stundensignal und Wecker (siehe Verdrahtung).

## Einstellungen im Browser

Erreichbar unter der IP-Adresse aus der Statusleiste oder `http://wetteruhr.local` (Geraetename einstellbar).
Die Seite hat links eine Navigation mit Kategorien (auf dem Handy als Leiste oben):

| Kategorie | Inhalt |
|---|---|
| Status | WLAN, IP, Uhrzeit, Wetter, Design, Dimmung, Display, freier Speicher |
| Anzeige | Uhr-Design (Vorschaukarten), Akzentfarbe, Design-Wechsel, Extras (Feiertage, Silvester-Automatik, Weihnachtsschlitten, UFO, Aquarium), Sprache, Sekunden, Ausrichtung |
| Helligkeit | Schieberegler, Display ein/aus (Standby), Zeitplan-Dimmung, Nachtmodus mit Testbild |
| WLAN | Netzwerkname mit Suche, Passwort |
| Summer & Wecker | Stundensignal, Nachtruhe, Touch-Klick, Summer testen, Wecker mit Wochentagen |
| Zeit & Wetter | Zeitzone, NTP an/aus, NTP-Server, Datum und Uhrzeit manuell, Koordinaten, Wetter-Intervall |
| System | Geraetename, Web-Passwort, Firmware-Update ueber WLAN, Werkseinstellungen |

Alle Felder gehoeren zu einem Formular: "Speichern" uebernimmt die Eingaben aller Kategorien auf einmal.
Design, Farbe und Schieberegler wirken sofort. Die zuletzt geoeffnete Kategorie merkt sich der Browser.
Aenderungen am WLAN, NTP-Server oder Geraetenamen starten das Geraet neu.

### Erste Einrichtung

1. Ohne gespeicherte WLAN-Daten startet der Access-Point **Wetteruhr-Setup**
   (Passwort aus `config.h`, Standard `wetteruhr1`, bitte aendern).
2. Mit dem Handy oder PC verbinden, im Browser `http://192.168.4.1` oeffnen.
3. WLAN eintragen, Zeitzone und Standort waehlen, speichern. Das Geraet startet neu.
   Standort: im Reiter "Wetter" unter "Ort suchen" einen Ort oder eine Postleitzahl eingeben und den Treffer antippen,
   Breiten- und Laengengrad werden eingetragen (danach Speichern). Die Suche braucht Internet - im Einrichtungs-WLAN
   der Uhr also erst nach der WLAN-Einrichtung, oder die Koordinaten von Hand eintragen.
4. Faellt das WLAN spaeter laenger als 60 s aus, oeffnet sich der Access-Point erneut und schliesst sich nach
   der Wiederverbindung.

### Sicherheit

Die Seite laeuft ueber unverschluesseltes HTTP. Ohne Web-Passwort kann jeder im selben Netzwerk sie bedienen.
Setze deshalb ein Web-Passwort (Benutzername `admin`). Das gespeicherte WLAN-Passwort wird nie wieder an den
Browser ausgegeben (leeres Feld = unveraendert).

## Uhr-Designs und Farben

Im Browser unter "Uhr-Design" gibt es Vorschaukarten. Ein Klick wirkt sofort auf dem Display und wird gespeichert.

| Nr. | Design | Beschreibung |
|---|---|---|
| 0 | Flip-Karten | zwei Karten fuer Stunden und Minuten |
| 1 | Digital + Balken | grosse Zeit mit Sekundenbalken |
| 27 | Grossanzeige | Uhrzeit ueber die ganze Breite (7-Segment, 134 Pixel hoch), darunter Temperatur, Datum und Wochentag - aus der Ferne lesbar |
| 28 | Kalender | Monatsblatt mit Feiertagen (rot), besonderen Tagen (Punkt) und Schulferien (blau), daneben heute / demnaechst / Ferien-Countdown und Wetter |
| 29 | Spritpreise | Guenstigster Preis fuer Super E5 und E10 im Umkreis (Marke, Entfernung, Strasse, Mittel) und die vier naechsten offenen Tankstellen; Daten von Tankerkoenig (MTS-K), eigener kostenloser API-Schluessel noetig |
| 30 | Baustelle | 7-Segment-Uhr: bei jedem Minutenwechsel kommen kleine Bauarbeiter mit Leitern, haengen Segmente ab und andere auf (hoechstens rund 11 s, genaue Zeit steht unten); dazwischen Hammer, Schubkarre, Kaffeepause, Polier |

Die uebrigen klassischen Designs (Digital klassisch/farbig/Duo, drei Analoguhren, Modern, Binaer) wurden entfernt.
Die Grossanzeige hat die Nummer 27, weil neue Designs immer hinten angehaengt werden (gespeicherte Nummern bleiben gueltig).

**Feine Darstellung** (Anzeige > Darstellung): Die Themen-Designs werden in 160x120 gezeichnet und auf 320x240
vergroessert.
- *Kanten glaetten*: Treppenstufen an schraegen Kanten werden beim Vergroessern geglaettet (Scale2x).
- *Schrift in voller Aufloesung*: Texte, Datum und Zahlen der Designs werden in voller Aufloesung und geglaettet
  darueber gezeichnet (38 KB Speicher, waehrend Uebergaengen und Laufschrift wie bisher).
Auf dem CYD ist beides voreingestellt, beim ESP32-C3 aus (einschaltbar).

Akzentfarben: Cyan, Gruen, Orange, Gelb, Rot, Pink, Blau, Weiss, Violett. Die Farbe wird auch fuer Sekunden,
Wochentag und Wetterzustand verwendet. Die Vorschaubilder im Browser sind vereinfachte Darstellungen,
das Display weicht im Detail ab.

Standard fuer den ersten Start: `DEFAULT_CLOCK_STYLE` und `DEFAULT_ACCENT` in `config.h`.

### Laufschrift

Browser > "Laufschrift": Text eingeben (bis 160 Zeichen), Umlaute und Sonderzeichen sind erlaubt. Die Tasten unter
dem Textfeld fuegen haeufige Zeichen ein (ä ö ü Ä Ö Ü ß € ° ♥ → ← ↑ ↓ • ± é è). Moeglich sind ausserdem µ ² £ ¥ « » ½ ¼ à ç ñ
und weitere westeuropaeische Buchstaben; unbekannte Zeichen erscheinen als "?".

- **Einmalig:** Der Text laeuft beim Speichern einmal ueber den Bildschirm. Der Knopf "Jetzt einmal abspielen" wiederholt das jederzeit.
- **Dauerschleife:** Der Text laeuft immer wieder, dazwischen die eingestellte Pause (0 = nahtlos).
- Position (oben, Mitte, unten), Groesse (16 oder 32 Pixel hoch), Farbe, Geschwindigkeit und dunkles Hintergrundband sind einstellbar.
- Die Schrift ist die eingebaute 5x7-Pixelschrift und liegt ueber jedem Design. Bei klassischen Designs wird der Bildschirm nach
  dem Durchlauf einmal neu aufgebaut (kurzes Aufblitzen), bei Themen-Designs nicht. Im Standby pausiert die Laufschrift.

### Automatischer Design-Wechsel

Im Browser unter "Anzeige" > "Automatischer Design-Wechsel": Haken setzen, Intervall waehlen (Sekunden, Minuten oder
Stunden; 10 s bis 24 h), die gewuenschten Designs ankreuzen (mindestens zwei) und optional "Zufaellige Reihenfolge".
Nach "Speichern" wechselt die Uhr im Takt durch die gewaehlten Designs, mit dem jeweiligen Uebergang der Themen-Designs.
Ein Klick auf eine Design-Karte zeigt das Design sofort und startet das Intervall neu. Im Standby pausiert der Timer.

**Feiertage automatisch:** Weihnachten, Silvester, Valentinstag, Halloween und Ostern kommen jeweils 10 Tage vor dem
Termin von selbst in den Wechsel und fallen nach dem Fest wieder heraus - ohne dass die eigene Liste geaendert wird.
Zeitfenster: Weihnachten 14.-26.12., Silvester 21.12.-1.1., Valentinstag 4.-14.2., Halloween 21.-31.10., Ostern
10 Tage vor Ostersonntag bis Ostermontag. Abschalten unter *Anzeige > Extras*. Die Status-Seite zeigt beim
Uhr-Design z. B. "(Wechsel aktiv + Halloween, naechster in 42 s)". Die Zahl der Tage steht in `config.h`
(`HOL_DAYS_BEFORE`).

### Themen-Designs (Pixel-Retro, Nr. 2-26)

Animierte Szenen mit eigenen, festen Farben (die Akzentfarbe wirkt hier nicht). Alle zeigen Uhrzeit,
Datum, Temperatur und Wetterdaten; Sekunden nur, wenn "Sekunden anzeigen" aktiv ist. Figuren, Namen und Symbole
sind eigene Erfindungen im Retro-Stil.

| Nr. | Design | Szene |
|---|---|---|
| 2 | Abenteuer | Nachtlandschaft mit Mond und Kiefern, Zeit in goldenen Zellen auf einer Steintafel, Wanderer mit Stab, Gluehwuermchen, Herzen zeigen das Wetter, Funkenregen zur vollen Minute |
| 3 | Fallende Bloecke | Ein Computerspieler legt Steine in einen Schacht (macht absichtlich Fehler und raeumt ab und zu auf). Links Zeit, Sekundenzellen, naechster Stein, Temperatur, Zeilenzaehler |
| 4 | Huepfwelt | Ziffern in Bonus-Bloecken; ein runder Held springt bei jedem Zeitwechsel unter den passenden Block, sammelt Muenzen; Wolken, Gebuesch, Ziegelboden |
| 5 | Neon-Raster | Leuchtraster mit wandernden Lichtimpulsen, Punktmatrix-Zeit, orangefarbenes Lichtmotorrad umrundet den Rand (Sekunden), Lichtring zur vollen Minute, Scanlines |
| 6 | Asteroiden | Vektorlook: Sterne mit Parallaxe, trudelnde Brocken, Schiff schiesst lenkende Geschosse, Splitter, Leben-Symbole; Zeit aus Liniensegmenten |
| 7 | Code-Regen | Gruener Zeichenregen in drei Tiefenstufen, Uhr im freien Feld, Terminal mit Datum/Temperatur/Wind, Datenimpuls zur Minute, Scanbalken alle 20 s, Glitch zur Stunde |
| 8 | Ziegelbrecher | Fuenf bunte Steinreihen, Ball und Schlaeger spielen von selbst, Steine zerfallen in Funken, Uhr gross in Reihenfarben in der Mitte, Steine blinken zur Minute |
| 9 | Froschfurt | Ufer mit Uhr, Wasser mit Staemmen und Schildkroeten, Insel, drei Fahrspuren; ein Frosch huepft nach oben (mit gelegentlichen Fehlspruengen) |
| 10 | Raketenabwehr | Sternenhimmel und Pixelstadt, Raketenspuren werden von Abwehrstellungen abgefangen; Uhr in einer Kommandozentrale, Radarring zur Minute |
| 11 | Neonbrecher | Neon-Spielfeld, Uhr oben ueber dem Feld, Leuchtball, doppelte Bloecke, Kapsel macht den Schlaeger breiter |
| 12 | Pulsierendes Herz | Herz schlaegt im Doppelschlag (ca. 70/min) mit Ringen und aufsteigenden Mini-Herzen, EKG-Kurve, Datum links, Wetter rechts, Sekundenbalken; zur vollen Minute Blitz und Herzchen |
| 13 | Sinuskurve | Oszilloskop mit drei laufenden Wellen (Cyan, Magenta, gelbe Summe), Sekundenpunkt reitet auf der gelben Kurve; zur vollen Minute schlaegt die Amplitude aus |
| 14 | Badminton | Rot gegen Blau vor jubelndem Publikum, gezaehlt nach der neuen Zaehlweise 3x15 (Satz bis 15, ab 14:14 mit 2 Punkten Vorsprung, hoechstens 21; Pause bei 8 Punkten, im 3. Satz dort Seitenwechsel; zwei Gewinnsaetze, fast immer ueber 3 Saetze). Clear, Drop, Smash im Sprung mit Geschwindigkeitsanzeige und Leuchtspur, Drive, Netzball; Punkte durch Gewinnschlag (Gegner hechtet vergeblich), Netz oder Aus, knappe Aus-Baelle per Hawk-Eye (kann das Urteil kippen). Momentum mit Serien und Aufholjagden, Rallye-Zaehler, SATZBALL/MATCHBALL/VERLAENGERUNG, Sieger jubelt, Konfetti zum Matchgewinn; zur vollen Minute Funken am Netz. Der Spielstand bleibt erhalten: nach einem Designwechsel geht das Match genau dort weiter, nach Neustart oder Stromausfall ab dem zuletzt gesicherten Stand (Sicherung im Flash nach jedem Punkt, hoechstens alle 8 s; Satz- und Seitenwechsel sofort). Erst wenn ein Sieger feststeht, beginnt ein neues Match |
| 15 | Testbild | Fernseh-Testbild (eigene Gestaltung): Raster, Farbbalken, Kreis, Graukeil, Uhrzeit im schwarzen Streifen, rollender Balken, Schnee und Stoerstreifen; auch fuer den Nachtmodus |
| 16 | Dackelwelpe | Schwarz-brauner Dackelwelpe jagt auf der Wiese einem Ball nach, setzt sich, schnueffelt, bellt zur vollen Minute "WUFF!"; Tag und Nacht |
| 17 | Flugradar | Radarschirm mit echten Flugzeugen im Umkreis (siehe unten); optional ab und zu ein UFO |
| 18 | Traumsand | Ein erfundener Wicht auf einer Wolke streut goldenen Sand, Sterne, Mondsichel, Sternschnuppe; Sandschauer zur vollen Minute |
| 19 | Aquarium | Korallenriff mit Farbverlauf, Lichtstrahlen und tanzenden Lichtmustern auf dem Sand, Korallen, Seeanemone, wogender Seetang, Seestern, Schatztruhe (klappt ab und zu auf). Clownfische (verstecken sich in der Anemone), Doktorfische, Segelflosser, Kugelfisch, Neon-Schwarm, Qualle, Krebs. Fuettern zur vollen und halben Stunde und per Knopf. Alle paar Minuten Besuch, der Reihe nach: eine freundliche Seeschlange (die Fische fliehen, der Kugelfisch blaest sich auf, der Krebs versteckt sich), ein Forschungs-U-Boot mit Scheinwerfer, das anhaelt und "PING" macht, ein Hai (die Fische fliehen) und ein Taucher, der in der Mitte anhaelt und mit Blitz fotografiert (die Fische kommen neugierig naeher). Knoepfe unter Anzeige > Extras: "Fische fuettern", "Besuch: Seeschlange / U-Boot / Hai / Taucher" |
| 20 | ISS-Tracker | Weltkarte mit Tag/Nacht und der echten ISS-Position (Abruf alle 5 s von open-notify.org); optional Weihnachtsschlitten (siehe unten) |
| 21 | Sonne und Mond | Tagesdiagramm der Hoehe von Sonne und Mond, Auf-/Untergang, Mondphase; ohne Internet aus Standort und Uhrzeit gerechnet |
| 22 | Weihnachten | Verschneite Winternacht, geschmueckter Tannenbaum mit blinkenden Lichtern, Geschenke, Schneefall; Countdown bis Heiligabend 18 Uhr (Tage und Std:Min:Sek), der Adventskranz zuendet an jedem Adventssonntag eine Kerze mehr; am 24. ab 18 Uhr bis 26.12. "FROHE WEIHNACHTEN"; zur vollen Minute Lauflicht am Baum |
| 23 | Halloween | Vollmond, Fledermaeuse, Spinne am Faden, Friedhof mit totem Baum, flackernder Kuerbis, schwebendes Gespenst; Countdown bis 31.10., am Tag selbst "HAPPY HALLOWEEN"; zur vollen Minute saust das Gespenst heran: "BUH!" |
| 24 | Ostern | Fruehlingswiese, Osterhase hoppelt und wackelt mit den Ohren, versteckte bemalte Eier, Schmetterlinge, Uhrzeit in Ostereier-Farben; Countdown bis Ostersonntag (echtes Osterdatum), an Ostersonntag und -montag "FROHE OSTERN"; zur vollen Minute schluepft im Nest ein Kueken: "PIEP!" |
| 25 | Valentinstag | Aufsteigende Herzen, zwei schnaebelnde Turteltauben auf einem Ast, Amors Pfeil fliegt durchs Bild; Countdown bis 14.02., am Tag selbst "ALLES LIEBE"; zur vollen Minute oeffnet sich ein Liebesbrief und ein grosses Herz zerplatzt |
| 26 | Silvester | Stadt-Silhouette mit Feuerwerk (Ring, Chrysantheme, goldene Weide, Knistersterne); Countdown bis Neujahr, am 31.12. als Std:Min:Sek, letzte Minute mit riesigen Sekunden, um Mitternacht Lichtblitz, "PROSIT NEUJAHR" und Dauerfeuerwerk, am 1.1. "FROHES NEUES JAHR" |

Beim Wechsel von oder zu einem Themen-Design laeuft ein eigener Uebergangseffekt. Die Szene wird in einen
160x120-Puffer mit 256 Farben gezeichnet (ca. 19 KB RAM, nur waehrend ein Themen-Design aktiv ist), auf 320x240
verdoppelt und nur in geaenderten 32x16-Kacheln zum Display gesendet. Reicht der Speicher nicht, faellt die Uhr
auf Design 0 (Flip-Karten) zurueck.

**Kategorien:** Auf der Seite *Anzeige* filtern Schaltflaechen die Design-Karten. Im automatischen Wechsel sind die
Designs nach Kategorie gruppiert; ein Haken an der Kategorie waehlt alle ihre Designs. Kategorien: Klassische Uhren,
Spiele & Arcade, Tiere & Natur, Technik & Retro, Traum & Gefuehl, Himmel & Weltraum, Feiertage.

**Umstellung von der alten Version:** Entfernt wurden die klassischen Designs ausser Flip-Karten und Digital + Balken
sowie Shiba-Inu-Welpe, Mayen, Tarnmuster, Maerchenschloss, Arena-Duell und Astrologie. Dadurch haben sich die Nummern
geaendert. Beim ersten Start rechnet die Uhr die gespeicherte Auswahl und die Wechsel-Liste automatisch um:
entfernte Designs fallen aus der Liste, ein entferntes ausgewaehltes Design wird durch ein aehnliches ersetzt
(z. B. Shiba -> Dackel, Maerchenschloss -> Traumsand, Astrologie -> Sonne und Mond, Analoguhren -> Flip-Karten).

**Umstellung ab 2026.11.09-3:** Entfernt wurden Labyrinth, Zahnrad-Werk, Blockwelt, Familie, Weihnachtself und
Squishy Dumpling; die Nummern ab 4 sind nachgerueckt. Auch hier rechnet die Uhr Auswahl und Wechsel-Liste beim ersten
Start selbst um (Labyrinth/Blockwelt -> Abenteuer, Zahnrad-Werk -> Code-Regen, Familie/Squishy Dumpling -> Dackelwelpe,
Weihnachtself -> Weihnachten).

### Feiertage und Extras

Browser > "Anzeige" > "Extras":

- **Feiertags-Designs automatisch im Design-Wechsel** (Standard an): siehe "Automatischer Design-Wechsel".
- **Silvester-Automatik** (Standard an): Am 31.12. von 23:30 bis 1.1. 00:30 zeigt die Uhr automatisch das Design
  "Silvester" mit Countdown und Feuerwerk, egal welches Design gewaehlt ist. Sie hat Vorrang vor dem Nachtmodus und
  dem automatischen Wechsel. Danach geht es mit dem gewaehlten Design bzw. der Liste weiter.
- **ISS-Tracker zeigt** die ISS, immer den Weihnachtsschlitten oder den Schlitten nur vom 1. bis 26.12.
  (Standard). Der Schlitten mit zwei Rentieren (eines mit blinkender roter Nase) fliegt immer dort, wo gerade
  Mitternacht ist, also mit 15 Grad pro Stunde nach Westen, und zieht eine Glitzerspur. Unten steht die
  Entfernung zu dir und wann er bei dir ist (deine Mitternacht). Dafuer braucht es kein Internet, nur die Uhrzeit.
- **Flugradar: UFO** (Standard an): Ab und zu (etwa alle 2 bis 5 Minuten, solange das Radar laeuft) taucht fuer ca.
  20 Sekunden ein "unbekanntes Objekt" auf. Es schwebt, springt ruckartig an neue Stellen, blinkt in Magenta und
  Gruen, die Infotafel zeigt "UFO!" mit unmoeglichen Werten, unten steht "+1 UFO". Nur ein Spass, keine echten Daten.
  Der Knopf **"UFO jetzt zeigen"** schaltet auf das Flugradar und laesst sofort eines auftauchen.

Die Countdowns rechnen mit der eingestellten Zeitzone (Sommer-/Winterzeit inklusive).

Eigenes Zifferblatt ergaenzen: Modul nach dem Muster `face_*.h` schreiben (`enter`, `draw`, `cover`), in `faces.h`
einbinden und in `FACES[]` direkt **vor "Feiertag"** eintragen (wird Design 31, 32, ...), dann `FACE_COUNT` und `CLOCK_STYLE_COUNT` erhoehen sowie Name,
Kategorie und Vorschau in `webui.h` ergaenzen.

## Datum und Uhrzeit manuell

Browser > "Zeit & Wetter":

- **"Uhrzeit automatisch per NTP"**: Mit Haken holt die Uhr die Zeit aus dem Internet (Standard). Ohne Haken
  gibt es keinen NTP-Abgleich, die Zeit kommt nur aus dem Browser. Die Umstellung wirkt ohne Neustart.
- **"Datum und Uhrzeit manuell"**: Datum und Uhrzeit eintragen oder "Zeit vom Browser uebernehmen" druecken,
  dann **"Uhrzeit setzen"**. Dieser Knopf uebernimmt nur Datum und Uhrzeit, keine anderen Felder.
  Die Eingabe gilt in der eingestellten Zeitzone, Sommer- und Winterzeit werden automatisch erkannt.
- Mit NTP wird eine manuell gesetzte Zeit beim naechsten Abgleich (etwa stuendlich) wieder ueberschrieben.
- Die Uhr hat keine Pufferbatterie (RTC). Nach einem Stromausfall ist die Zeit weg und muss ohne NTP neu gesetzt
  werden. Ein Neustart ueber den Browser behaelt sie in der Regel.
- Die Status-Seite zeigt "(manuell gesetzt)" und die Zeitquelle.

## Touch-Taster (TTP223)

| TTP223 | ESP32-C3 SuperMini |
|---|---|
| VCC | 3V3 (nicht 5V) |
| GND | GND |
| I/O | GPIO 5 (`PIN_TOUCH` in `config.h`, ab Werk 5) |

Loetbruecken A und B offen lassen (Ausgang HIGH bei Beruehrung, nur solange beruehrt).
Bedienung: kurz tippen = naechstes Design aus der Wechsel-Liste, zweimal = Laufschrift, 1 s halten = Standby, im Standby weckt jede
Beruehrung, ein klingelnder Wecker wird abgestellt.

**Fehlersuche:** Die Status-Seite zeigt unter "Touch-Taster" den Pegel am Pin und wie oft eine Beruehrung erkannt
wurde (Seite beim Beruehren neu laden).
- Bleibt der Pegel bei Beruehrung auf LOW: Verdrahtung pruefen (I/O wirklich an GPIO 5? GND gemeinsam?). Die LED
  auf dem Modul muss bei Beruehrung leuchten, sonst bekommt das Modul keinen Strom.
- Steht er dauerhaft auf HIGH: Loetbruecke A ist geschlossen (Ausgang invertiert) oder das Modul hat sich beim
  Einschalten mit aufgelegtem Finger kalibriert. Strom aus und wieder an, ohne die Flaeche zu beruehren.
- Wird "erkannt" hochgezaehlt, aber nichts passiert: Nach einem Design-Wechsel ist der Touch 1,5 s gesperrt
  (`TOUCH_LOCK_MS`), nach einer Auswahl im Browser 2 s.

**Weiterblaettern:** Sind unter "Automatischer Design-Wechsel" mindestens zwei Designs angehakt, springt ein Tipp
zum naechsten Design dieser Liste (in Listenreihenfolge, auch bei zufaelligem Wechsel). Ist der Wechsel aktiv, laeuft
er danach normal weiter: das naechste automatische Umschalten kommt nach dem vollen Intervall ab dem Tipp. Ist der
Wechsel aus, bleibt das angetippte Design und wird gespeichert. Ohne Liste geht es durch alle Designs.

**Start und Speichern bei aktivem Wechsel:** Die Uhr startet direkt mit einem Design aus der Liste (dem angewaehlten,
wenn es in der Liste steht, sonst dem naechsten der Liste) und wechselt ab dem Start im eingestellten Intervall.
"Speichern" unterbricht den Wechsel nicht. Nur ein Klick auf eine Design-Karte zeigt dieses Design 2 Minuten lang,
danach geht es in der Liste weiter. Die Status-Seite zeigt, in wie vielen Sekunden der naechste Wechsel kommt.

## Summer und Wecker

Unterstuetzt wird ein **aktiver** Piezo-Summer fuer 3 V (mit eingebautem Tongeber, piept von selbst, sobald Spannung
anliegt). Ein passiver Summer ohne Tongeber bleibt stumm.

Anschluss an **GPIO 10** (`PIN_BUZZER` in `config.h`, -1 = nicht verbaut):

| Variante | Verdrahtung |
|---|---|
| Mit Transistor (empfohlen) | GPIO 10 -> 1 kOhm -> Basis NPN (BC547, S8050, 2N2222). Emitter -> GND. Kollektor -> Summer "-". Summer "+" (langes Bein) -> 3V3 |
| Direkt | Nur wenn der Summer laut Datenblatt hoechstens ca. 12 mA braucht: GPIO 10 -> Summer "+", Summer "-" -> GND |

Viele 3-V-Summer ziehen 20-30 mA, das ist zu viel fuer einen GPIO. Im Zweifel den Transistor nehmen. Bei
magnetischen Summern (mit Spule) eine Diode 1N4148 parallel zum Summer setzen, Kathode (Ring) an "+".
Nicht GPIO 2, 8 oder 9 verwenden (Boot-Pins). Schaltet die Ansteuerung invertiert (PNP), `BUZZER_ACTIVE_HIGH` auf 0.

Browser > "Summer & Wecker":

- **Stundensignal**: zur vollen Stunde zweimal kurz. Optional still waehrend der Zeitplan-Dimmung (Nachtruhe, Standard an).
- **Klick bei Beruehrung**: nur sichtbar, wenn ein Touch-Taster verbaut ist (`PIN_TOUCH`).
- **Summer testen**: kurzes Testmuster.
- **Wecker**: Weckzeit und Wochentage. Er piept bis zu 5 Minuten (`ALARM_MAX_MS`) und schaltet ein Display im
  Standby ein. Abstellen per Touch-Taster (jede Beruehrung) oder per Knopf "Wecker abstellen" im Browser
  (Status bzw. "Summer & Wecker"). Er braucht eine gueltige Uhrzeit (NTP oder manuell).

## Zeitplan-Dimmung

Im Browser unter "Zeitplan-Dimmung": Haken setzen, "Dimmen ab" und "Zurueck zur normalen Helligkeit um" waehlen,
dazu die Helligkeit waehrend der Dimmung (5-100 %). Beispiel: 22:00 bis 07:00 mit 15 %. Liegt "ab" spaeter als
"um", gilt das Fenster ueber Mitternacht. Nach "Speichern" wirkt es sofort, danach wechselt das Display automatisch.

- Waehrend des Fensters gilt der Dimmwert statt des Schiebereglers, ausserhalb der Schieberegler.
- Es wird eine gueltige Uhrzeit benoetigt (NTP). Ohne Uhrzeit bleibt die normale Helligkeit.
- Ohne Backlight-Umbau werden nur die Farben abgedunkelt (siehe Abschnitt Dimmung), mit Umbau per PWM.
- **Nachtmodus mit Testbild:** Haken "Nachtmodus: waehrend der Dimmung das Testbild zeigen". Im Fenster zeigt
  die Uhr dann das Testbild (Design 15) statt des gewaehlten Designs, auch wenn der automatische Design-Wechsel an
  ist. Am Ende des Fensters kehrt sie zum gewaehlten Design zurueck. Ein Tipp auf den Touch-Taster waehlt nachts
  das naechste Design fuer den Tag, das Testbild bleibt bis zum Fensterende. Standard: `DEFAULT_DIM_TESTCARD`.
- **Display aus:** Haken "Display im Zeitfenster ganz ausschalten". Zu Beginn aus, am Ende wieder an. Eine
  Beruehrung schaltet es fuer 10 Sekunden mit der Kurz-Helligkeit (5-10 %, einstellbar) ein, danach geht es
  wieder aus. Eine zweite Beruehrung in diesen 10 Sekunden laesst es bis zum naechsten Fenster an; der Wecker
  schaltet es ebenfalls ein.
- **Je Wochentag:** Haken "Fuer jeden Wochentag einzeln einstellen". Dann gilt eine Tabelle Mo-So mit je
  "nichts", "dimmen" oder "Display aus" und eigener Beginn- und Endzeit. Ein Fenster ueber Mitternacht gehoert
  zum Tag, an dem es beginnt (Fr 23:00-08:00 gilt bis Samstag frueh). Helligkeit und Testbild gelten fuer alle Tage.
- Standardwerte: `DEFAULT_DIM_*` in `config.h`.

## Dimmung: was geht und was nicht

Das Backlight des GMT020-02-7P ist fest verdrahtet, das Modul hat keinen BL-Pin.

- **Ohne Umbau (Standard):** Software-Dimmung. Alle Farben werden gleichmaessig abgedunkelt. Das senkt die
  Helligkeit der Anzeige, das Backlight selbst bleibt aber gleich hell und schwarze Flaechen leuchten weiter.
  Bei einem dunklen Design wirkt das trotzdem deutlich. Standby (per Browser) schaltet nur den Controller ab (Backlight bleibt an).
- **Mit Umbau: echte PWM-Dimmung und Backlight wirklich aus.** Dazu muss der Masseweg des Backlights
  (LED-Minus) ueber einen N-Kanal-MOSFET laufen, dessen Gate ein GPIO per PWM steuert:
  - N-MOSFET mit niedriger Gate-Schwelle (z. B. AO3400 oder IRLML6344), Gate-Vorwiderstand 100-220 Ohm,
    10 kOhm Pulldown Gate nach GND
  - LED-Minus von GND trennen und ueber Drain/Source des MOSFETs fuehren
  - Gate-Pin in `PIN_TFT_BL` in `config.h` eintragen (z. B. 10 oder das jetzt freie GPIO0)
  - Das Backlight zieht etwa 60 mA und darf nie direkt von einem GPIO versorgt werden.

  **Ich kann aus dem Foto nicht sicher erkennen, wo LED-Minus auf deiner Platine verlaeuft** und was Q1 ist.
  Fuehre den Umbau nur durch, wenn du die Leiterbahn eindeutig identifiziert hast (z. B. mit Multimeter im
  Durchgangsmodus und einer Lupe). Ein schaerferes Nahfoto der Platinenrueckseite hilft, das zu klaeren.

## CYD 2,8 Zoll (ESP32-2432S028R)

Das "Cheap Yellow Display" hat alles auf der Platine: ESP32, 2,8-Zoll-Display, Touchscreen, Backlight-Steuerung,
Verstaerker fuer einen Lautsprecher, RGB-LED, USB. **Es muss nichts verdrahtet werden.**

| Teil | auf der Platine | Funktion in der Uhr |
|---|---|---|
| Display ILI9341 320 x 240 | SPI: SCK 14, MOSI 13, MISO 12, CS 15, DC 2 | gleiches Bild wie beim C3 |
| Backlight | GPIO21 | **echte Helligkeitsregelung** (PWM), Standby schaltet das Licht ganz aus |
| Touchscreen XPT2046 | CLK 25, MOSI 32, MISO 39, CS 33, IRQ 36 | die ganze Flaeche wirkt wie der Touch-Taster (siehe unten) |
| Lautsprecher-Anschluss "SPEAK" | GPIO26 ueber Verstaerker | Wecker, Stundengong, Klick, Klang-Effekte; Ton per PWM (`sfx_core.h`) |
| RGB-LED (Rueckseite) | GPIO4/16/17 | einstellbar (siehe unten "RGB-LED"); Wecker blinkt rot |

**Bedienung am Touchscreen** (wie beim Touch-Taster): kurz tippen = naechstes Design aus der Wechsel-Liste,
doppelt tippen = Laufschrift, 1 s halten = Menue (Spiele, Standby, Zurueck), im Standby weckt jede Beruehrung, klingelt der Wecker,
stellt jede Beruehrung ihn ab. Ein Stift ist nicht noetig, ein Finger reicht (resistiver Touch: kurz etwas fester tippen).
Die Empfindlichkeit stellt `XPT_Z_MIN` in `config.h` ein (kleiner = empfindlicher); unter *Status > Touch-Taster*
steht der gemessene Druck (Z).

**Ton:** einen kleinen Lautsprecher (8 Ohm, 0,5-2 W, Stecker JST 1,25 mm 2-polig) an "SPEAK" stecken. Ohne
Lautsprecher bleibt die Uhr einfach stumm. Wer lieber einen **aktiven** 3-V-Summer nimmt: an CN1 (GPIO27 und GND),
in `config.h` `PIN_BUZZER 27` und `BUZZER_TONE_HZ 0`.

**Klaenge mit Lautsprecher (CYD):** Browser > "Summer & Wecker":

- **Lautstaerke** (Regler, 5-100 %). Jeder Klang hat einen Knopf &#9654; zum Anhoeren - mit der Reglerstellung, ohne Speichern.
- **Weckton**: Piepser, Klingel, Fanfare, Kuckuck, Gong, Morgenstimmung (Grieg), Arcade, Sirene, Vogelgezwitscher.
- **Stundengong**: Piep-Piep, Westminster, Kuckuck und Glockenschlag (zaehlen die Stunde), Arcade-Muenze, Glockenspiel.
- **Klang-Effekte** (einzeln abschaltbar): Melodie zur Feiertags-Einblendung (Weihnachten, Neujahr, Karneval,
  Halloween, Valentinstag, Ostern, Ferien, sonst Troete; an stillen Feiertagen nichts), Silvester-Countdown mit
  Feuerwerk um 0 Uhr, UFO im Flugradar, automatischer Designwechsel (Standard aus), Wetterwechsel (Regen, Schnee,
  Gewitter beginnt).
- Effekte schweigen im Standby, waehrend der Wecker klingelt und (wenn gewaehlt) waehrend der Zeitplan-Dimmung.
- Die Toene sind Rechteckwellen per PWM (`sfx_core.h`, gleiche Ton-Engine wie in RetroCYD).

**Stromversorgung:** USB-C oder Micro-USB mit 5 V, ca. 115 mA.

**Display-Anpassung (ILI9341 oder ST7789):** CYD-Platinen gibt es mit zwei verschiedenen Display-Controllern. Die Uhr
erkennt den Controller beim Start selbst. Ist das Bild trotzdem um 90 Grad gedreht, spiegelverkehrt oder in falschen
Farben, im Browser unter *System > Display-Anpassung* einstellen, ohne neu zu kompilieren:

- **Display-Controller:** automatisch, ILI9341 oder ST7789 (zuerst das umstellen)
- **Achsen tauschen** (Bild um 90 Grad gedreht und gespiegelt), **Links/rechts spiegeln**, **Oben/unten spiegeln**
- **Rot und Blau tauschen**, **Farben invertieren** (Negativ)

Jede Aenderung wirkt sofort nach "Speichern". Unter *Status* steht, welcher Controller erkannt wurde.
Steht das Bild nur auf dem Kopf: *Anzeige > Darstellung > Ausrichtung* auf "180 Grad gedreht".

### Spiele: RetroCYD als zweites Programm

Auf dem CYD kann neben der Uhr die Spielekonsole **RetroCYD** (13 Spiele, Xbox-Controller per Bluetooth) liegen.
Beide sind eigene Programme in den zwei Programmbereichen des Flash; es laeuft immer eines davon.

- **Einschalten** (Strom an oder Reset-Taste): Auswahl **Uhr** oder **Spiele** am Bildschirm antippen.
  Ohne Auswahl startet nach 6 s die Uhr. Nach einem Neustart aus der Software (Update, "Zur Uhr") kommt direkt die Uhr.
- **In der Uhr lange halten** (1 s): Menue mit **Spiele**, **Standby**, **Zurueck** (Knopf antippen).
- **In RetroCYD lange halten** (1,5 s, Bildschirm oder BOOT): Menue mit **ZUR UHR**, **SETUP / WLAN**, **ZURUECK**
  (im Spiel: ZUR UHR, SPIELMENUE, WEITERSPIELEN). Tippen = naechster Punkt, halten = waehlen; mit Controller
  hoch/runter und A. Im Spielemenue gibt es ausserdem den Punkt **ZUR UHR**.
- Im Browser der Uhr: *System > Spiele (RetroCYD)* mit "Spiele starten" und "Touch kalibrieren"; *Status* zeigt, ob
  RetroCYD installiert ist.
- **Touch einrichten:** Beim ersten Start mit Spielen zeigt die Uhr drei rote Kreuze zum Antippen, damit die Knoepfe
  genau getroffen werden. Spaeter jederzeit ueber "Touch kalibrieren".
- WLAN, Einstellungen und Touch-Kalibrierung der Uhr werden zusaetzlich ausserhalb des gemeinsamen Einstellungsspeichers
  gesichert; geht der Speicher beim Wechsel verloren, stellt die Uhr alles beim naechsten Start wieder her. RetroCYD
  nutzt im Setup das WLAN der Uhr, wenn es kein eigenes hat.
- Waehrend gespielt wird, laeuft die Uhr nicht (kein Wecker). RetroCYD uebernimmt beim ersten Start den
  Display-Chip und das WLAN der Uhr.

**Installieren:**
- neu: `WetterUhr_<Version>_CYD_mitSpielen_erstinstallation.bin` per USB an `0x0` (Uhr und Spiele in einem Rutsch), oder
- zu einer laufenden Uhr: im Browser der Uhr unter *System > Firmware-Update* die Datei `RetroCYD_<Version>_update.bin`
  einspielen. Die Uhr laeuft danach einfach weiter.

**Updates:** beide im Browser der Uhr unter *System > Firmware-Update*.
- **RetroCYD-Update:** Datei `RetroCYD_..._update.bin`; die Uhr schreibt sie neben sich und laeuft weiter.
- **Uhr-Update:** Datei `WetterUhr_..._CYD_update.bin`. Weil sich ein laufendes Programm nicht selbst ueberschreiben
  kann, startet die Uhr dafuer kurz RetroCYD im Update-Modus (Anzeige "UHR-UPDATE"). Die Browser-Seite wartet, bis
  RetroCYD unter derselben Adresse bereit ist, schickt die Datei dorthin, und RetroCYD startet die neue Uhr. Das
  dauert etwa eine halbe Minute; die Seite nicht schliessen. Kommt keine Datei, geht RetroCYD nach 3 Minuten zur Uhr
  zurueck.
- Alternativ geht ein Uhr-Update auch im RetroCYD-Setup (lange halten > SETUP / WLAN > Browser > Firmware-Update).
- Die Dateinamen muessen "RetroCYD" bzw. "WetterUhr" enthalten; beide Seiten pruefen zusaetzlich den Inhalt.
- Ohne RetroCYD gehen Uhr-Updates wie bisher direkt im Browser der Uhr.

RetroCYD wird mit dem Boardpaket *esp32_bluepad32* und der Bibliothek *LovyanGFX* gebaut (siehe `RetroCYD.ino`); die
Datei `cyd_shared.h` ist in beiden Projekten gleich.

**Erstinstallation ohne Arduino IDE:** <https://espressif.github.io/esptool-js/> in Chrome oder Edge oeffnen, CYD per USB
verbinden, *Connect*, Adresse `0x0`, Datei `WetterUhr_<Version>_CYD_erstinstallation.bin`, *Program*. Danach den
Access-Point **Wetteruhr-Setup** (Passwort `wetteruhr1`) oeffnen und unter `http://192.168.4.1` einrichten.
Klappt die Verbindung nicht: eventuell fehlt der USB-Treiber fuer den CH340-Chip.

**Updates per WLAN:** immer die Datei mit `CYD` im Namen nehmen (`..._CYD_update.bin`). Eine Datei fuer das
andere Board lehnt die Uhr ab ("Falsche Firmware fuer dieses Board").


## Kalender: Feiertage, besondere Tage, Schulferien

Im Browser im Reiter **Kalender**:

| Einstellung | Bedeutung |
|---|---|
| Bundesland | bestimmt die gesetzlichen Feiertage und die Schulferien ("keins" = nur bundesweite Feiertage) |
| Anzeigen | gesetzliche Feiertage, besondere Tage, Schulferien, Einblendung am Feiertag, Laufschrift (einzeln abschaltbar) |
| Einblenden alle | Abstand der Einblendungen am Feiertag (5-60 Minuten; 7-22 Uhr, nicht im Dimm-Zeitfenster) |
| Laufschrift alle | Abstand der Kalender-Laufschrift (10-240 Minuten) |
| Einblendung ansehen | jede der 37 Szenen 20 Sekunden lang zeigen |

- **Feiertage** werden in der Uhr berechnet (Ostern, Advent, Buss- und Bettag ...), auch ohne Internet.
- **Besondere Tage:** Valentinstag, Weiberfastnacht, Rosenmontag, Faschingsdienstag, Muttertag, Vatertag,
  Erntedank, Halloween, Sankt Martin, Nikolaus, 1.-4. Advent, Heiligabend, Silvester, Ferienbeginn, letzter Schultag.
- **Schulferien** kommen von [OpenHolidays](https://www.openholidaysapi.org) (frei, ohne Schluessel) und werden in der
  Uhr gespeichert (Abruf nach dem Speichern und dann einmal pro Woche). Massgeblich sind die Angaben des
  Kultusministeriums.
- **Einblendung:** am Feier- oder besonderen Tag erscheint regelmaessig fuer 20 Sekunden ein eigenes animiertes Bild
  (z. B. Luther mit Hammer am Reformationstag, Bollerwagen am Vatertag, Schere und Krawatte an Weiberfastnacht,
  Adventskranz mit der richtigen Zahl Kerzen) mit Uhrzeit und Namen, dazu ein Spruch als Laufschrift.
- **Laufschrift:** "Morgen ist Sankt Martin", "Noch 12 Tage bis zu den Herbstferien", "Herbstferien: noch 4 Tage frei!".
- **Design 28 "Kalender"** zeigt das Monatsblatt dauerhaft (Anzeige > Design).
- Fernsteuerung: `/cal.json?y=2026` (Jahresuebersicht), `POST /calpop` mit `id` (Einblendung testen).

### RGB-LED

Im Browser unter **Helligkeit > RGB-LED** (nur CYD):

| Einstellung | Moeglichkeiten |
|---|---|
| Modus | aus, feste Farbe, Wetter-Farbe, Temperatur-Farbe, Farbwechsel (ca. 60 s), Atmen, Sekundenpuls |
| Farbe, Helligkeit | fuer feste Farbe, Atmen und Sekundenpuls; Helligkeit gilt fuer alle Modi |
| Wann | immer, nur nachts (Nachtlicht), nachts aus. "Nachts" = Dimm-Zeitfenster, ohne Zeitplan nach Sonnenstand |
| Hinweise | Wecker (rot blinkend), kein WLAN (orange, alle 3 s), Update (blau), Gewitter (violett) und Frost (eisblau) als Doppelblitz alle 8 s |

Wetter-Farbe: gelb = Sonne, dunkelblau = klare Nacht, grau = Wolken, blau = Regen, weiss = Schnee, violett mit
Blitzen = Gewitter. Temperatur: blau (-10 Grad) - tuerkis - gruen - gelb - rot (30 Grad).
Aenderungen sind sofort 8 Sekunden lang zu sehen, gespeichert wird mit "Speichern". Im Standby bleibt die LED aus
(ausser Wecker und Update). In RetroCYD steuern die Spiele die LED (Menue-Farbe, Blitze, Startampel ...).

## Verdrahtung (ESP32-C3 SuperMini)

Modul-Beschriftung (links nach rechts, laut Foto): CS, DC, RST, SDA, SCL, VCC, GND.

| Bauteil | Anschluss | ESP32-C3 SuperMini |
|---|---|---|
| TFT | SCL | GPIO4 |
| TFT | SDA | GPIO6 |
| TFT | CS | GPIO7 |
| TFT | DC | GPIO3 |
| TFT | RST | GPIO1 |
| TFT | VCC | 3V3 |
| TFT | GND | GND |
| Touch-Taster TTP223 (optional) | I/O (VCC an 3V3, GND an GND) | GPIO5 (`PIN_TOUCH`) |
| Aktiver Summer 3 V (optional) | ueber NPN-Transistor, siehe "Summer und Wecker" | GPIO10 (`PIN_BUZZER`) |
| (optional) MOSFET-Gate | - | `PIN_TFT_BL` (freier GPIO, z. B. GPIO0) |

Touch-Taster (TTP223, Jumper unveraendert): kurz tippen = naechstes Design (aus der Wechsel-Liste), doppelt tippen = Laufschrift, 1 s halten = Standby an/aus, im Standby weckt jede Beruehrung.
GPIO0 ist frei. Nicht belegen: GPIO2, GPIO8, GPIO9 (Strapping/Boot), GPIO20/21 (UART). Display-Kabel kurz halten.

## Installation (Arduino IDE 2.x)

1. **Boardpaket:** Boardverwalter-URL
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json` unter *Datei > Voreinstellungen*
   eintragen, dann "esp32 by Espressif Systems" installieren.
2. **Bibliotheken** (Bibliotheksverwalter): *Adafruit GFX Library*, *Adafruit ST7735 and ST7789 Library*,
   *Adafruit ILI9341* (fuer das CYD), *ArduinoJson* in **Version 7.x**. (`WebServer`, `Preferences`, `ESPmDNS`, `WiFi`, `HTTPClient` sind im Boardpaket enthalten.)
3. **Board:**
   - CYD 2,8 Zoll: *ESP32 Dev Module*, **Partition Scheme: Minimal SPIFFS (1.9MB APP with OTA)**.
   - ESP32-C3: *ESP32C3 Dev Module*, *USB CDC On Boot: Enabled*, **Partition Scheme: Minimal SPIFFS (1.9MB APP with OTA)**,
     bei Boot-Problemen *Flash Mode: DIO*.
   Das Partitionsschema ist noetig fuer Updates ueber WLAN (siehe unten). `config.h` erkennt das Board selbst.
4. Bei Upload-Problemen: BOOT gedrueckt halten, RESET druecken, loslassen, dann hochladen.

## Update ueber WLAN (OTA)

Neue Firmware laesst sich ohne USB-Kabel einspielen. Die Einstellungen (WLAN, Designs, Wecker, Badminton-Stand ...)
bleiben erhalten.

**Einmalig vorher:** Das Partitionsschema muss Platz fuer ein Update haben. Mit dem frueher empfohlenen
*Huge APP (3MB No OTA)* geht es nicht; die Web-Seite zeigt dann unter *System* einen Hinweis. Einmal per USB mit
*Partition Scheme: Minimal SPIFFS (1.9MB APP with OTA)* hochladen. Die Einstellungen bleiben dabei
erhalten (gleicher NVS-Bereich). Meldet die Arduino IDE beim Kompilieren mehr als 100 % Programmspeicher, passt die
Firmware nicht in 1,9 MB.

**Weg 1 - im Browser:**
1. Arduino IDE: *Sketch > Kompilierte Binaerdatei exportieren* (Strg+Alt+S).
2. Im Sketch-Ordner unter `build/...` liegt `WetterUhr.ino.bin`. Nur diese Datei verwenden, nicht
   `...merged.bin`, `...bootloader.bin` oder `...partitions.bin`.
3. Browser > *System* > *Firmware-Update ueber WLAN*: Datei waehlen, "Update installieren".
4. Fortschritt im Browser und auf dem Display. Die Uhr prueft die Datei und startet nur bei Erfolg neu; bei einem
   Fehler (falsche Datei, zu gross, Verbindung abgebrochen) laeuft die alte Firmware einfach weiter.
5. Unter *Status* > *Firmware* stehen danach Version und Bauzeit der neuen Firmware.

**Weg 2 - direkt aus der Arduino IDE:** Uhr im selben WLAN, in der IDE unter *Werkzeuge > Port* den Netzwerk-Port
(Geraetename, z. B. `wetteruhr at 192.168.x.x`) waehlen und normal hochladen. Ist ein Web-Passwort gesetzt, fragt
die IDE danach. Abschalten mit `ARDUINO_OTA 0` in `config.h`.

**Neue Versionen:** Jede Version kommt als Komplettpaket und als Update-Paket mit nur den geaenderten Dateien.
Welche Dateien sich geaendert haben, steht in `CHANGELOG.md`. Fuer ein Update die Dateien aus dem Update-Paket in den
Sketch-Ordner kopieren (vorhandene ueberschreiben, entfernte loeschen), Binaerdatei exportieren und per Weg 1 oder 2
einspielen. Die Firmware selbst ist immer eine einzige Datei; das Update ersetzt das ganze Programm.

**Sicherheit:** Ohne Web-Passwort kann jeder im WLAN eine Firmware einspielen. Bitte ein Web-Passwort setzen.

## Inbetriebnahme in dieser Reihenfolge

1. Display, ESP32-C3 und optionale Teile verdrahten (siehe Verdrahtung).
2. `WetterUhr` einmal per USB hochladen (Partitionsschema mit OTA), Einrichtungsablauf wie oben.
3. Danach Updates per WLAN (siehe "Update ueber WLAN").

## Sprache

Unter Anzeige > Darstellung > **Sprache** stehen Deutsch, English, Francais, Espanol und Italiano zur Wahl.
Die Sprache gilt fuer das Display (alle Designs, Wochentage, Datum, Wettertexte, Feiertags-Gruesse, Meldungen)
und fuer die Browser-Seite; sie wirkt sofort nach "Speichern". Datumsformat: Deutsch `31.10.`, sonst `31/10`.
Voreinstellung fuer neue Geraete: `DEFAULT_LANG` in `config.h`.

Die Pixelschrift der Themen-Designs zeigt Grossbuchstaben ohne Akzente (z. B. NOEL, PAQUES); das spanische N mit
Tilde wird dargestellt (FELIZ ANO mit Tilde). Alle Texte stehen in `lang.h` (Display) und `lang_web.h` (Browser),
eine Zeile pro Text mit allen Sprachen nebeneinander; eine weitere Sprache bekommt dort eine zusaetzliche Spalte.

## Projektdateien

| Datei | Inhalt |
|---|---|
| `WetterUhr.ino` | Hauptprogramm: Anzeige, WLAN, Wetterabruf |
| `config.h` | Pins, Standardwerte, feste Optionen |
| `settings.h` | Dauerhafte Einstellungen (Flash) |
| `webui.h` | Browser-Einstellungsseite |
| `board.h` | Unterschiede der Boards: Display-Treiber, Touchscreen, RGB-LED |
| `led.h` | CYD: RGB-LED (Modi, Hinweise, Vorschau) |
| `cyd_shared.h` | CYD: Touch-Koordinaten und Kalibrierung, Erkennen/Umschalten des zweiten Programms (gleich in RetroCYD) |
| `dualboot.h` | CYD: Startauswahl Uhr/Spiele, Halte-Menue, Touch-Kalibrierung |
| `lang.h`, `lang_web.h` | Texte in allen Sprachen (Display bzw. Browser-Seite), Wochentage, Datumsformat |
| `icons.h` | Farben, Akzentfarben, Wettersymbole, Wettercode-Texte |
| `types.h` | Gemeinsame Typen (Weather, Align) |
| `faces.h` | Themen-Designs: Verwaltung, Kachel-Ausgabe, Uebergaenge, Liste der Zifferblaetter |
| `faces_core.h` | Gemeinsame Bausteine: Pixelziffern, Sprites, Text, Zufall |
| `ticker.h` | Laufschrift: UTF-8 zu Pixelschrift, Scrollen, Zeichnen |
| `faces_fx.h` | Gemeinsame Effekte: Partikel, Ballbewegung, Arcade-Schrift |
| `buzzer.h` | Aktiver Piezo-Summer: Tonmuster, Wecker-Zustand |
| `CHANGELOG.md` | Versionen und geaenderte Dateien |
| `face_*.h`, `pet.h`, `astro.h`, `iss_map.h` | je ein Themen-Zifferblatt bzw. Hilfsdaten (Haustier-Szene, Astronomie, Weltkarte) |
| `face_xmas.h`, `face_halloween.h`, `face_easter.h`, `face_valentine.h`, `face_newyear.h` | Feiertags-Designs |

## Funktionsweise

- **Nichts blockiert:** Wetterabruf laeuft in eigenem FreeRTOS-Task, WLAN-Suche asynchron. Die Hauptschleife
  bedient Anzeige und Webserver. Beim Seitenaufruf kann der Webserver kurz (Millisekunden) beschaeftigt sein.
- **Zeit:** SNTP, POSIX-Zeitzone mit automatischer Sommer-/Winterzeit. Bei WLAN-Ausfall laeuft die Uhr intern weiter.
- **Wetter:** Intervall einstellbar (Standard 15 min). Nach Fehlern erneuter Versuch nach 1 min. Nach drei verpassten
  Intervallen wird "Wetter veraltet" angezeigt und die Werte werden orange.
- **Speicher schonen:** Die Helligkeit wird erst 3 s nach der letzten Aenderung in den Flash geschrieben.
- **Flackerarm:** Es werden nur geaenderte Elemente neu gezeichnet. Software-Dimmung zeichnet einmal komplett neu.

## Bekannte Einschraenkungen

- Umlaute: Die grossen Schriften der klassischen Designs haben keine, Texte sind ASCII ("Gefuehlt"). Nur die Laufschrift beherrscht Umlaute. Das Gradzeichen wird gezeichnet.
- TLS ohne Zertifikatspruefung (`setInsecure()`): verschluesselt, aber der Server wird nicht verifiziert.
- Das Layout ist fuer Querformat (320 x 240) gebaut.
- HTTP-Seite ohne Verschluesselung, kein Schutz gegen Angriffe aus dem eigenen Netzwerk ausser dem Passwort.
- Zeitzonenliste ist eine Auswahl haeufiger Zonen; andere ueber den POSIX-String eintragen.

## Fehlersuche

| Symptom | Moegliche Ursache / Abhilfe |
|---|---|
| Display bleibt weiss | VCC/GND, Pinbelegung, RST pruefen |
| Rot und Blau vertauscht | `TFT_SWAP_RB 1` |
| Farben invertiert | `TFT_FORCE_INVERT` auf 0 oder 1 testen |
| Bildstoerungen | Kabel kuerzen, Masse sicher verbinden |
| Seite nicht erreichbar | IP in der Statusleiste pruefen, gleiches Netzwerk, `wetteruhr.local` geht nicht in jedem Netz |
| Passwort vergessen | Web-Passwort ueber "Werkseinstellungen" nicht erreichbar: Flash komplett loeschen (Arduino IDE: Tools > Erase All Flash) |
| Kein WLAN / instabil | 2,4 GHz, SSID/Passwort, `WIFI_REDUCE_TX_POWER 1` testen |
| Wetter "keine Daten" | Serielle Ausgabe lesen (HTTP-Code), Koordinaten pruefen |
| Dimmen aendert nur Farben | Erwartet ohne Backlight-Umbau, siehe Abschnitt Dimmung |
| Bootschleife | GPIO2/8/9 nicht belegen, Flash Mode DIO, Datenkabel verwenden |


## Online-Update, Sicherung, Schutz (Browser > System)

- **Online-Update:** "Online nach Update suchen" vergleicht mit `firmware/latest.json` auf GitHub. Der Browser laedt
  die passende Datei und schickt sie an die Uhr; das Handy oder der PC braucht dafuer Internet.
- **Einstellungen sichern:** "Als Datei speichern" bzw. "Einspielen". WLAN-Daten und Browser-Passwort sind nicht
  enthalten. Auf einem anderen Board-Typ bleiben Drehung und Display-Anpassung unveraendert.
- **Notbetrieb:** nach drei Abstuerzen kurz nach dem Start eine Stunde nur Uhr und Browser.
- **Geplanter Neustart:** alle 20 Tage nachts zwischen 3 und 5 Uhr (rund 3 s).

## Spritpreise (Design 29)

Zeigt die aktuellen Preise fuer **Super E5** und **Super E10** rund um den Standort (Breiten-/Laengengrad im Reiter
"Zeit & Wetter"). Nur fuer Deutschland.

- **Einrichten:** Kostenlosen API-Schluessel bei https://creativecommons.tankerkoenig.de beantragen (Reiter
  "API-Key", kommt per Mail), im Browser unter **Zeit & Wetter > Spritpreise** eintragen, Umkreis 1-25 km waehlen
  (Standard 5 km), Speichern. Danach das Design "Spritpreise" waehlen oder in den automatischen Wechsel aufnehmen.
  Die Status-Seite zeigt, ob der Abruf klappt (Zeile "Spritpreise").
- **Anzeige:** oben die Uhrzeit, darunter je eine Karte fuer E5 und E10 mit dem guenstigsten Preis einer offenen
  Tankstelle im Umkreis (letzte Ziffer hochgestellt wie an der Tankstelle), Marke, Entfernung, Strasse und dem
  Mittel aller offenen Tankstellen. Darunter die vier naechsten offenen Tankstellen mit beiden Preisen (der
  guenstigste gruen). Unten: Stand, Anzahl offener Tankstellen, Quelle. Ist der Stand aelter als 40 Minuten oder
  scheiterte der letzte Abruf, steht die Zeile in Orange.
- **Trend:** Pfeil und Zahl rechts oben in der Karte zeigen die letzte Aenderung des guenstigsten Preises in Cent
  (gruen billiger, orange teurer). Er erscheint, sobald sich der Preis zwischen zwei Abrufen geaendert hat.
- **Abruf:** nur, solange das Design auf dem Display zu sehen ist (nicht im Hintergrund, nicht im Standby).
  Beim Erscheinen sofort, wenn die Preise aelter als 15 Minuten sind oder noch keine da sind; bleibt das Design
  dauerhaft stehen, alle 15 Minuten plus zufaellig 0-90 Sekunden. Nach Fehlern 2, 5, 10, dann 15 Minuten. Das haelt
  die Regeln von Tankerkoenig ein (hoechstens alle 5 Minuten, nicht zu runden Uhrzeiten, hoechstens 1 Anfrage pro
  Minute). Die Antwort wird Tankstelle fuer Tankstelle gelesen, auch 25 km Umkreis in einer Grossstadt brauchen
  deshalb kaum Arbeitsspeicher.
- **Daten und Lizenz:** Markttransparenzstelle fuer Kraftstoffe (MTS-K) ueber Tankerkoenig, Lizenz CC BY 4.0
  (Quellenangabe steht auf dem Bildschirm).

## Flugradar (Design 17)

Zeigt echte Flugzeuge rund um den Standort (Breiten-/Laengengrad im Reiter "Wetter"; der Radius steht
direkt darunter, Standard 25 km). Norden ist oben, der Standort liegt in der Mitte.

- **Daten:** Offene ADS-B-Dienste, die der Reihe nach probiert werden: adsb.lol, airplanes.live, adsb.fi
  (nur private, nicht kommerzielle Nutzung; Quellenangabe: adsb.lol, airplanes.live, adsb.fi). Es wird kein Konto
  und kein Schluessel gebraucht. Bei Ausfall eines Dienstes springt die Uhr automatisch zum naechsten.
- **Abruf:** alle 10 Sekunden, aber nur solange das Design angezeigt wird (auch bei der automatischen Rotation).
  Zwischen zwei Abrufen werden die Positionen anhand von Kurs und Geschwindigkeit weitergerechnet, damit die Flugzeuge
  fluessig fliegen. Meldungen im Schirm: "LADE...", "KEIN WLAN", "KEINE DATEN", "KEINE FLUGZEUGE", "VERALTET".
- **Darstellung:** Pfeil = Flugzeug in Kursrichtung mit kurzer Spur; Farben: grau = am Boden, cyan unter 3000 ft,
  gruen unter 10000 ft, gelb unter 25000 ft, orange darueber. Das markierte Flugzeug (weisser Ring, Rufzeichen)
  wechselt alle fuenf Sekunden; rechts steht seine Infotafel: Rufzeichen, Typ, Hoehe (FL = Flugflaeche in 100 ft),
  Steigen/Sinken als Pfeil, Geschwindigkeit in Knoten und Entfernung in km.
- **Hinweise:** Nicht jedes Flugzeug sendet ADS-B (z. B. manche Militaermaschinen), und sehr tiefe Flugzeuge
  werden von Empfaengern in der Naehe manchmal nicht erfasst. Wichtig ist ein richtig eingetragener Standort.
  Die Daten sind eine Hobby-Anzeige und keine Flugsicherungs-Information.
