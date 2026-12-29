//! Wegweiser an Bundesstrassen: Pfeilwegweiser (Z 415 / 418 / 419), Vorwegweiser (Z 438), Nummernschild (Z 401).
//! Regeln nach RWB 2000, soweit zugaenglich (siehe Wegweiser\rwb_masse.md im Projektordner): h = Schrifthoehe, E = h / 7,
//! Ziffern im Nummernzeichen 0,75 h. Alle Masse in mm ab linker oberer Ecke der Tafel, y nach unten.

//------------------------------------------------------------------------------------------------
class NDS_WegweiserBau
{
	//------------------------------------------------------------------------------------------------
	//! Grobe Breite eines Textes in der Mittelschrift. Reicht, um eine Gruppe aus Nummernzeichen und Name auszumitteln;
	//! zu lange Texte verkleinert die Zeile ohnehin selbst.
	static float Schaetze(string text, float hoehe)
	{
		float b;
		string c;
		for (int i = 0, n = text.Length(); i < n; i++)
		{
			c = text.Get(i);
			if (c == "i" || c == "l" || c == "j" || c == "." || c == "," || c == "I" || c == "1" || c == " ")
				b += 0.38;
			else if (c == "m" || c == "w" || c == "M" || c == "W")
				b += 1.0;
			else if (c == "t" || c == "f" || c == "r" || c == "-")
				b += 0.5;
			else
				b += 0.7;
		}

		return b * hoehe;
	}

	//------------------------------------------------------------------------------------------------
	//! Vieleck mit ausgerundeten Ecken, um einzug nach innen versetzt (fuer Rand und Innenfeld der Pfeilform)
	static void Rund(notnull array<vector> ecken, notnull array<float> radien, float einzug, int teile, notnull array<vector> aus)
	{
		int n = ecken.Count();
		vector p, a, b, m, c, t0, t1;
		float halb, s, r, ri, w0, dw, w;
		for (int i = 0; i < n; i++)
		{
			p = ecken[i];
			a = ecken[(i + n - 1) % n] - p;
			b = ecken[(i + 1) % n] - p;
			a.Normalize();
			b.Normalize();
			halb = Math.Acos(Math.Clamp(vector.Dot(a, b), -1, 1)) * 0.5;
			s = Math.Sin(halb);
			m = a + b;
			m.Normalize();
			r = radien[i];
			if (r <= einzug)
			{
				aus.Insert(p + m * (einzug / s));
				continue;
			}

			c = p + m * (r / s);
			t0 = p + a * (r / Math.Tan(halb));
			t1 = p + b * (r / Math.Tan(halb));
			w0 = Math.Atan2(t0[1] - c[1], t0[0] - c[0]);
			dw = Math.Atan2(t1[1] - c[1], t1[0] - c[0]) - w0;
			while (dw > Math.PI)
				dw -= Math.PI2;

			while (dw < -Math.PI)
				dw += Math.PI2;

			ri = r - einzug;
			for (int j = 0; j <= teile; j++)
			{
				w = w0 + dw * j / teile;
				aus.Insert(Vector(c[0] + ri * Math.Cos(w), c[1] + ri * Math.Sin(w), 0));
			}
		}
	}

	//------------------------------------------------------------------------------------------------
	//! Breite des Nummernzeichens im Wegweiser (19,7 N, gleich fuer ein bis drei Ziffern)
	static float NummerBreite(float h)
	{
		return 19.7 * 0.75 * h / 7;
	}

	//------------------------------------------------------------------------------------------------
	//! Nummernzeichen (Z 401 verkleinert): gelb mit schwarzem Rand, linke Kante bei x, Mitte bei yc
	static void Nummer(notnull array<ref NDS_SchildElement> elemente, string nummer, float x, float yc, float h)
	{
		float n = 0.75 * h / 7;
		float b = 19.7 * n;
		float hh = 11.3 * n;
		elemente.Insert(NDS_SchildBau.Flaeche(x + b * 0.5, yc, b, hh, 1.7 * n));
		elemente.Insert(NDS_SchildBau.Flaeche(x + b * 0.5, yc, b - 1.5 * n, hh - 1.5 * n, 0.95 * n, 0, NDS_SchildBau.Gelb()));
		elemente.Insert(NDS_SchildBau.Text(nummer, x + b * 0.5, yc, 7 * n, b - 4 * n));
	}

