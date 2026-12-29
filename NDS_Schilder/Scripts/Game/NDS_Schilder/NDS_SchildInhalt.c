//! Inhalt-Bausteine: sitzen am Eltern-Entity einer Aufstellung und liefern den Schildflaechen ihren Inhalt.
//! Der Kartenbauer stellt hier nur ein, was auf dem Schild steht (Ortsname, Entfernung ...). Lage, Schriftgroessen und Raender
//! stehen als Regel im Skript und folgen den Zeichnungen der StVO-Zeichen. Alle Masse in mm ab linker oberer Ecke, y nach unten.

//------------------------------------------------------------------------------------------------
//! Kurzformen zum Anlegen von Elementen im Skript (new setzt die Vorgaben der Attribute nicht)
class NDS_SchildBau
{
	//------------------------------------------------------------------------------------------------
	static Color Gelb()
	{
		return new Color(0.941, 0.792, 0, 1);
	}

	//------------------------------------------------------------------------------------------------
	static Color Schwarz()
	{
		return new Color(0.106, 0.106, 0.106, 1);
	}

	//------------------------------------------------------------------------------------------------
	static Color Rot()
	{
		return new Color(0.757, 0.071, 0.11, 1);
	}

	//------------------------------------------------------------------------------------------------
	static Color Weiss()
	{
		return new Color(0.945, 0.941, 0.918, 1);
	}

	//------------------------------------------------------------------------------------------------
	static Color Blau()
	{
		return new Color(0, 0.325, 0.529, 1);
	}

	//------------------------------------------------------------------------------------------------
	static NDS_SchildText Text(string text, float x, float y, float hoehe, float breite = 0, NDS_ESchildAusrichtung ausrichtung = NDS_ESchildAusrichtung.MITTE, Color farbe = null, int gruppe = 0)
	{
		NDS_SchildText t = new NDS_SchildText();
		t.m_fX = x;
		t.m_fY = y;
		t.m_sText = text;
		t.m_fSchrifthoehe = hoehe;
		t.m_fMaxBreite = breite;
		t.m_eAusrichtung = ausrichtung;
		t.m_iGruppe = gruppe;
		if (farbe)
			t.m_Farbe = farbe;
		else
			t.m_Farbe = Schwarz();

		return t;
	}

	//------------------------------------------------------------------------------------------------
	static NDS_SchildEntfernung Entfernung(float wert, float x, float y, float hoehe, float breite = 0, NDS_ESchildAusrichtung ausrichtung = NDS_ESchildAusrichtung.RECHTS, Color farbe = null, string einheit = "km")
	{
		NDS_SchildEntfernung t = new NDS_SchildEntfernung();
		t.m_fX = x;
		t.m_fY = y;
		t.m_fWert = wert;
		t.m_sEinheit = einheit;
		t.m_fSchrifthoehe = hoehe;
		t.m_fMaxBreite = breite;
		t.m_eAusrichtung = ausrichtung;
		if (farbe)
			t.m_Farbe = farbe;
		else
			t.m_Farbe = Schwarz();

		return t;
	}

	//------------------------------------------------------------------------------------------------
	//! rand > 0: nur ein Rahmen dieser Breite
	static NDS_SchildFlaeche Flaeche(float x, float y, float breite, float hoehe, float radius = 0, float rand = 0, Color farbe = null)
	{
		NDS_SchildFlaeche f = new NDS_SchildFlaeche();
		f.m_fX = x;
		f.m_fY = y;
		f.m_fBreite = breite;
		f.m_fHoehe = hoehe;
		f.m_fRadius = radius;
		f.m_fRand = rand;
		if (farbe)
			f.m_Farbe = farbe;
		else
			f.m_Farbe = Schwarz();

		return f;
	}

	//------------------------------------------------------------------------------------------------
	//! Rand eines Zeichens: aussen der Kontraststreifen in Grundfarbe, dann der Rand
	static NDS_SchildFlaeche Rahmen(float breite, float hoehe, float kontrast, float rand, float radius, Color farbe = null)
	{
		return Flaeche(breite * 0.5, hoehe * 0.5, breite - 2 * kontrast, hoehe - 2 * kontrast, radius - kontrast, rand, farbe);
	}

