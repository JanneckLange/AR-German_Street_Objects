//! Zusatzzeichen mit einstellbarer Zahl: 1001-30 ("auf 500 m", mit zwei Pfeilen) und 1004-30 ("in 200 m", ohne Pfeile).
//! Das feste Bild der Tafel zeigt das ganze Schild ohne die Zahl. Davor liegt in Sichtweite die gezeichnete Flaeche mit dem ganzen Schild und der Zahl;
//! Weiss und Schwarz sind deshalb so gewaehlt, dass Flaeche und festes Bild im Spiel gleich hell sind.
//! Masse aus den Vorlagen der StVO-Zeichen (600 x 330 mm, groessere Tafeln im gleichen Verhaeltnis), objekte\verkehrszeichen_ort\masse.md.

//------------------------------------------------------------------------------------------------
[ComponentEditorProps(category: "NDS_Schilder", description: "Zusatzzeichen: Zahl und Einheit, zum Beispiel 500 m")]
class NDS_ZusatzzahlComponentClass : NDS_SchildInhaltComponentClass
{
}

class NDS_ZusatzzahlComponent : NDS_SchildInhaltComponent
{
	[Attribute("500 m", UIWidgets.EditBox, "Was auf dem Zusatzzeichen steht, zum Beispiel 500 m oder 1,2 km. Lange Angaben werden kleiner", category: "Zusatzzeichen")]
	protected string m_sText;

	[Attribute("750", UIWidgets.EditBox, "Breite der Tafel in mm (gehoert zum Modell)", category: "Schild (Technik)")]
	protected float m_fBreite;

	[Attribute("412", UIWidgets.EditBox, "Hoehe der Tafel in mm (gehoert zum Modell)", category: "Schild (Technik)")]
	protected float m_fHoehe;

	[Attribute("1", UIWidgets.CheckBox, "Pfeile links und rechts (1001-30). Ohne Pfeile steht die Zahl groesser in der Mitte (1004-30)", category: "Schild (Technik)")]
	protected bool m_bPfeile;

	protected static const float VORLAGE = 600;		//!< Breite der Vorlage, auf die sich die Masse unten beziehen
	protected static const float PFEILMITTE = 210.35;	//!< Mitte der Pfeile neben der Schildmitte

	//------------------------------------------------------------------------------------------------
	//! Weiss der Folie: im Spiel so hell wie #e7e7e3 im festen Bild (die Schildflaeche wird mit 0,8 abgedunkelt)
	protected static Color Weiss()
	{
		return new Color(0.9995, 0.9995, 0.982, 1);
	}

	//------------------------------------------------------------------------------------------------
	//! Schwarz der Folie: wie #141414 im festen Bild
	protected static Color Schwarz()
	{
		return new Color(0.116, 0.116, 0.116, 1);
	}

	//------------------------------------------------------------------------------------------------
	//! Angabe zur Laufzeit setzen (wirkt auf dem Rechner, auf dem es aufgerufen wird)
	void SetzeText(string text)
	{
		m_sText = text;
		ZeichneNeu();
	}

	//------------------------------------------------------------------------------------------------
	//! Senkrechter Pfeil in einem Stueck. Der erste Punkt ist die Spitze: von ihr aus sind alle Ecken auf geradem Weg erreichbar
	protected NDS_SchildVieleck Pfeil(float x, float y, float k)
	{
		array<vector> p = {
			Vector(x, y - 87.5 * k, 0),
			Vector(x + 39.35 * k, y - 48.1 * k, 0),
			Vector(x + 39.35 * k, y - 20 * k, 0),
			Vector(x + 11.3 * k, y - 48.1 * k, 0),
			Vector(x + 11.3 * k, y + 87.5 * k, 0),
			Vector(x - 11.3 * k, y + 87.5 * k, 0),
			Vector(x - 11.3 * k, y - 48.1 * k, 0),
			Vector(x - 39.35 * k, y - 20 * k, 0),
			Vector(x - 39.35 * k, y - 48.1 * k, 0)
		};
		return NDS_SchildBau.Vieleck(p, Schwarz());
	}

	//------------------------------------------------------------------------------------------------
	override bool Erzeuge(int flaeche, notnull array<ref NDS_SchildElement> elemente, out Color grund)
	{
		grund = Weiss();
		float k = m_fBreite / VORLAGE;
		float x = m_fBreite * 0.5;
		float y = m_fHoehe * 0.5;
		elemente.Insert(NDS_SchildBau.Rahmen(m_fBreite, m_fHoehe, 10 * k, 15 * k, 40 * k, Schwarz()));
		if (!m_bPfeile)
		{
			elemente.Insert(NDS_SchildBau.Text(m_sText, x, y, 140 * k, 500 * k, NDS_ESchildAusrichtung.MITTE, Schwarz(), 1));
			return true;
		}

		elemente.Insert(Pfeil(x - PFEILMITTE * k, y, k));
		elemente.Insert(Pfeil(x + PFEILMITTE * k, y, k));
		elemente.Insert(NDS_SchildBau.Text(m_sText, x, y + 22 * k, 114 * k, 320 * k, NDS_ESchildAusrichtung.MITTE, Schwarz(), 1));
		return true;
	}
}
