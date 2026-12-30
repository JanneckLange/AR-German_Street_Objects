# Ortstafeln

![Ortstafel im Rohrrahmen, Vorderseite](../bilder/ortstafeln/rohrrahmen_vorn.jpg)

## Was ist das?

Die gelbe Ortstafel (Zeichen 310) steht an jedem Eingang einer geschlossenen Ortschaft. Ab hier gelten innerorts 50 km/h. Ihre Rückseite ist die
Ortsendetafel (Zeichen 311): Sie zeigt, welcher Ort hier endet und welcher als nächster kommt.

## Wie funktioniert das System?

![Vorderseite und Rückseite mit Erklärung](../bilder/ortstafeln/tafel.svg)

| Zeile | Bedeutung | Beispiel |
|---|---|---|
| Vorderseite oben | amtlicher Name des Ortes | Musterdorf |
| Vorderseite unten | Landkreis, oder die Gemeinde bei einem Ortsteil | Kreis Musterkreis |
| Rückseite oben | nächster Ort an dieser Straße, Entfernung in ganzen Kilometern | Nachbarort, 4 km |
| Rückseite unten | Ort, der hier endet, rot durchgestrichen | Musterdorf |

**Durchgerechnet:** Zwischen Musterdorf und Nachbarort liegen 4 km. Am Ortsausgang von Musterdorf steht auf der Rückseite "Nachbarort 4 km". Am
Ortsausgang von Nachbarort steht in Gegenrichtung "Musterdorf 4 km". Beide Orte brauchen also je Straße eine eigene Tafel mit eigenen Texten.

Heißt der Kreis wie der Ort, bleibt die zweite Zeile leer.

## Wo steht sie?

![Lageplan mit Ortstafeln an beiden Ortseingängen](../bilder/ortstafeln/lageplan.svg)

| Regel | Beleg |
|---|---|
| Dort, wo die zusammenhängende Bebauung auf einer der beiden Straßenseiten erkennbar beginnt. Die Gemeindegrenze spielt keine Rolle. | belegt [1] |
| "Zusammenhängend" zählt nur, was von dieser Straße erschlossen ist, also Zufahrt oder Tür zur Straße hat. | belegt [1] |
| Rechts für den, der hineinfährt. Eine zweite Tafel links nur, wenn die rechte schlecht zu sehen ist. | belegt [1] |
| Etwa rechtwinklig zur Fahrbahn. | belegt [1] |
| 1,50 m zwischen der befestigten Fahrbahn und der nächsten Kante der Tafel, innerorts genügen 0,50 m. | belegt [1] |
| 0 bis 30 m vor der Grenze des ersten bebauten Grundstücks. | geschätzt, kein Maß vorgeschrieben |
| Auch auf kleinen öffentlichen Straßen. Auf gesperrten Wirtschaftswegen steht keine. | belegt [1] / geschätzt |

![Schnitt mit Höhen und Abständen](../bilder/ortstafeln/schnitt.svg)

Die Höhen stecken schon im Prefab: Auf den Boden setzen genügt.

![Ortseingang aus Fahrersicht: Ortstafel rechts vor den ersten Häusern, davor die letzten Leitpfosten](../bilder/ortstafeln/strasse_ortseingang.jpg)

Testaufstellung auf einer Karte des Spiels, mit den voreingestellten Texten.

## Wo steht sie nicht?

![Falsch und richtig](../bilder/ortstafeln/falsch_richtig.svg)

- Einzelhof, Streusiedlung und Häuser, die nur an einem Feldweg liegen: keine Ortstafel.
- Ortsumgehung, die am Ort vorbeiführt: keine Ortstafel.
- Leitpfosten enden an der Ortstafel, siehe [Leitpfosten](leitpfosten.md).

## So geht es im World Editor

1. Prefab wählen (Tabelle unten) und an die Straße ziehen. Der Ursprung liegt in der Mitte der Tafel: Von dort bis zum Asphalt sind es 2,00 m (1,50 m und die halbe Tafel).
2. Drehen: Ungedreht zeigt die Vorderseite nach Norden (+z). Sie muss zum einfahrenden Verkehr zeigen, also **Fahrtrichtung + 180 Grad**. Beispiel:
   Die Straße führt nach Osten (90 Grad) in den Ort, die Tafel bekommt 270 Grad.
3. Die Entity wählen und am Baustein `NDS_OrtstafelComponent` die Texte eintragen: Ortsname, Zusatz, nächster Ort, Entfernung.
4. Den Pfeil auf der Rückseite einstellen: 0 = geradeaus, 90 = rechts, -90 = links. Ohne Pfeil das Häkchen entfernen.
5. Am anderen Ende des Ortes dasselbe mit dem dortigen Nachbarort.
6. Alter einstellen: Feld `Zustand` am Baustein `NDS_VerfallComponent` der Aufstellung auf SAUBER, GEBRAUCHT oder STARK_VERWITTERT. An alte Dorfstraßen passen gebrauchte Tafeln (geschätzt).
7. Im Spielmodus ansehen: Der World Editor zeigt nur eine Vorschau in Prüfschrift, und zwar von vorn und bis 50 m Entfernung. Sonst ist die Tafel dort schwarz.

![World Editor: Ortstafel gewählt, rechts der Baustein mit seinen Textfeldern, in der Ansicht die Vorschau in Prüfschrift](../bilder/ortstafeln/editor.jpg)

## Was gehört zusammen?

| Einzelpfosten | Zwei Pfosten | Rohrrahmen, Rückseite |
|---|---|---|
| ![Ortstafel an einem Pfosten](../bilder/ortstafeln/einzelpfosten.jpg) | ![Ortstafel an zwei Pfosten](../bilder/ortstafeln/zwei_pfosten.jpg) | ![Rückseite der Ortstafel im Rohrrahmen](../bilder/ortstafeln/rohrrahmen_hinten.jpg) |

| Prefab | Aufbau | Breite | Unterkante |
|---|---|---|---|
| `NDS_Ortstafel_Rohrrahmen` | Tafel im gebogenen Rohrrahmen mit zwei Beinen | 1,02 m mit Rahmen | 1,00 m |
| `NDS_Ortstafel_Einzelpfosten` | zwei flache Tafeln, vorn und hinten an einem Pfosten | 0,90 m | 2,00 m |
| `NDS_Ortstafel_Zwei_Pfosten` | zwei Tafeln mit Randprofil an zwei Pfosten | 0,90 m | 2,00 m |

Alle drei tragen dieselben Texte und haben beide Seiten. Innerhalb eines Ortes am besten eine Bauart für alle Eingänge nehmen (geschätzt).
Über einem Radweg müsste die Unterkante 2,20 m hoch sein (belegt [1]). So hoch ist keine der drei: Die Tafel steht dann neben dem Weg.

## Quellen

1. Allgemeine Verwaltungsvorschrift zur StVO, zu den Zeichen 310 und 311 und zu §§ 39 bis 43:
   [verwaltungsvorschriften-im-internet.de](https://www.verwaltungsvorschriften-im-internet.de/bsvwvbund_26012001_S3236420014.htm)

> **Nicht belegt:** Eine eigene Regel für Niedersachsen und die dort übliche Bauart sind nicht gefunden. Geschätzt sind der Abstand zum ersten Haus und
> der Pfostenabstand bei zwei Pfosten. Gehen zwei Orte ineinander über, bleibt die Rückseite in Wirklichkeit leer (belegt [1]); das lässt sich an diesen
> Prefabs nicht einstellen.
