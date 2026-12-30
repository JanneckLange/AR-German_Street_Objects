# Leitpfosten

![Leitpfosten der Mod nebeneinander](../bilder/leitpfosten/reihe.jpg)

## Was ist das?

Leitpfosten (Zeichen 620) zeigen außerorts, wo die Straße entlangführt, vor allem bei Nacht, Nebel und Schnee. Viele tragen dazu ein **Stationszeichen**: zwei
kleine Tafeln, an denen Polizei, Rettungsdienst und Straßenmeisterei ablesen, wo genau sie sind. In Niedersachsen ersetzen sie seit 2007 die Kilometersteine.

## Wie funktioniert das System?

### Farben und Rückstrahler

![Was der Fahrer sieht](../bilder/leitpfosten/fahrersicht.svg)

| Merkmal | Bedeutung | Beleg |
|---|---|---|
| ein senkrechtes Rechteck | rechter Fahrbahnrand | belegt [1] |
| zwei runde Punkte übereinander | linker Fahrbahnrand | belegt [1] |
| schwarzes Band fällt schräg ab | immer zur Fahrbahn hin, so sieht man auch am Tag, welche Seite es ist | belegt [1] |
| gelbe statt weiße Rückstrahler | hier mündet eine Straße ein | belegt [1] |
| blauer Reflektor auf der Rückseite | Wildwarner: Er soll Wild vor Scheinwerfern warnen. Die Wirkung ist umstritten. | belegt [5] / Praxis |

### Abschnitt und Station

![Abschnitt, Station und die beiden Tafeln](../bilder/leitpfosten/station.svg)

- Jede Straße ist in **Abschnitte** geteilt. Ein Abschnitt reicht von einem Netzknoten zum nächsten. Netzknoten sind Kreuzungen und Einmündungen von
  Bundes-, Landes- und Kreisstraßen; Gemeindestraßen und Feldwege zählen nicht. Die Nummern steigen in Zehnerschritten: 10, 20, 30.
- Die **Station** ist die Entfernung vom Anfang des Abschnitts. Sie beginnt in jedem Abschnitt neu bei 0.
- Alle **200 m** steht ein Stationszeichen: 0,2 - 0,4 - 0,6 und so weiter.
- Ein Pfosten trägt vorn und hinten verschiedene Tafeln: eine mit Abschnitt und Station, eine mit Land, Kreis und Straßennummer. Von Zeichen zu Zeichen tauschen sie die
  Seite. So liest jede Fahrtrichtung abwechselnd beide.
- In einer Ortsdurchfahrt steht "OD" statt der Abschnittsnummer.

**Durchgerechnet:** Auf dem Schild steht Abschnitt 10, Station 1,4 und klein 00. Das sind 1400 m hinter dem Anfang des Abschnitts 10. Bei einem Zeichen alle 200 m ist es
das siebte (1400 : 200). Auf der Geraden steht alle 50 m ein Pfosten, also trägt jeder vierte ein Stationszeichen.

## Wo stehen sie?

![Lageplan auf der Geraden bis zur Ortstafel](../bilder/leitpfosten/lageplan_ort.svg)

| Regel | Beleg |
|---|---|
| Nur außerhalb geschlossener Ortschaften. Die Reihe endet an der Ortstafel. | belegt [2] / Folgerung |
| Auf beiden Seiten, einander gegenüber. | belegt [1] |
| Auf der Geraden alle 50 m. | belegt [1] |
| Mindestens 0,50 m neben der befestigten Kante. | belegt [1] |
| Steht eine Baumreihe an der Straße, stehen die Pfosten davor. | belegt [1] |
| Stationszeichen nur an einem Rand: rechts in Richtung der steigenden Station. | belegt [3][4] |

![Schnitt am Fahrbahnrand](../bilder/leitpfosten/schnitt.svg)

### Kurve

Je enger die Kurve, desto dichter stehen die Pfosten. In engen Kurven (bis 100 m Radius) steht innen nur jedem zweiten einer gegenüber (belegt [1]).

![Kurve mit Kurvenfaktor 2 und 1](../bilder/leitpfosten/lageplan_kurve.svg)

