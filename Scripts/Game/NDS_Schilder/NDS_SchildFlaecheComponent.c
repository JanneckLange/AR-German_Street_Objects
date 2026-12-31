//! Schildflaeche mit frei einstellbarem Inhalt.
//! Die Flaeche ist ein eigenes, duennes Netz vor der Tafel. Ihr Material benutzt "$rendertarget" als BCRMap.
//! Gezeichnet wird nur, solange eine Kamera in Sichtweite VOR der Flaeche steht oder gleich davor stehen wird. Sonst ist die Flaeche
//! unsichtbar und kostet weder Speicher noch Rechenzeit; die Tafel darunter zeigt dann ihr festes Bild (Grundfarbe und Rand).
//! In der Naehe (NDS_SchildVerwaltung.NAH) sind immer beide Seiten gezeichnet: wer um ein Schild herumgeht oder -fliegt, saehe sonst
//! bis zur naechsten Pruefung eine leere Tafel (vom Nutzer am 28.12.2026 im Spiel bemerkt).
//! Ist die Tafel zerstoerbar (SCR_DestructionMultiPhaseComponent am Eltern-Entity, wie bei den Schildern des Spiels), zieht die Flaeche mit ihrem
//! Text auf das Truemmerstueck um (NDS_TafelTruemmer in NDS_Truemmer.c ruft WechsleTraeger). Gibt es keines, verschwindet sie: der Baustein des
//! Spiels loescht nur zerstoerbare Kinder, die Flaeche bliebe sonst in der Luft stehen.
//! Den Inhalt liefert entweder ein NDS_SchildInhaltComponent am Eltern-Entity (Ortsname usw. als einfache Felder)
//! oder die eigene Liste m_aElemente.

//------------------------------------------------------------------------------------------------
//! Schaltet alle Schildflaechen einer Welt nach Entfernung zur Kamera ein und aus (ein Aufruf alle TAKT ms fuer alle).
class NDS_SchildVerwaltung
{
	static const int TAKT = 250;		//!< Millisekunden zwischen zwei Pruefungen
	static const float NAH = 30;		//!< bis zu dieser Entfernung (m) sind auch abgewandte Flaechen gezeichnet
	static const float VORAUS = 1.5;	//!< so viele Sekunden wird die Bewegung der Kamera vorausgerechnet
	static const int NACHLAUF = 12;		//!< so viele Pruefungen (3 s) bleibt eine Flaeche noch gezeichnet, wenn sie nicht mehr gebraucht wird
	static const int HOECHSTENS = 48;	//!< so viele Schildtexturen gleichzeitig, weitere warten
	static const float NORMALWINKEL = 60;	//!< Bildwinkel (lotrecht, Grad), fuer den die Sichtweite der Flaechen gilt

	protected static ref array<NDS_SchildFlaecheComponent> s_aFlaechen = {};
	protected static ScriptCallQueue s_Warteschlange;
	protected static vector s_vLetzteKamera;
	protected static float s_fZoom = 1;
	protected static bool s_bLetzteGueltig;

	//------------------------------------------------------------------------------------------------
	static void Melde(NDS_SchildFlaecheComponent flaeche)
	{
		if (!flaeche || !GetGame())
			return;

		if (!s_aFlaechen.Contains(flaeche))
			s_aFlaechen.Insert(flaeche);

		// nach einem Weltwechsel gibt es eine neue Warteschlange
		ScriptCallQueue schlange = GetGame().GetCallqueue();
		if (schlange && schlange != s_Warteschlange)
		{
			s_Warteschlange = schlange;
			s_bLetzteGueltig = false;
			schlange.CallLater(Pruefe, TAKT, true);
		}
	}

	//------------------------------------------------------------------------------------------------
	static void Vergiss(NDS_SchildFlaecheComponent flaeche)
	{
		s_aFlaechen.RemoveItem(flaeche);
	}

