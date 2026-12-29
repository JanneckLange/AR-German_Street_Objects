//! Truemmerstueck, das die Beschriftung der Tafel behaelt.
//! Das Spiel erzeugt Truemmer nur aus einem Modell. Der Text unserer Schilder liegt aber auf eigenen Schildflaechen (Kind-Entities der Tafel) und
//! ginge dabei verloren: am Boden laege eine leere gelbe Tafel. Dieser Baustein haengt deshalb die Schildflaechen, so wie sie gerade gezeichnet
//! sind, von der Tafel auf das Truemmerstueck um. Es wird nichts neu gezeichnet, die Schrift bleibt ohne Unterbrechung stehen.
//! Auch die Pfosten benutzen ihn (sie haben keine Schildflaechen): Tafeln und Rohre sind so duenn, dass sie ohne CCD ab und zu durch den Boden fallen.
//! Das Spiel laesst Truemmer zufaellig wirbeln (bis vier Umdrehungen je Sekunde). Schlanke Pfosten flogen dadurch durch die Luft oder standen
//! sekundenlang auf ihrem Rohrende. Hier kippt jedes Teil um seinen Fuss in Stossrichtung, mit wenig Zufall.
//! Voraussetzung: das Truemmer-Modell hat denselben Ursprung wie die Tafel (bei uns immer so).
//! Truemmer rechnet jeder Spieler fuer sich (wie im Spiel), es wird nichts zusaetzlich uebertragen.

[BaseContainerProps(), SCR_Spawnable_SmallDebrisTitle()]
class NDS_TafelTruemmer : SCR_DebrisSpawnable
{
	protected static const float KIPPEN_MIN = 1.0;		//!< Anfangsdrehung beim Umkippen in rad/s
	protected static const float KIPPEN_MAX = 1.5;
	protected static const float ZUFALL_DREHUNG = 0.35;	//!< rad/s je Achse, damit nicht jedes Teil gleich faellt
	protected static const float STOSS_MAX = 1.5;		//!< m/s, die der Treffer dem Teil hoechstens mitgibt

	protected static const int WACHE_MS = 100;			//!< so oft wird nach dem Teil gesehen, solange es liegt (5 bis 10 s)
	protected static const int NACHSTOSS_ANZAHL = 6;	//!< in den ersten Durchgaengen wird nachgestossen, wenn es noch steht
	protected static const float TRAEGHEIT_MIN = 0.2;	//!< kleinster Drehwiderstand im Verhaeltnis zum groessten
	protected static const float DAEMPFUNG_WEG = 0.05;
	protected static const float DAEMPFUNG_DREHUNG = 0.6;
	protected static const float KANTE = 0.35;			//!< Flaeche einer Tafel weniger als 20 Grad aus der Senkrechten: steht auf der Kante
	protected static const int KANTENSTOESSE = 4;
	protected static const float KIPPT = 0.985;			//!< Hochachse unter diesem Wert (10 Grad): faellt von selbst

	//------------------------------------------------------------------------------------------------
	override IEntity Spawn(IEntity owner, Physics parentPhysics, SCR_HitInfo hitInfo, bool snapToTerrain = false)
	{
		if (!owner || !hitInfo || !m_ModelPrefabs || m_ModelPrefabs.IsEmpty())
			return null;

		array<NDS_SchildFlaecheComponent> flaechen = {};
		array<NDS_AnhaftungComponent> belaege = {};
		IEntity kind = owner.GetChildren();
		while (kind)
		{
			NDS_SchildFlaecheComponent f = NDS_SchildFlaecheComponent.Cast(kind.FindComponent(NDS_SchildFlaecheComponent));
			if (f)
				flaechen.Insert(f);

			NDS_AnhaftungComponent b = NDS_AnhaftungComponent.Cast(kind.FindComponent(NDS_AnhaftungComponent));
			if (b)
				belaege.Insert(b);

			kind = kind.GetSibling();
		}

		// Ein Modell in mehreren Fassungen (neu, gebraucht, gelb): die Materialzuweisung des Prefabs gilt auch fuer das Truemmerstueck
		string zuweisung = "";
		if (m_bUseMaterialsFromParent)
		{
			ResourceName eigenesModell;
			SCR_Global.GetModelAndRemapFromResource(SCR_ResourceNameUtils.GetPrefabName(owner), eigenesModell, zuweisung);
		}

		vector lage[4];
		GetSpawnTransform(owner, lage);
		SCR_DebrisSmallEntity stueck = SCR_DebrisSmallEntity.SpawnDebris(owner.GetWorld(), lage, m_ModelPrefabs[0], m_fMass, Math.RandomFloat(m_fLifetimeMin, m_fLifetimeMax), m_fDistanceMax, m_fPriority, vector.Zero, vector.Zero, zuweisung, false, m_eMaterialSoundType);
		if (stueck)
			Umwerfen(stueck, hitInfo);

		// Kein Truemmerstueck (zu weit weg oder zu viele): die Flaechen verschwinden mit der Tafel
		foreach (NDS_SchildFlaecheComponent flaeche : flaechen)
		{
			if (stueck)
				flaeche.WechsleTraeger(owner, stueck);
			else
				flaeche.Verschwinde();
		}

		foreach (NDS_AnhaftungComponent belag : belaege)
		{
			if (stueck)
				belag.WechsleTraeger(owner, stueck);
			else
				belag.Verschwinde();
		}

		return stueck;
	}

