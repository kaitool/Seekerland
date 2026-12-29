# Seekerland · Verstecken in Bern

**Mac-Entwicklungsversion für zwei Personen im selben lokalen Netz**  
Stand 29. Dezember 2026 · Unreal Engine 5.9 · Region Bern–Wabern

Du bist gleichzeitig auf der Suche und auf der Flucht. Willst du für eine Fahrt deinen Standort verraten? Ein Selfie bringt dir das erste Billett. Vielleicht erkennt dein Gegenüber im Hintergrund das Münster.

## Die neue Karte prüfen

Die Karte umfasst einen 3 × 3 km grossen Ausschnitt von Bern bis Wabern. **M** öffnet die Karte. In der freien Erkundung kannst du mit **←** und **→** zwischen fünf Seiten wechseln. Nach jedem Ortswechsel schliesst sich die Karte. Die Kürzel in der folgenden Tabelle gelten bei offener Karte.

| Rundgang | Einstieg | Woran du Fehler erkennst |
| --- | --- | --- |
| Bahnhof Bern | **Shift + Alt + V** für die Neuengasse, **Alt + 0** für die Christoffelpassage | Die Kamera soll am Treppenantritt unter die Decke folgen. An den Podesten darf kein Stück Terrain in die Stufen ragen. |
| Altstadt und Matte | **Alt + 2** für die Mattentreppe, **Alt + Y** für den Tychsteg | Prüfe Auf- und Abstieg. Achte auf Stufen, an denen die Figur hängen bleibt, und auf sichtbare Spalten zum Boden. |
| Weissenbühl | **Z + 1** für den Vorplatz, **Z + 2** für das Gegenperron | Prüfe die Mauer am Hang und den Abstand der Kamera zur ersten Dachstütze. |
| Marzili | **Z + 7** für den Uferweg, **Z + 5** für den Giebel, **Z + 0** für die Maschinenhalle | Folge dem Wasser unter die Brücke. Vergleiche die Reflexe auf den Fenstern und die Flecken am Sockel bei beiden Lichtstimmungen mit **L**. |

Bei einem lokalen Update bleiben die Ordner **Content**, **Plugins** und **Saved** erhalten. Die Änderungen betreffen vier Dateien in **Source/Seekerland**, dazu **Config/DefaultEditor.ini**, **Tests/riverside_test.py** und **README.md**. Der öffentliche Quellstand enthält keine regionalen Binärdaten oder lizenzierten Modelle. Die 42 zusätzlichen Einträge in der Paketliste gegenüber `b88aa95` umfassen unter anderem Gräser, Felsstücke, Lampen, Leitungen, Glas und Oberflächen mit Gebrauchsspuren.

## Eine Partie starten

1. Öffnet auf beiden Macs denselben Build. Die bisherige App unter **Saved/StagedBuilds/Mac/Seekerland.app** enthält die jüngsten Kartenänderungen noch nicht. Sie bleibt als spielbare Reserve erhalten, bis ein frischer Build aus diesem Quellstand getestet ist. Ihr startet in der freien Erkundung, bis ihr eine LAN-Partie eröffnet oder beitretet.
2. Eine Person drückt **K** und wartet, bis das Spiel auf den zweiten Teilnehmer wartet. Die lokale IPv4-Adresse des Hosts steht in macOS unter Systemeinstellungen → Netzwerk → aktive Verbindung → Details → TCP/IP.
3. Die andere Person drückt **J**, tippt die lokale IPv4 mit Punkten ein und bestätigt mit **Eingabe**. J bricht die Eingabe ab. Verwendet die Zahlenreihe. Das Spiel nutzt den Unreal-Standardport 7777. Es gibt keine öffentliche Spielersuche. Nutzt ein vertrauenswürdiges lokales Netz.
4. Sobald beide Figuren bereit sind, beginnt die Runde mit 20 Sekunden Schutzzeit. Danach kannst du die andere Person im Sichtfeld aus höchstens 5,5 Metern mit **F** fangen. Wände blockieren den Zugriff. Ein Fang beendet das Duell. **O** verlässt die Partie.

Du hast fünf Herzen. Die Zone beginnt nach einer Minute zu schrumpfen. Alle 20 Sekunden ausserhalb der Zone kostet es dich ein Herz. Wer übrig bleibt, gewinnt. Ist nach drei Stunden niemand ausgeschieden, endet das Duell unentschieden. Wiederverbinden ist in dieser Version noch nicht möglich.

## Mit Informationen bezahlen

- **Tab** öffnet das Telefon. Mit ↑ und ↓ wählst du einen von zehn Hinweisen und mit Eingabe gibst du ihn gegen Spiel-Franken weiter. ← und → blättern durch empfangene Nachrichten. Der Host berechnet den Betrag und die Sperrzeit.
- **Selfie** bringt CHF 10, mit zehn Minuten Pause. Der Host fotografiert die Spielfigur und ihre Umgebung. Scheitert die Aufnahme, gibt es keine Gutschrift.
- **Kanton** bringt CHF 30, mit 20 Minuten Pause. Aktuell liegt die ganze Karte im Kanton Bern. Dieser Hinweis verrät daher sehr wenig.
- **Live-Ort** bringt CHF 55. Für zehn Minuten sieht die Gegenseite deine aktuelle Position auf der Karte. Die Sperrzeit ab Aktivierung beträgt 15 Minuten.
- **M** öffnet die Karte. 1 bis 9 lösen im Duell für CHF 10 eine sofortige Fahrt aus. Zwischen Fahrten liegen 75 Sekunden. Ein Ziel muss mindestens 50 Meter entfernt und innerhalb der Zone sein. Das Billett versetzt dich direkt zum Ziel. Tram und Strassenverkehr dienen der Stadtszene.
- **U** kostet CHF 25 und gibt eine grobe Himmelsrichtung und die Distanz in 25-Meter-Schritten. Die andere Person wird gewarnt. Wartezeit 60 Sekunden. Fahrten und Peilungen sind während der Schutzzeit gesperrt.

## Bern erkunden

**WASD** bewegen · **Shift + W** oder **X** sprinten · **Leertaste** springen, in der Luft nochmals drücken für den Doppelsprung · **E** hinsetzen und aufstehen · **G** ducken oder im Sprint rutschen · **C** Kamera · **M** Karte · **H** Anzeigen · **L** Abendlicht · **F9** Bildschirmfoto. Die Ortswahl ist ausserhalb der Partie kostenlos.

Drücke im Sprint kurz G, um zu rutschen. Bergab gleitest du weiter. Mit A und D lenkst du leicht nach, mit S bremst du ab. Die Leertaste beendet das Rutschen mit einem Sprung. Bei geringerem Tempo duckst du dich mit G. Mit Z gehst du langsam und siehst am Hang die kürzeren Schritte.

| Taste | Ort |
| --- | --- |
| 1 | Münstergasse |
| 2 | Münsterplattform und Kaffeestand |
| 3 | Altstadt West |
| 4 | Bundesplatz |
| 5 | Bahnhofplatz |
| 6 | Nydegg |
| 7 | Aare beim Kirchenfeld |
| 8 | Aare bei Wabern |
| 9 | Wabern |
| 0 | Aareweg West, nur in der freien Erkundung |
| N | Mosesbrunnen, nur in der freien Erkundung |
| I | Münsterplatz mit Blick auf die drei Portale, nur in der freien Erkundung |
| T | Westfassade mit Südgiebel, nur in der freien Erkundung |
| Y | Vom Brunnen zum Münster, nur in der freien Erkundung |
| F1 / F2 | Bubenbergdenkmal / Widmannbrunnen in der freien Erkundung |
| Rückschritt / Punkt / Komma | Im Stehen heranwinken, zustimmen oder ablehnen. Bewegung beendet die Geste. |
| F3 | Schanzenbrücke mit Blick auf die Welle, nur in der freien Erkundung |
| F4 | Passerelle der Welle, nur in der freien Erkundung |
| F5 | Bahnhofplatz mit Blick zum Baldachin, nur in der freien Erkundung |
| F6 | Am Aareweg oberhalb der Treppe, nur in der freien Erkundung |
| F7 | Mitten in der Aare, nur in der freien Erkundung |
| F8 | Tramhaltestelle am Bahnhof, freie Erkundung |
| B | Bahnhofhalle mit Läden und Abfahrtstafeln, freie Erkundung |
| V | Perron 1/2 auf der Seite der Welle, freie Erkundung |

## Quartiere erkunden

Öffne mit **M** die Karte und halte **Shift** für die zweite Seite. Während einer Partie stehen dort nur die vereinbarten neun Fahrtziele zur Verfügung.

| Mit gedrückter Umschalttaste | Freie Erkundung |
| --- | --- |
| 1 · 2 · 3 | Zytglogge · Kramgasse · Bärenplatz |
| 4 · 5 · 6 | Untertorbrücke · Grosse Schanze · Helvetiaplatz |
| 7 · 8 · 9 · 0 | Marzili · Mattenenge · Nydeggasse · Bärenpark |
| N · I · T · Y | Eigerplatz · Rosengarten · Dählhölzli · Eichholz |
| B · V | Monbijoubrücke · Dalmazibrücke |