	//------------------------------------------------------------------------------------------------
	static void Pruefe()
	{
		if (!GetGame())
			return;

		BaseWorld welt = GetGame().GetWorld();
		if (!welt)
			return;

		vector kamera[4];
		welt.GetCurrentCamera(kamera);

		// Durch ein Fernglas oder Zielfernrohr sind Schilder weiter lesbar: die Sichtweite waechst mit der Vergroesserung
		float zoom = 1;
		CameraManager kameras = GetGame().GetCameraManager();
		if (kameras)
		{
			CameraBase aktuelle = kameras.CurrentCamera();
			if (aktuelle)
			{
				float winkel = aktuelle.GetVerticalFOV();
				if (winkel > 1 && winkel < NORMALWINKEL)
					zoom = NORMALWINKEL / winkel;
			}
		}

		// Nicht jede Vergroesserung steht an der Kamera (der Bildwinkel kann auch unmittelbar an der Welt gesetzt sein): zusaetzlich am Bild messen.
		// Zwei Punkte 10 m vor der Kamera, 1 m uebereinander: ihr Abstand auf dem Bildschirm ergibt den tatsaechlichen Bildwinkel.
		WorkspaceWidget flaeche0 = GetGame().GetWorkspace();
		if (flaeche0)
		{
			vector vorn = kamera[3] + kamera[2] * 10;
			vector a = flaeche0.ProjWorldToScreenNative(vorn, welt);
			vector b = flaeche0.ProjWorldToScreenNative(vorn + kamera[1], welt);
			float pixel = Math.AbsFloat(b[1] - a[1]);
			float breit, hoch;
			flaeche0.GetScreenSize(breit, hoch);
			if (pixel > 0.5 && hoch > 1)
			{
				float halb = hoch * 0.05 / pixel;	// Tangens des halben Bildwinkels
				float gemessen = Math.Tan(NORMALWINKEL * 0.5 * Math.DEG2RAD) / halb;
				if (gemessen > zoom)
					zoom = gemessen;
			}
		}

		zoom = Math.Clamp(zoom, 1, 8);
		s_fZoom = zoom;

		int aktiv;
		NDS_SchildFlaecheComponent flaeche;
		for (int i = s_aFlaechen.Count() - 1; i >= 0; i--)
		{
			flaeche = s_aFlaechen[i];
			if (!flaeche)
				s_aFlaechen.Remove(i);
			else if (flaeche.IstAn())
				aktiv++;
		}

		// Wo die Kamera in VORAUS Sekunden steht, wenn sie sich so weiterbewegt: Flaechen, vor die sie gleich kommt, werden schon jetzt gezeichnet.
		// Ein Sprung der Kamera (Kamerawechsel, Teleport) zaehlt nicht als Bewegung.
		vector voraus = kamera[3];
		if (s_bLetzteGueltig)
		{
			vector weg = kamera[3] - s_vLetzteKamera;
			if (weg.LengthSq() < 100 * 100 * TAKT * TAKT * 0.000001)
				voraus = kamera[3] + weg * (VORAUS * 1000 / TAKT);
		}

		s_vLetzteKamera = kamera[3];
		s_bLetzteGueltig = true;

		foreach (NDS_SchildFlaecheComponent f : s_aFlaechen)
		{
			aktiv += f.Pruefe(kamera[3], voraus, zoom, aktiv < HOECHSTENS);
		}
	}

	//------------------------------------------------------------------------------------------------
	//! Fuer Pruefungen: die zuletzt erkannte Vergroesserung (1 = normaler Bildwinkel)
	static float GetZoom()
	{
		return s_fZoom;
	}

	//------------------------------------------------------------------------------------------------
	//! Fuer Pruefungen: Zahl der gerade gezeichneten Flaechen, alle = Zahl der angemeldeten
	static int Zaehle(out int alle)
	{
		int an;
		alle = 0;
		foreach (NDS_SchildFlaecheComponent f : s_aFlaechen)
		{
			if (!f)
				continue;

			alle++;
			if (f.IstAn())
				an++;
		}

		return an;
	}
}

