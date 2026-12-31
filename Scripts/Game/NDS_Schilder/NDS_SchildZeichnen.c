//! Frei einstellbares Schild: Elemente und Zeichner (Mod NDS_Schilder)
//! Das Bild der Schildflaeche entsteht erst im Spiel aus einer Liste von Elementen: Flaeche, Text, Entfernung, Pfeil, Linienpfeil, Bild.
//! Alle Masse sind Millimeter, gemessen von der linken oberen Ecke der Schildflaeche. Spaetere Elemente liegen ueber frueheren.
//! Das Material der Schildflaeche benutzt dafuer "$rendertarget" als BCRMap.

enum NDS_ESchildAusrichtung
{
	LINKS,
	MITTE,
	RECHTS
}

//------------------------------------------------------------------------------------------------
//! Ziel, auf das die Elemente eines Schildes zeichnen. Alle Angaben in Millimetern.
class NDS_SchildZeichner
{
	float m_fBreite;	//!< Schildflaeche in Millimetern
	float m_fHoehe;
	float m_fStauchung = 1;	//!< so breit wird die Schrift im Verhaeltnis zur Mittelschrift

	void Dreiecke(notnull array<float> punkte, notnull array<int> ecken, notnull Color farbe);
	void Text(string text, float x, float y, float schrifthoehe, float breite, NDS_ESchildAusrichtung ausrichtung, float drehung, notnull Color farbe);
	void Bild(ResourceName datei, string name, float x, float y, float breite, float hoehe, float drehung, notnull Color farbe);
	void Abschluss();	//!< nach dem letzten Element aufrufen
}

//------------------------------------------------------------------------------------------------
//! Zeichnet im Spiel in die Schildtextur
class NDS_SchildTexturZeichner : NDS_SchildZeichner
{
	WorkspaceWidget m_wFlaeche;
	Widget m_wInhalt;
	float m_fPixel;		//!< Bildpunkte je Millimeter, gilt fuer Zeichenbefehle
	float m_fEinheit;	//!< Oberflaechen-Einheiten je Millimeter
	protected ref array<ref array<ref CanvasWidgetCommand>> m_aBefehle = {};

	//! Je eine Vorlage fuer links, mittig und rechts
	protected static const ref array<ResourceName> VORLAGEN = {
		"{A72D4B6626FB573D}UI/layouts/NDS_Schilder/SchildZeile_Links.layout",
		"{1993730FCDB10CA6}UI/layouts/NDS_Schilder/SchildZeile.layout",
		"{785C1FC316B54414}UI/layouts/NDS_Schilder/SchildZeile_Rechts.layout"
	};
	protected static const float GROSSBUCHSTABE = 0.711;	//!< Hoehe der Grossbuchstaben im Verhaeltnis zur Schriftgroesse
	protected static const float GAMMA = 2.2;
	protected static const float SOCKEL = 10;	//!< Deckung des letzten, addierten Bildes, siehe Abschluss

	//------------------------------------------------------------------------------------------------
	//! Das Material liest die Schildtextur als lineare Farbe. Ohne Umrechnung wirken alle Farben blass und Gelb gruenlich.
	protected Color Farbe(notnull Color f)
	{
		return new Color(Math.Pow(f.R(), GAMMA), Math.Pow(f.G(), GAMMA), Math.Pow(f.B(), GAMMA), f.A());
	}

	//------------------------------------------------------------------------------------------------
	override void Dreiecke(notnull array<float> punkte, notnull array<int> ecken, notnull Color farbe)
	{
		CanvasWidget leinwand = CanvasWidget.Cast(m_wFlaeche.CreateWidget(WidgetType.CanvasWidgetTypeID, WidgetFlags.VISIBLE | WidgetFlags.BLEND, Color.White, 0, m_wInhalt));
		if (!leinwand)
			return;

		FrameSlot.SetAnchorMin(leinwand, 0, 0);
		FrameSlot.SetAnchorMax(leinwand, 1, 1);
		FrameSlot.SetOffsets(leinwand, 0, 0, 0, 0);
		TriMeshDrawCommand befehl = new TriMeshDrawCommand();
		befehl.m_iColor = Farbe(farbe).PackToInt();
		befehl.m_Indices = ecken;
		befehl.m_Vertices = {};
		int n = punkte.Count();
		for (int i = 0; i < n; i += 2)
		{
			befehl.m_Vertices.Insert(punkte[i] * m_fPixel / m_fStauchung);
			befehl.m_Vertices.Insert(punkte[i + 1] * m_fPixel);
		}

		array<ref CanvasWidgetCommand> liste = {};
		liste.Insert(befehl);
		m_aBefehle.Insert(liste);	// die Leinwand merkt sich nur einen Zeiger
		leinwand.SetDrawCommands(liste);
	}