| Radius der Kurve | 20 m | 50 m | 100 m | 200 m | 300 m | 400 m | ab 500 m |
|---|---|---|---|---|---|---|---|
| Abstand mit Kurvenfaktor 2 (Voreinstellung) | 6 m | 10 m | 20 m | 30 m | 40 m | 50 m | 50 m |

Die Voreinstellung setzt halb so viele Pfosten wie die Vorschrift von 1957. Kurvenfaktor 1 folgt ihr genau und wirkt sehr dicht.
Auf jeder vollen 200-m-Station steht auch in der Kurve ein Pfosten. Dazwischen rückt der Generator die Abstände passend zusammen.

![Kurve aus Fahrersicht, gesetzt vom Generator mit Kurvenfaktor 2](../bilder/leitpfosten/kurve.jpg)

### Einmündung

![Lageplan einer Einmündung mit gelben Pfosten](../bilder/leitpfosten/lageplan_einmuendung.svg)

An jeder Ecke der durchgehenden Straße steht ein gelber Pfosten, etwa dort, wo die Ausrundung endet (belegt [1]). Gegenüber geht die Reihe weiß weiter. An einer
Kreuzung stehen vier gelbe, auf jeder Seite zwei. Vom gelben Pfosten bis zum nächsten weißen ist es höchstens der übliche Abstand, auf der Geraden also 50 m (geschätzt).
Wo die Reihe der Nebenstraße beginnt, ist geschätzt.

![Einmündung bei Nacht im Abblendlicht: rechts die gelben Rechtecke, links die beiden Punkte](../bilder/leitpfosten/nacht.jpg)

### Wildwarner

Nur auf einzelnen Strecken an Wald oder Feldrand, einige hundert Meter bis wenige Kilometer, dort an jedem Pfosten auf beiden Seiten (geschätzt). Der blaue Reflektor sitzt auf
der von der Straße abgewandten Seite (belegt für Brandenburg [5]).

## Wo stehen sie nicht?

![Falsch und richtig](../bilder/leitpfosten/falsch_richtig.svg)

- Nicht im Ort und nicht mitten in einer Einmündung.
- An Feldwegen bleibt eine Lücke, ohne gelbe Pfosten (geschätzt).
- An Schutzplanken gehören Pfosten, die auf der Planke sitzen. Diese sind für freies Gelände.

## So geht es im World Editor

### Mit dem Generator

1. Die Linie (Spline) der Straße wählen oder eine eigene auf die Straßenmitte legen. Ihre Zeichenrichtung ist die Richtung der steigenden Station.
2. `NDS_PG_Leitpfosten_Neu` oder `NDS_PG_Leitpfosten_Gebraucht` als Kind unter die Linie legen. Die Pfosten erscheinen sofort.
3. `Strassenbreite` einstellen: 7,1 bei Asphaltstraßen mit Road Width 8, 10,6 bei Road Width 12.
4. Stationszeichen beschriften: Abschnitt, Station Anfang (Station am ersten Punkt der Linie, in Metern), Klasse (B, L oder K), Nummer, Kreis. Ohne Stationszeichen die
   Liste `Pfosten Station` leeren.
5. Zustände mischen: In `Prefab Names` mehrere Pfosten eintragen, in `Weights` ihre Häufigkeit. 200 gebrauchte auf 1 geknickten ergeben etwa einen geknickten auf 5 km.
6. An Einmündungen und in Orten eine Lücke lassen: Vor und hinter der Lücke braucht die Linie je einen Punkt. Dem vorderen unter `Data` ein `PrefabGeneratorPointData` geben
   und dort `Generate` ausgeschaltet lassen. Es gilt von diesem Punkt bis zum nächsten, für **beide** Ränder. Die gelben Pfosten und die fehlenden weißen gegenüber von
   Hand setzen.
7. Beginnt hinter einer Kreuzung ein neuer Abschnitt, dort eine neue Linie mit eigenem Generator legen. Station Anfang ist dann die Entfernung vom Knoten bis zum ersten
   Punkt der Linie: Beginnt sie 20 m dahinter, 20 eintragen.
8. Am ersten und am letzten Punkt einer Linie steht immer ein Pfosten. Steht dort schon einer, zum Beispiel ein gelber, die Linie kürzer enden lassen.

![World Editor: Der Generator liegt als Kind unter der Linie der Straße, rechts unten seine Felder](../bilder/leitpfosten/editor.jpg)

