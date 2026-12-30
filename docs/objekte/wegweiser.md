# Wegweiser

![Doppelter Pfeilwegweiser gegenüber einer Einmündung](../bilder/wegweiser/strasse_gegenueber.jpg)

## Was ist das?

Wegweiser führen außerorts von Ort zu Ort. Diese hier gehören an Bundesstraßen und an die Einmündungen von Landes- und Kreisstraßen. Eine Abzweigung wird
dreimal gezeigt: vorher (Vorwegweiser), am Abzweig (Pfeilwegweiser) und danach zur Bestätigung (Nummernschild).

## Wie funktioniert das System?

![Bedeutung der Zeichen 438, 415, 418, 419 und 401](../bilder/wegweiser/zeichen.svg)

Die Farbe und die Nummer richten sich nach der Straße, **in die der Pfeil zeigt**, nicht nach der Straße, an der er steht (geschätzt aus den Namen der Zeichen [2]).

| Angabe | Regel | Beleg |
|---|---|---|
| Ziele | außerorts je Richtung ein Fernziel und höchstens ein Nahziel, Fernziel oben | belegt [3] / Praxis |
| Fernziel | größerer, bekannter Ort an dieser Straße | belegt [3] |
| Nahziel | nächster kleinerer Ort | belegt [3] |
| Wiederholung | ein genanntes Ziel wird bis zur Ankunft weiter genannt | nur aus zweiter Hand [5] |
| Entfernung | bis zur Ortsmitte, ab 10 km ohne Nachkommastelle | geschätzt |

**Durchgerechnet:** Die B 999 führt von Nachbarort über einen Abzweig nach Kreisstadt. Vom Abzweig sind es 4 km bis Nachbarort, 12 km bis Kreisstadt und 1,5 km
in der Nebenstraße bis Heidehof.

| Schild | Text |
|---|---|
| Vorwegweiser für den Verkehr aus Nachbarort | geradeaus Kreisstadt, rechts Heidehof, links leer |
| Vorwegweiser für den Verkehr aus Kreisstadt | geradeaus Nachbarort, links Heidehof, rechts leer |
| Pfeilwegweiser in die Nebenstraße | Heidehof 1,5, ohne Nummer, weißer Grund (kleine Straße, Zeichen 419) |
| Doppelter Pfeilwegweiser gegenüber der Nebenstraße | rechts Kreisstadt 12 mit Nummer 999, links Nachbarort 4 mit Nummer 999 |
| Nummernschild hinter dem Abzweig | 999 |

## Wo stehen sie?

![Lageplan einer Einmündung mit allen Schildern](../bilder/wegweiser/lageplan.svg)

| Schild | Standort | Beleg |
|---|---|---|
| Vorwegweiser | 100 bis 250 m vor dem Knoten, rechts, rechtwinklig zur Fahrbahn | Praxis [4] |
| Pfeilwegweiser für den Verkehr auf der Bundesstraße | im Knoten **hinter** dem Abbiegepunkt, Spitze in die Zielrichtung | Praxis [4] |
| dieselben, genaue Stelle | an der hinteren Ecke der Nebenstraße, bis 5 m hinter dem Ende der Ausrundung. Für Rechtsabbieger steht er rechts der Bundesstraße, für Linksabbieger links. | geschätzt |
| Pfeilwegweiser für den Verkehr aus der Nebenstraße | gegenüber der Einmündung, parallel zur Bundesstraße, auch wenn die Nebenstraße schräg ankommt. Lesbar beim Halten. | geschätzt |
| Nummernschild | rechts, 50 bis 150 m hinter dem Knoten, je Fahrtrichtung eines | geschätzt |
| alle | 1,50 m neben der befestigten Fahrbahn | belegt [1] |

![Schnitt mit Höhen und Abständen](../bilder/wegweiser/schnitt.svg)

Der Abstand zählt von der Kante der Tafel, nicht vom Pfosten. Die Höhen stecken im Prefab.

| Vorwegweiser vor der Einmündung | Einmündung aus Fahrersicht |
|---|---|
| ![Vorwegweiser rechts an einer Straße im Wald](../bilder/wegweiser/strasse_vorwegweiser.jpg) | ![Einmündung mit Pfeilwegweisern und gelbem Leitpfosten](../bilder/wegweiser/strasse_einmuendung.jpg) |

Testaufstellung auf einer Karte des Spiels, mit den voreingestellten Texten.

## Wo stehen sie nicht?

![Falsch und richtig](../bilder/wegweiser/falsch_richtig.svg)

- An Feldwegen, Hofzufahrten und reinen Anliegerstraßen steht kein Wegweiser.
- An einer kleinen Kreisstraße fehlt der Vorwegweiser oft (geschätzt).
- Eine Kreuzung braucht für "geradeaus" meist kein eigenes Schild: Das steht im Vorwegweiser (geschätzt).
- Das Nummernschild gibt es nur für Bundesstraßen.

## So geht es im World Editor

1. Am Abzweig beginnen: den Pfeilwegweiser an die hintere Ecke der Nebenstraße stellen, 1,50 m zwischen Tafelkante und Asphalt. Der Ursprung der Prefabs liegt in der Mitte
   zwischen den Pfosten; wie weit er vom Asphalt entfernt sein muss, steht in der Tabelle unten.