	//------------------------------------------------------------------------------------------------
	//! Ziel mit optionalem Nummernzeichen als Gruppe im Bereich x0..x1. ausrichtung: wohin die Gruppe rueckt
	static void Ziel(notnull array<ref NDS_SchildElement> elemente, string text, string nummer, float x0, float x1, float yc, float h, NDS_ESchildAusrichtung ausrichtung)
	{
		float e = h / 7;
		if (nummer.IsEmpty())
		{
			// ohne Nummernzeichen richtet die Zeile selbst aus (genauer als die geschaetzte Breite)
			float anker = x0;
			if (ausrichtung == NDS_ESchildAusrichtung.MITTE)
				anker = (x0 + x1) * 0.5;
			else if (ausrichtung == NDS_ESchildAusrichtung.RECHTS)
				anker = x1;

			elemente.Insert(NDS_SchildBau.Text(text, anker, yc, h, x1 - x0, ausrichtung));
			return;
		}

		float vor = NummerBreite(h) + 5 * e;

		float breite = Math.Min(Schaetze(text, h), x1 - x0 - vor);
		float start = x0;
		if (ausrichtung == NDS_ESchildAusrichtung.MITTE)
			start = (x0 + x1 - vor - breite) * 0.5;
		else if (ausrichtung == NDS_ESchildAusrichtung.RECHTS)
			start = x1 - vor - breite;

		Nummer(elemente, nummer, start, yc, h);
		elemente.Insert(NDS_SchildBau.Text(text, start + vor, yc, h, x1 - start - vor, NDS_ESchildAusrichtung.LINKS));
	}

	//------------------------------------------------------------------------------------------------
	//! Rand und Kontraststreifen nach der Diagonale der Tafel (RWB)
	static void Rand(float breite, float hoehe, out float kontrast, out float rand, out float radius)
	{
		float d = Math.Sqrt(breite * breite + hoehe * hoehe);
		kontrast = 10;
		rand = 15;
		radius = 40;
		if (d > 1350)
		{
			kontrast = 15;
			rand = 20;
		}

		if (d > 1800)
		{
			rand = 25;
			radius = 60;
		}

		if (d > 2250)
		{
			kontrast = 20;
			rand = 30;
		}

		if (d > 3350)
		{
			kontrast = 30;
			rand = 45;
			radius = 120;
		}
	}
}

//------------------------------------------------------------------------------------------------
[ComponentEditorProps(category: "NDS_Schilder", description: "Pfeilwegweiser Z 415 / 418 / 419: Ziel, Entfernung, Strassennummer")]
class NDS_PfeilwegweiserComponentClass : NDS_SchildInhaltComponentClass
{
}

//! Pfeilwegweiser, einzeilig. Leserichtung immer: Nummernzeichen, Ziel, Entfernung.
class NDS_PfeilwegweiserComponent : NDS_SchildInhaltComponent
{
	[Attribute("Kreisstadt", UIWidgets.EditBox, "Ziel", category: "Wegweiser")]
	protected string m_sZiel;

	[Attribute("12", UIWidgets.EditBox, "Entfernung in km. 0 = keine Angabe", params: "0 999 0.1", category: "Wegweiser")]
	protected float m_fEntfernung;

	[Attribute("", UIWidgets.EditBox, "Nummer der Bundesstrasse im Nummernzeichen (Z 415). Leer = ohne Nummer (Z 418)", category: "Wegweiser")]
	protected string m_sNummer;