	//------------------------------------------------------------------------------------------------
	override void Text(string text, float x, float y, float schrifthoehe, float breite, NDS_ESchildAusrichtung ausrichtung, float drehung, notnull Color farbe)
	{
		TextWidget feld = TextWidget.Cast(m_wFlaeche.CreateWidgets(VORLAGEN[ausrichtung], m_wInhalt));
		if (!feld)
			return;

		float groesse = schrifthoehe / GROSSBUCHSTABE * m_fEinheit;
		FrameSlot.SetAnchor(feld, 0, 0);
		FrameSlot.SetAlignment(feld, 0.5 * ausrichtung, 0.5);
		FrameSlot.SetSize(feld, breite * m_fEinheit / m_fStauchung, groesse * 1.5);
		FrameSlot.SetPos(feld, x * m_fEinheit / m_fStauchung, y * m_fEinheit);
		feld.SetDesiredFontSize(groesse);
		feld.SetMinFontSize(groesse * 0.35);
		feld.SetColor(Farbe(farbe));
		feld.SetText(text);
		if (drehung != 0)
		{
			feld.SetPivot(0.5 * ausrichtung, 0.5);
			feld.SetRotation(drehung);
		}
	}

	//------------------------------------------------------------------------------------------------
	override void Bild(ResourceName datei, string name, float x, float y, float breite, float hoehe, float drehung, notnull Color farbe)
	{
		ImageWidget bild = ImageWidget.Cast(m_wFlaeche.CreateWidget(WidgetType.ImageWidgetTypeID, WidgetFlags.VISIBLE | WidgetFlags.BLEND | WidgetFlags.STRETCH, Farbe(farbe), 0, m_wInhalt));
		if (!bild)
			return;

		if (name.IsEmpty())
			bild.LoadImageTexture(0, datei);
		else
			bild.LoadImageFromSet(0, datei, name);

		bild.SetImage(0);
		FrameSlot.SetAnchor(bild, 0, 0);
		FrameSlot.SetAlignment(bild, 0.5, 0.5);
		FrameSlot.SetSize(bild, breite * m_fEinheit / m_fStauchung, hoehe * m_fEinheit);
		FrameSlot.SetPos(bild, x * m_fEinheit / m_fStauchung, y * m_fEinheit);
		bild.SetPivot(0.5, 0.5);
		bild.SetRotation(drehung);
	}

	//------------------------------------------------------------------------------------------------
	//! Gleicher Glanz fuer Grund, Pfeile und Schrift. Das Material liest Alpha als Rauheit; jede Flaeche zaehlt dort das Quadrat ihrer Deckung hinzu,
	//! eine Schrift setzt es auf 0 und spiegelt dann schraeg gesehen den Himmel. Ein schwarzes, addiertes Bild laesst die Farbe stehen und hebt Alpha
	//! ueberall um SOCKEL * SOCKEL an, die Unterschiede verschwinden darin. RoughnessScale der Schildflaeche ist darauf abgestimmt.
	override void Abschluss()
	{
		ImageWidget sockel = ImageWidget.Cast(m_wFlaeche.CreateWidget(WidgetType.ImageWidgetTypeID, WidgetFlags.VISIBLE | WidgetFlags.BLEND | WidgetFlags.ADDITIVE | WidgetFlags.STRETCH, new Color(0, 0, 0, SOCKEL), 100, m_wInhalt));
		if (!sockel)
			return;

		FrameSlot.SetAnchorMin(sockel, 0, 0);
		FrameSlot.SetAnchorMax(sockel, 1, 1);
		FrameSlot.SetOffsets(sockel, 0, 0, 0, 0);
	}
}

#ifdef WORKBENCH
//------------------------------------------------------------------------------------------------
//! Zeichnet im World Editor eine Vorschau vor das Schild, denn dort bleibt die Schildtextur leer
class NDS_SchildVorschauZeichner : NDS_SchildZeichner
{
	BaseWorld m_Welt;
	vector m_aLage[4];
	vector m_vMitte;		//!< Mitte der Schildflaeche im Modell, in Metern
	protected int m_iLage;