2. Drehen: Ungedreht zeigt die Vorderseite nach Norden (+z). Sie zeigt zum Verkehr, der sie lesen soll, also **Fahrtrichtung + 180 Grad**. Der Wegweiser
   gegenüber der Einmündung schaut in die Nebenstraße hinein.
3. "Links" und "Rechts" im Namen des Prefabs meinen die Spitze, von vorn gesehen.
4. Texte ändern: im Prefab die Tafel wählen (Kind der Aufstellung). Pfeile haben `NDS_PfeilwegweiserComponent`, der Vorwegweiser `NDS_VorwegweiserComponent`,
   das Nummernschild `NDS_NummernschildComponent`. Beim doppelten Wegweiser hat jede Tafel ihre eigenen Felder: oben der Pfeil nach rechts, unten der nach links.
   Alle Felder und ihre Voreinstellungen stehen unter [Aufstellen](../aufstellen.md).
5. Am Vorwegweiser ein Ziel leeren, wenn es dort keinen Arm gibt. Ab Werk sind alle drei Arme beschriftet.
6. Vorwegweiser 100 bis 250 m davor, Nummernschild 50 bis 150 m dahinter, dann alles für die Gegenrichtung.
7. Alter einstellen: Feld `Zustand` am Baustein `NDS_VerfallComponent` der Aufstellung auf SAUBER, GEBRAUCHT oder STARK_VERWITTERT. An neuen Bundesstraßen stehen saubere, an alten Straßen gebrauchte (geschätzt).
8. An die Ecken der Einmündung gehören gelbe [Leitpfosten](leitpfosten.md). Vorfahrt und Tempo am selben Knoten: Seite [Verkehrszeichen](verkehrszeichen.md).

## Was gehört zusammen?

| Vorwegweiser | Pfeilwegweiser doppelt | Nummernschild |
|---|---|---|
| ![Vorwegweiser](../bilder/wegweiser/vorwegweiser.jpg) | ![Doppelter Pfeilwegweiser](../bilder/wegweiser/pfeilwegweiser_doppelt.jpg) | ![Nummernschild](../bilder/wegweiser/nummernschild.jpg) |

| Prefab | Zeichen | Tafel | Ursprung bis Asphalt |
|---|---|---|---|
| `NDS_Vorwegweiser` | 438 | 2,75 x 1,50 m | 2,90 m |
| `NDS_Pfeilwegweiser_Bundesstrasse_Links`, `NDS_Pfeilwegweiser_Bundesstrasse_Rechts` | 415 | 2,50 x 0,45 m, mit Nummer | 2,60 m |
| `NDS_Pfeilwegweiser_Links`, `NDS_Pfeilwegweiser_Rechts` | 418, mit weißem Grund 419 | 2,00 x 0,45 m | 2,35 m |
| `NDS_Pfeilwegweiser_Doppelt` | 415 rechts und 418 links | 2,50 und 2,00 m breit | 1,55 m, parallel zur Straße |
| `NDS_Nummernschild` | 401 | 0,42 x 0,25 m | 1,70 m |

Die Abstände ergeben 1,50 m bis zur Kante der Tafel. Bei den Pfeilen gilt das, wenn die Spitze von der Bundesstraße weg zeigt.

An jeder Tafel lassen sich Nummer und Grundfarbe ändern. Aus dem linken Pfeil des doppelten Wegweisers wird mit der Nummer 999 ein Zeichen 415.

## Quellen

1. Allgemeine Verwaltungsvorschrift zur StVO, zu §§ 39 bis 43:
   [verwaltungsvorschriften-im-internet.de](https://www.verwaltungsvorschriften-im-internet.de/bsvwvbund_26012001_S3236420014.htm)
2. StVO, Anlage 3 (Namen und Bilder der Zeichen): [gesetze-im-internet.de](https://www.gesetze-im-internet.de/stvo_2013/anlage_3.html)
3. Fernstraßen-Bundesamt, Bundesstraßenverzeichnis 2025 (Fern- und Nahziele):
   [fba.bund.de](https://fba.bund.de/fileadmin/user_upload/PDFs/Bundesstra%C3%9Fenverzeichnis/20251001_BVerz_2025.pdf)
4. Landwehr, Wegweisende Beschilderung (Hersteller): [landwehr.de](https://www.landwehr.de/wegweisende-beschilderung.html)
5. Wikipedia, Richtlinien für die wegweisende Beschilderung außerhalb von Autobahnen:
   [de.wikipedia.org](https://de.wikipedia.org/wiki/Richtlinien_f%C3%BCr_die_wegweisende_Beschilderung_au%C3%9Ferhalb_von_Autobahnen)

> **Nicht belegt:** Die amtliche Richtlinie für diese Wegweiser (RWB 2000) lag nicht im Original vor. Standorte im Knoten, der Abstand des Nummernschilds und
> die Schreibweise der Entfernungen sind deshalb Praxiswerte oder geschätzt. Geschätzt sind auch die Größe des Vorwegweisers und die Pfostenabstände.