	//------------------------------------------------------------------------------------------------
	static NDS_SchildPfeil Pfeil(float x, float y, float winkel, float laenge, float spitze, float schaft, bool iso = true, Color farbe = null)
	{
		NDS_SchildPfeil p = new NDS_SchildPfeil();
		p.m_fX = x;
		p.m_fY = y;
		p.m_fWinkel = winkel;
		p.m_fLaenge = laenge;
		p.m_fSpitze = spitze;
		p.m_fSchaft = schaft;
		p.m_bIso = iso;
		if (farbe)
			p.m_Farbe = farbe;
		else
			p.m_Farbe = Schwarz();

		return p;
	}

	//------------------------------------------------------------------------------------------------
	//! ISO-Pfeil der Wegweiser: Spitze so breit wie der Pfeil lang, Schaft 1/5 der Laenge
	static NDS_SchildPfeil IsoPfeil(float x, float y, float winkel, float laenge, Color farbe = null)
	{
		return Pfeil(x, y, winkel, laenge, laenge, laenge / 14 * 2.8, true, farbe);
	}

	//------------------------------------------------------------------------------------------------
	static NDS_SchildLinie Linie(notnull array<vector> punkte, float staerke, Color farbe = null, float spitze = 0)
	{
		NDS_SchildLinie l = new NDS_SchildLinie();
		l.m_fX = 0;
		l.m_fY = 0;
		l.m_aPunkte = {};
		l.m_aPunkte.Copy(punkte);
		l.m_fStaerke = staerke;
		l.m_fSpitze = spitze;
		if (farbe)
			l.m_Farbe = farbe;
		else
			l.m_Farbe = Schwarz();

		return l;
	}

	//------------------------------------------------------------------------------------------------
	static NDS_SchildVieleck Vieleck(notnull array<vector> punkte, Color farbe = null)
	{
		NDS_SchildVieleck v = new NDS_SchildVieleck();
		v.m_fX = 0;
		v.m_fY = 0;
		v.m_aPunkte = {};
		v.m_aPunkte.Copy(punkte);
		if (farbe)
			v.m_Farbe = farbe;
		else
			v.m_Farbe = Schwarz();

		return v;
	}
}

//------------------------------------------------------------------------------------------------
[ComponentEditorProps(category: "NDS_Schilder", description: "Grundform der Inhalt-Bausteine", visible: false)]
class NDS_SchildInhaltComponentClass : ScriptComponentClass
{
}

//! Grundform. Abgeleitete Bausteine fuellen Erzeuge().
class NDS_SchildInhaltComponent : ScriptComponent
{
	//------------------------------------------------------------------------------------------------
	//! \param flaeche Nummer der Schildflaeche (Attribut der Flaeche)
	//! \param elemente wird gefuellt
	//! \param grund Grundfarbe der Flaeche
	//! \return false, wenn diese Flaeche ihren eigenen Inhalt behalten soll
	bool Erzeuge(int flaeche, notnull array<ref NDS_SchildElement> elemente, out Color grund)
	{
		return false;
	}

	//------------------------------------------------------------------------------------------------
	//! Alle Flaechen der Aufstellung neu zeichnen (nach einer Aenderung per Skript)
	void ZeichneNeu()
	{
		ZeichneKinder(GetOwner(), 0);
	}

	//------------------------------------------------------------------------------------------------
	//! Die Schildflaechen haengen als Kinder an den Tafeln, die Tafeln am Gestell: alle Ebenen darunter durchgehen
	protected void ZeichneKinder(IEntity eltern, int tiefe)
	{
		IEntity kind = eltern.GetChildren();
		while (kind)
		{
			NDS_SchildFlaecheComponent f = NDS_SchildFlaecheComponent.Cast(kind.FindComponent(NDS_SchildFlaecheComponent));
			if (f)
				f.ZeichneNeu();
			else if (tiefe < 3 && !kind.FindComponent(NDS_SchildInhaltComponent))
				ZeichneKinder(kind, tiefe + 1);

			kind = kind.GetSibling();
		}
	}
}

//------------------------------------------------------------------------------------------------
[ComponentEditorProps(category: "NDS_Schilder", description: "Ortstafel: Ortsname, Zusatz, naechster Ort, Entfernung")]
class NDS_OrtstafelComponentClass : NDS_SchildInhaltComponentClass
{
}

//! Ortstafel 900 x 600 mm: Flaeche 0 = Zeichen 310 (Ortseingang), Flaeche 1 = Zeichen 311 (Ortsende).
//! Kontraststreifen 10, Rand 15, Eckradius 37,5; Schrift 160 / 70 mm, Rueckseite 110 / 63 mm, roter Balken 72 mm.
class NDS_OrtstafelComponent : NDS_SchildInhaltComponent
{
	[Attribute("Musterdorf", UIWidgets.EditBox, "Ortsname (Vorderseite gross, Rueckseite durchgestrichen)", category: "Ortstafel")]
	protected string m_sOrtsname;