//------------------------------------------------------------------------------------------------
[ComponentEditorProps(category: "NDS_Schilder", description: "Schildflaeche mit einstellbarem Inhalt (zeichnet nur in der Naehe)")]
class NDS_SchildFlaecheComponentClass : ScriptComponentClass
{
}

class NDS_SchildFlaecheComponent : ScriptComponent
{
	[Attribute("0", UIWidgets.EditBox, "Nummer der Flaeche innerhalb der Aufstellung. Der Inhalt-Baustein am Eltern-Entity entscheidet danach, was hier steht (Ortstafel: 0 = Ortseingang, 1 = Ortsende)", category: "Schild")]
	protected int m_iFlaeche;

	[Attribute("0.941 0.792 0 1", UIWidgets.ColorPicker, "Grundfarbe, falls kein Inhalt-Baustein am Eltern-Entity sitzt", category: "Schild")]
	protected ref Color m_Grundfarbe;

	[Attribute(desc: "Eigener Inhalt, falls kein Inhalt-Baustein am Eltern-Entity sitzt", category: "Schild")]
	protected ref array<ref NDS_SchildElement> m_aElemente;

	[Attribute("900", UIWidgets.EditBox, "Breite der Schildflaeche in mm (gehoert zum Modell)", category: "Schild (Technik)")]
	protected float m_fBreite;

	[Attribute("600", UIWidgets.EditBox, "Hoehe der Schildflaeche in mm (gehoert zum Modell)", category: "Schild (Technik)")]
	protected float m_fHoehe;

	[Attribute("0.6", UIWidgets.EditBox, "Bildpunkte je mm. Kleiner spart Speicher, groesser ist aus der Naehe schaerfer", params: "0.1 2 0.05", category: "Schild (Technik)")]
	protected float m_fAufloesung;

	[Attribute("1", UIWidgets.EditBox, "Schmalere Schrift: auf diese Breite wird die Schrift gestaucht (1 = Mittelschrift, 0.73 = so schmal wie die Engschrift). Die Textur wird dafuer breiter, alles andere bleibt gleich", params: "0.4 1 0.01", category: "Schild (Technik)")]
	protected float m_fStauchung;

	[Attribute("1", UIWidgets.CheckBox, "Stark verwittert: heller Schleier ueber dem Bild. Aus bei Schildern, deren Verfall ganz als Decal davor liegt (Verkehrszeichen)", category: "Schild (Technik)")]
	protected bool m_bBleicht;

	[Attribute("120", UIWidgets.EditBox, "Bis zu dieser Entfernung in m wird der Inhalt gezeichnet", params: "5 1000 5", category: "Schild (Technik)")]
	protected float m_fSichtweite;

	[Attribute("{41E2D8DA43E65422}UI/layouts/NDS_Schilder/SchildText.layout", UIWidgets.ResourceNamePicker, "Rahmen", "layout", category: "Schild (Technik)")]
	protected ResourceName m_sRahmen;

	protected static const int ZEIGEN = 150;	//!< Millisekunden vom Zeichnen bis zum Einblenden
	protected static const int ANHALTEN = 1000;	//!< danach wird die Textur nicht mehr neu gezeichnet
	protected static const int MINDESTENS = 5;	//!< so viele Durchgaenge der Warteschlange muessen vorher noch gelaufen sein (Ruckler beim Laden)
	protected static const int TRAEGERFRIST = 100;	//!< so lange nach der Zerstoerung darf das Truemmerstueck auf sich warten lassen (Mitspieler)
	protected static const float BLEICH = 0.035;	//!< stark verwittert: so viel heller Schleier liegt ueber dem ganzen Bild
	protected static const float RUECKWEG = 1.15;	//!< ausgeschaltet wird erst etwas weiter weg als eingeschaltet

