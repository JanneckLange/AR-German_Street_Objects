//! Zustand der Schilder: sauber, gebraucht, stark verwittert (Vorgabe des Nutzers 30.12.2026: das saubere Schild ist der Standard, Verfall kommt als Decal darueber).
//! Der Baustein sitzt am Schild (dort wird der Zustand eingestellt) und an jedem Teil, das Verfall zeigen kann (Tafel, Pfosten): die Teile kennen ihre
//! Decal-Netze, das Schild den Zustand. Ein Teil mit "wie das ganze Schild" richtet sich nach dem naechsten Eltern-Entity mit diesem Baustein.
//! Das Decal ist ein eigenes Kind-Entity und entsteht erst, wenn es gebraucht wird, im Editor wie im Spiel. Ein sauberes Schild kostet nichts.
//! Es wird nicht uebertragen: jeder Rechner baut es aus demselben Feld des Prefabs oder der Welt, ein Server ohne Bild gar nicht.

enum NDS_EVerfall
{
	WIE_DAS_SCHILD = -1,
	SAUBER = 0,
	GEBRAUCHT = 1,
	STARK_VERWITTERT = 2
}

//! Welcher Ausschnitt des Belagbilds auf der Tafel liegt (nur runde Zeichen haben zwei)
enum NDS_EVerfallMuster
{
	NACH_STANDORT = 0,
	MUSTER_1 = 1,
	MUSTER_2 = 2
}

[ComponentEditorProps(category: "NDS_Schilder", description: "Zustand des Schilds: sauber, gebraucht oder stark verwittert")]
class NDS_VerfallComponentClass : ScriptComponentClass
{
}

class NDS_VerfallComponent : ScriptComponent
{
	[Attribute("0", UIWidgets.ComboBox, "Zustand. An Tafel und Pfosten heisst WIE_DAS_SCHILD: es gilt der Zustand, der am ganzen Schild eingestellt ist", "", ParamEnumArray.FromEnum(NDS_EVerfall), category: "NDS_Schilder")]
	protected int m_iZustand;

	[Attribute("0", UIWidgets.ComboBox, "Muster des Belags an einer runden Tafel. NACH_STANDORT waehlt selbst; stehen zwei gleiche Schilder nebeneinander, hier von Hand verschieden einstellen", "", ParamEnumArray.FromEnum(NDS_EVerfallMuster), category: "NDS_Schilder")]
	protected int m_iMuster;

	[Attribute("", UIWidgets.ResourceNamePicker, "Decal-Netz fuer gebraucht", params: "xob", category: "NDS_Schilder (Technik)")]
	protected ResourceName m_sGebraucht;

	[Attribute("", UIWidgets.ResourceNamePicker, "Decal-Netz fuer stark verwittert", params: "xob", category: "NDS_Schilder (Technik)")]
	protected ResourceName m_sStark;

	[Attribute("", UIWidgets.ResourceNamePicker, "Decal-Netz fuer gebraucht, zweites Muster. Leer = es gibt nur eins", params: "xob", category: "NDS_Schilder (Technik)")]
	protected ResourceName m_sGebraucht2;

	[Attribute("", UIWidgets.ResourceNamePicker, "Decal-Netz fuer stark verwittert, zweites Muster. Leer = es gibt nur eins", params: "xob", category: "NDS_Schilder (Technik)")]
	protected ResourceName m_sStark2;

	[Attribute("", UIWidgets.ResourceNamePicker, "gebraucht: Teil, der mit dem Bruchstueck faellt. Leer = das ganze Netz", params: "xob", category: "NDS_Schilder (Technik)")]
	protected ResourceName m_sGebrauchtBruch;

	[Attribute("", UIWidgets.ResourceNamePicker, "stark verwittert: Teil, der mit dem Bruchstueck faellt. Leer = das ganze Netz", params: "xob", category: "NDS_Schilder (Technik)")]
	protected ResourceName m_sStarkBruch;

	[Attribute("", UIWidgets.ResourceNamePicker, "gebraucht: Teil, der am Stumpf bleibt", params: "xob", category: "NDS_Schilder (Technik)")]
	protected ResourceName m_sGebrauchtStumpf;

	[Attribute("", UIWidgets.ResourceNamePicker, "stark verwittert: Teil, der am Stumpf bleibt", params: "xob", category: "NDS_Schilder (Technik)")]
	protected ResourceName m_sStarkStumpf;

	[Attribute("0", UIWidgets.EditBox, "Hoehe des Gelaendes ueber dem Ursprung des Teils in m (Pfosten stecken verschieden tief)", category: "NDS_Schilder (Technik)")]
	protected float m_fGelaende;

	protected static const ResourceName TRAEGER = "{178E852845940939}Prefabs/NDS_Schilder/Baukasten/NDS_Verfall.et";

	protected IEntity m_Decal;

	//------------------------------------------------------------------------------------------------
	//! Zustand an diesem Teil: der eigene oder der des naechsten Eltern-Entity mit diesem Baustein
	int GetZustand()
	{
		if (m_iZustand != NDS_EVerfall.WIE_DAS_SCHILD)
			return m_iZustand;

		IEntity eltern;
		if (GetOwner())
			eltern = GetOwner().GetParent();

		return ZustandAn(eltern);
	}

	//------------------------------------------------------------------------------------------------
	//! Zustand, der fuer etwas gilt, das an diesem Entity haengt (Schildflaechen). Ohne Baustein weiter oben: sauber
	static int ZustandAn(IEntity entity)
	{
		while (entity)
		{
			NDS_VerfallComponent v = NDS_VerfallComponent.Cast(entity.FindComponent(NDS_VerfallComponent));
			if (v)
				return v.GetZustand();

			entity = entity.GetParent();
		}

		return NDS_EVerfall.SAUBER;
	}