	vector m_vKamera;
	float m_fPixelJeMeter;	//!< Bildpunkte, die ein Meter in einem Meter Abstand einnimmt

	protected static const int HOECHSTENS = 384;
	protected static const float ZEICHENBREITE = 0.715;	//!< Breite eines Zeichens der Pruefschrift im Verhaeltnis zur Schrifthoehe
	protected static const float SCHRIFTMASS = 1.7;	//!< Schriftgroesse der Pruefschrift im Verhaeltnis zur Hoehe der Grossbuchstaben

	//------------------------------------------------------------------------------------------------
	//! Millimeter auf dem Schild -> Punkt in der Welt; die Vorderseite zeigt nach +Z
	protected vector Welt(float x, float y)
	{
		vector p = m_vMitte + Vector((m_fBreite * 0.5 - x) * 0.001, (m_fHoehe * 0.5 - y) * 0.001, 0.002 + 0.0005 * m_iLage);
		return p.Multiply4(m_aLage);
	}

	//------------------------------------------------------------------------------------------------
	override void Dreiecke(notnull array<float> punkte, notnull array<int> ecken, notnull Color farbe)
	{
		if (farbe.A() < 0.5)
			return;

		m_iLage++;
		vector p[HOECHSTENS];
		int n = Math.Min(ecken.Count(), HOECHSTENS);
		for (int i = 0; i < n; i++)
			p[i] = Welt(punkte[ecken[i] * 2], punkte[ecken[i] * 2 + 1]);

		Shape.CreateTris(farbe.PackToInt(), ShapeFlags.ONCE | ShapeFlags.NOOUTLINE | ShapeFlags.DOUBLESIDE, p, n / 3);
	}

	//------------------------------------------------------------------------------------------------
	override void Text(string text, float x, float y, float schrifthoehe, float breite, NDS_ESchildAusrichtung ausrichtung, float drehung, notnull Color farbe)
	{
		// Die Pruefschrift kennt keine Umlaute und liegt immer flach vor dem Bild: sie zeigt Inhalt und Lage, nicht die echte Schrift
		text.Replace("ä", "ae");
		text.Replace("ö", "oe");
		text.Replace("ü", "ue");
		text.Replace("Ä", "Ae");
		text.Replace("Ö", "Oe");
		text.Replace("Ü", "Ue");
		text.Replace("ß", "ss");
		float laenge = text.Length() * schrifthoehe * ZEICHENBREITE;
		float masstab = 1;
		if (laenge > breite)
			masstab = breite / laenge;

		vector p = Welt(x + laenge * masstab * 0.5 * (1 - ausrichtung), y);
		float pixel = schrifthoehe * masstab * 0.001 * m_fPixelJeMeter / Math.Max(0.1, vector.Distance(p, m_vKamera)) * SCHRIFTMASS;
		if (pixel < 4)
			return;

		DebugTextWorldSpace.Create(m_Welt, text, DebugTextFlags.ONCE | DebugTextFlags.CENTER, p[0], p[1], p[2], pixel, farbe.PackToInt());
	}

	//------------------------------------------------------------------------------------------------
	override void Bild(ResourceName datei, string name, float x, float y, float breite, float hoehe, float drehung, notnull Color farbe)
	{
		// Bilder nur als Rahmen andeuten
		m_iLage++;
		vector p[5];
		p[0] = Welt(x - breite * 0.5, y - hoehe * 0.5);
		p[1] = Welt(x + breite * 0.5, y - hoehe * 0.5);
		p[2] = Welt(x + breite * 0.5, y + hoehe * 0.5);
		p[3] = Welt(x - breite * 0.5, y + hoehe * 0.5);
		p[4] = p[0];
		Shape.CreateLines(farbe.PackToInt(), ShapeFlags.ONCE, p, 5);
	}
}
#endif

//------------------------------------------------------------------------------------------------
[BaseContainerProps()]
class NDS_SchildElement
{
	[Attribute("100", UIWidgets.EditBox, "Lage quer in mm vom linken Rand")]
	float m_fX;

	[Attribute("100", UIWidgets.EditBox, "Lage hoch in mm vom oberen Rand")]
	float m_fY;

	[Attribute("0.02 0.02 0.02 1", UIWidgets.ColorPicker, "Farbe")]
	ref Color m_Farbe;

