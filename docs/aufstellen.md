# Aufstellen: alle Felder

Wo die Objekte an der Straße stehen, erklären die Seiten [Ortstafeln](objekte/ortstafeln.md), [Wegweiser](objekte/wegweiser.md),
[Verkehrszeichen](objekte/verkehrszeichen.md) und [Leitpfosten](objekte/leitpfosten.md). Hier steht, was sich an ihnen einstellen lässt.

## Drehung

| Objekt | Drehung um die Hochachse |
|---|---|
| Schilder: Vorderseite zum entgegenkommenden Leser | Fahrtrichtung + 180 Grad |
| Leitpfosten am rechten Rand | Fahrtrichtung + 180 Grad |
| Leitpfosten am linken Rand | Fahrtrichtung |

Fahrtrichtung: Norden 0, Osten 90, Süden 180, Westen 270 Grad.

## Zustand der Schilder

Baustein `NDS_VerfallComponent` an Ortstafeln, Wegweisern und Verkehrszeichen. An der Aufstellung selbst gilt er für das ganze Schild.

| Feld | Bedeutung | ab Werk |
|---|---|---|
| Zustand | SAUBER, GEBRAUCHT oder STARK_VERWITTERT. An einer einzelnen Tafel oder einem Pfosten heißt WIE_DAS_SCHILD: Es gilt der Zustand der Aufstellung | SAUBER an der Aufstellung, WIE_DAS_SCHILD an den Teilen |
| Muster | nur an runden Tafeln: welches von zwei Schmutzmustern erscheint. NACH_STANDORT wählt selbst, MUSTER_1 und MUSTER_2 legen es fest | NACH_STANDORT |

Leitpfosten haben dieses Feld nicht: Neu und gebraucht sind dort eigene Prefabs.

## Texte der Schilder

Prefab in die Welt ziehen, die Entity mit dem Baustein wählen und dessen Felder ändern.

### Ortstafeln

Baustein `NDS_OrtstafelComponent`, sitzt an der Aufstellung selbst.

| Feld | Bedeutung | ab Werk |
|---|---|---|
| Ortsname | Name des Ortes, steht auf beiden Seiten | Musterdorf |
| Zusatz | Kreis oder Gemeinde, darf leer sein | Kreis Musterkreis |
| Naechster Ort | Rückseite oben | Nachbarort |
| Entfernung | Rückseite, in km, 0 = keine Angabe | 4 |
| Pfeil | Pfeil auf der Rückseite | an |
| Pfeil Winkel | 0 = geradeaus, 90 = rechts, -90 = links | 0 |

### Pfeilwegweiser

Baustein `NDS_PfeilwegweiserComponent`, sitzt an der Tafel (Kind der Aufstellung).

| Feld | Bedeutung | ab Werk |
|---|---|---|
| Ziel | Ort, zu dem der Pfeil zeigt | Kreisstadt mit Nummer, Nachbarort ohne |
| Entfernung | in km, 0 = keine Angabe | 12 mit Nummer, 4 ohne |
| Nummer | Nummer der Bundesstraße, leer = ohne | 999 an `NDS_Pfeilwegweiser_Bundesstrasse_Links`, `NDS_Pfeilwegweiser_Bundesstrasse_Rechts` und der oberen Tafel von `NDS_Pfeilwegweiser_Doppelt`, sonst leer |
| Weiss | weißer statt gelber Grund (Zeichen 419) | aus |

### Vorwegweiser

Baustein `NDS_VorwegweiserComponent`, sitzt an der Tafel.

| Feld | Bedeutung | ab Werk |
|---|---|---|
| Geradeaus | Ziel geradeaus, leer = der Arm entfällt | Kreisstadt |
| Links | Ziel links, leer = der Arm entfällt | Nachbarort |
| Rechts | Ziel rechts, leer = der Arm entfällt | Heidehof |
| Nummer Geradeaus, Nummer Links, Nummer Rechts | nur eintragen, wenn dieser Arm eine Bundesstraße ist | leer |

### Nummernschild

Baustein `NDS_NummernschildComponent`, sitzt an der Tafel. Einziges Feld: Nummer, ab Werk 999.

### Stationszeichen

Baustein `NDS_StationszeichenComponent`, sitzt am Leitpfosten. Setzt der Generator die Pfosten, füllt er diese Felder selbst.

| Feld | Bedeutung | ab Werk |
|---|---|---|
| Abschnitt | Nummer des Abschnitts | 10 |
| Station | in Metern, 1400 wird zu 1,4 und klein 00 | 1400 |
| Ortsdurchfahrt | OD statt der Abschnittsnummer | aus |
| Klasse | B, L oder K | neu B, gebraucht L |
| Nummer | Nummer der Straße, höchstens drei Ziffern | 999 |
| Kreis | Kennzeichen des Kreises | XX |
| Land | Kopfzeile | NIEDERSACHSEN |
| Seiten Tauschen | vertauscht die beiden Tafeln | aus |

### Ansicht im World Editor


Die Felder unter "(Technik)" gehören zum Modell und bleiben, wie sie sind. Im World Editor erscheint nur eine Vorschau in Prüfschrift, von vorn und bis 50 m
Entfernung. Sonst ist die Schildfläche dort schwarz. Das echte Schriftbild zeigt der Spielmodus. Als Game Master lassen sich die Texte nicht ändern.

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
| Abschnitt, Station Anfang | Nummer des Abschnitts, Station am ersten Punkt der Linie in Metern | 10 und 0 |
| Klasse, Nummer, Kreis | Straße auf den Stationszeichen | neu B 999, gebraucht L 999, Kreis XX |

Lücken entstehen am Punkt der Linie: unter `Data` ein `PrefabGeneratorPointData` mit ausgeschaltetem `Generate`. Von diesem Punkt bis zum nächsten stehen dann an beiden
Rändern keine Pfosten.
