# Aufstellen: alle Felder

Wo die Objekte an der Straße stehen, erklären die Seiten [Ortstafeln](objekte/ortstafeln.md), [Wegweiser](objekte/wegweiser.md) und
[Leitpfosten](objekte/leitpfosten.md). Hier steht, was sich an ihnen einstellen lässt.

## Drehung

| Objekt | Drehung um die Hochachse |
|---|---|
| Schilder: Vorderseite zum entgegenkommenden Leser | Fahrtrichtung + 180 Grad |
| Leitpfosten am rechten Rand | Fahrtrichtung + 180 Grad |
| Leitpfosten am linken Rand | Fahrtrichtung |

Fahrtrichtung: Norden 0, Osten 90, Süden 180, Westen 270 Grad.

## Texte der Schilder

Prefab in die Welt ziehen, die Entity wählen und die Felder am Baustein ändern.

| Baustein | sitzt an | Felder |
|---|---|---|
| `NDS_OrtstafelComponent` | Aufstellung | Ortsname, Zusatz (Kreis oder Gemeinde), nächster Ort, Entfernung, Pfeil und seine Richtung |
| `NDS_PfeilwegweiserComponent` | Tafel (Kind der Aufstellung) | Ziel, Entfernung (0 = keine), Nummer der Bundesstraße, weißer Grund (Zeichen 419) |
| `NDS_VorwegweiserComponent` | Tafel | Ziel geradeaus, links und rechts (leer = der Arm entfällt), je eine Nummer |
| `NDS_NummernschildComponent` | Tafel | Nummer |
| `NDS_StationszeichenComponent` | Leitpfosten | Abschnitt, Station in Metern, Ortsdurchfahrt (OD), Klasse, Nummer, Kreis, Land, Tafeln vertauschen |

Die Felder unter "(Technik)" gehören zum Modell und bleiben, wie sie sind. Im World Editor erscheint nur eine Vorschau in Prüfschrift.
Das echte Schriftbild zeigt der Spielmodus. Als Game Master lassen sich die Texte nicht ändern.

## Generator für Leitpfosten

`NDS_PG_Leitpfosten_Neu` und `NDS_PG_Leitpfosten_Gebraucht` liegen als Kind unter der Linie der Straße.

| Feld | Wirkung | Voreinstellung |
|---|---|---|
| Strassenbreite | Breite des Asphalts. Road Width 8 ergibt 7,1 m, Road Width 12 ergibt 10,6 m | 7,1 |
| Seitenabstand | Abstand von der befestigten Kante | 0,5 m |
| Rechts, Links | Pfosten an diesem Rand, in Zeichenrichtung der Linie | beide an |
| Kurven | in Kurven enger setzen | an |
| Kurvenfaktor | 1 = genau nach der Vorschrift von 1957 (sehr dicht), 2 = halb so viele Pfosten in Kurven | 2 |
| Prefab Names, Weights | Pfosten und ihre Häufigkeit, mehrere werden gemischt | neu oder gebraucht |
| Pfosten Station, Gewichte Station | Pfosten mit Stationszeichen, ebenso mischbar; leer = keine Stationszeichen | neu oder gebraucht |
| Stationsabstand | Abstand der Stationszeichen | 200 m |
| Abschnitt, Station Anfang | Nummer des Abschnitts, Station am ersten Punkt der Linie | 10 und 0 |
| Klasse, Nummer, Kreis | Straße auf den Stationszeichen | B 999 oder L 999, XX |