	//------------------------------------------------------------------------------------------------
	protected void Umwerfen(notnull IEntity stueck, notnull SCR_HitInfo hitInfo)
	{
		Physics p = stueck.GetPhysics();
		if (!p)
			return;

		vector richtung = hitInfo.m_HitDirection;
		richtung[1] = 0;
		if (richtung.LengthSq() < 0.0001)
			richtung = Vector(Math.RandomFloat(-1, 1), 0, Math.RandomFloat(-1, 1));

		if (richtung.LengthSq() < 0.0001)
			richtung = vector.Forward;

		richtung.Normalize();

		float kippen = Math.RandomFloat(KIPPEN_MIN, KIPPEN_MAX);
		float stoss = Math.Min(hitInfo.m_HitDamage * m_fDamageToImpulse / m_fMass, STOSS_MAX) * Math.RandomFloat(0.3, 1);
		Kippe(p, stueck, richtung, kippen, stoss);

		vector lo, hi;
		stueck.GetBounds(lo, hi);
		vector d = hi - lo;

		// Ein duennes Rohr hat um seine Laengsachse fast keinen Drehwiderstand: am Boden drehte es sich wie ein Kreisel und tanzte schraeg auf der Spitze
		vector tr = Vector(d[1] * d[1] + d[2] * d[2], d[0] * d[0] + d[2] * d[2], d[0] * d[0] + d[1] * d[1]) * (m_fMass / 12);
		float groesste = Math.Max(tr[0], Math.Max(tr[1], tr[2])) * TRAEGHEIT_MIN;
		p.SetInertiaTensorV(Vector(Math.Max(tr[0], groesste), Math.Max(tr[1], groesste), Math.Max(tr[2], groesste)));
		p.SetDamping(DAEMPFUNG_WEG, DAEMPFUNG_DREHUNG);

		// Im ersten Augenblick stehen die festen Tafeln noch da (das Spiel loescht sie ein Bild spaeter) und halten den Pfosten fest: Stoss wiederholen.
		// Teile, die schon unter dem Gelaende beginnen (Keller, Tunnel), werden nicht nach oben geholt
		vector mitte = stueck.CoordToParent(p.GetCenterOfMass());
		bool ueberGelaende = mitte[1] > stueck.GetWorld().GetSurfaceY(mitte[0], mitte[2]);
		GetGame().GetCallqueue().CallLater(Wache, WACHE_MS, false, stueck, richtung, kippen, NACHSTOSS_ANZAHL, KANTENSTOESSE, ueberGelaende);

		// Durchfallen verhindern: die Bahn zwischen zwei Rechenschritten wird mit einer Kugel geprueft. Ihr Halbmesser richtet sich nach der halben Breite
		// (mittleres Mass): eine kleine Kugel in der Tafelmitte haelt erst, wenn eine Ecke schon tief im Boden steckt.
		// Nur fuer Tafeln: Pfosten fallen nicht durch, blieben mit der Pruefung aber am Stumpf haengen und stauten Fallgeschwindigkeit auf
		if (d[0] > d[2] * 2)
			p.EnableCCD(Math.Min(d[0], d[2]) * 0.5, Math.Min(d[0], d[1]) * 0.4);
	}

	//------------------------------------------------------------------------------------------------
	//! Kippen um die Unterkante: Drehung und dazu passende Bewegung des Schwerpunkts. Nur drehen reicht nicht, der Fuss bremst das ab
	protected static void Kippe(notnull Physics p, notnull IEntity stueck, vector richtung, float kippen, float stoss)
	{
		vector lo, hi;
		stueck.GetBounds(lo, hi);
		float hebel = p.GetCenterOfMass()[1] - lo[1];
		p.SetVelocity(richtung * (kippen * hebel + stoss));
		p.SetAngularVelocity(Vector(richtung[2], 0, -richtung[0]) * kippen + Vector(Math.RandomFloat(-1, 1), Math.RandomFloat(-1, 1), Math.RandomFloat(-1, 1)) * ZUFALL_DREHUNG);
	}