	[Attribute("0", UIWidgets.CheckBox, "Weisser Grund (Z 419, Ziele innerorts) statt Gelb", category: "Wegweiser")]
	protected bool m_bWeiss;

	[Attribute("1", UIWidgets.CheckBox, "Tafel zeigt nach rechts (gehoert zum Modell)", category: "Wegweiser (Technik)")]
	protected bool m_bRechts;

	[Attribute("2000", UIWidgets.EditBox, "Breite der Tafel in mm (gehoert zum Modell)", category: "Wegweiser (Technik)")]
	protected float m_fBreite;

	[Attribute("450", UIWidgets.EditBox, "Hoehe der Tafel in mm (gehoert zum Modell)", category: "Wegweiser (Technik)")]
	protected float m_fHoehe;

	[Attribute("140", UIWidgets.EditBox, "Schrifthoehe in mm (RWB: 140 bei Tempo 70, 175 bei Tempo 100)", category: "Wegweiser (Technik)")]
	protected float m_fSchrift;

	//------------------------------------------------------------------------------------------------
	void SetzeTexte(string ziel, float entfernung, string nummer)
	{
		m_sZiel = ziel;
		m_fEntfernung = entfernung;
		m_sNummer = nummer;
		ZeichneNeu();
	}

	//------------------------------------------------------------------------------------------------
	override bool Erzeuge(int flaeche, notnull array<ref NDS_SchildElement> elemente, out Color grund)
	{
		float b = m_fBreite;
		float hh = m_fHoehe;
		float h = m_fSchrift;
		float e = h / 7;
		float kontrast, rand, radius;
		NDS_WegweiserBau.Rand(b, hh, kontrast, rand, radius);
		if (m_bWeiss)
			grund = NDS_SchildBau.Weiss();
		else
			grund = NDS_SchildBau.Gelb();

		// Pfeilform: 60-Grad-Spitze, Radien im Verhaeltnis der an Z 415 gemessenen (Spitze 41 : Schulter 125 : hinten 47,5)
		float s = hh * 0.866;
		array<vector> ecken = {};
		array<float> radien = {};
		if (m_bRechts)
		{
			ecken.Insert(Vector(0, 0, 0));
			ecken.Insert(Vector(b - s, 0, 0));
			ecken.Insert(Vector(b, hh * 0.5, 0));
			ecken.Insert(Vector(b - s, hh, 0));
			ecken.Insert(Vector(0, hh, 0));
			radien.Insert(radius);
			radien.Insert(radius * 2.63);
			radien.Insert(radius * 0.863);
			radien.Insert(radius * 2.63);
			radien.Insert(radius);
		}
		else
		{
			ecken.Insert(Vector(s, 0, 0));
			ecken.Insert(Vector(b, 0, 0));
			ecken.Insert(Vector(b, hh, 0));
			ecken.Insert(Vector(s, hh, 0));
			ecken.Insert(Vector(0, hh * 0.5, 0));
			radien.Insert(radius * 2.63);
			radien.Insert(radius);
			radien.Insert(radius);
			radien.Insert(radius * 2.63);
			radien.Insert(radius * 0.863);
		}

		array<vector> aussen = {};
		NDS_WegweiserBau.Rund(ecken, radien, kontrast, 6, aussen);
		elemente.Insert(NDS_SchildBau.Vieleck(aussen));
		array<vector> innen = {};
		NDS_WegweiserBau.Rund(ecken, radien, kontrast + rand, 6, innen);
		elemente.Insert(NDS_SchildBau.Vieleck(innen, grund));

		float rahmen = kontrast + rand;
		float links = rahmen + 4 * e;
		float rechts = b - s;
		if (!m_bRechts)
		{
			links = s;
			rechts = b - rahmen - 4 * e;
		}

		float yc = hh * 0.5;
		float x = links;
		if (!m_sNummer.IsEmpty())
		{
			NDS_WegweiserBau.Nummer(elemente, m_sNummer, x, yc, h);
			x += NDS_WegweiserBau.NummerBreite(h) + 5 * e;
		}

		float ende = rechts;
		if (m_fEntfernung > 0)
		{
			// Ziffern in voller Schrifthoehe, "km" in 0,74 h auf derselben Grundlinie
			elemente.Insert(NDS_SchildBau.Text("km", rechts, yc + 0.13 * h, 0.74 * h, 0, NDS_ESchildAusrichtung.RECHTS));
			float xz = rechts - 1.4 * h - 3 * e;
			elemente.Insert(NDS_SchildBau.Entfernung(m_fEntfernung, xz, yc, h, 0, NDS_ESchildAusrichtung.RECHTS, null, ""));
			int zehntel = Math.Round(m_fEntfernung * 10);
			float ziffern = 0.72;
			if (zehntel >= 100)
				ziffern = 1.44;

			if (zehntel >= 1000)
				ziffern = 2.16;

			if (zehntel % 10 != 0)
				ziffern += 1.0;

			ende = xz - ziffern * h - 5 * e;
		}

		elemente.Insert(NDS_SchildBau.Text(m_sZiel, x, yc, h, ende - x, NDS_ESchildAusrichtung.LINKS));
		return true;
	}
}