	protected Widget m_wRahmen;
	protected RTTextureWidget m_wTextur;
	protected ref NDS_SchildTexturZeichner m_Zeichner;
	protected bool m_bAn;
	protected SCR_DestructionMultiPhaseComponent m_Traeger;	//!< zerstoerbare Tafel, auf der die Flaeche liegt (kann fehlen)
	protected bool m_bTraegerGesucht;
	protected bool m_bHoertZu;	//!< am Schadens-Ereignis des Traegers angemeldet (nur solange die Flaeche gezeichnet ist)
	protected IEntity m_Truemmer;	//!< Truemmerstueck, auf dem die Flaeche nach der Zerstoerung liegt
	protected bool m_bAufTruemmer;
	protected bool m_bBleich;	//!< auf dem Truemmerstueck: die Tafel war ausgebleicht (NDS_VerfallComponent)
	protected int m_iDurchgang;	//!< Durchgaenge der Warteschlange seit Ablauf von ANHALTEN
	protected int m_iUnnoetig;	//!< Pruefungen in Folge, in denen die Flaeche nicht mehr gebraucht wurde

	//------------------------------------------------------------------------------------------------
	bool IstAn()
	{
		return m_bAn;
	}

	//------------------------------------------------------------------------------------------------
	int GetFlaeche()
	{
		return m_iFlaeche;
	}

	//------------------------------------------------------------------------------------------------
	//! Neu zeichnen, zum Beispiel nachdem ein Skript den Inhalt-Baustein geaendert hat
	void ZeichneNeu()
	{
		if (!m_bAn)
			return;

		Schalte(false);
		Schalte(true);
	}

	//------------------------------------------------------------------------------------------------
	//! Von der Verwaltung: liefert +1, wenn die Flaeche eingeschaltet wurde, -1 nach dem Ausschalten, sonst 0
	int Pruefe(vector kamera, vector voraus, float zoom, bool darfNeu)
	{
		IEntity owner = GetOwner();
		if (!owner)
			return 0;

		vector lage[4];
		owner.GetWorldTransform(lage);
		float weit = m_fSichtweite * zoom;
		if (m_bAn)
			weit *= RUECKWEG;

		// Von hinten sieht man die Flaeche nicht (die Rueckseite einer Tafel hat ihre eigene). Gezeichnet wird deshalb, wenn die Kamera vor der
		// Flaeche steht, gleich davor stehen wird oder so nah ist, dass sie in einem Augenblick herum sein kann.
		float nah = NDS_SchildVerwaltung.NAH;
		if (m_bAn)
			nah *= RUECKWEG;

		float abstand = vector.DistanceSq(kamera, lage[3]);
		bool soll = abstand < weit * weit && (abstand < nah * nah || vector.Dot(kamera - lage[3], lage[2]) > 0 || vector.Dot(voraus - lage[3], lage[2]) > 0);

		// Auf einer zerstoerten Tafel steht nichts mehr (auch nicht bei Mitspielern, die erst spaeter dazukommen)
		if ((soll || m_bAn) && TraegerZerstoert(owner))
		{
			// Gezeichnete Flaechen raeumt TraegerWeg() ab, sobald feststeht, dass kein Truemmerstueck sie uebernimmt; hier nur als Rueckhalt
			if (m_bAn && m_iUnnoetig < NDS_SchildVerwaltung.NACHLAUF - 2)
				m_iUnnoetig = NDS_SchildVerwaltung.NACHLAUF - 2;

			soll = false;
		}

		if (soll == m_bAn)
		{
			m_iUnnoetig = 0;
			return 0;
		}

		// Nicht sofort ausschalten: wer kurz stehen bleibt oder hin und her geht, loest sonst jedes Mal ein neues Zeichnen aus
		if (!soll)
		{
			m_iUnnoetig++;
			if (m_iUnnoetig < NDS_SchildVerwaltung.NACHLAUF)
				return 0;
		}

		m_iUnnoetig = 0;

		if (soll && !darfNeu)
			return 0;

		Schalte(soll);
		if (m_bAn == soll)
		{
			if (soll)
				return 1;

			return -1;
		}

		return 0;
	}