### Von Hand

Ungedreht passt ein Pfosten an den **linken** Rand einer Straße, die nach Norden führt. Für den linken Rand gilt also **Fahrtrichtung**, für den rechten **Fahrtrichtung + 180 Grad**.
Beispiel: Die Straße führt nach Osten (90 Grad), der rechte Pfosten bekommt 270 Grad.

Stationszeichen von Hand: am Baustein `NDS_StationszeichenComponent` die Station in Metern eintragen (1400 wird zu 1,4 und klein 00) und bei jedem zweiten Zeichen
die Tafeln vertauschen.

## Was gehört zusammen?

![Leitpfosten von nahem: Wildwarner, Stationszeichen und gelbe Rückstrahler](../bilder/leitpfosten/station_nah.jpg)

Es gibt einen Leitpfosten in vier Ausführungen und drei Verfallsstufen:

| Ausführung | Verfallsstufe | Prefab |
|---|---|---|
| Strecke | neu<br>gebraucht<br>umgeknickt | `NDS_Leitpfosten_Neu`<br>`NDS_Leitpfosten_Gebraucht`<br>`NDS_Leitpfosten_Gebraucht_Geknickt` |
| Einmündung, gelb | neu<br>gebraucht | `NDS_Leitpfosten_Neu_Gelb`<br>`NDS_Leitpfosten_Gebraucht_Gelb` |
| Stationszeichen | neu<br>gebraucht | `NDS_Leitpfosten_Neu_Station`<br>`NDS_Leitpfosten_Gebraucht_Station` |
| Wildwarner | neu<br>gebraucht | `NDS_Leitpfosten_Neu_Wildwarner`<br>`NDS_Leitpfosten_Gebraucht_Wildwarner` |
| Generator | neu<br>gebraucht | `NDS_PG_Leitpfosten_Neu`<br>`NDS_PG_Leitpfosten_Gebraucht` |

- **Neu und gebraucht** sind dasselbe Modell. Gebraucht hat eine Oberfläche mit Schmutz, Kratzern und trüben Rückstrahlern, dazu grünen Belag als Decal.
- **Umgeknickt** ist ein eigenes Modell, weil sich die Form ändert. Oberfläche und Belag sind die der Stufe gebraucht.
- Neu und gebraucht haben dieselben Maße und werden nach denselben Regeln aufgestellt.

Neue Pfosten passen an frisch ausgebaute Bundesstraßen, gebrauchte an ältere Landes- und Kreisstraßen. Der umgeknickte ist eine Ausnahme: höchstens einer auf einige Kilometer
(geschätzt).

## Quellen

1. Hinweise für Leitpfosten, Bundesministerium für Verkehr, 1957, geändert 1992:
   [fragdenstaat.de](https://media.frag-den-staat.de/files/foi/954833/hlb-57_geschwaerzt.pdf)
2. Allgemeine Verwaltungsvorschrift zur StVO, zu § 43:
   [verwaltungsvorschriften-im-internet.de](https://www.verwaltungsvorschriften-im-internet.de/bsvwvbund_26012001_S3236420014.htm)
3. Niedersächsische Landesbehörde für Straßenbau und Verkehr, Handreichung zur Stationierung, 2023:
   [strassenbau.niedersachsen.de](https://www.strassenbau.niedersachsen.de/download/45496/Handreichung_zur_Einfuehrung_der_Stationierung.pdf)
4. Bundesanstalt für Straßenwesen, Anweisung Straßeninformationsbank, Kernsystem, 2024:
   [bast.de](https://www.bast.de/DE/Publikationen/Regelwerke/Verkehrstechnik/Downloads/A01-Kernsystem.pdf?__blob=publicationFile&v=1)
5. Runderlass Wildunfälle, Brandenburg, 1999:
   [bravors.brandenburg.de](https://bravors.brandenburg.de/verwaltungsvorschriften/gem_re_wildunfaelle_1999)

> **Nicht belegt:** Eine eigene Regel für Niedersachsen zum Aufstellen von Leitpfosten und Wildwarnern ist nicht gefunden. Offen ist auch, ob an einer Einmündung
> beide Flanken des Pfostens gelb sind und ob direkt am Netzknoten ein Zeichen steht. Der Generator setzt bei Station 0 keines.
