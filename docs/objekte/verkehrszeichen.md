# Verkehrszeichen

![Tempo 70 über Überholverbot auf beiden Seiten einer Landstraße im Spiel](../bilder/verkehrszeichen/strasse_tempo70.jpg)

## Was ist das?

Die Zeichen, die an einer Bundesstraße und ihren Einmündungen stehen: Vorfahrt, Tempo, Überholverbot. Die Nummern stammen aus der Straßenverkehrs-Ordnung und gelten in ganz
Deutschland. Alle Tafeln sind flache Bleche mit reflektierender Folie an einem verzinkten Rohrpfosten.

| Wort | Bedeutung |
|---|---|
| Knoten | Kreuzung oder Einmündung |
| Einmündung | eine Straße endet an einer anderen |
| Nebenstraße | die Straße, die am Knoten warten muss |
| außerorts, innerorts | außerhalb und innerhalb der gelben Ortstafeln |
| Streckenverbot | ein Verbot, das von seinem Schild bis zu einem Ende-Schild gilt: Tempo und Überholen |
| Fahrbahn | hier: der Asphalt, gemessen bis zu seiner Kante |

In der Spalte „Beleg“ steht, worauf eine Angabe beruht: **belegt** mit Nummer der Quelle, **Praxis** (üblich, ohne Vorschrift) oder **geschätzt**.

## Wie funktioniert das System?

![Bedeutung der Zeichen](../bilder/verkehrszeichen/bedeutung.svg)

| Zeichen | Bedeutung | Beleg |
|---|---|---|
| 306 | Vorfahrtstraße, bis 205, 206 oder 307 kommt. Außerorts darf man auf ihrer Fahrbahn nicht parken. | belegt [4] |
| 301 | Vorfahrt nur am nächsten Knoten | belegt [4] |
| 205, 206 | Vorfahrt gewähren, bei 206 vorher halten | belegt [3] |
| 102 | Kreuzung oder Einmündung, an der rechts vor links gilt | belegt [2] |
| 274 | Höchstgeschwindigkeit, ab dem Schild | belegt [3] |
| 276, 277 | Überholverbot für alle Kraftfahrzeuge, für solche über 3,5 t | belegt [3] |
| 278, 280, 281 | Ende genau eines Verbots: Tempo, 276, 277 | belegt [3] |
| 282 | Ende aller Streckenverbote | belegt [3] |

**Vorfahrt ist immer ein Paar.** Hat eine Straße 306 oder 301, bekommt jede einmündende Straße 205 oder 206 (belegt [1]). Einzige
Ausnahme: Feld- und Waldwege, die man als solche erkennt, bleiben ohne Schild (belegt [1]). Wer aus ihnen kommt, muss ohnehin warten (belegt [6]).

**Ein Verbot endet nicht am Knoten.** Tempo 70 gilt über die Einmündung hinweg, bis 278 oder 282 kommt (Folgerung aus [3]). Wer aus der Nebenstraße einbiegt, sieht das
Schild nicht; bei 200 m Reststrecke ist das vertretbar, bei längeren Strecken steht hinter dem Knoten noch einmal 70 (belegt [1], Länge geschätzt).

**Durchgerechnet:** Auf einer Bundesstraße mit 100 km/h steht 200 m vor der Einmündung 70 über Überholverbot, 200 m dahinter 282. Bei 70 km/h fährt man rund 19 m in der Sekunde,
für die 400 m dazwischen also gut 20 Sekunden.

### Größe

Sie richtet sich nach dem Tempo, das am Schild erlaubt ist (belegt [1]).

| Form | Größe in der Mod | wofür |
|---|---|---|
| Kreis | 600 mm | über 20 bis 80 km/h |
| Kreis | 750 mm | über 80 km/h, also auch das erste „70“ auf einer Straße mit 100 |
| Dreieck | 900 mm Seitenlänge | 50 bis 100 km/h |
| Quadrat | 600 mm Seitenlänge | 50 bis 100 km/h |
| Achteck | 900 mm | Zuordnung geschätzt |

Ein Schild auf der Rückseite eines anderen bekommt dessen Größe, weil es am selben Pfosten sitzt (geschätzt).

## Wo stehen sie?

![Lageplan einer Einmündung](../bilder/verkehrszeichen/lageplan.svg)

| 306 gleich hinter der Einmündung | 205 an der Nebenstraße |
|---|---|
| ![Vorfahrtstraße rechts hinter der Eckrundung](../bilder/verkehrszeichen/strasse_306.jpg) | ![Vorfahrt gewähren rechts vor der Einmündung](../bilder/verkehrszeichen/strasse_205.jpg) |

Längs der Straße zählen die Maße ab der Mitte des Knotens, bei 306 ab dem Ende der Eckrundung, bei 205 und 206 vom Pfosten bis zur
Asphaltkante der anderen Straße.