	void Zeichne(notnull NDS_SchildZeichner z);

	//! x, y drehen und an die Lage des Elements setzen
	protected void Punkt(notnull array<float> liste, float x, float y, float winkel)
	{
		float s = Math.Sin(winkel * Math.DEG2RAD);
		float c = Math.Cos(winkel * Math.DEG2RAD);
		liste.Insert(m_fX + x * c - y * s);
		liste.Insert(m_fY + x * s + y * c);
	}

	protected void Dreieck(notnull array<int> liste, int a, int b, int c)
	{
		liste.Insert(a);
		liste.Insert(b);
		liste.Insert(c);
	}
}

//------------------------------------------------------------------------------------------------
//! Zeichenbreiten der DIN 1451 Mittelschrift. Damit rechnet der Baustein selbst aus, wie breit ein Text wird,
//! und kann mehreren Zeilen dieselbe Schriftgroesse geben (sonst verkleinert die Oberflaeche jede Zeile einzeln).
class NDS_SchildSchrift
{
	//! Vorschub der Zeichen 32 bis 255 (Latin-1) in Tausendstel der Schriftgroesse, ausgemessen an DIN1451_Mittelschrift.ttf
	protected static const ref array<int> BREITEN = {
		240, 258, 292, 480, 480, 519, 648, 240, 278, 278, 352, 600, 240, 407, 240, 333,
		480, 337, 480, 480, 480, 480, 484, 480, 480, 494, 240, 240, 611, 600, 592, 463,
		800, 623, 610, 556, 630, 556, 537, 610, 648, 258, 481, 630, 556, 758, 684, 610,
		593, 610, 610, 574, 500, 630, 556, 832, 536, 500, 519, 278, 344, 278, 542, 500,
		245, 480, 519, 444, 519, 498, 278, 519, 537, 240, 258, 519, 258, 852, 537, 500,
		519, 519, 389, 480, 278, 537, 444, 722, 480, 444, 444, 293, 163, 163, 501, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		269, 180, 457, 499, 487, 548, 163, 426, 611, 790, 333, 429, 556, 342, 790, 313,
		310, 545, 312, 325, 245, 451, 482, 151, 247, 215, 318, 423, 694, 701, 747, 424,
		623, 623, 586, 623, 611, 672, 836, 556, 556, 556, 556, 556, 258, 258, 258, 258,
		630, 684, 610, 610, 610, 610, 610, 504, 610, 630, 630, 630, 630, 500, 593, 537,
		480, 480, 480, 480, 500, 480, 799, 444, 500, 500, 500, 500, 240, 240, 240, 240,
		500, 537, 500, 500, 500, 500, 500, 556, 500, 537, 537, 537, 537, 444, 519, 444
	};
	protected static const float GROSSBUCHSTABE = 0.711;

	//------------------------------------------------------------------------------------------------
	//! Breite eines Texts in mm bei der Hoehe der Grossbuchstaben in mm
	static float Breite(string text, float schrifthoehe)
	{
		int summe;
		int n = text.Length();
		for (int i = 0; i < n; i++)
		{
			int c = text.ToAscii(i);
			if (c < 0)
				c += 256;

			// Umlaute und ß kommen als zwei Bytes (UTF-8)
			if ((c == 0xC2 || c == 0xC3) && i + 1 < n)
			{
				int d = text.ToAscii(i + 1);
				if (d < 0)
					d += 256;

				if (c == 0xC3)
					d += 0x40;

				c = d;
				i++;
			}
			else if (c >= 0x80)
			{
				// Folgebyte eines anderen Zeichens: das Zeichen zaehlt einmal mit mittlerer Breite
				if (c >= 0xC0)
					summe += 500;

				continue;
			}

			if (c >= 32 && c < 256)
				summe += BREITEN[c - 32];
		}

		return summe * 0.001 * schrifthoehe / GROSSBUCHSTABE;
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), BaseContainerCustomTitleField("m_sText")]
class NDS_SchildText : NDS_SchildElement
{
	[Attribute("Text", UIWidgets.EditBox, "Text")]
	string m_sText;

	[Attribute("100", UIWidgets.EditBox, "Hoehe der Grossbuchstaben in mm")]
	float m_fSchrifthoehe;

	[Attribute("0", UIWidgets.EditBox, "Groesste Breite in mm, laengere Texte werden kleiner. 0 = bis zum Schildrand")]
	float m_fMaxBreite;