//------------------------------------------------------------------------------------------------
[ComponentEditorProps(category: "NDS_Schilder", description: "Vorwegweiser Z 438: Ziele geradeaus, links, rechts mit Knotenbild")]
class NDS_VorwegweiserComponentClass : NDS_SchildInhaltComponentClass
{
}

//! Vorwegweiser mit Knotenbild. Ein leeres Ziel laesst den Arm des Knotens weg.
class NDS_VorwegweiserComponent : NDS_SchildInhaltComponent
{
	[Attribute("Kreisstadt", UIWidgets.EditBox, "Ziel geradeaus. Leer = die Strasse endet am Knoten", category: "Wegweiser")]
	protected string m_sGeradeaus;

	[Attribute("", UIWidgets.EditBox, "Strassennummer geradeaus (Nummernzeichen), leer = ohne", category: "Wegweiser")]
	protected string m_sNummerGeradeaus;

	[Attribute("Nachbarort", UIWidgets.EditBox, "Ziel nach links. Leer = kein Abzweig", category: "Wegweiser")]
	protected string m_sLinks;

	[Attribute("", UIWidgets.EditBox, "Strassennummer links, leer = ohne", category: "Wegweiser")]
	protected string m_sNummerLinks;

	[Attribute("Heidehof", UIWidgets.EditBox, "Ziel nach rechts. Leer = kein Abzweig", category: "Wegweiser")]
	protected string m_sRechts;

	[Attribute("", UIWidgets.EditBox, "Strassennummer rechts, leer = ohne", category: "Wegweiser")]
	protected string m_sNummerRechts;

	[Attribute("2750", UIWidgets.EditBox, "Breite der Tafel in mm (gehoert zum Modell)", category: "Wegweiser (Technik)")]
	protected float m_fBreite;

	[Attribute("1500", UIWidgets.EditBox, "Hoehe der Tafel in mm (gehoert zum Modell)", category: "Wegweiser (Technik)")]
	protected float m_fHoehe;

	[Attribute("140", UIWidgets.EditBox, "Schrifthoehe in mm (RWB: 140 bei Tempo 70, 175 bei Tempo 100)", category: "Wegweiser (Technik)")]
	protected float m_fSchrift;

	//------------------------------------------------------------------------------------------------
	void SetzeTexte(string geradeaus, string links, string rechts)
	{
		m_sGeradeaus = geradeaus;
		m_sLinks = links;
		m_sRechts = rechts;
		ZeichneNeu();
	}