| Zeichen | Standort | Beleg |
|---|---|---|
| 274, 276 | dort, wo das Verbot beginnt; vor einem Knoten rund 200 m, rechts | belegt [5] / Maß geschätzt |
| 276 | außerorts auf beiden Straßenseiten, samt der 274 am selben Pfosten | belegt [1] |
| 306 | außerorts gleich hinter jedem Knoten, dessen Nebenstraße 205 oder 206 hat, rechts: rund 5 m hinter dem Ende der Eckrundung. Steht dort ein Pfeilwegweiser, ein paar Meter dahinter. Innerorts davor. | belegt [1] / Maß und Wiederholung geschätzt |
| 301 | unmittelbar vor dem Knoten, rechts. Für Straßen, die nur an einzelnen Knoten Vorfahrt haben, zum Beispiel eine Kreisstraße an einer Dorfstraße. | belegt [1] / Beispiel geschätzt |
| 205, 206 | an der Nebenstraße, rund 5 m vor der anderen Straße, rechts | belegt [1] / Maß geschätzt |
| 206 statt 205 | nur bei schlechter Sicht oder besonderer Gefahr, dann mit Haltlinie: weißer Balken quer über die eigene Fahrspur (nicht Teil der Mod) | belegt [1] |
| 102 | 150 bis 250 m vor dem Knoten, rechts; nur in den Zufahrten, in denen man die Straße von rechts schlecht erkennt | belegt [1] [5] |
| 278 bis 282 | dort, wo das Verbot endet, rechts; am Knoten rund 200 m dahinter | geschätzt |

**Unterbrochene Mittellinie:** 70 über Überholverbot rechts und links. Das linke Schild ist die Ausführung mit `_282` im Namen: Auf seiner Rückseite steht das Ende für die Gegenrichtung,
denn wer vom Knoten wegfährt, sieht es rechts.

**Durchgezogene Mittellinie:** Sie verbietet das Überholen schon, das Überholverbot entfällt (belegt [1]). Dann steht rechts nur `NDS_Zeichen_274_70_D750` und 200 m hinter dem Knoten, wieder rechts
an eigenem Pfosten, `NDS_Zeichen_278_70_D600`.

![Höhen und Abstände](../bilder/verkehrszeichen/schnitt.svg)

| Regel | Beleg |
|---|---|
| Unterkante 2,00 m über der Fahrbahn, über einem Radweg 2,20 m. Liegt der Boden am Pfosten tiefer als die Fahrbahn, das Schild um diesen Unterschied anheben. | belegt [1] / Folgerung |
| Außerorts 1,50 m Abstand zur Fahrbahn, innerorts 0,50 m, gemessen bis zur Schildkante. | belegt [1] / Praxis |
| Höchstens drei Zeichen an einem Pfosten, höchstens zwei Verbote für dieselbe Richtung. | belegt [1] |
| 205, 206 und 102 stehen allein am Pfosten. | belegt [1] / Folgerung |
| Quer zur Straße, die Vorderseite zum Fahrer. | belegt [1] |

## Wo stehen sie nicht?

![Falsch und richtig](../bilder/verkehrszeichen/falsch_richtig.svg)

- 301 und 102 stehen nicht an einer Bundesstraße: Dort gilt 306.
- 102 passt nur an kleine Straßen ohne Vorfahrtschilder, zum Beispiel zwei Dorfstraßen oder Straßen auf dem Übungsplatz. An einem Feld- oder Waldweg gilt kein rechts vor links (belegt [6]).
- „100“ hebt kein „70“ auf, dafür gibt es 278 und 282 (geschätzt).
- So wenige Schilder wie möglich (belegt [1]). Was man ohnehin sieht, braucht keines.

## So geht es im World Editor

1. Prefab aus `Prefabs/NDS_Schilder/Verkehrszeichen` an den Straßenrand ziehen. Der Ursprung liegt auf Geländehöhe in der Mitte des Pfostens, die Höhe stimmt also von selbst.
2. Drehen: Fahrtrichtung + 180 Grad. Führt die Straße nach Osten (90 Grad), bekommt das Schild für diese Richtung 270 Grad.
   In einer Kurve zählt die Richtung, aus der man das Schild rund 50 m vorher sieht. Liegt der Standort mitten in einer engen Kurve, das Schild besser auf die Gerade davor setzen (geschätzt).
3. Abstand: Die Pfostenmitte steht 1,80 m neben der Fahrbahn bei Kreisen mit 600 mm, 1,90 m bei 750 mm, 1,95 m bei Dreieck, Quadrat und Achteck. Das ergibt 1,50 m bis zur Schildkante.
   Innerorts 1,00 m weniger. Gemessen wird bis zu der Asphaltkante, die an dieser Stelle wirklich da ist: An einem Knoten rundet sie sich aus, dort rückt 205 mit nach außen.