	[Attribute("1", UIWidgets.ComboBox, "Ausrichtung zur Lage", "", ParamEnumArray.FromEnum(NDS_ESchildAusrichtung))]
	NDS_ESchildAusrichtung m_eAusrichtung;

	[Attribute("0", UIWidgets.EditBox, "Drehung in Grad im Uhrzeigersinn")]
	float m_fDrehung;

	[Attribute("0", UIWidgets.EditBox, "Gruppe: Texte mit derselben Nummer (groesser 0) bekommen dieselbe Schriftgroesse. Ist eine Zeile zu lang, werden alle Zeilen der Gruppe gleich viel kleiner")]
	int m_iGruppe;

	float m_fFaktor = 1;	//!< Verkleinerung der Gruppe, setzt der Baustein vor dem Zeichnen

	//------------------------------------------------------------------------------------------------
	string GetAnzeige()
	{
		return m_sText;
	}

	//------------------------------------------------------------------------------------------------
	//! Breite, die dem Text zur Verfuegung steht
	float GetBreite(notnull NDS_SchildZeichner z)
	{
		float breite = m_fMaxBreite;
		if (breite > 0)
			return breite;

		if (m_eAusrichtung == NDS_ESchildAusrichtung.LINKS)
			breite = z.m_fBreite - m_fX;
		else if (m_eAusrichtung == NDS_ESchildAusrichtung.RECHTS)
			breite = m_fX;
		else
			breite = 2 * Math.Min(m_fX, z.m_fBreite - m_fX);

		return breite * 0.94;
	}

	//------------------------------------------------------------------------------------------------
	//! Verkleinerung, die dieser Text braucht, damit er in seine Breite passt (1 = passt)
	float GetBedarf(notnull NDS_SchildZeichner z)
	{
		float soll = NDS_SchildSchrift.Breite(GetAnzeige(), m_fSchrifthoehe) * z.m_fStauchung;
		float platz = GetBreite(z) * 0.98;
		if (soll <= platz || soll <= 0)
			return 1;

		return platz / soll;
	}

	//------------------------------------------------------------------------------------------------
	override void Zeichne(notnull NDS_SchildZeichner z)
	{
		string anzeige = GetAnzeige();
		if (anzeige.IsEmpty())
			return;

		if (m_fFaktor < 1)
		{
			z.Text(anzeige, m_fX, m_fY, m_fSchrifthoehe * m_fFaktor, GetBreite(z), m_eAusrichtung, m_fDrehung, m_Farbe);
			return;
		}

		float breite = m_fMaxBreite;
		if (breite <= 0)
		{
			if (m_eAusrichtung == NDS_ESchildAusrichtung.LINKS)
				breite = z.m_fBreite - m_fX;
			else if (m_eAusrichtung == NDS_ESchildAusrichtung.RECHTS)
				breite = m_fX;
			else
				breite = 2 * Math.Min(m_fX, z.m_fBreite - m_fX);

			breite *= 0.94;
		}

		z.Text(anzeige, m_fX, m_fY, m_fSchrifthoehe, breite, m_eAusrichtung, m_fDrehung, m_Farbe);
	}
}

//------------------------------------------------------------------------------------------------
[BaseContainerProps(), BaseContainerCustomTitleField("m_fWert")]
class NDS_SchildEntfernung : NDS_SchildText
{
	[Attribute("5", UIWidgets.EditBox, "Entfernung")]
	float m_fWert;

	[Attribute("km", UIWidgets.EditBox, "Einheit, darf leer bleiben")]
	string m_sEinheit;

	[Attribute("0", UIWidgets.EditBox, "Hoehe der Nachkommastelle in mm (Radwegweiser: 5/7 der Zahl). 0 = wie die Zahl. Groesser 0: die Lage ist das Komma, die Zahl steht rechtsbuendig davor")]
	float m_fNachkommaHoehe;

	[Attribute("0", UIWidgets.CheckBox, "Schreibweise der Radwegweiser: unter 10 immer mit Nachkommastelle (2,0), ab 10 gerundet ohne")]
	bool m_bNullZeigen;