	[Attribute("Kreis Musterkreis", UIWidgets.EditBox, "Zeile unter dem Ortsnamen: Gemeinde oder Landkreis. Leer = nur der Ortsname", category: "Ortstafel")]
	protected string m_sZusatz;

	[Attribute("Nachbarort", UIWidgets.EditBox, "Rueckseite: naechster Ort", category: "Ortstafel")]
	protected string m_sNaechsterOrt;

	[Attribute("4", UIWidgets.EditBox, "Rueckseite: Entfernung zum naechsten Ort in km. 0 = keine Angabe", params: "0 999 0.1", category: "Ortstafel")]
	protected float m_fEntfernung;

	[Attribute("1", UIWidgets.CheckBox, "Rueckseite: Pfeil neben dem naechsten Ort", category: "Ortstafel")]
	protected bool m_bPfeil;

	[Attribute("0", UIWidgets.EditBox, "Rueckseite: Richtung des Pfeils in Grad (0 = geradeaus, 90 = rechts, -90 = links)", params: "-180 180 1", category: "Ortstafel")]
	protected float m_fPfeilWinkel;

	protected static const float B = 900;
	protected static const float H = 600;

	//------------------------------------------------------------------------------------------------
	//! Texte zur Laufzeit setzen (wirkt auf dem Rechner, auf dem es aufgerufen wird)
	void SetzeTexte(string ortsname, string zusatz, string naechsterOrt, float entfernung)
	{
		m_sOrtsname = ortsname;
		m_sZusatz = zusatz;
		m_sNaechsterOrt = naechsterOrt;
		m_fEntfernung = entfernung;
		ZeichneNeu();
	}

	//------------------------------------------------------------------------------------------------
	override bool Erzeuge(int flaeche, notnull array<ref NDS_SchildElement> elemente, out Color grund)
	{
		grund = NDS_SchildBau.Gelb();
		if (flaeche == 0)
		{
			elemente.Insert(NDS_SchildBau.Rahmen(B, H, 10, 15, 37.5));
			if (m_sZusatz.IsEmpty())
			{
				elemente.Insert(NDS_SchildBau.Text(m_sOrtsname, 450, 300, 160, 790));
			}
			else
			{
				elemente.Insert(NDS_SchildBau.Text(m_sOrtsname, 450, 216, 160, 790));
				elemente.Insert(NDS_SchildBau.Text(m_sZusatz, 450, 412, 70, 790));
			}

			return true;
		}

		// Ortsende: unten der Ortsname unter dem roten Balken, oben der naechste Ort
		elemente.Insert(NDS_SchildBau.Text(m_sOrtsname, 450, 442, 160, 790));
		array<vector> balken = {Vector(-38, 605.5, 0), Vector(939, 286.5, 0)};
		elemente.Insert(NDS_SchildBau.Linie(balken, 72, NDS_SchildBau.Rot()));
		elemente.Insert(NDS_SchildBau.Flaeche(450, 150, 900, 300, 0, 0, NDS_SchildBau.Gelb()));
		elemente.Insert(NDS_SchildBau.Flaeche(450, 300, 862, 15));

		float breite = 780;
		if (m_bPfeil)
			breite = 560;

		float x = 75 + breite * 0.5;
		if (m_fEntfernung > 0)
		{
			elemente.Insert(NDS_SchildBau.Text(m_sNaechsterOrt, x, 108, 110, breite));
			elemente.Insert(NDS_SchildBau.Entfernung(m_fEntfernung, x, 224, 63, 0, NDS_ESchildAusrichtung.MITTE));
		}
		else
		{
			elemente.Insert(NDS_SchildBau.Text(m_sNaechsterOrt, x, 160, 110, breite));
		}

		if (m_bPfeil)
			elemente.Insert(NDS_SchildBau.Pfeil(770, 146, m_fPfeilWinkel, 194, 111, 26, true));

		elemente.Insert(NDS_SchildBau.Rahmen(B, H, 10, 15, 37.5));
		elemente.Insert(NDS_SchildBau.Flaeche(450, 300, 900, 600, 37.5, 10, NDS_SchildBau.Gelb()));
		return true;
	}
}
