//! Gestell aus mehreren Pfosten (Eltern-Entity ohne eigenes Modell): faellt ein Pfosten, fallen die Tafeln mit.
//! Die Zerstoerung selbst macht der Baustein des Spiels (SCR_DestructionMultiPhaseComponent) an jedem Pfosten und an jeder Tafel, genau wie bei
//! den Schildern des Spiels. Er kennt aber nur "Kinder gehen mit" und "Eltern gehen mit". Pfosten und Tafeln sind hier Geschwister unter einem
//! Gestell (ein Pfostenpaar sind zwei Einzelpfosten): diese Verbindung stellt dieser Baustein her.
//! Regel: Wird ein Pfosten zerstoert (er wechselt auf seinen Stumpf), fallen alle Tafeln des Gestells als Truemmer. Die anderen Pfosten bleiben stehen.
//! Eine einzeln zerstoerte Tafel laesst die Pfosten stehen.
//! Laeuft nur dort, wo die Welt gerechnet wird (Server oder Einzelspieler); zu den Mitspielern uebertraegt das Spiel das Ergebnis selbst.

[ComponentEditorProps(category: "NDS_Schilder", description: "Gestell aus mehreren Pfosten: faellt ein Pfosten, fallen die Tafeln mit")]
class NDS_VerbundComponentClass : ScriptComponentClass
{
}

class NDS_VerbundComponent : ScriptComponent
{
	protected bool m_bGefallen;
	protected bool m_bZweiterVersuch;

	//------------------------------------------------------------------------------------------------
	//! Pfosten sind die zerstoerbaren Kinder mit Schadensstufe (Stumpf), Tafeln die ohne (sie werden geloescht)
	protected static bool IstPfosten(SCR_DestructionMultiPhaseComponent z)
	{
		return z.GetNumDamagePhases() > 1;
	}

	//------------------------------------------------------------------------------------------------
	protected void Verbinde()
	{
		IEntity owner = GetOwner();
		if (!owner)
			return;

		int pfosten;
		IEntity kind = owner.GetChildren();
		while (kind)
		{
			SCR_DestructionMultiPhaseComponent z = SCR_DestructionMultiPhaseComponent.Cast(kind.FindComponent(SCR_DestructionMultiPhaseComponent));
			if (z && IstPfosten(z))
			{
				z.GetOnDamageStateChanged().Insert(PfostenGeaendert);
				pfosten++;
			}

			kind = kind.GetSibling();
		}

		// Kinder noch nicht da: einmal spaeter nachsehen
		if (pfosten == 0 && !m_bZweiterVersuch)
		{
			m_bZweiterVersuch = true;
			GetGame().GetCallqueue().CallLater(Verbinde, 1000);
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void PfostenGeaendert(EDamageState zustand)
	{
		if (zustand != EDamageState.DESTROYED || m_bGefallen)
			return;

		m_bGefallen = true;

		// Erst im naechsten Bild: der Pfosten steckt noch mitten in seiner eigenen Zerstoerung
		GetGame().GetCallqueue().CallLater(Faelle);
	}

	//------------------------------------------------------------------------------------------------
	//! Alle Tafeln fallen, mit Truemmern und Staub wie bei "Kinder gehen mit" im Baustein des Spiels (DeleteParentWithEffects)
	protected void Faelle()
	{
		IEntity owner = GetOwner();
		if (!owner)
			return;

		IEntity kind = owner.GetChildren();
		while (kind)
		{
			IEntity naechstes = kind.GetSibling();
			SCR_DestructionMultiPhaseComponent z = SCR_DestructionMultiPhaseComponent.Cast(kind.FindComponent(SCR_DestructionMultiPhaseComponent));
			if (z && !IstPfosten(z) && !z.IsDestroyed())
				z.DeleteParentWithEffects();

			kind = naechstes;
		}
	}

	//------------------------------------------------------------------------------------------------
	override protected void OnPostInit(IEntity owner)
	{
		super.OnPostInit(owner);
		if (GetGame() && GetGame().InPlayMode())
			SetEventMask(owner, EntityEvent.INIT);
	}

	//------------------------------------------------------------------------------------------------
	override protected void EOnInit(IEntity owner)
	{
		if (Replication.IsServer())
			Verbinde();
	}
}