	//------------------------------------------------------------------------------------------------
	//! Deutsche Schreibweise: 3,5 km, ganze Zahlen ohne Komma
	override string GetAnzeige()
	{
		int zehntel = Math.Round(m_fWert * 10);
		if (m_bNullZeigen && zehntel >= 100)
			zehntel = Math.Round(m_fWert) * 10;

		string t = (zehntel / 10).ToString();
		int rest = zehntel - (zehntel / 10) * 10;
		if (rest != 0 || (m_bNullZeigen && zehntel < 100))
			t += "," + rest.ToString();

		if (!m_sEinheit.IsEmpty())
			t += " " + m_sEinheit;

		return t;
	}

	//------------------------------------------------------------------------------------------------
	override void Zeichne(notnull NDS_SchildZeichner z)
	{
		if (m_fNachkommaHoehe <= 0)
		{
			super.Zeichne(z);
			return;
		}

		int zehntel = Math.Round(m_fWert * 10);
		if (m_bNullZeigen && zehntel >= 100)
			zehntel = Math.Round(m_fWert) * 10;

		int ganz = zehntel / 10;
		int rest = zehntel - ganz * 10;
		float breite = m_fMaxBreite;
		if (breite <= 0)
			breite = m_fX * 0.94;

		float gross = m_fSchrifthoehe * m_fFaktor;
		float kleinHoehe = m_fNachkommaHoehe * m_fFaktor;
		z.Text(ganz.ToString(), m_fX, m_fY, gross, breite, NDS_ESchildAusrichtung.RECHTS, 0, m_Farbe);
		string klein;
		if (rest != 0 || (m_bNullZeigen && ganz < 10))
			klein = "," + rest.ToString();

		if (!m_sEinheit.IsEmpty())
			klein += " " + m_sEinheit;

		// gleiche Grundlinie wie die Zahl
		if (!klein.IsEmpty())
			z.Text(klein, m_fX, m_fY + (gross - kleinHoehe) * 0.5, kleinHoehe, (z.m_fBreite - m_fX) * 0.94, NDS_ESchildAusrichtung.LINKS, 0, m_Farbe);
	}
}

//------------------------------------------------------------------------------------------------
//! Rechteck, auf Wunsch mit runden Ecken oder nur als Rand
[BaseContainerProps()]
class NDS_SchildFlaeche : NDS_SchildElement
{
	[Attribute("100", UIWidgets.EditBox, "Breite in mm")]
	float m_fBreite;

	[Attribute("100", UIWidgets.EditBox, "Hoehe in mm")]
	float m_fHoehe;

	[Attribute("0", UIWidgets.EditBox, "Eckenradius in mm")]
	float m_fRadius;

	[Attribute("0", UIWidgets.EditBox, "Strichstaerke in mm: nur der Rand wird gezeichnet. 0 = ausgefuellt")]
	float m_fRand;

	[Attribute("0", UIWidgets.EditBox, "Drehung in Grad im Uhrzeigersinn")]
	float m_fDrehung;

	protected static const int SCHRITTE = 6;	//!< Teilung je Ecke

	//------------------------------------------------------------------------------------------------
	protected void Umriss(notnull array<float> liste, float hb, float hh, float r)
	{
		r = Math.Max(0, Math.Min(r, Math.Min(hb, hh)));
		for (int e = 0; e < 4; e++)
		{
			float mx = hb - r;
			float my = hh - r;
			if (e == 1 || e == 2)
				mx = -mx;
			if (e >= 2)
				my = -my;

			for (int i = 0; i <= SCHRITTE; i++)
			{
				float w = i;
				w = (e + w / SCHRITTE) * Math.PI_HALF;
				Punkt(liste, mx + r * Math.Cos(w), my + r * Math.Sin(w), m_fDrehung);
			}
		}
	}

	//------------------------------------------------------------------------------------------------
	override void Zeichne(notnull NDS_SchildZeichner z)
	{
		array<float> p = {};
		array<int> d = {};
		int n = 4 * (SCHRITTE + 1);
		Umriss(p, m_fBreite * 0.5, m_fHoehe * 0.5, m_fRadius);
		if (m_fRand > 0)
		{
			Umriss(p, m_fBreite * 0.5 - m_fRand, m_fHoehe * 0.5 - m_fRand, m_fRadius - m_fRand);
			for (int i = 0; i < n; i++)
			{
				int k = (i + 1) % n;
				Dreieck(d, i, k, n + i);
				Dreieck(d, k, n + k, n + i);
			}
		}
		else
		{
			for (int j = 1; j < n - 1; j++)
				Dreieck(d, 0, j, j + 1);
		}

		z.Dreiecke(p, d, m_Farbe);
	}
}

