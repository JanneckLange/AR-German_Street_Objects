//! Leitpfosten: Stationszeichen am Kopf, Belag (Decal) der beim Umfahren mitfaellt, Generator fuer Pfostenreihen entlang einer Strasse.
//! Regeln und Quellen: objekte/leitpfosten/aufstellen.md

//------------------------------------------------------------------------------------------------
[ComponentEditorProps(category: "NDS_Schilder", description: "Stationszeichen am Leitpfosten: Abschnitt, Station, Strasse, Kreis")]
class NDS_StationszeichenComponentClass : NDS_SchildInhaltComponentClass
{
}

//! Zwei Taefelchen 90 x 140 mm: eines nennt Abschnitt und Station, das andere Kreis und Strasse. Flaeche 0 = Flanke mit dem Rechteck (sieht, wer in
//! Richtung der Stationierung faehrt), Flaeche 1 = Flanke mit den runden Rueckstrahlern (sieht der Gegenverkehr).
//! Der Inhalt wird in der Breite gestaucht gezeichnet: 118,4 mm gedacht auf 90 mm Tafel. So wird aus der Mittelschrift die schmale Schrift der Vorlage.
class NDS_StationszeichenComponent : NDS_SchildInhaltComponent
{
	[Attribute("10", UIWidgets.EditBox, "Nummer des Abschnitts, von Kreuzung zu Kreuzung in Zehnerschritten (10, 20, 30)", category: "Stationszeichen")]
	protected string m_sAbschnitt;

	[Attribute("1400", UIWidgets.EditBox, "Station in Metern ab Beginn des Abschnitts, in der Regel alle 200 m. 5800 wird zu 5,8 und klein 00", params: "0 99999 1", category: "Stationszeichen")]
	protected int m_iStation;

	[Attribute("0", UIWidgets.CheckBox, "Ortsdurchfahrt: OD statt der Abschnittsnummer", category: "Stationszeichen")]
	protected bool m_bOrtsdurchfahrt;

	[Attribute("B", UIWidgets.EditBox, "Klasse der Strasse: B, L oder K", category: "Stationszeichen")]
	protected string m_sKlasse;

	[Attribute("999", UIWidgets.EditBox, "Nummer der Strasse, hoechstens drei Ziffern", category: "Stationszeichen")]
	protected string m_sNummer;

	[Attribute("XX", UIWidgets.EditBox, "Kennzeichen des Kreises, hoechstens vier Buchstaben", category: "Stationszeichen")]
	protected string m_sKreis;

	[Attribute("NIEDERSACHSEN", UIWidgets.EditBox, "Kopfzeile: Bundesland", category: "Stationszeichen")]
	protected string m_sLand;

	[Attribute("0", UIWidgets.CheckBox, "Tafeln vertauschen. An der Strasse wechselt das von Stationszeichen zu Stationszeichen, damit jede Fahrtrichtung beide sieht", category: "Stationszeichen")]
	protected bool m_bSeitenTauschen;

	[Attribute("0.6 0.6 0.6 1", UIWidgets.ColorPicker, "Farbe des Untergrunds. An das Weiss des Pfostens angeglichen: neu heller, gebraucht dunkler", category: "Stationszeichen")]
	protected ref Color m_Grund;

	protected static const float STAUCHUNG = 0.76;		//!< Ziffernbreite der Vorlage gegenueber der Mittelschrift

	//------------------------------------------------------------------------------------------------
	//! Zur Laufzeit setzen (wirkt auf dem Rechner, auf dem es aufgerufen wird)
	void SetzeStation(string abschnitt, int station, bool tauschen)
	{
		m_sAbschnitt = abschnitt;
		m_iStation = station;
		m_bSeitenTauschen = tauschen;
		ZeichneNeu();
	}

	//------------------------------------------------------------------------------------------------
	void SetzeStrasse(string klasse, string nummer, string kreis)
	{
		m_sKlasse = klasse;
		m_sNummer = nummer;
		m_sKreis = kreis;
		ZeichneNeu();
	}