	//------------------------------------------------------------------------------------------------
	//! Die zerstoerbare Tafel (oder der Rohrrahmen), auf der die Flaeche liegt: das naechste Eltern-Entity mit dem Zerstoerungs-Baustein des Spiels
	protected bool TraegerZerstoert(IEntity owner)
	{
		if (!m_bTraegerGesucht)
		{
			m_bTraegerGesucht = true;
			IEntity eltern = owner.GetParent();
			while (eltern && !m_Traeger)
			{
				m_Traeger = SCR_DestructionMultiPhaseComponent.Cast(eltern.FindComponent(SCR_DestructionMultiPhaseComponent));
				eltern = eltern.GetParent();
			}
		}

		return m_Traeger && (m_Traeger.IsDestroyed() || m_Traeger.GetDamagePhase() > 0);
	}

	//------------------------------------------------------------------------------------------------
	//! Vom Schadens-Ereignis des Traegers. Gleich danach uebernimmt das Truemmerstueck die Flaeche; kommt keines, wird sie ausgeblendet
	protected void TraegerGeaendert(EDamageState zustand)
	{
		if (zustand == EDamageState.DESTROYED && m_bAn)
			GetGame().GetCallqueue().CallLater(TraegerWeg, TRAEGERFRIST);
	}

	//------------------------------------------------------------------------------------------------
	protected void TraegerWeg()
	{
		IEntity owner = GetOwner();
		if (owner && m_bAn && TraegerZerstoert(owner))
			Schalte(false);
	}

	//------------------------------------------------------------------------------------------------
	//! Von NDS_TafelTruemmer: die Flaeche zieht mit ihrem Text von der zerstoerten Tafel auf das Truemmerstueck um und bewegt sich mit ihm.
	//! Sie bleibt bei der Verwaltung angemeldet. Das Spiel loescht nur das Truemmerstueck, nicht seine Kinder: die Flaeche sieht deshalb
	//! jedes Bild nach (EOnFrame, nur in diesen paar Sekunden) und loescht sich mit ihm.
	void WechsleTraeger(notnull IEntity alt, notnull IEntity neu)
	{
		IEntity owner = GetOwner();
		if (!owner || owner.IsDeleted() || System.IsConsoleApp())
			return;

		// Den Inhalt mitnehmen: am Truemmerstueck gibt es keinen Inhalt-Baustein mehr, und die Flaeche muss sich noch einmal zeichnen koennen
		array<ref NDS_SchildElement> elemente = {};
		Color grund;
		NDS_SchildInhaltComponent inhalt = FindeInhalt(owner);
		if (inhalt && inhalt.Erzeuge(m_iFlaeche, elemente, grund))
		{
			m_aElemente = elemente;
			if (grund)
				m_Grundfarbe = grund;
		}

		m_bBleich = IstBleich(owner);
		HoerZu(false);
		m_Traeger = null;
		m_bTraegerGesucht = true;	// ein Truemmerstueck ist kein zerstoerbarer Traeger
		GetGame().GetCallqueue().Remove(TraegerWeg);

		// Lage auf der Tafel ausrechnen und auf das Truemmerstueck uebertragen (es kann etwas angehoben worden sein)
		vector lageAlt[4], lageNeu[4], lage[4], aufTafel[4];
		alt.GetWorldTransform(lageAlt);
		neu.GetWorldTransform(lageNeu);
		owner.GetWorldTransform(lage);
		Math3D.MatrixInvMultiply4(lageAlt, lage, aufTafel);
		Math3D.MatrixMultiply4(lageNeu, aufTafel, lage);
		alt.RemoveChild(owner, true);
		owner.SetWorldTransform(lage);
		neu.AddChild(owner, -1, EAddChildFlags.AUTO_TRANSFORM | EAddChildFlags.RECALC_LOCAL_TRANSFORM);
		m_Truemmer = neu;
		m_bAufTruemmer = true;
		owner.SetFlags(EntityFlags.ACTIVE, false);
		SetEventMask(owner, EntityEvent.FRAME);
	}