4. Alter einstellen: Feld `Zustand` am Baustein `NDS_VerfallComponent` auf SAUBER, GEBRAUCHT oder STARK_VERWITTERT. Es gilt für das ganze Schild.
5. Stehen zwei gleiche runde Schilder nebeneinander, wählt der Schmutz sein Muster nach dem Standort. Sehen beide trotzdem gleich aus, an einer Tafel das Feld `Muster` von Hand wählen.

Im Game Master stehen die Schilder unter den Namen „Tempo 70“, „Vorfahrtstraße“ und so weiter, jeweils auch mit dem Zusatz „gebraucht“.

## Was gehört zusammen?

| Zeichen | Prefab | im Game Master |
|---|---|---|
| 274 | `NDS_Zeichen_274_30_D600`, `NDS_Zeichen_274_50_D600`, `NDS_Zeichen_274_60_D600`, `NDS_Zeichen_274_70_D750`, `NDS_Zeichen_274_80_D750`, `NDS_Zeichen_274_100_D750`; jede Zahl auch in der anderen Größe | 30 bis 60 in 600 mm, ab 70 in 750 mm |
| 278 | `NDS_Zeichen_278_50_D600`, `NDS_Zeichen_278_70_D750`, `NDS_Zeichen_278_80_D750`; jede Zahl auch in der anderen Größe | 50 in 600 mm, ab 70 in 750 mm |
| 276, 277, 280, 281, 282 | `NDS_Zeichen_276_D750`, `NDS_Zeichen_277_D750`, `NDS_Zeichen_280_D750`, `NDS_Zeichen_281_D750`, `NDS_Zeichen_282_D750`; jedes auch mit `_D600` | 750 mm |
| 102, 205, 206, 301, 306 | `NDS_Zeichen_102`, `NDS_Zeichen_205`, `NDS_Zeichen_206`, `NDS_Zeichen_301`, `NDS_Zeichen_306` | ja |
| Tempo 70 über Überholverbot | `NDS_Zeichen_274_70_276_D600`, `NDS_Zeichen_274_70_276_D750` | 750 mm |
| dasselbe, auf der Rückseite 282 | `NDS_Zeichen_274_70_276_282_D600`, `NDS_Zeichen_274_70_276_282_D750` | 750 mm |

- An einer neuen Bundesstraße stehen saubere Schilder, an Kreis- und Dorfstraßen gebrauchte. Es zählt die Straße, an der das Schild steht. Stark verwitterte sind Ausnahmen (geschätzt).
- „Gebraucht“ ist kein eigenes Prefab, sondern das Feld `Zustand`. Nur im Game Master gibt es dafür einen eigenen Eintrag.
- Andere Zusammenstellungen: Pfosten und Tafeln liegen einzeln in `Baukasten` und `Baukasten/Zeichen`. Tafeln mit `_D750` oder `_Rohr76` im
  Namen gehören an den dicken Pfosten (76 mm), alle anderen an den dünnen (60 mm).
- Wegweiser und Nummernschild am selben Knoten: Seite [Wegweiser](wegweiser.md).

## Quellen

1. Allgemeine Verwaltungsvorschrift zur StVO, Stand 2025:
   [verwaltungsvorschriften-im-internet.de](https://www.verwaltungsvorschriften-im-internet.de/bsvwvbund_26012001_S3236420014.htm)
2. StVO Anlage 1, Gefahrzeichen: [Anlage 1](https://www.gesetze-im-internet.de/stvo_2013/anlage_1.html)
3. StVO Anlage 2, Vorschriftzeichen: [Anlage 2](https://www.gesetze-im-internet.de/stvo_2013/anlage_2.html)
4. StVO Anlage 3, Richtzeichen: [Anlage 3](https://www.gesetze-im-internet.de/stvo_2013/anlage_3.html)
5. StVO §§ 40 und 41: [§ 40](https://www.gesetze-im-internet.de/stvo_2013/__40.html), [§ 41](https://www.gesetze-im-internet.de/stvo_2013/__41.html)
6. StVO § 8, Vorfahrt: [§ 8](https://www.gesetze-im-internet.de/stvo_2013/__8.html)

> **Nicht belegt:** Für den Abstand von 306 hinter dem Knoten, 205 vor dem Fahrbahnrand und den Vorlauf von Tempo 70 vor einer Einmündung nennt keine der Quellen ein Metermaß. Auch eine eigene Regel
> für Niedersachsen ist nicht gefunden. Die Farben sind für das Licht im Spiel eingemessen, nicht nach der Farbnorm.