	//------------------------------------------------------------------------------------------------
	override bool Erzeuge(int flaeche, notnull array<ref NDS_SchildElement> elemente, out Color grund)
	{
		grund = m_Grund;
		bool station = flaeche == 0;
		if (m_bSeitenTauschen)
			station = !station;

		// Der Pfeil zeigt zur steigenden Station: fuer den Fahrer in Stationierungsrichtung nach rechts, fuer den Gegenverkehr nach links
		if (station)
			Stationstafel(elemente, flaeche == 1);
		else
			Strassentafel(elemente);

		return true;
	}

	//------------------------------------------------------------------------------------------------
	protected void Stationstafel(notnull array<ref NDS_SchildElement> elemente, bool pfeilLinks)
	{
		Feld(elemente, 23.3, 14.2, 64.4, 29.6);
		Feld(elemente, 2.2, 32.2, 23, 79);
		Feld(elemente, 23, 32.2, 43.6, 79);
		Feld(elemente, 43.6, 32.2, 64.4, 79);
		Feld(elemente, 64.4, 32.2, 86, 79);

		if (m_bOrtsdurchfahrt)
			Ziffern(elemente, "OD", {33.3, 54}, 55.5, 40);
		else if (m_sAbschnitt.Length() > 2)
			Ziffern(elemente, Rechts(m_sAbschnitt, 4), {12.6, 33.3, 54, 75.2}, 55.5, 40);
		else
			Ziffern(elemente, Rechts(m_sAbschnitt, 2), {33.3, 54}, 55.5, 40);

		Zeile(elemente, "ABSCHNITT", 44.5, 86.3, 8.8, 70);

		Feld(elemente, 2.2, 97.6, 19, 126.6);
		Feld(elemente, 19, 97.6, 36.4, 126.6);
		Feld(elemente, 45, 97.6, 63.4, 126.6);
		int km = m_iStation / 1000;
		int zehntel = (m_iStation % 1000) / 100;
		int rest = m_iStation % 100;
		string gross = " ";
		if (km >= 10)
			gross = ((km / 10) % 10).ToString();

		gross = gross + (km % 10).ToString() + "," + zehntel.ToString();
		Ziffern(elemente, gross, {10.6, 27.7, 40.7, 54.2}, 112.6, 23);
		Zeile(elemente, "STATION", 44.5, 134, 5.8, 40);

		Feld(elemente, 69, 96.8, 83.2, 106.8);
		Feld(elemente, 65.4, 112, 75.6, 128);
		Feld(elemente, 75.6, 112, 85.8, 128);
		Ziffern(elemente, (rest / 10).ToString() + (rest % 10).ToString(), {70.5, 80.7}, 120, 9);

		float hinten = 70;
		float spitze = 82.4;
		if (pfeilLinks)
		{
			hinten = 82.2;
			spitze = 69.8;
		}

		array<vector> dreieck = {Vector(hinten / STAUCHUNG, 98.4, 0), Vector(hinten / STAUCHUNG, 105.4, 0), Vector(spitze / STAUCHUNG, 101.9, 0)};
		elemente.Insert(NDS_SchildBau.Vieleck(dreieck));
	}

	//------------------------------------------------------------------------------------------------
	protected void Strassentafel(notnull array<ref NDS_SchildElement> elemente)
	{
		Zeile(elemente, m_sLand, 45, 7, 5.2, 70);
		Feld(elemente, 3.2, 14.2, 43, 28.3);
		for (int i = 0; i < 4; i++)
		{
			Feld(elemente, 47 + 10 * i, 14.2, 57 + 10 * i, 28.3);
		}

		Zeile(elemente, "KREIS", 23.1, 21.3, 9.6, 36);
		Ziffern(elemente, Rechts(m_sKreis, 4), {52, 62, 72, 82}, 21.3, 9.6);

		Feld(elemente, 30, 32, 60, 76.6);
		Zeile(elemente, m_sKlasse, 45, 54.3, 36, 28);
		Feld(elemente, 5.2, 80.8, 15.8, 126);
		Feld(elemente, 15.8, 80.8, 35.5, 126);
		Feld(elemente, 35.5, 80.8, 55.3, 126);
		Feld(elemente, 55.3, 80.8, 75, 126);
		Feld(elemente, 75, 80.8, 84.8, 126);
		Ziffern(elemente, Rechts(m_sNummer, 3), {25.6, 45.4, 65.2}, 103.4, 36);
	}