//------------------------------------------------------------------------------------------------
//! Gerader Pfeil in beliebiger Richtung
[BaseContainerProps(), BaseContainerCustomTitleField("m_fWinkel")]
class NDS_SchildPfeil : NDS_SchildElement
{
	[Attribute("0", UIWidgets.Slider, "Richtung in Grad: 0 = geradeaus (oben), 90 = rechts, 180 = unten, 270 = links", "0 360 1")]
	float m_fWinkel;

	[Attribute("150", UIWidgets.EditBox, "Laenge in mm")]
	float m_fLaenge;

	[Attribute("90", UIWidgets.EditBox, "Breite der Spitze in mm")]
	float m_fSpitze;

	[Attribute("28", UIWidgets.EditBox, "Strichstaerke des Schafts in mm")]
	float m_fSchaft;

	[Attribute("0", UIWidgets.CheckBox, "ISO-Pfeil der Wegweiser: offene Spitze aus zwei Strichen (90 Grad) statt gefuelltem Dreieck")]
	bool m_bIso;

	//------------------------------------------------------------------------------------------------
	override void Zeichne(notnull NDS_SchildZeichner z)
	{
		array<float> p = {};
		float o = -m_fLaenge * 0.5;
		if (m_bIso)
		{
			float w = m_fSpitze * 0.5;
			float v = m_fSchaft * 1.4142;	// Strichstaerke laengs der Achse gemessen
			float h = m_fSchaft * 0.5;
			Punkt(p, 0, o, m_fWinkel);
			Punkt(p, w, o + w, m_fWinkel);
			Punkt(p, w, o + w + v, m_fWinkel);
			Punkt(p, 0, o + v, m_fWinkel);
			Punkt(p, -w, o + w + v, m_fWinkel);
			Punkt(p, -w, o + w, m_fWinkel);
			Punkt(p, h, o + v * 0.5, m_fWinkel);
			Punkt(p, h, -o, m_fWinkel);
			Punkt(p, -h, -o, m_fWinkel);
			Punkt(p, -h, o + v * 0.5, m_fWinkel);
			array<int> e = {0, 1, 2, 0, 2, 3, 0, 3, 4, 0, 4, 5, 6, 7, 8, 6, 8, 9};
			z.Dreiecke(p, e, m_Farbe);
			return;
		}

		float k = o + m_fSpitze * 0.72;	// Unterkante der Spitze
		float s = m_fSchaft * 0.5;
		Punkt(p, 0, o, m_fWinkel);
		Punkt(p, m_fSpitze * 0.5, k, m_fWinkel);
		Punkt(p, -m_fSpitze * 0.5, k, m_fWinkel);
		Punkt(p, s, k, m_fWinkel);
		Punkt(p, s, -o, m_fWinkel);
		Punkt(p, -s, -o, m_fWinkel);
		Punkt(p, -s, k, m_fWinkel);
		array<int> d = {0, 1, 2, 3, 4, 5, 3, 5, 6};
		z.Dreiecke(p, d, m_Farbe);
	}
}

//------------------------------------------------------------------------------------------------
//! Gefuellte Flaeche ueber beliebige Eckpunkte (Rahmenpfeil der Radwegweiser, Sonderformen).
//! Alle Ecken muessen vom ersten Punkt aus auf geradem Weg erreichbar sein.
[BaseContainerProps()]
class NDS_SchildVieleck : NDS_SchildElement
{
	[Attribute("", UIWidgets.EditBox, "Eckpunkte in mm, gemessen von der Lage des Elements: X nach rechts, Y nach unten, Z bleibt 0")]
	ref array<vector> m_aPunkte;

	[Attribute("0", UIWidgets.EditBox, "Drehung in Grad im Uhrzeigersinn")]
	float m_fDrehung;

	//------------------------------------------------------------------------------------------------
	override void Zeichne(notnull NDS_SchildZeichner z)
	{
		if (!m_aPunkte || m_aPunkte.Count() < 3)
			return;

		array<float> p = {};
		array<int> d = {};
		int n = m_aPunkte.Count();
		float flaeche;
		for (int i = 0; i < n; i++)
		{
			vector a = m_aPunkte[i];
			vector b = m_aPunkte[(i + 1) % n];
			flaeche += a[0] * b[1] - a[1] * b[0];
			Punkt(p, a[0], a[1], m_fDrehung);
		}

		for (int k = 1; k < n - 1; k++)
		{
			if (flaeche >= 0)
				Dreieck(d, 0, k, k + 1);
			else
				Dreieck(d, 0, k + 1, k);
		}

		z.Dreiecke(p, d, m_Farbe);
	}
}