	//------------------------------------------------------------------------------------------------
	override protected void EOnFrame(IEntity owner, float timeSlice)
	{
		if (!m_bAufTruemmer || (m_Truemmer && !m_Truemmer.IsDeleted() && owner.GetParent() == m_Truemmer))
			return;

		m_bAufTruemmer = false;
		ClearEventMask(owner, EntityEvent.FRAME);
		if (m_bAn)
			Schalte(false);

		NDS_SchildVerwaltung.Vergiss(this);
		GetGame().GetCallqueue().CallLater(LoescheFlaeche, 0, false, owner);
	}

	//------------------------------------------------------------------------------------------------
	protected static void LoescheFlaeche(IEntity flaeche)
	{
		if (flaeche && !flaeche.IsDeleted())
			SCR_EntityHelper.DeleteEntityAndChildren(flaeche);
	}

	//------------------------------------------------------------------------------------------------
	//! Von NDS_TafelTruemmer: die Tafel ist zerstoert, es gibt aber kein Truemmerstueck
	void Verschwinde()
	{
		if (m_bAn)
			Schalte(false);
	}

	//------------------------------------------------------------------------------------------------
	protected void HoerZu(bool an)
	{
		if (an == m_bHoertZu)
			return;

		m_bHoertZu = false;
		if (!m_Traeger)
			return;

		if (an)
			m_Traeger.GetOnDamageStateChanged().Insert(TraegerGeaendert);
		else
			m_Traeger.GetOnDamageStateChanged().Remove(TraegerGeaendert);

		m_bHoertZu = an;
	}

	//------------------------------------------------------------------------------------------------
	//! Stark verwittert: die Folie ist ausgebleicht, das Bild wird gedaempft gezeichnet
	protected bool IstBleich(IEntity owner)
	{
		return m_bBleicht && (m_bBleich || NDS_VerfallComponent.ZustandAn(owner.GetParent()) == NDS_EVerfall.STARK_VERWITTERT);
	}

	//------------------------------------------------------------------------------------------------
	protected NDS_SchildInhaltComponent FindeInhalt(IEntity owner)
	{
		IEntity eltern = owner.GetParent();
		while (eltern)
		{
			NDS_SchildInhaltComponent inhalt = NDS_SchildInhaltComponent.Cast(eltern.FindComponent(NDS_SchildInhaltComponent));
			if (inhalt)
				return inhalt;

			eltern = eltern.GetParent();
		}

		return null;
	}

	//------------------------------------------------------------------------------------------------
	//! Flaechen aus aelteren Karten kennen das Feld nicht oder tragen 0
	protected float GetStauchung()
	{
		if (m_fStauchung <= 0)
			return 1;

		return Math.Clamp(m_fStauchung, 0.4, 1);
	}