	//------------------------------------------------------------------------------------------------
	//! Feldlinie der Tafel von x0, y0 bis x1, y1 in mm
	protected void Feld(notnull array<ref NDS_SchildElement> elemente, float x0, float y0, float x1, float y1)
	{
		elemente.Insert(NDS_SchildBau.Flaeche((x0 + x1) * 0.5 / STAUCHUNG, (y0 + y1) * 0.5, (x1 - x0) / STAUCHUNG, y1 - y0, 0, 0.4, new Color(0.45, 0.45, 0.44, 1)));
	}

	//------------------------------------------------------------------------------------------------
	protected void Zeile(notnull array<ref NDS_SchildElement> elemente, string text, float x, float y, float hoehe, float breite)
	{
		elemente.Insert(NDS_SchildBau.Text(text, x / STAUCHUNG, y, hoehe, breite / STAUCHUNG));
	}

	//------------------------------------------------------------------------------------------------
	//! Klebeziffern: jedes Zeichen sitzt mittig in seinem Feld
	protected void Ziffern(notnull array<ref NDS_SchildElement> elemente, string text, notnull array<float> mitten, float y, float hoehe)
	{
		for (int i = 0; i < mitten.Count() && i < text.Length(); i++)
		{
			string zeichen = text.Substring(i, 1);
			if (zeichen != " ")
				elemente.Insert(NDS_SchildBau.Text(zeichen, mitten[i] / STAUCHUNG, y, hoehe));
		}
	}

	//------------------------------------------------------------------------------------------------
	//! rechtsbuendig auf n Zeichen: vorn aufgefuellt oder gekuerzt
	protected string Rechts(string text, int n)
	{
		while (text.Length() < n)
		{
			text = " " + text;
		}

		if (text.Length() > n)
			text = text.Substring(text.Length() - n, n);

		return text;
	}
}

//------------------------------------------------------------------------------------------------
[ComponentEditorProps(category: "NDS_Schilder", description: "Belag oder Aufkleber (Decal), der beim Zerstoeren auf das Truemmerstueck umzieht")]
class NDS_AnhaftungComponentClass : ScriptComponentClass
{
}

//! Sitzt am Decal-Kind eines zerstoerbaren Teils. Der umgefahrene Pfosten wird durch das Umfahren nicht sauber: der Belag zieht auf das Truemmerstueck um
//! (NDS_TafelTruemmer) und verschwindet mit ihm. Ist das Teil schon zerstoert (Mitspieler, die spaeter dazukommen) oder entsteht kein Truemmerstueck,
//! wird der Belag ausgeblendet; am Stumpf bringt ihn dessen eigenes Modell mit.
class NDS_AnhaftungComponent : ScriptComponent
{
	[Attribute("", UIWidgets.ResourceNamePicker, "Modell des Belags fuer das Truemmerstueck (ohne den Teil, der am Stumpf bleibt). Leer = dasselbe Modell", params: "xob", category: "NDS_Schilder")]
	protected ResourceName m_sBruchmodell;

	protected static const int NACHSCHAU_MS = 100;		//!< alle 0,1 s werden JE_RUNDE Belaege nachgesehen: 1000 Pfosten sind nach 2,5 s einmal durch
	protected static const int JE_RUNDE = 40;

	protected static ref array<NDS_AnhaftungComponent> s_aAlle = {};
	protected static int s_iNaechster;

	protected ref Resource m_Bruch;
	protected ref Resource m_Stumpf;
	protected ResourceName m_sStumpfmodell;	//!< Teil des Belags, der am Stumpf bleibt (nur bei NDS_VerfallComponent)
	protected SCR_DestructionMultiPhaseComponent m_Traeger;
	protected IEntity m_Truemmer;
	protected bool m_bAufTruemmer;

	//------------------------------------------------------------------------------------------------
	//! Von NDS_VerfallComponent: Belag fuer das Bruchstueck und fuer den Stumpf
	void SetNetze(ResourceName bruch, ResourceName stumpf)
	{
		m_sBruchmodell = bruch;
		m_sStumpfmodell = stumpf;
	}