//------------------------------------------------------------------------------------------------
//! Linie ueber mehrere Punkte, auf Wunsch mit Pfeilspitze am Ende (Abzweige auf Vorwegweisern)
[BaseContainerProps()]
class NDS_SchildLinie : NDS_SchildElement
{
	[Attribute("", UIWidgets.EditBox, "Punkte in mm, gemessen von der Lage des Elements: X nach rechts, Y nach unten, Z bleibt 0")]
	ref array<vector> m_aPunkte;

	[Attribute("40", UIWidgets.EditBox, "Strichstaerke in mm")]
	float m_fStaerke;

	[Attribute("0", UIWidgets.EditBox, "Breite der Pfeilspitze am letzten Punkt in mm, 0 = keine Spitze")]
	float m_fSpitze;

	//------------------------------------------------------------------------------------------------
	override void Zeichne(notnull NDS_SchildZeichner z)
	{
		if (!m_aPunkte || m_aPunkte.Count() < 2)
			return;

		array<float> p = {};
		array<int> d = {};
		float h = m_fStaerke * 0.5;
		int letzter = m_aPunkte.Count() - 1;
		for (int i = 0; i < letzter; i++)
		{
			vector a = m_aPunkte[i];
			vector b = m_aPunkte[i + 1];
			vector r = (b - a).Normalized();
			vector q = Vector(-r[1], r[0], 0);
			vector ende = b;
			if (i == letzter - 1 && m_fSpitze > 0)
				ende = b - r * m_fSpitze * 0.72;

			int n = p.Count() / 2;
			Ecke(p, a + q * h);
			Ecke(p, ende + q * h);
			Ecke(p, ende - q * h);
			Ecke(p, a - q * h);
			Dreieck(d, n, n + 1, n + 2);
			Dreieck(d, n, n + 2, n + 3);

			if (i == letzter - 1 && m_fSpitze > 0)
			{
				n = p.Count() / 2;
				Ecke(p, b);
				Ecke(p, ende + q * m_fSpitze * 0.5);
				Ecke(p, ende - q * m_fSpitze * 0.5);
				Dreieck(d, n, n + 1, n + 2);
			}
			else if (i < letzter - 1)
			{
				// runde Ecke zum naechsten Stueck
				n = p.Count() / 2;
				Ecke(p, b);
				for (int s = 0; s <= 16; s++)
					Ecke(p, b + Vector(Math.Cos(s * Math.PI2 / 16) * h, Math.Sin(s * Math.PI2 / 16) * h, 0));
				for (int t = 1; t <= 16; t++)
					Dreieck(d, n, n + t, n + t + 1);
			}
		}

		z.Dreiecke(p, d, m_Farbe);
	}

	protected void Ecke(notnull array<float> liste, vector v)
	{
		Punkt(liste, v[0], v[1], 0);
	}
}

//------------------------------------------------------------------------------------------------
//! Beliebiges Bild: Sinnbild, Wappen, eigenes Logo
[BaseContainerProps()]
class NDS_SchildBild : NDS_SchildElement
{
	[Attribute("", UIWidgets.ResourceNamePicker, "Bild oder Bildersammlung", "edds imageset")]
	ResourceName m_sBild;

	[Attribute("", UIWidgets.EditBox, "Name in der Bildersammlung, bei einzelnen Bildern leer")]
	string m_sName;

	[Attribute("100", UIWidgets.EditBox, "Breite in mm")]
	float m_fBreite;

	[Attribute("100", UIWidgets.EditBox, "Hoehe in mm")]
	float m_fHoehe;

	[Attribute("0", UIWidgets.EditBox, "Drehung in Grad im Uhrzeigersinn")]
	float m_fDrehung;

	//------------------------------------------------------------------------------------------------
	override void Zeichne(notnull NDS_SchildZeichner z)
	{
		if (!m_sBild.IsEmpty())
			z.Bild(m_sBild, m_sName, m_fX, m_fY, m_fBreite, m_fHoehe, m_fDrehung, m_Farbe);
	}
}

//------------------------------------------------------------------------------------------------