	//------------------------------------------------------------------------------------------------
	override bool Erzeuge(int flaeche, notnull array<ref NDS_SchildElement> elemente, out Color grund)
	{
		float b = m_fBreite;
		float hh = m_fHoehe;
		float h = m_fSchrift;
		float e = h / 7;
		float kontrast, rand, radius;
		NDS_WegweiserBau.Rand(b, hh, kontrast, rand, radius);
		grund = NDS_SchildBau.Gelb();
		elemente.Insert(NDS_SchildBau.Rahmen(b, hh, kontrast, rand, radius));

		// Knotenbild, Masse an Z 438 abgelesen: Gesamthoehe 46 E, Abzweig 15,8 E ueber dem Fuss und 23,5 E lang, Schaft 3 E, Spitze 10 E breit
		float rahmen = kontrast + rand;
		float xm = b * 0.5;
		float fuss = hh - rahmen - 4 * e;
		float spitze = fuss - 46 * e;
		float ya = fuss - 15.8 * e;
		float arm = 23.5 * e;
		float schaft = 3 * e;
		float kopf = 10 * e;

		array<vector> p = {};
		p.Insert(Vector(xm, fuss, 0));
		if (m_sGeradeaus.IsEmpty())
		{
			p.Insert(Vector(xm, ya - schaft * 0.5, 0));
			elemente.Insert(NDS_SchildBau.Linie(p, schaft));
		}
		else
		{
			p.Insert(Vector(xm, spitze, 0));
			elemente.Insert(NDS_SchildBau.Linie(p, schaft, null, kopf));
			NDS_WegweiserBau.Ziel(elemente, m_sGeradeaus, m_sNummerGeradeaus, rahmen + 6 * e, b - rahmen - 6 * e, spitze - 4 * e - h * 0.5, h, NDS_ESchildAusrichtung.MITTE);
		}

		float yz = ya - schaft * 0.5 - 4 * e - h * 0.5;
		if (!m_sLinks.IsEmpty())
		{
			array<vector> l = {};
			l.Insert(Vector(xm, ya, 0));
			l.Insert(Vector(xm - arm, ya, 0));
			elemente.Insert(NDS_SchildBau.Linie(l, schaft, null, kopf));
			NDS_WegweiserBau.Ziel(elemente, m_sLinks, m_sNummerLinks, rahmen + 6 * e, xm - schaft * 0.5 - 5 * e, yz, h, NDS_ESchildAusrichtung.MITTE);
		}

		if (!m_sRechts.IsEmpty())
		{
			array<vector> r = {};
			r.Insert(Vector(xm, ya, 0));
			r.Insert(Vector(xm + arm, ya, 0));
			elemente.Insert(NDS_SchildBau.Linie(r, schaft, null, kopf));
			NDS_WegweiserBau.Ziel(elemente, m_sRechts, m_sNummerRechts, xm + schaft * 0.5 + 5 * e, b - rahmen - 6 * e, yz, h, NDS_ESchildAusrichtung.MITTE);
		}

		return true;
	}
}

//------------------------------------------------------------------------------------------------
[ComponentEditorProps(category: "NDS_Schilder", description: "Nummernschild Z 401: Nummer der Bundesstrasse")]
class NDS_NummernschildComponentClass : NDS_SchildInhaltComponentClass
{
}

//! Nummernschild 420 x 250 mm: gelb, schwarzer Rand, Ziffern.
class NDS_NummernschildComponent : NDS_SchildInhaltComponent
{
	[Attribute("999", UIWidgets.EditBox, "Nummer der Bundesstrasse", category: "Wegweiser")]
	protected string m_sNummer;

	//------------------------------------------------------------------------------------------------
	void SetzeNummer(string nummer)
	{
		m_sNummer = nummer;
		ZeichneNeu();
	}

	//------------------------------------------------------------------------------------------------
	override bool Erzeuge(int flaeche, notnull array<ref NDS_SchildElement> elemente, out Color grund)
	{
		grund = NDS_SchildBau.Gelb();
		elemente.Insert(NDS_SchildBau.Flaeche(210, 125, 412, 242, 34, 17));
		elemente.Insert(NDS_SchildBau.Text(m_sNummer, 210, 125, 155, 330));
		return true;
	}
}