	//------------------------------------------------------------------------------------------------
	protected void ZeichneAlles(IEntity owner, notnull NDS_SchildZeichner z)
	{
		array<ref NDS_SchildElement> elemente = m_aElemente;
		Color grund = m_Grundfarbe;

		array<ref NDS_SchildElement> erzeugt = {};
		Color farbe;
		NDS_SchildInhaltComponent inhalt = FindeInhalt(owner);
		if (inhalt && inhalt.Erzeuge(m_iFlaeche, erzeugt, farbe))
		{
			elemente = erzeugt;
			if (farbe)
				grund = farbe;
		}

		z.m_fBreite = m_fBreite;
		z.m_fHoehe = m_fHoehe;
		z.m_fStauchung = GetStauchung();
		array<float> ecken = {0, 0, m_fBreite, 0, m_fBreite, m_fHoehe, 0, m_fHoehe};
		array<int> dreiecke = {0, 1, 2, 0, 2, 3};
		z.Dreiecke(ecken, dreiecke, grund);
		bool bleich = IstBleich(owner);
		Color schleier = Color.FromRGBA(222, 218, 206, 255 * BLEICH);
		if (!elemente)
		{
			if (bleich)
				z.Dreiecke(ecken, dreiecke, schleier);

			return;
		}

		// Gruppen: alle Texte einer Gruppe bekommen die Verkleinerung der laengsten Zeile
		map<int, float> gruppen = new map<int, float>();
		NDS_SchildText zeile;
		float bedarf, bisher;
		foreach (NDS_SchildElement messen : elemente)
		{
			zeile = NDS_SchildText.Cast(messen);
			if (!zeile)
				continue;

			zeile.m_fFaktor = 1;
			if (zeile.m_iGruppe <= 0)
				continue;

			bedarf = zeile.GetBedarf(z);
			if (!gruppen.Find(zeile.m_iGruppe, bisher) || bedarf < bisher)
				gruppen.Set(zeile.m_iGruppe, bedarf);
		}

		foreach (NDS_SchildElement setzen : elemente)
		{
			zeile = NDS_SchildText.Cast(setzen);
			if (zeile && zeile.m_iGruppe > 0 && gruppen.Find(zeile.m_iGruppe, bisher))
				zeile.m_fFaktor = bisher;
		}

		foreach (NDS_SchildElement element : elemente)
		{
			if (element)
				element.Zeichne(z);
		}

		if (bleich)
			z.Dreiecke(ecken, dreiecke, schleier);
	}

	//------------------------------------------------------------------------------------------------
	protected bool Zeichne(IEntity owner)
	{
		// Ein Server ohne Bild braucht keine Schildtextur
		if (System.IsConsoleApp() || !GetGame())
			return false;

		WorkspaceWidget flaeche = GetGame().GetWorkspace();
		if (!flaeche)
			return false;

		m_wRahmen = flaeche.CreateWidgets(m_sRahmen);
		if (!m_wRahmen)
			return false;

		m_wTextur = RTTextureWidget.Cast(m_wRahmen.FindAnyWidget("Textur"));
		if (!m_wTextur)
		{
			Entferne(owner);
			return false;
		}

		m_Zeichner = new NDS_SchildTexturZeichner();
		m_Zeichner.m_wFlaeche = flaeche;
		m_Zeichner.m_wInhalt = m_wRahmen.FindAnyWidget("Inhalt");
		m_Zeichner.m_fPixel = m_fAufloesung;
		m_Zeichner.m_fEinheit = flaeche.DPIUnscale(m_fAufloesung);
		FrameSlot.SetSize(m_wTextur, m_fBreite / GetStauchung() * m_Zeichner.m_fEinheit, m_fHoehe * m_Zeichner.m_fEinheit);

		ZeichneAlles(owner, m_Zeichner);
		m_Zeichner.Abschluss();
		m_wTextur.SetRenderTarget(owner);
		return true;
	}

	//------------------------------------------------------------------------------------------------
	protected void Schalte(bool an)
	{
		IEntity owner = GetOwner();
		if (!owner)
			return;

		ScriptCallQueue schlange = GetGame().GetCallqueue();
		schlange.Remove(ZeigeAn);
		schlange.Remove(HalteAn);
		Entferne(owner);
		owner.ClearFlags(EntityFlags.VISIBLE, false);
		m_bAn = false;
		if (!an || TraegerZerstoert(owner) || !Zeichne(owner))
		{
			HoerZu(false);
			return;
		}

		m_bAn = true;
		m_iDurchgang = 0;
		HoerZu(true);
		schlange.CallLater(ZeigeAn, ZEIGEN);
		schlange.CallLater(HalteAn, ANHALTEN);
	}

	//------------------------------------------------------------------------------------------------
	//! Erst einblenden, wenn die Textur einmal gezeichnet ist
	protected void ZeigeAn()
	{
		IEntity owner = GetOwner();
		if (owner && m_bAn)
			owner.SetFlags(EntityFlags.VISIBLE, false);
	}