Der Mac-Build [676241e](https://github.com/kaitool/Seekerland/tree/676241e72d719b45271471a61fda88db6651e028) enthält 40 Ziele. Auf der Kramgasse läuft man unter den Lauben. Am Bundesplatz stehen die 26 Wasserdüsen im Plattenraster. In der Matte führen Treppen zur Aare. Beim Wechsel in den Abend mit **L** lassen sich die Wandleuchten und die Fensterwirkung vergleichen.

### Weitere Arbeiten im Quellcode

Die zusätzlichen Ziele erfordern einen neuen Build. **Shift + F1** zeigt die Freitreppe des Rathauses mit dem Vennerbrunnen. **Shift + F2** führt zum Casinoplatz mit den drei Durchgängen und dem zurückgesetzten Obergeschoss. **Shift + F3** führt zur Haltestelle Hasler. Die Linie 3 pendelt im Modell zwischen Kocherpark und Eigerplatz auf einem Gleis mit Zwischenhalt. Die zweite Schiene dient der Darstellung. Der Verlauf und die Zeiten sind angenähert.

Für die Ausarbeitung dienten die [Südfassade des Rathauses](https://www.sta.be.ch/de/start/themen/rathaus.html), die [Aussenansicht des Casinos](https://www.casinobern.ch/assets/lbwp-cdn/casinobern/files/1573555698/190920_casino_doku_354-haus-aussen.jpg) und die Strassenansichten von [Rathausplatz](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.9483611,7.4522987&heading=20.2&pitch=11&fov=96) und [Hasler](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.9439906,7.4322263&heading=144&pitch=1&fov=90) als Sichtreferenzen. Die Gebäudedaten bestimmen die Lage. Details wie Uhr, Brunnen und Geländer sind nach Sicht modelliert.

**Weitere Ziele in der freien Erkundung**

Öffne die Karte mit **M**. Halte **Shift** für die zweite oder **Alt** (am Mac **⌥**) für die dritte Seite. **Shift + Alt** zeigt die vierte Seite, **Z** die fünfte. Alternativ blätterst du mit den Pfeiltasten links und rechts und wählst das Ziel mit der eingeblendeten Taste. Bei geöffneter Karte stehen in der freien Erkundung 106 Ziele zur Wahl. **R** richtet die Kamera wieder in Blickrichtung der Figur aus. Im Mehrspielermodus gelten weiterhin die neun ursprünglichen Fahrziele.

| Taste bei offener Karte | Ort | Worauf du beim Rundgang achten kannst |
| --- | --- | --- |
| Shift + F4 | Gerechtigkeitsgasse | Durchgang unter den Lauben und Blick auf die Waage am Brunnen |
| Shift + F5 | Kleine Schanze | Musikpavillon, Sitzbank auf der Bühne und Gartencafé |
| Shift + F6 | Marzilibad | Bahnmarkierungen im 50-Meter-Becken, Sprungturm und Garderobenzeile |
| Shift + F7 | Mühlenplatz | Beide Brunnentröge und Abdeckung des Mattebachs |
| Shift + F8 | Bärengraben | Rundgang auf der gekrümmten Mauer am alten Graben |
| Alt + 1 | Inselplatz | Haltestelle der Linie 12, Veloführung und gedeckter Gehweg vor sitem-insel |
| Alt + 2 | Mattentreppe | Von der Münsterplattform über vier Podeste hinunter zur Badgasse |
| Alt + 3 | Kornhausplatz | Bogenreihe, Mittelteil, Kindlifresserbrunnen und Schienen zum Casinoplatz |
| Alt + 4 | Eigerplatz Süd | Die Ladenzeile und der Rücksprung unter den zwölf Bürogeschossen |
| Alt + 5 | Schwarzenburgstrasse | Steigung und Quergefälle bis zur Weissensteinstrasse |
| Alt + 6 | Laupenstrasse | Rundung des SUVA-Hauses, Mittelportal der Nummer 7 und Blick zum Hirschengraben |
| Alt + 7 | Passage 49/50 | Von der Welle über die gedeckte Brücke zu den beiden Abgängen |
| Alt + 8 | Schwellenmätteli | Von der Restaurantterrasse zum Wehr und zur Kiesinsel schauen |
| Alt + 9 | Waisenhausplatz | Fassadenachsen des früheren Waisenhauses, Sommermöblierung und Holländerturm |
| Alt + 0 | Christoffelpassage | Zwei Treppenläufe von der Halle Richtung Baldachin |
| Alt + N | Einsteinhaus | Nummer 49 mit grossem Bogen, Geländer und Kellerzugang |
| Alt + I | Simsonbrunnen | Löwenfigur und Blick entlang der Lauben |
| Alt + T | Kreuzgassbrunnen | Geripptes Ovalbecken und Girlanden |
| Alt + Y | Tychsteg | Vom Holzsteg über den Kanal ins Mattequartier |
| Alt + B | Erlacherhof | Vom Tor an der Junkerngasse in den Ehrenhof |
| Alt + V | Bärenplatz Ost | Unter dem Haus zur Rückseite am Käfiggässchen |
| Alt + F1 | Thunplatz | Wasserschloss mit halbrundem Becken und Kaskade |
| Alt + F2 | Depot Eigerplatz | Torreihe, Schienenfächer und Vorhof-Garage |
| Alt + F3 | Obergericht | Über die breite Treppe zu den vier Säulen |
| Alt + F4 | Le Pavillon | Gartenseite mit Vordach und Lukarnen |
| Alt + F5 | Schauplatzgasse | Eingangsfront des Bristol mit zwei Säulen und drei Balkonen |
| Alt + F6 | Altes Tramdepot | Vom Vorplatz über die Freitreppe zum Eingang und rechts zur Aareterrasse |
| Alt + F7 | Hotel City | Schräge Ecke, Lochsteinfelder, Dachfenster und Zebrastreifen |
| Alt + F8 | Marzilibahn | Von der Hangseite zur Ausweiche mit beiden Wagen |

**Stadtspaziergänge auf Seite 4**

Halte in der offenen Karte **Shift + Alt** und drücke die angegebene Taste. Im Spiel steht dafür **S+A**. Die Ankunft berücksichtigt jetzt die Höhe und die Neigung des Bodens sowie die tatsächliche Grösse der Spielfigur. Der Blickwinkel ist für jedes Ziel separat gesetzt.

| Taste | Ziel | Worauf du achten kannst |
| --- | --- | --- |
| 1 | Stadttheater | Drei Portalnischen, Balkone, sechs Kugelleuchten und die Stufen zum Kornhausplatz |
| 2 | Kornhausbrücke | Übergang von 3,40 auf 2,80 m Achsabstand, Fachwerk, Querdrähte, Hängelampen und Obelisken |
| 3 | Museum für Kommunikation | Vom Hof am Lautsprecherturm vorbei zum blauen Vordach mit Auslage |
| 4 | Naturhistorisches Museum | Zebrastreifen und geteilte Freitreppe unter dem vorspringenden Vortragssaal |
| 5 | Wöschhüsi | Auskragendes Dach mit sichtbarer Untersicht, Rautenschmuck und kleiner Kanal |
| 6 | Felsenburg | Vom Klösterlistutz zur Turmseite mit sechs ovalen Blenden |
| 7 | Nationalbank | Gittertor, zwei Laternen, vier Säulen, Rundgiebel und Dachauge |
| 8 | Kantonalbank | Fünf hohe Rundbogenfenster, zurückgesetzte Flügel und drei Fahnenmasten |
| 9 | WKS | Storen und Glasbänder an der Schwarztorstrasse |
| 0 | Hochschule 6 | Blick vom Vorplatz auf die gegliederte Front |
| N | Blumenmarkt | Bepflanzte Tische am Bärenplatz |
| I | Talstation | Uhr und Plakate an der Marzilibahn |
| T | Bollwerk | Vom roten Velostreifen zum gestreiften Sonnenschutz an der Ecke |
| Y | Bauschacht | Zum Sichtfenster auf der Grossen Schanze |
| B | Altenberg | Blick von der Untertorbrücke zu den Lukarnen auf der anderen Flussseite |
| V | Neuengasse | Zwischen den beiden Rolltreppen hinunter zur Bahnhofshalle |
| F1 | Unterführung | Vom unteren Gang über die 24 Stufen zum Bollwerk |
| F2 | Schönausteg | Von der östlichen Rampe über den Holzbelag ans andere Aareufer |
| F3 | Aarbergergasse | Rundbogenfenster der Hauptpost und die zwei Balkone gegenüber |
| F4 | Schönauufer | Vom Pumpwerk zurück zum Schönausteg |
| F5 | Passerelle | Rechts am Lift vorbei, oben über das Bollwerk zur Bahnhofsterrasse |
| F6 | Pumpwerk | Zwei Wasserstrahlen an der gebogenen Bruchsteinmauer |
| F7 | UniS | Velos, rote Stele, auskragendes Vordach und offene Fensterflügel |
| F8 | Alpines Museum | Vom Café am Helvetiaplatz rechts um die Ecke zur Schulwarte |

**Vom Bahnhof Weissenbühl ans Wasser**

Drücke **M** und dann **←**, um direkt zur letzten Seite zu springen. Die Ziffern gelten auf dieser Seite auch ohne gehaltenes Z.

| Taste | Ort | Rundgang |
| --- | --- | --- |
| 1 | Weissenbühl | Vom Vorplatz zum hölzernen Giebel mit Uhr und drei Stufen |
| 2 | Perron 2 | Unter dem Dach entlang der Stützen über die Gleise zum Hausperron schauen |
| 3 | Bahnhofinsel | Von der Einfahrt zur niedrigen Steinmauer und zur Haltestelle der Linie 28 |
| 4 | Südbahnhofstrasse | Über den gelben Fussgängerstreifen und Richtung Wendeschlaufe |
| 5 | Dampfzentrale | Südgiebel mit sechs Rundbögen, Storen und ausgefahrener Markise |
| 6 | Haupteingang | Zum Schriftzug über dem Westportal und zur Foyerseite |
| 7 | Marziliufer | Auf dem Uferweg an der Halle vorbei unter die Monbijoubrücke |
| 8 | Kiesufer | Am Eichholz vom Wasser auf den flachen Randstreifen steigen |
| 9 | Schulwarte | Über die Stufen zu den Fenstern und den Fahnen |
| 0 | Maschinenhalle | Vom Fluss zu den hohen, unterteilten Hallenfenstern schauen |

**Grenzen des Modells**

An der [UniS](https://bern.wordcamp.org/2017/location/) zeigen die Bilder von der [Schanzeneckstrasse](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.9503844,7.4358473&heading=214&pitch=11&fov=90) und der [Blick entlang der Velos](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.9503844,7.4358473&heading=232&pitch=0&fov=54) das Vorbild für die Fensterreihen, die Leuchten und die Stele. Die Räder der zwölf Velos folgen dem Gefälle. Die fünf Stufen laufen teilweise im ansteigenden Vorplatz aus. Die Tür bleibt geschlossen.

Die [Südseite des Alpinen Museums](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.9438769,7.4484443&heading=349&pitch=8&fov=90) entspricht einer Ansicht von 2021. Der Ausstellungstext ist frei gestaltet. Die [Schulwarte](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.9442086,7.4489151&heading=259.5&pitch=10&fov=90) hat einen separaten Treppenantritt zur Strassenseite. Bei den Putzmaterialien steuert der Rotkanal die Stärke der Verschmutzung. Sie klingt über den ersten 1,28 m über dem Sockel aus. Helligkeit und Farbwirkung müssen noch im gerenderten Bild geprüft werden.

Vom Schönausteg führt ein rund 548 m langer Weg zum bestehenden Abschnitt am [Eichholz](https://www.koeniz.ch/public/upload/assets/19967/221026_koeniz_innerorts_oktober_2022.pdf?fp=1#page=5). Verlauf und [Kieszugang](https://www.digezz.ch/projekte/bern-fuer-anfaenger/orte/bilder/eichholz01.jpg) sind auf die lokale Topografie zugeschnitten. Auf den steilen Teilstücken ist das Profil mit 1,5 % Quergefälle zum Fluss hin modelliert. Knicke im Terrain nahe der Wasserlinie bleiben erhalten. Die Kamera berücksichtigt beim Verlassen der Aare auch die Wasserhöhe unter dem Objektiv.

**Bern Weissenbühl**

Das [Aufnahmegebäude](https://bauinventar.bern.ch/pdfs/suedbahnhofstrasse_14_14a.pdf) an der Südbahnhofstrasse steht zwischen dem Vorplatz und dem Hausperron. Der [Holzgiebel](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.9358235,7.4303056&heading=246&pitch=7&fov=90), die [historische Strassenansicht](https://commons.wikimedia.org/wiki/File:SBB_Historic_-_F_122_00095_003_-_Bern_Weissenbuehl_GBS_BLS_Stationsgebaeude_Strassenseite.jpg) und das [Foto vom Gegenperron](https://stellwerke.info/stw/img/ch-BNWE/27649/2ea15a109fbdbc4cd2954c0b2af940af.jpg) liefern die Fassadenvorlagen. Die Uhr steht still. Träger und Leitungen unter den Dächern sind vereinfacht.

Die [BLS](https://www.bls.ch/-/media/bls/pdf/uebrige-pdfs/trassen-netzzugang/infrastruktur-trassen-betriebspunkte.pdf?la=de&vs=1) führt zwei Perrons mit 234 und 220 m Länge. Aktuell sind davon jeweils 74 m mit 55 cm Kantenhöhe über der Schienenoberkante und beidseitig vier Metern Auslauf modelliert. Der Gleismittenabstand von 4,40 m ist aus den Dachkanten abgeleitet. Die Spurweite beträgt 1435 mm. Die rotweissen Abschrankungen markieren die provisorischen Enden. Hier fährt noch kein Zug.

An der [Südbahnhofstrasse](https://bkm-bauinv.bern.ch/gruppen/weissenbuehl.pdf) schliesst die Wendeschlaufe der [Linie 28 nach Wankdorf](https://www.bernmobil.ch/de/fahrplan-netz/fahrplan-nach-linien/linie-28) an. Der Inselrand folgt dem geneigten Vorplatz. Die [Ansicht der Grüninsel](https://commons.wikimedia.org/wiki/File:Kalksteinskulptur_Fr%C3%BChling_(Walter_Schnegg_1951)_01.jpg) zeigt die Bruchsteinmauer und die farbigen Behälter rechts vom Eingang. Die Skulptur ist nur im Umriss angedeutet. Die Lage der Haltestellentafel ist geschätzt. Busverkehr und Schleppkurven sind hier noch offen.

**Dampfzentrale und Marziliufer**

Am [Südgiebel](https://www.yonder.fr/sites/default/files/styles/lg-insert/public/contenu/destinations/Dampfzentrale%20Bern_Foto_Sabine%20Burger.jpg?itok=K25OEol7) sitzen die Fenster paarweise zwischen den Zierbändern. [Der Schriftzug](https://assets01.sdd1.ch/assets/lbwp-cdn/baerner-meitschi/files/1686569621/dampfzentrale_070623_anninamilena01-768x512.jpg) steht auf der kurzen Westseite. Die hohen Sprossenfenster zur Aare folgen der [Ansicht der Stadt Bern](https://www.bern.ch/themen/planen-und-bauen/stadtentwicklung/stadtentwicklungsprojekte/gaswerkareal/gaswerkareal/20200805-08.jpg/%40%40images/1fe80a99-d354-4369-a295-8a310c2d2ae2.jpeg). Für diese Fenster ist das dunkle, undurchsichtige Glas aus City Sample Buildings vorgesehen. Foyer und Halle sind noch geschlossen. Der rund 400 m lange [Weg entlang der Aare](https://www.bern.ch/mediencenter/medienmitteilungen/aktuell_ptk/marzili-gaswerkareal-ende-der-bauarbeiten-entlang-der-aare) ist dem lokalen Gelände angepasst. Die genaue Uferlinie nach dem Umbau bleibt zu prüfen.

**Neuengasse und Bollwerk**

Die [Neuengasse-Unterführung im SBB-Plan](https://cdnsource.sbb.ch/content/dam/infrastruktur/trafimage/bahnhofplaene/plan-bern-a4.pdf.sbbdownload.pdf) und die [Aussenansicht](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.9492355,7.4407032&heading=137&pitch=-10&fov=95) geben die Verbindung vor. Der Weg im Spiel verläuft gerade. Die Breite von 6,20 m, die Stufenzahl, das Lichtband und die Ladenaufteilung sind Modellannahmen. Die Rolltreppen stehen still. Beim Abstieg verkürzt sich der Kameraabstand, eine nähere Zoomstufe bleibt erhalten. Am [Bollwerk 15](https://bauinventar.bern.ch/pdfs/bollwerk_15_neuengasse_46.pdf) erkennt man die [Markisen](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.9492355,7.4407032&heading=25&pitch=9&fov=90).

Weiter nördlich überspannt die [Passerelle](https://www.bern.ch/mediencenter/medienmitteilungen/aktuell_ptk/2007-01-passerelle) das [Bollwerk](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.9497023,7.4405925&heading=5&pitch=2&fov=66). Der Gehweg schliesst mit weniger als 3 cm Höhenunterschied an die vorhandene Terrasse an. Die beiden Treppenläufe mit je 21 Steigungen sind an die offene Fläche neben der [Ecke Aarbergergasse](https://bauinventar.bern.ch/pdfs/aarbergergasse_63.pdf) angepasst. Der Glaslift bleibt geschlossen. Für das Geschäftshaus gibt es eine [zweite Ansicht](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.9497023,7.4405925&heading=53&pitch=13&fov=90).

Beim [Installationsplatz Grosse Schanze](https://zukunftbahnhofbern.ch/news/erweiterter-installationsplatz-grosse-schanze) schliesst eine Absperrung die Vertiefung im Geländemodell ein. Das Sichtfenster und die Einteilung der Bauwand sind frei gestaltet. Beim [Schulhaus Morillon](https://www.competitionline.com/de/news/ergebnisse/schulraumerweiterung-wabern-morillon-ch-456827/prizegroup/3-rang-3-preis-168168.html) wurden zwei einzelne Geländesenken geglättet. Am [Altenberg](https://bkm-bauinv.bern.ch/gruppen/altenberg-kloesterli.pdf) folgen die Fenster den vermessenen Häuserkanten.

Der [Schönausteg](https://www.bs-ing.ch/news/artikel/gesamtsanierung-schoenausteg) verbindet beide Wege am Fluss. Die [Aufnahmen der Sanierung](https://www.bern.ch/mediencenter/medienmitteilungen/aktuell_ptk/der-schoenausteg-kehrt-heim) zeigen die beiden Portalrahmen. Am Pumpwerk ist der [Brunnen mit Fisch und Frosch](https://commons.wikimedia.org/wiki/File:Pumpwerk_Sch%C3%B6nau-Brunnen_04.jpg) als vereinfachtes Steinbecken mit Metallfiguren und statischen Wasserstrahlen nachgebaut.

Der [städtische Sanierungsplan](https://stadtrat.bern.ch/de/dokumente/d0405465b5b84861ad463ae4f61534e3-332) und der [Gleisplan](https://stadtrat.bern.ch/de/dokumente/cddfb12e2d6645eface287f65523a977-332) liefern die Abstände der Pfeiler und die Breite der Kornhausbrücke. Der erste Abschnitt ab dem [Stadttheater](https://www.bgbern.ch/medienmitteilungen/detail/burgergemeinde-unterstuetzt-sanierung-des-stadttheaters) misst im Spiel 194 m. Die begehbare Strecke endet nach 192 m an einer markierten Spielgrenze. Für die Nordseite fehlen Geländedaten. Die Gleise auf der Brücke sind statisch. Das Fachwerk und die [Leuchten](https://www.bahnbilder.de/bild/schweiz~strassenbahn~strassenbahn-bern-bernmobil/915217/auf-ihrem-weg-nach-wankdorf-ueberquert.html) folgen den Fotos in vereinfachter Form.

Am Bundesplatz stammen die Fensterfolgen aus den Panoramen zur [Nationalbank](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.9469913,7.444446&heading=74&pitch=17&fov=57) und zur [Kantonalbank](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.9469913,7.444446&heading=282&pitch=8&fov=31). An den Positionen der acht Skulpturen sitzen vorerst Steinreliefs. Bei den beiden Banken, am Theater und bei den Museen sind die Aussentreppen und Vorplätze begehbar. Die Türen bleiben geschlossen.

Die Bebauung entlang der Bernastrasse und beim Museumshof folgt den lokalen Gebäudekanten. Die Bilder vom [Naturhistorischen Museum](https://www.nmbe.ch/de/museum/ueber-uns), vom [Museum für Kommunikation](https://www.mfk.ch/medien/medienbilder-27112024), vom [Wöschhüsi](https://www.mattegucker.ch/images/stories/woesch01.jpg) und von der [Felsenburg](https://www.bgbern.ch/news/detail/felsenburg-mit-neuer-alter-farbe) zeigen die Vorlagen für die Details. Weitere Ansichten zeigen die [Talstation](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.94512988,7.44316367&heading=319&pitch=7&fov=90) und das [Haus 59](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.94459383,7.43030642&heading=191&pitch=14&fov=90).

Die Geometrietests vergleichen die Wasseroberfläche bei Kirchenfeld, Nydegg und Dalmazi mit dem Flussbett. Die Brücke hat einen eigenen Test für den Übergang beim Stadttheater, die Durchfahrtshöhe über der Schüttestrasse und die Fundamente. Die Materialgruppen von Bahnhof und Ufer werden für die Sichtweitenberechnung teilweise getrennt. Die Konsolenzeile `SL_BANDS` protokolliert die Aufteilung. Die Wirkung auf die Bildrate erfordert eine Messung im Spiel.

**Vom Eigerplatz zum Kocherpark**

Beim [Depot](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.9419465,7.430614&heading=237&pitch=1&fov=90) orientieren sich die Tore am [Foto von Bernmobil](https://www.bernmobil.ch/sites/default/files/2023-10/Depot-Eigerplatz_01.jpg). Die Verzweigung der Gleise ist angenähert. Folge der Zieglerstrasse am [Hotel City](https://www.hrs.ch/de/projekte/hotel-astoria) vorbei zur [Schwarztorstrasse](https://www.bern.ch/mediencenter/medienmitteilungen/aktuell_ptk/velo-gegenverkehr-auf-der-schwarztorstrasse). Beim [früheren Radio-Schweiz-Hochhaus](https://bauinventar.bern.ch/pdfs/schwarztorstrasse_61_zieglerst.pdf) und [Haus 59](https://www.eak.admin.ch/de/kontakt) unterscheiden sich die Fensterteilungen und die Stellung der Storen. Die Belpstrasse und die Brunnmattstrasse schliessen den Abschnitt an die Effingerstrasse an.

**Entlang der Aare**

Die [Marzilibahn](https://www.marzilibahn.ch/assets/files/marzilibahn.ch-Technische_Daten.pdf) hat 80 cm Spurweite. Die beiden [Wagen](https://www.marzilibahn.ch/transforms/slideshow/_2400xAUTO_crop_center-center_none/marzilibahn-bild-1.jpg) stehen an der Ausweiche. Die Portale geben die Achse vor. Schienenhöhe, Pfeiler und Stationsfassaden sind angenähert. Die beiden Wege unter der Brücke bleiben offen.

Beim [Alten Tramdepot](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.9478348,7.4596651&heading=195&pitch=7&fov=90) führt der Weg über acht Stufen am Fachwerk entlang. Hinter dem Eingangsvorbau endet der Innenraum. Die [Aareterrasse](https://gourmetmedia.ch/fileadmin/_processed_/2/b/csm_165088_33ea56c0ec.jpeg) mit sieben Tischen folgt dem Hang. Die genaue Kurve und Möblierung sind gestalterische Ergänzungen.

**Kleine Details auf dem Weg**

Am Rand der Grossen Schanze steht das [ehemalige SBB-Verwaltungsgebäude](https://www.unibe.ch/unibe/portal/content/e809/e946/e1376738/e1379322/e1379501/e1379514/section1379517/files1379518/Factsheet_Hochschulstrasse_def_ger.pdf) mit einer sechsstufigen Freitreppe und roten Fensterrahmen. Die Portalproportionen am [Obergericht](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.9491343,7.4360461&heading=343&pitch=16&fov=90) sind geschätzt.

Die [Schauplatzgasse](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.947384,7.442486&heading=5&pitch=12&fov=90) verbindet Bahnhof und Bundesplatz. Die Aufnahme von 2013 dient als Vorbild für die Balkone am Bristol. Am [Bärenplatz](https://www.baerner-meitschi.ch/blumenlaeden-bern/) stehen zwei blaue Marktzelte mit Schnittblumen. Die genaue Position des temporären Stands ist geschätzt. Am [Thunplatz](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.9403899,7.4586528&heading=330&pitch=1&fov=51) bleibt das vermessene Dach erhalten. Darunter stehen eine Bank und eine Glaswand, seitlich ein Billettautomat. Auf der anderen Strassenseite liegt die [Villa Le Pavillon](https://commons.wikimedia.org/wiki/File:Villa_Le_Pavillon,_Bern.jpg).

**Was du auf diesen Wegen siehst**

Zwischen Zytglogge und Gerechtigkeitsgasse stehen 117 einzeln eingepasste Laubenfassaden. Die Abfolge von 260 Öffnungen, die Kellerklappen, Storen und Läden orientieren sich an der [Kramgasse](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.947979,7.4512887&heading=274&pitch=7&fov=90) und am [Einsteinhaus](https://www.einstein-bern.ch/de/das-einstein-haus/). Die Brunnen stehen an den Inventarpunkten für [Simson](https://api3.geo.admin.ch/rest/services/kgs/MapServer/ch.babs.kulturgueter/652/extendedHtmlPopup) und [Kreuzgasse](https://api3.geo.admin.ch/rest/services/kgs/MapServer/ch.babs.kulturgueter/633/extendedHtmlPopup). Figuren und Fassadenschmuck sind vereinfacht. Die Fenster werden bei Dämmerung in Gruppen heller. Verschmutzte Scheiben und Kratzer sind lokal begrenzt.

Am [Käfigturm](https://www.bvd.be.ch/content/dam/bvd/dokumente/de/agg/3_bauprojekte/abgeschlossene-bauprojekte/verwaltung/1977_bern_kaefigturm_zwischenbericht-2.pdf#page=30) trennen sich die Gleise. Der südliche Bogen und der Durchgang bei der Zytglogge haben eigene Gewölbe. Die Uhren zeigen eine feste Zeit. Der Durchgang beim [Bärenplatz 7/9](https://bauinventar.bern.ch/pdfs/baerenplatz_7_kaefiggaesschen_.pdf) ist im Spiel offen. Die öffentliche Durchquerung vor Ort ist unbestätigt. Das Gittertor des [Erlacherhofs](https://www.bern.ch/zu-gast-in-bern/bern-stellt-sich-vor/erlacherhof) öffnet den Blick in den Hof.

Im Norden liegen der [Waisenhausplatz](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.950025,7.44452&heading=16&pitch=7&fov=93) mit [Sommermöblierung](https://www.bern.ch/themen/stadt-recht-und-politik/mitreden-und-mitgestalten/kora-bern/kora-projekte/waisenhausplatz) und die Hodlerstrasse. Im Südosten verlängert sich die Thunstrasse um rund 443 m zum [Wasserschloss](https://api3.geo.admin.ch/rest/services/kgs/MapServer/ch.babs.kulturgueter/656/extendedHtmlPopup). Die Gleiskurve ist angenähert. An der Matte führt der [Tychsteg](https://www.bern.ch/mediencenter/medienmitteilungen/aktuell_ptk/wasserbauplan-geht-in-die-oeffentliche-mitwirkung/listingblock.2014-12-11.7072801521/wegleitung-mitwirkung-hochwasserschutz.pdf/at_download/file#page=10) über den Kanal.

Vom Bahnhof führt eine vereinfachte [Christoffelpassage](https://www.kultur.bkd.be.ch/de/start/themen/archaeologie/archaeologie-im-kanton-bern/archaeologische-ausflugsziele/bern--christoffelpassage.html) nach Süden. Die [SBB-Wegbeschreibung](https://www.sbb.ch/de/reiseinformationen/bahnhoefe/bahnhof-finden/bahnhof-bern/bahnhofsbeschrieb.html), der [Kantenplan](https://www.bernmobil.ch/sites/default/files/2026-12/Kantenplan%20Bern%20Bahnhof%20FPW%202026%202027.pdf) und die [Tragwerkspläne](https://www.nextroom.at/data/media/med_binary/original/1265021025.pdf#page=4) dienen als Orientierung. Unter dem Baldachin gibt es vier Haltekanten mit festen Richtungsanzeigen. An der [Welle](https://www.holzbaukultur.ch/de/bauten/welle-von-bern-bern.php) schliessen die beiden Brückenköpfe an das Gelände an. Die Beschriftung von [Welle 7](https://www.evoline.com/en/company/welle7) liegt an der Westseite. Die Unterführung Mitte ist nicht begehbar.

**Rundgänge im neuen Quellstand**

Die fünf Perrons zwischen der Welle und dem östlichen Bahnhof sind durchgehend modelliert. Die Schienen folgen einer gemeinsamen Achse mit 1,435 m zwischen den inneren Fahrkanten. Bei Gleis 49/50 sind die Abgänge angenähert, der Lift und die Weichen fehlen. Die Anzeigetafel benutzt eine simulierte Uhr. Der [Bahnhofplan der SBB](https://cdnsource.sbb.ch/content/dam/infrastruktur/trafimage/bahnhofplaene/plan-bern-a4.pdf.sbbdownload.pdf) und die [Beschreibung des Zugangs zu Gleis 49/50](https://zukunftbahnhofbern.ch/news/gleis-49-50-die-brennendsten-fragen-und-antworten) dienen zur Orientierung.

Die [Ansicht an der Laupenstrasse 7](https://www.google.com/maps/@?api=1&map_action=pano&viewpoint=46.9472667,7.4366598&heading=194&pitch=26&fov=93) und das [Bauinventar](https://bauinventar.bern.ch/pdfs/laupenstrasse_7.pdf) zeigen die sieben Lukarnen. Die Schaufenster bleiben geschlossen. Beim [Schwellenmätteli](https://www.schwellenmaetteli.ch/restaurant-terrasse/) folgen Wasserfläche und Schwimmhöhe demselben Längsprofil. Die vier Gruppen der [Mattenschwelle](https://www.bs-ing.ch/projekte/projekt-3125) sind feststehend. Weitere Details liegen am Nydegghof sowie am Löschbrunnen in der Münstergasse.

Am Helvetiaplatz führen Treppen zum gerundeten Vorbau der Kunsthalle. Gegenüber hat das Historische Museum eine eigene Fensterreihe und ein vereinfachtes Mosaik. Die Fensterteilung, Dachaufbauten und Gebrauchsspuren sind gestalterische Ergänzungen. Das Marzilibad zeigt einen Sommerbetrieb. Die dargestellten Schienen sind nicht alle befahren. Die Karte bildet einen Ausschnitt von rund 3 × 3 km ab.

Als Vorlagen dienten die [Pläne zum Inselplatz](https://www.bern.ch/politik-und-verwaltung/stadtverwaltung/tvs/tiefbau/projekte/abgeschlossene-projekte/optimierung-inselplatz-fuer-oev-und-veloverkehr), die [Fassaden von sitem-insel](https://buero-b.ch/projekt/sitem-insel/), die [Kunsthalle](https://www.mqb.ch/de/institutionen/kunsthalle-bern), das [Hochhaus am Eigerplatz](https://www.emchberger.ch/de/referenz/hochhaus-eigerplatz), die [Kleine Schanze](https://www.openhouse-bern.org/programm/kleine-schanze), der [Situationsplan Marzili](https://www.bern.ch/politik-und-verwaltung/stadtverwaltung/prd/hochbau-stadt-bern/bauprojekte/gesamtsanierung-und-erneuerung-freibad-marzili/projektbeschrieb/beilagen/Situationsplan.jpg/download), die [Beschreibung der Matte](https://www.bern.ch/politik-und-verwaltung/stadtverwaltung/tvs/tiefbau/gestaltung_nutzung/platzgeschichten/matte) und die [Mattentreppe](https://commons.wikimedia.org/wiki/File:Mattetreppe.jpg). Die Höhenprüfungen verwenden die lokalen Dreiecke des Geländes. Die Fab-Pakete bleiben im lokalen Unreal-Projekt.

Mit `python3 -B Tests/riverside_test.py` werden bei vorhandener lokaler `region.bin` unter anderem 27’086 Höhenproben über 47 Streckenzüge mit insgesamt 12,04 km Länge, die Antritte beider Rathaustreppen und das Höhenprofil des Trams geprüft. Die Entwicklungsversion misst 240 aufeinanderfolgende Bilder bei aktivem Fenster. Nach grösseren Ortswechseln beginnt eine neue Messung. Die Felder `peak_x`, `peak_y` und `peak_z` geben die Position der Spielfigur beim langsamsten Einzelbild an. Im Log stehen dafür `SL_BERN_TIMING` und bei mehr als vier Millisekunden pro nachgeladener Zelle `SL_CELL`.

## Vom Bubenbergdenkmal zum Widmannbrunnen

Starte in der freien Erkundung mit **F1**. Geh am Sockel vorbei und folge dem Mittelweg zwischen den beiden Baumreihen. Vier Passanten gehen hier in beide Richtungen. **E** setzt dich auf eine der acht seitlichen Bänke und lässt dich wieder aufstehen. Mit **F2** siehst du den Pavillon am anderen Ende der Allee. Die Tasten ändern die neun Reiseziele im Duell nicht.

Die beiden Denkmäler sind von Hand modelliert. Die 25 Baumstandorte sind eine Schätzung aus den Oberflächenhöhen. Die Spitzahorne stehen hier für die Kastanien. Die Tramkurve ist zwischen Haltepunkten interpoliert. Das Café, die Standorte der parkierten Autos und die Laternen sind gestalterische Ergänzungen. Die abgestellten Fahrzeuge am Platz bleiben stehen. Auf der Schanzenbrücke fahren zwei Autos und zwei Velos.

Für den Bau werden die lokal lizenzierten Inhalte aus City Sample Buildings, FreeStoneWall01A, Advanced Glass Pack, RestaurantScene, Deko Matrix, Executive Office Furniture Starter, Vehicle Variety Pack, European Beech, European Hornbeam, Game Animation Sample und MetaHuman Crowd benötigt. Die Projektkonfiguration nennt die verwendeten Pakete. Die kommerziellen Quelldateien liegen ausserhalb des Git-Repositorys. Die neue Passerellenrampe überbrückt die Senke am Nordende. Am Trottoir der Schanzenstrasse ist die Grube im Höhenmodell geschlossen.

## Vom Bahnhofplatz zur Welle

Mit **5** blickst du zum Bahnhofseingang, mit **F5** zum Glasdach und mit **F8** zum Tramhalt. Das siebenteilige Tram pendelt auf rund 282 Metern zwischen Bahnhofplatz und Hirschengraben. Warte am Halt, wenn das Tram gerade unterwegs ist. In der freien Erkundung bremst es bei Hindernissen auf dem Gleis. Im Netz folgen Tram und Strassenverkehr der Serverzeit und blockieren den Weg nicht. Mitfahren ist noch nicht möglich.

Vom Platz gelangst du durch die Glastüren ins Erdgeschoss. Auf beiden Seiten des mittleren Podests führen je eine feste Treppe und zwei nachgebildete Rolltreppen in die tiefere Halle. Die Rolltreppen stehen still. Dreh dich unten um, um die Kaffeebar unter dem Podest zu sehen. **B** bringt dich direkt in die Halle. Folge der blauen Tafel und gehe rechts am ovalen Informationsschalter vorbei die hintere Treppe hinauf. Die Seitengalerien sind auf dieser Höhe verbunden. Im Ostflügel führt eine weitere Treppe ins Obergeschoss.

**Zur Hauptunterführung** gehst du von **B** aus vor dem blauen Treffpunkt nach rechts. Bleib unten und geh zwischen den Läden und den Rolltreppen hindurch. Hinter den Treppen biegst du links zur blauen Gleistafel ab. Von dort führt die Unterführung unter sechs Perronbänder. Links zweigen die Aufgänge zu den Gleispaaren 1/2, 3/4, 5/6, 7/8, 9/10 und 12/13 ab. Im Spiel ist der Gang 147 Meter lang. Die Treppen folgen schräg den Höhen im Geländemodell. Lage und Gestaltung sind rekonstruiert. Am letzten Aufgang endet der Gang.

Hinter den Läden führt die südliche Verbindung zum Perron 1/2. **V** bringt dich direkt dorthin. Treppen verbinden die Perrons mit der Welle. **F4** führt auf die Passerelle und **F3** aufs Trottoir der Schanzenbrücke. Die Lenker und Velofahrer bewegen sich mit ihren Fahrzeugen. Die neun Reiseziele im Duell bleiben unverändert.

Grundlage sind der [SBB-Bahnhofplan](https://cdnsource.sbb.ch/content/dam/infrastruktur/trafimage/bahnhofplaene/plan-bern-a4.pdf.sbbdownload.pdf), der [Bahnhofsbeschrieb](https://www.sbb.ch/de/reiseinformationen/bahnhoefe/bahnhof-finden/bahnhof-bern/bahnhofsbeschrieb.html) und die [Fassadenfotos von Atelier 5](https://atelier5.ch/arbeiten/2005-bahnhof-bern). Die Verglasung, die Verteilung der Treppen und der Treffpunkt orientieren sich am Vorbild. Geschosshöhen, Ladengrössen, die südliche Verbindung und die Anzeigen sind angenähert. An den sechs östlichen Treppenaustritten liegen gekrümmte Perronabschnitte mit Gleisen, Schwellen, Fahrdrähten, Lichtbändern, Stützen und Gleisnummern. Die Geländeausschnitte und die Mittellinien der Treppen haben gemeinsame Anschlusspunkte. Die Gleislage ist aus den Perronkanten angenähert. Bei Gleis 9 weicht das äussere Ende für den Gleisabstand von den Stützpunkten ab. Fünf Perrons verbinden die Ostseite mit der Welle. Sechs Fussgänger bewegen sich in der Unterführung, zwei auf der Welle. Zur Neuengasse, zur Christoffelpassage und zu Gleis 49/50 gibt es vereinfachte Zugänge. Die RBS-Ebene, betriebsfähige Lifte und der Zugverkehr fehlen.

Als visuelle Referenz für Taxistand, PostParc, Velos und Fussgängerstreifen dienten Strassenansichten von Juni und Juli 2024 am Bahnhofplatz, an der Schanzenbrücke und beim Bubenbergplatz. Die Elemente sind nachmodelliert. Die Strassenansichten enthalten keinen verlässlichen aktuellen Baustellenstand. Am Hirschengraben sind die acht Laternen an die lokalen Geländedreiecke angepasst.

Die Bodenanpassung greift vor dem Anlegen der Kollisionen. Sie gleicht die Senke vor dem Eingang und Unebenheiten bei der Heiliggeistkirche aus. Unter der Halle ist das Gelände abgesenkt. Erker, Gesimse und Balkone ergänzen geeignete Fassaden. Ihre Form ist eine gestalterische Ergänzung. Für die Ausstattung der Halle und der Terrasse verwendet das Spiel zusätzlich 26 Modelle aus den lokal installierten Fab-Paketen. Die Pfade stehen in **Config/DefaultEditor.ini**. Mit **python3 -B Tests/riverside_test.py** prüfst du Treppen, Freiräume, Modellpfade und mit installierter Region auch das Höhenmodell.

Auf der Passerelle verbinden gewölbte Glasfelder die sechs Holzdächer. Die Liftverkleidungen, Uhren und Fahrleitungsdrähte sind statisch. Entlang der Schanzenbrücke stehen Velos an Anlehnbügeln. Die Positionen von Anzeigen, Parkplätzen und Leuchten sind angenähert.

Die Strassenmitten sind aus den Abständen zwischen Gebäudefronten abgeleitet. In der Spital- und Marktgasse liegen zwei Tramgleise im Pflaster. In der Kram- und Gerechtigkeitsgasse markiert ein Rost den Verlauf des Stadtbachs. An schmalen Stellen variiert die Breite je Abschnitt. Die Beläge folgen den Dreiecken des Höhenmodells und verändern die Kollision der Strassen nicht.

Die Dachprofile folgen dem lokalen swisstopo-Modell. Für die Konstruktion dienten Fotos und Pläne der [Welle](https://www.holzbaukultur.ch/de/bauten/welle-von-bern-bern.php), des [Baldachins](https://beeldbank-nl.bouwenmetstaal.nl/pdf/CH970_1.pdf) und des [Burgerspitals](https://www.bgbern.ch/standort-burgerspital) als Vorbild. Das Fugenraster der 528 Glasfelder, die Brückenfahrbahn und die Fassade am Bollwerk sind von Hand an die Vermessung angepasst. Die Fab-Modelle von Tauben und Steinplatten kommen auch am Bahnhof zum Einsatz. Das Spiel verteilt die zusätzlichen Varianten von Spitzahorn und Hasel anhand der Kronenhöhen.

## In die Aare

Drücke **F6** und gehe mit **W** zwischen den Handläufen hinunter. Die Kamera blickt bereits zum anderen Ufer. Nach ungefähr sieben Metern beginnt die Figur zu schwimmen. Lass die Richtungstaste los, um Wasser zu treten. Mit **W** schwimmst du weiter, mit **Umschalt + W** erhöhst du das Schwimmtempo von 2,19 auf bis zu 3,88 m/s. Nach rund 38 Metern im Wasser geht die Figur am gegenüberliegenden Ufer wieder zu Fuss. **F7** bringt dich direkt ins Wasser. Wenn dein Mac die Funktionstasten für die Mediensteuerung nutzt, halte zusätzlich **fn** gedrückt.

Die Treppe ist ein entworfener Zugang an der vermessenen Böschung. Die beiden Flussarme teilen ihre Mittellinien mit der Bewegungserkennung. Die Spielfigur schwimmt an der Oberfläche. Die Kollision bleibt auf dem Höhenmodell. Armzug, Beinschlag und Körperneigung entstehen im Skelett des Spielers vor der Übertragung auf den MetaHuman. Strömung, Tauchen, Spritzwasser und die Tiefe des Flussbetts werden noch nicht simuliert. Die beiden neuen Zugänge sind keine Fahrziele im Duell.

## Rund um den Mosesbrunnen

Drücke **N** und gehe am Brunnen vorbei zur Fassade mit den beiden runden Fenstern. Am Tisch siehst du die roten Stühle aus nächster Nähe. Mit **I** blickst du über den Platz zu den Portalen. **T** zeigt die Tiefe der Gewölbe, **Y** den Blick aus der Sitzgruppe. Hinter dem Brunnen stehen die Lauben mit Holztüren, Lampen und Velos. Mit **H** blendest du die Anzeigen aus, mit **L** wechselst du das Licht. Im Duell bleiben die neun bisherigen Fahrziele und ihre Kosten gleich.

Das Zentrum des Brunnens folgt dem [Schweizer Kulturgüterschutzinventar, Objekt 636](https://api3.geo.admin.ch/rest/services/kgs/MapServer/ch.babs.kulturgueter/636/extendedHtmlPopup) bei E 2 600 909 und N 1 199 591. Die Gebäudekanten und Höhen kommen aus der lokalen Vermessung. Fotos und die Beschreibungen der Stadt Bern zum [Mosesbrunnen](https://www.bern.ch/mediencenter/medienmitteilungen/aktuell_ptk/sanierungsarbeiten-am-mosesbrunnen-abgeschlossen) und zu den [roten Bistrostühlen](https://www.bern.ch/mediencenter/medienmitteilungen/aktuell_ptk/rote-stuehle-und-tische-in-der-innenstadt-stossen-auf-anklang) dienen als Vorbild. Figur, Fassadenschmuck, Wasser und Sitzgruppen sind nachmodelliert. Die beweglichen Stühle stehen beispielhaft und sind vorerst Kulisse.

### Modelle aus der eigenen Fab-Bibliothek

Die GLBs und die daraus importierten Unreal-Pakete bleiben lokal. Für den optionalen Import bei geschlossenem Editor die beiden selbst lizenzierten Dateien in `Saved/MuensterFab/` ablegen.

- [Gascogne Pigeon Bird von Nyi Nyi Tun](https://www.fab.com/listings/d1156707-573d-42cb-ac12-2702f06284f3) als `gascogne_pigeon_bird_lowpoly_free.glb`
- [Historic Medieval Churchruin Floor Stone Slab 12 von Quixel Megascans](https://www.fab.com/listings/25aa65b9-edf1-4bd2-abf3-799cd202fae0) als `historic_medieval_churchruin_floor_stone_slab_12_xjvkbet_mid.glb`

Ein normaler Editorstart mit beiden Dateien importiert die Modelle nach `/Game/Seekerland/Platz/`. Erst nach dem Import und der Kontrolle von `Saved/MuensterFab/imported.txt` das Spiel verpacken. Ein vorhandener Bericht verhindert einen erneuten Import. Ohne diese optionalen Modelle bleiben Brunnen, Fassaden und Möbel erhalten.

## Eine Runde am Wasser

Starte mit **0**, lauf Richtung Kirchenfeldbrücke und wähle bei der ersten Verzweigung die Seite am Haus. Nach knapp 46 Metern treffen sich die Wege wieder. Auf dem Hauptweg kannst du dem Fluss rund 304 Meter folgen. **M** zeigt seinen Verlauf auf der regionalen Karte in Gold.

Mit **7** erreichst du direkt den Blick aufs Münster. Tritt an eine der sieben Bänke heran und drücke **E**. Mit **L** wechselst du das Licht. Der westliche Einstieg ist nur zum Erkunden da. Im Duell bleiben die neun bisherigen Fahrtziele und ihre Kosten bestehen.

## Was du im Stadtmodell ausprobieren kannst

- **2** startet an einer Bank auf der Münsterplattform. Tritt nah an die Bank, bleib stehen und drücke **E**. Beim Aufstehen bleibt die Figur vor der Sitzfläche. Zum Aufstehen drückst du nochmals **E** oder die **Leertaste**.
- **4** zeigt die Bundeshausfront mit drei nach dem Höhenprofil rekonstruierten Kuppeln. **5** richtet die Kamera auf den Bahnhof. Mit **B** gelangst du in die Halle. Abfahrtszeiten sind fiktiv. Die Automaten verkaufen keine Billette.
- Der Sprint erreicht 8,28 m/s. Die Spielfigur hat eigene Clips für den Absprung aus dem Stand und im Sprint, für den freien Fall und für leichte und schwere Landungen. Für den zweiten Sprung wird der Absprung erneut angesetzt.
- Bis zu 41 lokale Passanten verteilen sich auf die Münstergasse, die Münsterplattform, die westliche Altstadt, den Bundesplatz, die Bahnhofhalle, die Perrons, den Bahnhofplatz, den Hirschengraben, die Nydeggbrücke und das Aareufer. Sechs gehen und warten in der Bahnhofhalle, vier im Erdgeschoss und je eine Person auf den beiden Galerien. Sechs weitere gehen am Fluss auf einem gemeinsamen Weg hin und zurück. Zwei Paare wechseln zwischen Gesten und Pausen. Ein weiterer Besucher sitzt auf der Münsterplattform. Passanten werden ausserhalb der Umgebung ausgeblendet. Sie haben keine Dialoge oder eigene Reiserouten durchs ganze Stadtgebiet. Bei jedem Start ändern sich die Ausgangspositionen auf den vorgegebenen Wegen. Die Passanten sind lokale Figuren und können je nach Client an unterschiedlichen Stellen sein.

## Vom Münster zur Aare

Mit **2** kommst du auf die Münsterplattform. Gehe von der Startposition rund zehn Meter nach links, um mit **E** neben dem Gast Platz zu nehmen. Mit **6** erreichst du die Nydeggbrücke. Über **7** siehst du das Münster vom Aareufer. Der Turm folgt den vermessenen Höhen und Querschnitten. Die Fenster, Galerien und Steinrippen sind gestalterische Ergänzungen. Für die Sicht an den Bänken wurden zwei Baumkronen schmaler modelliert und ein Haselstrauch rund zwei Meter zurückversetzt.

## Ausbauplan für Bern

1. **Ufer und Altstadt verbinden.** Zuerst die öffentlich zugänglichen Aufgänge mit Höhenprofil und Kartendaten abgleichen. Eine Strecke gilt als verbunden, wenn man sie zu Fuss in beiden Richtungen ohne Ortswechsel per Taste und ohne Hängenbleiben schafft. Am Wasser auch die Sicht von der Brücke prüfen.
2. **Verstecke im Quartier prüfen.** An jeder Abzweigung testen, wo der Sichtkontakt abreisst und wo er wieder möglich ist. Lauben und erste begehbare Erdgeschosse bekommen geprüfte Türbreiten, Kollisionen und einen zweiten Fluchtweg, wo der Grundriss das zulässt.
3. **Alltag und Verkehr.** Die Wege vom Perron bis zum östlichen Ausgang mit Ortsaufnahmen abgleichen, den Verkehr an den Anschlussstrassen fortsetzen und das Einsteigen in ein Tram testen.
4. **Das Duell im Netz testen.** Mit zwei Spielern dieselbe Strecke über verschiedene Zugänge ausprobieren. Hinweise, Sichtkontakt und Fahrtkosten prüfen. Erst nach diesem Test das Netz quartierweise nach Wabern und in die Agglomeration ausdehnen.

Für jede neue Strecke den Weg bei Tag und am Abend ablaufen, die Kamera an Mauern und unter Brücken prüfen und beim Wechsel der Geländekacheln auf Ruckler achten. Die geplanten Verbindungen und Verkehrsmittel sind noch offen.

### Sichtprüfung der Bahnhofhalle

1. Mit **5** den Bahnhofplatz aufrufen. Die Glasfront bei Tag und mit **L** in der Dämmerung vergleichen. Dabei auf die Uhr, das Café und durchgehende Fensterprofile achten.
2. Mit **B** die Halle betreten. Seitlich an der Tafel vorbeigehen und die vorderen und hinteren Treppen aufwärts und abwärts testen. Bei allen Ausgängen auf die Kopffreiheit der Kamera und die Lücken im Geländer achten. Die Treppe zur obersten Galerie liegt vom Eingang aus gesehen rechts.
3. Die Schaufenster aus der Nähe prüfen. Im Reisezentrum stehen Gaststühle und Konsolentische, in den Restaurants Sitzbänke, Geschirr und Servierwagen. Im Laufzeitprotokoll bestätigt die Zeile `SL_ARCADE loaded=15 expected=15` das Laden der Zusatzmodelle. Die Anzeige ist kein Nachweis für deren korrekte Platzierung.
4. Mit **F9** die gleiche Ansicht vor und nach einer Änderung sichern. **F1** und **F4** dienen als Vergleich am Hirschengraben und auf der Welle. Bei neuem Licht auch die Schatten unter dem Glasdach und in den Lauben prüfen.

### Automatischer Streckentest

Mit `python3 -B Tests/riverside_test.py` prüfst du den Ausschnitt im Hallendach, den Abstand der Tafel zu den Geländern, die Galerieöffnung, die Modellliste, den Anschluss der Treppen an die Perrons, den Fahrzeugumlauf, die Tramkurve, Weganschlüsse, die Abstände zu Bänken und Masten sowie den Abstand zwischen Tram und Dachstützen. Liegt `Content/Geo/Bern/region.bin` lokal vor, prüft das Skript zusätzlich die Geländedreiecke, Aufstehpositionen und die freie Höhe der Passerelle bis zum Abzweiger zur Brücke. Der Test läuft ohne Unreal. Kollisionen, Animation und Sichtlinien prüfst du im Spiel.

## Daten und Grenzen

Gelände, Gebäude und Oberflächen © swisstopo. Die Region erstreckt sich über 3 × 3 km in LV95 von E 2 599 000 bis 2 602 000 und N 1 197 000 bis 1 200 000. Die Quellen sind swissALTI3D 2025, swissBUILDINGS3D 3.0 von 2021 und swissSURFACE3D Raster 2023. Die 24 979 möglichen Kronen beruhen auf Oberflächenhöhen und einem Dachfilter. Stammpositionen, Baumarten und Formen sind angenähert. Der Bahnhof, die Schanzenbrücke, die fünf Aarebrücken, das Bundeshaus, die Münsterfenster, die Details der Westportale, die Ladenfronten sowie der Aareweg mit seinen Sitzplätzen sind gestalterische Rekonstruktionen. Es fehlen unter anderem vollständige Strassenbeläge, begehbare Geschäfte, ein zusammenhängendes Verkehrsnetz, synchronisierte Passanten und weitere Quartiere. Die Ausbaurichtung ist der Kanton Bern, zuerst Stadt und Agglomeration.

Das lokale Quellarchiv enthält Kartendaten, die Generatoren für die Materialien und den Projektcode. Im öffentlichen Repository werden die grossen regionalen Datendateien und die binären Inhalte nicht mitgeliefert. Die separat lizenzierten Epic- und Fab-Originaldateien bleiben im installierten Projekt. Für einen neuen Rechner braucht es zusätzlich das Game Animation Sample mit Kellan, das MetaHuman Crowd Sample sowie die Pakete Norway Maple und Common Hazel in den Pfaden aus Config/DefaultEditor.ini. Die Mac-App ist ein separates lokales Build. Ausserhalb dieser Umgebung ist ein neuer Build erforderlich.

## Der erste Spielzug

Eine Person startet an der Münstergasse, die andere auf dem Bundesplatz. Ihr jagt euch gegenseitig. Mit dem Live-Ort kannst du dir fünf Fahrten leisten, gibst aber auch nach einer Fahrt deine neue Position preis. Wenn du lieber unerkannt bleibst, such dir für das Selfie einen Hintergrund ohne markante Gebäude. Die Peilung verrät eine Richtung und eine gerundete Distanz, der Empfänger erfährt von deiner Abfrage.

## Lokaler Netzwerktest für die Entwicklung

Bei geschlossenem Editor einen leeren Projektordner `Saved/TestBernDuel` anlegen und Seekerland im Unreal-Editor öffnen. Der Test vergleicht den Startort der beiden Figuren und sendet Aktionen vom Client an den Server. Das Ergebnis steht in `Saved/TestBernDuel/result.txt` und im Editorlog unter SL_DUEL, SL_CONTRACT, SL_BEARING, SL_TRIP und SL_ARRIVE. Die Testdaten bleiben im Projekt. Für den Testlauf sollte kein gleichzeitiger Build laufen. Das Testskript startet nur einmal pro leerem Anforderungsordner. Zwei externe Geräte müssen zusätzlich im LAN getestet werden.

## Frühere technische Dokumentation

Die folgenden Abschnitte dokumentieren frühere Entwicklungsstände. Für Spielregeln, Bedienung und aktuelle Kartengrösse gilt der Abschnitt oben. Die alte 504-Meter-Karte bleibt als technische Reserve erhalten.

## Build a local field test

Use a fresh writable checkout on an internal disk. Keep the earlier game in a different directory. Install the Epic Games Launcher distribution of **5.9.0**, including C++ support, and Python 3.9 or later. Set `UE_ROOT` to the folder containing `Engine` if the launcher paths differ.

- **Mac** — use native arm64 Python and a complete compatible Xcode, including the Metal toolchain. The 5.9.0 Apple SDK table accepts Xcode 15.2.0 through 27.9.0. Open Xcode once, finish setup and install the Metal Toolchain in Settings → Components. The build helper honors an explicit `DEVELOPER_DIR` and otherwise uses /Applications/Xcode.app. It tests a Metal kernel via xcrun. A path to a Metal stub is insufficient.
- **Windows 11 x64** — use the VS 2022 17.14 x64 Native Tools command prompt with Game development with C++, MSVC 14.44.35211 or later in the 14.44 series and Windows SDK 10.0.26100.0. Use `py -3` in place of `python3`. Run `py -3 -m pip install tzdata` if system IANA time zones are unavailable.
- See [Epic Mac requirements](https://dev.epicgames.com/documentation/en-us/unreal-engine/macos-development-requirements-for-unreal-engine?application_version=5.9), [Epic Windows requirements](https://dev.epicgames.com/documentation/en-us/unreal-engine/setting-up-visual-studio-development-environment-for-cplusplus-projects-in-unreal-engine?application_version=5.9) and the local engine's platform SDK configuration.

Run the following in the directory containing `Seekerland.uproject`.

```sh
python3 Tools/studio.py doctor
python3 Tools/studio.py setup
python3 Tools/studio.py smoke
python3 Tools/studio.py solo
```

The setup command runs portable tests, obtains three pinned, attributed survey archives from swisstopo, verifies their hashes, regenerates terrain and building inputs, checks survey continuity, creates preview geometry and the phone map, builds SeekerlandEditor and runs the editor Python script. A new map must produce a success marker. Close the editor before setup. If you already have the old project, use the following **instead of** the plain setup command.

```sh
python3 Tools/studio.py setup --legacy "/path/to/legacy-project"
```

The legacy directory must contain `geodata` and `UnrealImport`. No legacy executable or script is run. Use `stage` instead of `setup` to generate data without an engine. Append `--full` for the entire padded Bern export. Run `test` for just the portable checks or `compile` for just the editor build. The generated level is `/Game/Seekerland/Generated/Bern`. The editor starts on Entry, so open Bern explicitly for editing. Survey cells are constructed when play starts. Keep generated content private and back it up before editing. A build failure leaves its logs in `Saved/Logs`.

## Offline setup inside Unreal Editor

For a fresh source download with the original, checked Bern inputs available locally, open `Seekerland.uproject` with UE 5.9.0 and rebuild the project module when prompted. Stop Play and save any unsaved work. Copy just `Bern_1009x505.r16` and `build.json` into the project's `Saved/BernInputs` folder. Keep this data local.

In the editor use **Tools → Execute Python Script** and select `Content/Python/build_bern.py` from this checkout. This is an explicit alternative to the CLI setup for the inner survey. It checks input hashes, verifies the reconstructed geometry and phone map coverage, refuses conflicting data and existing levels, then creates the materials, lighting, two player starts and map receipt. It does not run CI or the automation test. Wait for the save marker in the Output Log and shaders to finish, then press Play. The unpopulated editor viewport does not contain the runtime survey. Run `smoke` separately.

### Optional one-shot inspection in UE 5.9

To request a local standalone session, with the editor closed, create an **empty** directory named `Saved/PlayBern` in this checkout. Open the project normally on Entry with the two source files staged as above, or with a previously saved Bern map and matching receipt. The project editor startup hook checks for a clean session, records the request in that directory, builds or opens Bern, requests one local player and takes a game viewport screenshot after 100 play ticks. Look for `SL_BERN_VIEW` in the editor log and check the screenshot under Saved/Screenshots. The log line reports measurements before assertions. Inspect subsequent errors too. The first BernSurvey capture in a local checkout can be viewed from the dashboard. Twenty extra warmup ticks precede a 120-interval wall-clock sample in Saved/PlayBern/ticks.json. Load that file from the dashboard to inspect the editor cadence, including stalls and throttling. It cannot substitute for game GPU timing or a packaged FPS benchmark. No screenshot is uploaded. A nonempty or absent request directory disables this workflow. To repeat it, rename the previous directory and create a fresh empty one. This inspection is separate from the automation test.

## Two-player test

1. Complete [avatar preflight](Docs/Avatar.md) on both machines. For cues add the [recorded footsteps](Docs/Audio.md). Define physical surfaces in the editor.
2. Run `python3 Tools/studio.py duel` to launch a listen host and a separate local client on port 7777. The second process waits for a listening event. The launcher leaves the host open. Use two machines if memory pressure prevents two editors. Test only on trusted development networks.
3. In solo mode verify both capsule starts and the phone survey first. In multiplayer both characters wait for each other to load. After the 20-second grace period aim at the opponent with a clear eye-level trace and press F. A direct tag ends the duel. Standing outside the test circle costs one heart per consecutive 20 seconds. The match clock stops at three hours. A sole survivor wins. Zero survivors or several survivors at timeout draw. A lost connection forfeits this test duel. There is no reconnection grace yet.
4. From the phone, share a selfie, canton or live position. The listen server captures a 240 × 160 JPEG, checks camera obstruction, flat frames and encoded size, then sends it to the other participant. A headless dedicated server rejects photos. Live updates use a marker with a server deadline and a client timeout. Read the eight most recent messages in the phone. Each photo stays attached to its own message. The short beacon, 20-metre LV95 grid, compass and radius clues supplement the original three. Long-range relevancy hardening and production anti-cheat remain open.
5. Use `python3 Tools/studio.py package` separately on each native host after setup. Inspect the Development archive under `Builds`. The server target requires a suitable source-built engine. This release has no validated dedicated build.

| Function | Keyboard and mouse | Controller |
| --- | --- | --- |
| Move and look | WASD, mouse | Sticks |
| Sprint forward | Shift + W or X alone | Left stick forward and click |
| Walk slowly | Alt + movement or Z alone | Partial stick |
| Jump | Space | Bottom face button outside phone |
| View / light / HUD | C / L / H | Keyboard |
| Camera distance | Wheel or = / - | D-pad right / left |
| Shoulder, FOV | Q, V | Right, left bumper |
| Crouch | G or Left Ctrl | East face button |
| Phone, map | Tab, M | Menu, north face button |
| Select and share | Up / Down, Enter | D-pad up / down, south face button |
| Read older / newer clues | Left / right | D-pad left / right with phone open |
| Focus while held | Right mouse | Left trigger |
| Toggle camera inertia | B | Right stick click |
| Identify | F | West face button |

## Implementation boundaries

- [World](Docs/World.md) covers the LV95 survey, elevation encoding, coverage index and validation. The default 504 m square uses 16 synchronously loaded procedural cells. The central lane is dressed at runtime. Most raw surfaces still lack street details, water, interiors, foliage and authored facades. World Partition, HLODs and regional streaming remain open.
- The two-person regional test uses a shrinking 140 m to 12 m circle. It does not claim national route reachability. The 40 original contract terms are preserved in `SeekerRules.h`. Seven have a server evidence path (original zero-based IDs 0, 1, 2, 5, 28, 34 and 39). Credits, travel, public matchmaking and AI opponents are pending. [Transit](Docs/Transit.md) documents the separate timetable importer.
- Attach `USLWitness` to a dedicated replicated gameplay actor with collision on Visibility, never a shared level container. Assign one role and set actor eye position, forward direction, light visibility and reliability. Both participants in an incident must be visible to its witness. Police may track only a directly observed suspect while sight is unbroken. Authored NPC meshes, behaviour and patrol routes are required. No civilians are generated by the map script.
- The camera uses the spring arm sweep, eases back along the current clear path after contact, shortens under low ceilings, and moves between shoulders. The focus dot projects the interaction ray independently of its target. Room transitions, obstruction, close-up mesh hiding and controller feel still need runtime validation.
- The Sprint material pass adds the suffix `_V3` and preserves older packages. Run the one-shot inspection to generate those assets for a previously generated map. The material generator produces twelve procedural materials with a wetness parameter. A seven-minute repeating study modulates sun, sky and three shared surface instances. Roofs, stone and soil dry at different rates. There is no simulated precipitation, rain sound or real weather input yet. Ground, wall and roof are provisional universal assignments. The central lane uses a limited setts mask. Test the shaded arcades and wet street in motion before approving any art. UE render settings are unprofiled starting points. Runtime procedural geometry does not supply the same distance-field or Nanite data as baked static meshes.