	//------------------------------------------------------------------------------------------------
	//! Von NDS_TafelTruemmer: das Truemmerstueck hat denselben Ursprung wie das zerstoerte Teil
	void WechsleTraeger(notnull IEntity alt, notnull IEntity neu)
	{
		IEntity owner = GetOwner();
		if (!owner || owner.IsDeleted() || System.IsConsoleApp())
			return;

		vector lageAlt[4], lageNeu[4], lage[4], aufTeil[4];
		alt.GetWorldTransform(lageAlt);
		neu.GetWorldTransform(lageNeu);
		owner.GetWorldTransform(lage);
		Math3D.MatrixInvMultiply4(lageAlt, lage, aufTeil);
		Math3D.MatrixMultiply4(lageNeu, aufTeil, lage);
		alt.RemoveChild(owner, true);

		// Was unten am Stumpf haftet, bleibt dort
		if (!m_sStumpfmodell.IsEmpty())
			NDS_VerfallComponent.Haenge(alt, m_sStumpfmodell, aufTeil[3], "", m_sStumpfmodell);

		if (!m_sBruchmodell.IsEmpty())
		{
			m_Bruch = Resource.Load(m_sBruchmodell);
			if (m_Bruch && m_Bruch.IsValid())
			{
				VObject modell = m_Bruch.GetResource().ToVObject();
				if (modell)
					owner.SetObject(modell, "");
			}
		}

		owner.SetWorldTransform(lage);
		neu.AddChild(owner, -1, EAddChildFlags.AUTO_TRANSFORM | EAddChildFlags.RECALC_LOCAL_TRANSFORM);
		m_Truemmer = neu;
		m_bAufTruemmer = true;
		s_aAlle.RemoveItem(this);
		owner.SetFlags(EntityFlags.ACTIVE | EntityFlags.VISIBLE, false);
		SetEventMask(owner, EntityEvent.FRAME);
	}

	//------------------------------------------------------------------------------------------------
	//! Kein Truemmerstueck, oder das Teil war schon zerstoert: nur der Belag am Stumpf bleibt
	void Verschwinde()
	{
		s_aAlle.RemoveItem(this);
		IEntity owner = GetOwner();
		if (!owner)
			return;

		if (!m_sStumpfmodell.IsEmpty())
		{
			m_Stumpf = Resource.Load(m_sStumpfmodell);
			if (m_Stumpf && m_Stumpf.IsValid() && m_Stumpf.GetResource().ToVObject())
			{
				owner.SetObject(m_Stumpf.GetResource().ToVObject(), "");
				return;
			}
		}

		owner.ClearFlags(EntityFlags.VISIBLE, false);
	}

	//------------------------------------------------------------------------------------------------
	//! Nur solange der Belag auf einem Truemmerstueck liegt: das Spiel loescht das Stueck, aber nicht seine Kinder
	override protected void EOnFrame(IEntity owner, float timeSlice)
	{
		if (!m_bAufTruemmer || (m_Truemmer && !m_Truemmer.IsDeleted() && owner.GetParent() == m_Truemmer))
			return;

		m_bAufTruemmer = false;
		ClearEventMask(owner, EntityEvent.FRAME);
		owner.ClearFlags(EntityFlags.VISIBLE, false);
		GetGame().GetCallqueue().CallLater(Loesche, 0, false, owner);
	}

	//------------------------------------------------------------------------------------------------
	protected static void Loesche(IEntity belag)
	{
		if (belag && !belag.IsDeleted())
			SCR_EntityHelper.DeleteEntityAndChildren(belag);
	}