	//------------------------------------------------------------------------------------------------
	//! Nach dem ersten Zeichnen anhalten: danach kostet das Schild keine Rechenzeit mehr, der Inhalt bleibt stehen.
	//! Das geht nur mit SetVisible: SetEnabled(false) haelt eine RTTextureWidget nicht an, sie wird weiter in jedem Bild neu gezeichnet
	//! (gemessen am 29.12.2026: 48 Texturen kosteten so bis zu 0,7 ms je Bild).
	//! Ein langer Ruckler darf die Frist nicht allein aufbrauchen, sonst wuerde eine nie gezeichnete Textur angehalten und das Schild bliebe leer.
	protected void HalteAn()
	{
		if (!m_wTextur)
			return;

		m_iDurchgang++;
		if (m_iDurchgang < MINDESTENS)
		{
			GetGame().GetCallqueue().CallLater(HalteAn, 30);
			return;
		}

		m_wTextur.SetVisible(false);
	}

	//------------------------------------------------------------------------------------------------
	protected void Entferne(IEntity owner)
	{
		if (m_wTextur && owner && !owner.IsDeleted())
			m_wTextur.RemoveRenderTarget(owner);

		if (m_wRahmen)
			m_wRahmen.RemoveFromHierarchy();

		m_wTextur = null;
		m_wRahmen = null;
		m_Zeichner = null;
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
		// Ohne Inhalt bleibt die Flaeche unsichtbar: darunter liegt das feste Bild der Tafel
		owner.ClearFlags(EntityFlags.VISIBLE, false);
		if (!System.IsConsoleApp() && GetGame() && GetGame().InPlayMode())
			NDS_SchildVerwaltung.Melde(this);
	}

	//------------------------------------------------------------------------------------------------
	override protected void OnDelete(IEntity owner)
	{
		NDS_SchildVerwaltung.Vergiss(this);
		if (GetGame() && GetGame().GetCallqueue())
		{
			GetGame().GetCallqueue().Remove(ZeigeAn);
			GetGame().GetCallqueue().Remove(HalteAn);
			GetGame().GetCallqueue().Remove(TraegerWeg);
		}

		HoerZu(false);
		Entferne(owner);
		super.OnDelete(owner);
	}

#ifdef WORKBENCH
	//------------------------------------------------------------------------------------------------
	override int _WB_GetAfterWorldUpdateSpecs(IEntity owner, IEntitySource src)
	{
		return EEntityFrameUpdateSpecs.CALL_WHEN_ENTITY_VISIBLE;
	}

	//------------------------------------------------------------------------------------------------
	//! Vorschau im World Editor, nur in der Naehe der Kamera und nur von vorn
	override void _WB_AfterWorldUpdate(IEntity owner, float timeSlice)
	{
		super._WB_AfterWorldUpdate(owner, timeSlice);
		if (GetGame() && GetGame().InPlayMode())
			return;

		vector kamera[4];
		owner.GetWorld().GetCurrentCamera(kamera);
		vector lage[4];
		owner.GetWorldTransform(lage);
		if (vector.DistanceSq(kamera[3], lage[3]) > 2500 || vector.Dot(kamera[3] - lage[3], lage[2]) <= 0)
			return;

		GenericEntity ding = GenericEntity.Cast(owner);
		if (!ding)
			return;

		WorldEditorAPI api = ding._WB_GetEditorAPI();
		if (!api)
			return;

		NDS_SchildVorschauZeichner z = new NDS_SchildVorschauZeichner();
		z.m_Welt = owner.GetWorld();
		z.m_vMitte = vector.Zero;
		z.m_aLage = lage;
		z.m_vKamera = kamera[3];
		z.m_fPixelJeMeter = api.GetScreenHeight() * 0.866;
		ZeichneAlles(owner, z);
	}
#endif
}