	//------------------------------------------------------------------------------------------------
	//! Sieht nach dem Teil, bis es verschwindet: stoesst es an, solange es noch steht, und legt es zurueck auf den Boden, falls es durchgerutscht ist
	protected static void Wache(IEntity stueck, vector richtung, float kippen, int stoesse, int kantenstoesse, bool ueberGelaende)
	{
		if (!stueck || stueck.IsDeleted())
			return;

		Physics p = stueck.GetPhysics();
		if (!p)
			return;

		vector lage[4];
		stueck.GetWorldTransform(lage);

		// Tafeln im freien Fall in Ruhe lassen, nur wer steht wird angestossen
		if (stoesse > 0 && lage[1][1] > KIPPT && p.GetVelocity()[1] > -0.5)
		{
			p.SetActive(ActiveState.ACTIVE);
			Kippe(p, stueck, richtung, kippen, 0);
		}

		// Kleine Tafeln bleiben sonst auf der Kante stehen (breiter Fuss durch Schellen und Randprofil): was hochkant zur Ruhe kommt, faellt um.
		// Nur wenige Versuche, abwechselnd nach beiden Seiten: was am stehenden Pfosten lehnt, bleibt danach lehnen und zuckt nicht
		if (stoesse <= 0 && kantenstoesse > 0 && p.GetVelocity().LengthSq() < 0.01 && p.GetAngularVelocity().LengthSq() < 0.04)
		{
			vector seite = richtung;
			if (kantenstoesse % 2 == 1)
				seite = -richtung;

			if (WirfVonDerKante(p, stueck, lage, seite))
				kantenstoesse--;
		}

		if (ueberGelaende)
		{
			vector mitte = stueck.CoordToParent(p.GetCenterOfMass());
			float boden = stueck.GetWorld().GetSurfaceY(mitte[0], mitte[2]);
			if (mitte[1] < boden - 0.02)
				LegeHin(p, stueck, lage, mitte, boden);
		}

		GetGame().GetCallqueue().CallLater(Wache, WACHE_MS, false, stueck, richtung, kippen, stoesse - 1, kantenstoesse, ueberGelaende);
	}

	//------------------------------------------------------------------------------------------------
	//! \return true, wenn das Teil stand und angestossen wurde
	protected static bool WirfVonDerKante(notnull Physics p, notnull IEntity stueck, vector lage[4], vector richtung)
	{
		vector lo, hi;
		stueck.GetBounds(lo, hi);
		vector d = (hi - lo) * 0.5;
		bool tafel = d[0] > d[2] * 2;
		vector wohin = richtung;
		float hoehe = d[1];
		if (tafel)
		{
			// Tafel steht, wenn ihre Flaeche fast senkrecht ist: ueber die Flaeche kippen
			if (Math.AbsFloat(lage[2][1]) > KANTE)
				return false;

			wohin = lage[2];
			wohin[1] = 0;
			if (vector.Dot(wohin, richtung) < 0)
				wohin = -wohin;

			hoehe = d[0] * Math.AbsFloat(lage[0][1]) + d[1] * Math.AbsFloat(lage[1][1]);
		}
		else if (Math.AbsFloat(lage[1][1]) < 1 - KANTE * KANTE)
		{
			return false;
		}

		wohin.Normalize();

		// So schnell, dass der Schwerpunkt sicher ueber die Kante kommt (Energie), mit Zuschlag
		float quer = d[2];
		float schraege = Math.Sqrt(hoehe * hoehe + quer * quer);
		float dreh = 1.5 * Math.Sqrt(2 * 9.81 * (schraege - hoehe) / (1.333 * schraege * schraege));
		p.SetActive(ActiveState.ACTIVE);
		p.SetVelocity(wohin * (dreh * hoehe));
		p.SetAngularVelocity(Vector(wohin[2], 0, -wohin[0]) * dreh);
		return true;
	}

	//------------------------------------------------------------------------------------------------
	//! Legt ein durchgerutschtes Teil flach auf den Boden: seine duennste Seite zeigt nach oben, die Richtung bleibt
	protected static void LegeHin(notnull Physics p, notnull IEntity stueck, vector lage[4], vector mitte, float boden)
	{
		vector lo, hi;
		stueck.GetBounds(lo, hi);
		vector d = hi - lo;
		vector com = p.GetCenterOfMass();
		vector neu[4];
		vector hoch = lage[1];
		hoch[1] = 0;
		if (hoch.LengthSq() < 0.0001)
			hoch = vector.Forward;

		hoch.Normalize();

		// Pfosten und Tafeln sind in z am duennsten: z nach oben oder unten, je nachdem, welche Seite schon oben war
		vector z = vector.Up;
		if (lage[2][1] < 0)
			z = -vector.Up;

		neu[1] = hoch;
		neu[2] = z;
		neu[0] = hoch * z;
		neu[3] = vector.Zero;
		vector ziel = mitte;
		ziel[1] = boden + d[2] + 0.02;
		neu[3] = ziel - com.Multiply3(neu);
		stueck.SetWorldTransform(neu);
		p.SetVelocity(vector.Zero);
		p.SetAngularVelocity(vector.Zero);
	}
}