	//------------------------------------------------------------------------------------------------
	protected static void Nachschau()
	{
		int n = Math.Min(JE_RUNDE, s_aAlle.Count());
		for (int i = 0; i < n; i++)
		{
			s_iNaechster++;
			if (s_iNaechster >= s_aAlle.Count())
				s_iNaechster = 0;

			if (s_aAlle.IsIndexValid(s_iNaechster) && s_aAlle[s_iNaechster])
				s_aAlle[s_iNaechster].Pruefe();
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void Pruefe()
	{
		IEntity owner = GetOwner();
		if (!owner || m_bAufTruemmer)
			return;

		if (!m_Traeger && owner.GetParent())
			m_Traeger = SCR_DestructionMultiPhaseComponent.Cast(owner.GetParent().FindComponent(SCR_DestructionMultiPhaseComponent));

		if (m_Traeger && m_Traeger.GetDamagePhase() > 0)
			Verschwinde();
	}

	//------------------------------------------------------------------------------------------------
	override protected void OnPostInit(IEntity owner)
	{
		super.OnPostInit(owner);
		SetEventMask(owner, EntityEvent.INIT);
	}

	//------------------------------------------------------------------------------------------------
	override protected void EOnInit(IEntity owner)
	{
		if (System.IsConsoleApp() || !GetGame() || !GetGame().InPlayMode())
			return;

		s_aAlle.Insert(this);
		if (GetGame().GetCallqueue().GetRemainingTime(Nachschau) == -1)
			GetGame().GetCallqueue().CallLater(Nachschau, NACHSCHAU_MS, true);
	}

	//------------------------------------------------------------------------------------------------
	override protected void OnDelete(IEntity owner)
	{
		s_aAlle.RemoveItem(this);
		super.OnDelete(owner);
	}
}

//------------------------------------------------------------------------------------------------
[EntityEditorProps(category: "NDS_Schilder", description: "Leitpfosten entlang einer Strasse: Kind einer Spline oder Polylinie auf der Strassenmitte", dynamicBox: true, visible: false)]
class NDS_LeitpfostenGeneratorEntityClass : PrefabGeneratorEntityClass
{
}

//! Setzt Pfostenpaare nach den Hinweisen fuer Leitpfosten (HLB): 50 m auf der Geraden, in Kurven und auf Wunsch davor und danach enger, Spitze zur Fahrbahn,
//! rechts das Rechteck, links die runden Rueckstrahler. Rechts in Zeichenrichtung der Linie traegt alle 200 m ein Pfosten das Stationszeichen.
//! Kreuzungen, Einmuendungen und Orte: am Punkt der Linie "Generate" ausschalten und dort die gelben Pfosten von Hand setzen.
class NDS_LeitpfostenGeneratorEntity : PrefabGeneratorEntity
{
	[Attribute("7.1", UIWidgets.EditBox, "Breite der befestigten Fahrbahn in m. Asphaltstrassen des Spiels: Road Width 8 ergibt 7,1, Road Width 12 ergibt 10,6", params: "0 40 0.1", category: "Leitpfosten")]
	protected float m_fStrassenbreite;

	[Attribute("0.5", UIWidgets.EditBox, "Abstand der Pfostenspitze von der befestigten Kante in m (Vorschrift: mindestens 0,50)", params: "0 10 0.05", category: "Leitpfosten")]
	protected float m_fSeitenabstand;

	[Attribute("1", UIWidgets.CheckBox, "Pfosten am rechten Rand (in Zeichenrichtung der Linie)", category: "Leitpfosten")]
	protected bool m_bRechts;

	[Attribute("1", UIWidgets.CheckBox, "Pfosten am linken Rand", category: "Leitpfosten")]
	protected bool m_bLinks;

	[Attribute("1", UIWidgets.CheckBox, "In Kurven enger setzen", category: "Leitpfosten")]
	protected bool m_bKurven;

	[Attribute("2", UIWidgets.EditBox, "Abstand in Kurven als Vielfaches der Vorschrift (Tafel 1 der HLB von 1957). 1 = genau nach Tafel, sehr dicht; 2 = halb so viele Pfosten, ab 400 m Radius wie auf der Geraden", params: "1 5 0.1", category: "Leitpfosten")]
	protected float m_fKurvenfaktor;

	[Attribute(uiwidget: UIWidgets.ResourcePickerThumbnail, desc: "Pfosten mit Stationszeichen. Mehrere Eintraege werden gemischt (z. B. neu und gebraucht). Leer = keine Stationszeichen", params: "et", category: "Stationszeichen")]
	protected ref array<ResourceName> m_aPfostenStation;

	[Attribute(uiwidget: UIWidgets.EditBox, desc: "Haeufigkeit je Eintrag der Liste darueber, wie bei Weights. Fehlt ein Wert, gilt 1", params: "0 inf", category: "Stationszeichen")]
	protected ref array<float> m_aGewichteStation;

	[Attribute("200", UIWidgets.EditBox, "Abstand der Stationszeichen in m", params: "50 1000 50", category: "Stationszeichen")]
	protected int m_iStationsabstand;

	[Attribute("10", UIWidgets.EditBox, "Nummer des Abschnitts", category: "Stationszeichen")]
	protected string m_sAbschnitt;

	[Attribute("0", UIWidgets.EditBox, "Station am ersten Punkt der Linie in m", params: "0 99999 1", category: "Stationszeichen")]
	protected int m_iStationAnfang;

	[Attribute("B", UIWidgets.EditBox, "Klasse der Strasse: B, L oder K", category: "Stationszeichen")]
	protected string m_sKlasse;

	[Attribute("999", UIWidgets.EditBox, "Nummer der Strasse", category: "Stationszeichen")]
	protected string m_sNummer;

	[Attribute("XX", UIWidgets.EditBox, "Kennzeichen des Kreises", category: "Stationszeichen")]
	protected string m_sKreis;

#ifdef WORKBENCH
	protected static const float HALBE_TIEFE = 0.06;	//!< der Ursprung liegt in der Pfostenmitte, 60 mm hinter der Spitze
	protected static const int FENSTER = 10;			//!< Meter vor und hinter der Stelle, aus denen der Radius bestimmt wird
	protected static const float UEBERGANG = 0.5;		//!< der Abstand waechst je Meter neben der Kurve um 0,5 m: ergibt die Uebergangsabstaende der Tafel 1

	//------------------------------------------------------------------------------------------------
	//! Die Linie wird je Meter abgetastet (Punkt i = i Meter ab Anfang), m_fDistance bleibt der groesste Pfostenabstand
	override protected void GenerateAssetPoints(notnull array<ref SCR_PrefabGeneratorPointMeta> metas)
	{
		float abstand = m_fDistance;
		m_fDistance = 1;
		super.GenerateAssetPoints(metas);
		m_fDistance = abstand;
	}

	//------------------------------------------------------------------------------------------------
	//! "Generate" am Punkt gilt von dort bis zum naechsten Punkt. Das Spiel sucht die Punktdaten bei einer Spline unter der falschen Nummer
	//! (Stuetzpunkt statt Ankerpunkt): Die Luecke fehlt dann oder reicht bis zum Ende der Linie
	override protected array<ref SCR_PrefabGeneratorPointMeta> GetMetaListSplineFromShapeOffset()
	{
		array<ref SCR_PrefabGeneratorPointMeta> metas = super.GetMetaListSplineFromShapeOffset();
		array<int> anker = m_ShapeNextPointHelper.GetAnchorPointIndices();
		map<int, ref ShapePointDataScriptBase> daten = GetFirstPointDataMap(PrefabGeneratorPointData);
		if (!anker || !daten)
			return metas;

		bool setzen = true;
		foreach (int i, SCR_PrefabGeneratorPointMeta meta : metas)
		{
			int punkt = anker.Find(i);
			if (punkt >= 0)
			{
				PrefabGeneratorPointData angabe = PrefabGeneratorPointData.Cast(daten.Get(punkt));
				setzen = !angabe || angabe.m_bGenerate;
			}

			meta.m_bGenerate = setzen;
		}

		return metas;
	}

	//------------------------------------------------------------------------------------------------
	override protected void Generate()
	{
		WorldEditorAPI api = _WB_GetEditorAPI();
		if (!api || api.UndoOrRedoIsRestoring())
			return;

		DeleteAllChildren();
		int laenge = m_aPoints.Count() - 1;
		if (!m_PrefabNames || m_PrefabNames.IsEmpty() || laenge < 1 || m_fDistance < 1)
			return;

		array<float> radien = {};
		array<bool> linkskurve = {};
		Radien(radien, linkskurve);

		array<int> stellen = {};
		VerteilePfosten(radien, stellen);

		int zaehler = 0;
		int nummer = 0;
		foreach (int stelle : stellen)
		{
			int station = m_iStationAnfang + stelle;
			bool zeichen = m_aPfostenStation && !m_aPfostenStation.IsEmpty() && m_iStationsabstand > 0 && station > 0 && station % m_iStationsabstand == 0;
			bool eng = m_bKurven && radien[stelle] <= 100;
			zaehler++;
			if (!eng)
				zaehler = 0;

			if (!m_aPoints[stelle].m_bDraw)
				continue;

			// In engen Kurven steht innen nur jedem zweiten Pfosten einer gegenueber
			bool innenAus = eng && zaehler % 2 == 1;
			if (m_bRechts && (zeichen || !innenAus || linkskurve[stelle]))
			{
				if (zeichen)
				{
					SetzeStationszeichen(api, Setze(api, WaehlePfosten(m_aPfostenStation, m_aGewichteStation), stelle, true), station, nummer % 2 == 1);
					nummer++;
				}
				else
				{
					Setze(api, WaehlePfosten(m_PrefabNames, m_Weights), stelle, true);
				}
			}

			if (m_bLinks && (!innenAus || !linkskurve[stelle]))
				Setze(api, WaehlePfosten(m_PrefabNames, m_Weights), stelle, false);
		}
	}

	//------------------------------------------------------------------------------------------------
	//! Zufaellig nach Gewicht aus der Liste, so lassen sich neue, gebrauchte und geknickte Pfosten mischen
	protected ResourceName WaehlePfosten(notnull array<ResourceName> pfosten, array<float> haeufigkeit)
	{
		array<float> gewichte = {};
		for (int i = 0; i < pfosten.Count(); i++)
		{
			if (haeufigkeit && haeufigkeit.IsIndexValid(i))
				gewichte.Insert(haeufigkeit[i]);
			else
				gewichte.Insert(1);
		}

		return pfosten[Math.ClampInt(SCR_ArrayHelper.GetWeightedIndex(gewichte, m_RandomGenerator.RandFloat01()), 0, pfosten.Count() - 1)];
	}

	//------------------------------------------------------------------------------------------------
	//! Pfosten stehen senkrecht, auch am Hang: nur die Himmelsrichtung kommt von der Linie. Ungedreht zeigt die Spitze nach rechts (linker Strassenrand)
	protected IEntitySource Setze(notnull WorldEditorAPI api, ResourceName pfosten, int stelle, bool rechts)
	{
		vector vor = m_aPoints[stelle].m_vForward;
		vor[1] = 0;
		vor.Normalize();
		vector quer = Vector(vor[2], 0, -vor[0]);
		float gier = Math.Atan2(vor[0], vor[2]) * Math.RAD2DEG;
		float seite = m_fStrassenbreite * 0.5 + m_fSeitenabstand + HALBE_TIEFE;
		if (rechts)
			gier += 180;
		else
			seite = -seite;

		vector ort = CoordToParent(m_aPoints[stelle].m_vPos + quer * seite);
		if (m_bSnapOffsetShapeToTheGround)
			ort[1] = api.GetTerrainSurfaceY(ort[0], ort[2]) + m_vShapeOffset[1];
		else
			ort[1] = ort[1] + m_vShapeOffset[1];

		return api.CreateEntity(pfosten, string.Empty, m_iSourceLayerID, m_Source, CoordToLocal(ort), Vector(0, gier, 0));
	}

	//------------------------------------------------------------------------------------------------
	protected void SetzeStationszeichen(notnull WorldEditorAPI api, IEntitySource pfosten, int station, bool tauschen)
	{
		if (!pfosten)
			return;

		for (int i = 0; i < pfosten.GetComponentCount(); i++)
		{
			if (pfosten.GetComponent(i).GetClassName() != "NDS_StationszeichenComponent")
				continue;

			array<ref ContainerIdPathEntry> weg = {new ContainerIdPathEntry("components", i)};
			api.SetVariableValue(pfosten, weg, "m_sAbschnitt", m_sAbschnitt);
			api.SetVariableValue(pfosten, weg, "m_iStation", station.ToString());
			api.SetVariableValue(pfosten, weg, "m_sKlasse", m_sKlasse);
			api.SetVariableValue(pfosten, weg, "m_sNummer", m_sNummer);
			api.SetVariableValue(pfosten, weg, "m_sKreis", m_sKreis);
			if (tauschen)
				api.SetVariableValue(pfosten, weg, "m_bSeitenTauschen", "1");

			return;
		}
	}

	//------------------------------------------------------------------------------------------------
	//! Radius an jeder Stelle im Grundriss (Umkreis dreier Punkte)
	protected void Radien(notnull array<float> radien, notnull array<bool> linkskurve)
	{
		int letzter = m_aPoints.Count() - 1;
		for (int i = 0; i <= letzter; i++)
		{
			vector a = m_aPoints[Math.Max(i - FENSTER, 0)].m_vPos;
			vector b = m_aPoints[i].m_vPos;
			vector c = m_aPoints[Math.Min(i + FENSTER, letzter)].m_vPos;
			a[1] = 0;
			b[1] = 0;
			c[1] = 0;
			vector ab = b - a;
			vector bc = c - b;
			float kreuz = ab[0] * bc[2] - ab[2] * bc[0];		// doppelte Dreiecksflaeche, positiv = Linkskurve
			float flaeche = Math.AbsFloat(kreuz);
			float radius = 100000;
			if (flaeche > 0.0001)
				radius = Math.Min(ab.Length() * bc.Length() * vector.Distance(a, c) / (2 * flaeche), radius);

			radien.Insert(radius);
			linkskurve.Insert(kreuz > 0);
		}
	}

	//------------------------------------------------------------------------------------------------
	//! Tafel 1 der HLB, dazwischen geradlinig, mal Kurvenfaktor
	protected float KurvenAbstand(float radius)
	{
		array<float> r = {20, 50, 100, 200, 300, 400, 500, 600};
		array<float> d = {3, 5, 10, 15, 20, 30, 40, 50};
		if (radius <= r[0])
			return d[0] * m_fKurvenfaktor;

		for (int i = 1; i < r.Count(); i++)
		{
			if (radius <= r[i])
				return Math.Lerp(d[i - 1], d[i], (radius - r[i - 1]) / (r[i] - r[i - 1])) * m_fKurvenfaktor;
		}

		return m_fDistance;
	}

	//------------------------------------------------------------------------------------------------
	//! Stellen in ganzen Metern ab Anfang der Linie. Alle Stationsabstand-Meter steht immer ein Pfosten, dazwischen teilen sich die Abstaende nach der Kurve auf
	protected void VerteilePfosten(notnull array<float> radien, notnull array<int> stellen)
	{
		int n = radien.Count();
		array<float> erlaubt = {};
		foreach (float r : radien)
		{
			if (m_bKurven)
				erlaubt.Insert(Math.Min(KurvenAbstand(r), m_fDistance));
			else
				erlaubt.Insert(m_fDistance);
		}

		for (int i = 1; i < n; i++)
			erlaubt[i] = Math.Min(erlaubt[i], erlaubt[i - 1] + UEBERGANG);

		for (int j = n - 2; j >= 0; j--)
			erlaubt[j] = Math.Min(erlaubt[j], erlaubt[j + 1] + UEBERGANG);

		int raster = m_iStationsabstand;
		if (raster < 1)
			raster = 200;

		int anfang = 0;
		stellen.Insert(0);
		while (anfang < n - 1)
		{
			// bis zur naechsten vollen Station, am Ende der Linie bis zum Schluss
			int ende = anfang + raster - (m_iStationAnfang + anfang) % raster;
			bool voll = ende <= n - 1;
			if (!voll)
				ende = n - 1;

			array<int> block = {};
			int s = anfang;
			while (s < ende)
			{
				int schritt = 1;
				while (schritt + 1 <= m_fDistance && s + schritt + 1 < n && schritt + 1 <= Math.Max(erlaubt[s], erlaubt[s + schritt + 1]))
					schritt++;

				s += schritt;
				if (s + 1 >= n && s < ende)
					s = ende;

				block.Insert(s);
			}

			// Am Ende der Linie bleibt der Rest frei, sonst rueckt der Block so zusammen, dass der letzte Pfosten auf der Station steht
			float faktor = 1;
			if (voll && !block.IsEmpty())
				faktor = (ende - anfang) / (float)(block[block.Count() - 1] - anfang);

			foreach (int p : block)
			{
				int stelle = anfang + Math.Round((p - anfang) * faktor);
				if (stelle <= n - 1 && stelle > stellen[stellen.Count() - 1])
					stellen.Insert(stelle);
			}

			anfang = ende;
		}
	}
#endif
}