	//------------------------------------------------------------------------------------------------
	//! Zustand zur Laufzeit aendern, fuer dieses Teil und alles, was darunter haengt. Gilt nur auf dem Rechner, der es aufruft
	void SetZustand(int zustand)
	{
		m_iZustand = zustand;
		Auffrischen(GetOwner());
	}

	//------------------------------------------------------------------------------------------------
	protected static void Auffrischen(IEntity entity)
	{
		if (!entity)
			return;

		NDS_VerfallComponent v = NDS_VerfallComponent.Cast(entity.FindComponent(NDS_VerfallComponent));
		if (v)
			v.Baue();

		NDS_SchildFlaecheComponent f = NDS_SchildFlaecheComponent.Cast(entity.FindComponent(NDS_SchildFlaecheComponent));
		if (f)
			f.ZeichneNeu();

		IEntity kind = entity.GetChildren();
		while (kind)
		{
			IEntity naechstes = kind.GetSibling();
			Auffrischen(kind);
			kind = naechstes;
		}
	}

	//------------------------------------------------------------------------------------------------
	//! Das Decal liegt noch an diesem Teil (beim Umfahren zieht es auf das Truemmerstueck um und gehoert dann nicht mehr hierher)
	protected bool HatDecal(IEntity owner)
	{
		return m_Decal && !m_Decal.IsDeleted() && m_Decal.GetParent() == owner;
	}

	//------------------------------------------------------------------------------------------------
	protected void Entferne(IEntity owner)
	{
		if (HatDecal(owner))
			SCR_EntityHelper.DeleteEntityAndChildren(m_Decal);

		m_Decal = null;
	}

	//------------------------------------------------------------------------------------------------
	//! Der Standort entscheidet, damit jeder Rechner dasselbe Muster waehlt
	protected bool ZweitesMuster(notnull IEntity owner)
	{
		if (m_iMuster != NDS_EVerfallMuster.NACH_STANDORT)
			return m_iMuster == NDS_EVerfallMuster.MUSTER_2;

		vector ort = owner.GetOrigin();
		int feld = Math.Floor(ort[0] / 3) + Math.Floor(ort[2] / 3);
		return Math.AbsInt(feld) % 2 == 1;
	}

	//------------------------------------------------------------------------------------------------
	protected void Baue()
	{
		IEntity owner = GetOwner();
		if (!owner || owner.IsDeleted() || System.IsConsoleApp())
			return;

		ResourceName netz, bruch, stumpf;
		switch (GetZustand())
		{
			case NDS_EVerfall.GEBRAUCHT:
				netz = m_sGebraucht;
				if (!m_sGebraucht2.IsEmpty() && ZweitesMuster(owner))
					netz = m_sGebraucht2;

				bruch = m_sGebrauchtBruch;
				stumpf = m_sGebrauchtStumpf;
				break;

			case NDS_EVerfall.STARK_VERWITTERT:
				netz = m_sStark;
				if (!m_sStark2.IsEmpty() && ZweitesMuster(owner))
					netz = m_sStark2;

				bruch = m_sStarkBruch;
				stumpf = m_sStarkStumpf;
				break;
		}

		Entferne(owner);
		if (!netz.IsEmpty())
			m_Decal = Haenge(owner, netz, Vector(0, m_fGelaende, 0), bruch, stumpf);
	}

	//------------------------------------------------------------------------------------------------
	//! Decal-Kind mit diesem Netz an ein Teil haengen
	static IEntity Haenge(notnull IEntity teil, ResourceName netz, vector ort, ResourceName bruch, ResourceName stumpf)
	{
		Resource vorlage = Resource.Load(TRAEGER);
		Resource modell = Resource.Load(netz);
		if (!vorlage || !vorlage.IsValid() || !modell || !modell.IsValid())
			return null;

		VObject form = modell.GetResource().ToVObject();
		if (!form)
			return null;

		EntitySpawnParams p = new EntitySpawnParams();
		p.TransformMode = ETransformMode.WORLD;
		teil.GetWorldTransform(p.Transform);
		p.Transform[3] = teil.CoordToParent(ort);
		IEntity decal = GetGame().SpawnEntityPrefabLocal(vorlage, teil.GetWorld(), p);
		if (!decal)
			return null;

		decal.SetObject(form, "");
		NDS_AnhaftungComponent halt = NDS_AnhaftungComponent.Cast(decal.FindComponent(NDS_AnhaftungComponent));
		if (halt)
			halt.SetNetze(bruch, stumpf);

		teil.AddChild(decal, -1, EAddChildFlags.AUTO_TRANSFORM | EAddChildFlags.RECALC_LOCAL_TRANSFORM);
		return decal;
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
		if (GetGame() && GetGame().InPlayMode())
			Baue();
	}

	//------------------------------------------------------------------------------------------------
	override protected void OnDelete(IEntity owner)
	{
		Entferne(owner);
		super.OnDelete(owner);
	}

#ifdef WORKBENCH
	//------------------------------------------------------------------------------------------------
	//! Im Editor: nach dem Laden und nach jeder Aenderung am Entity
	override void _WB_OnInit(IEntity owner, inout vector mat[4], IEntitySource src)
	{
		super._WB_OnInit(owner, mat, src);
		if (!GetGame() || !GetGame().InPlayMode())
			Baue();
	}

	//------------------------------------------------------------------------------------------------
	override bool _WB_OnKeyChanged(IEntity owner, BaseContainer src, string key, BaseContainerList ownerContainers, IEntity parent)
	{
		if ((key == "m_iZustand" || key == "m_iMuster") && GetGame() && !GetGame().InPlayMode())
			Auffrischen(owner);

		return super._WB_OnKeyChanged(owner, src, key, ownerContainers, parent);
	}
#endif
}
