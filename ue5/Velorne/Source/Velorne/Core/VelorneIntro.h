// Quête d'introduction de Brumeval « Éveil à Brumeval » (P2IntroQuest de Godot, déroulé de jeu3d js/story.js) :
// Ancien Théobald → Orvael (Magic Spin au Cercle des Arcanes) → Kaelen (initiation : 3 mannequins à l'épée).
// Récompense : PARAMÈTRE DE TEST (+100 XP, +50 or). Indépendant d'Unreal.
#pragma once
#include <string>
#include "VelorneJson.h"

namespace velorne {

struct IntroQuest {
	static constexpr int Done = 6, RewardXp = 100, RewardGold = 50;
	bool Accepted = false, TrialActive = false, MainAccepted = false;
	int Step = 0, TrialLeft = 3;
	static const char* Title() { return "Éveil à Brumeval"; }
	static const char* StepText(int S)
	{
		static const char* T[6] = {"Parler à l'Ancien Théobald", "Aller voir le Maître Mage Orvael au Cercle des Arcanes (est)", "Activer le Magic Spin",
			"Parler à Kaelen au terrain d'entraînement (ouest)", "Détruire 3 mannequins avec le style Épée", "Retourner voir Kaelen"};
		return (S >= 0 && S < 6) ? T[S] : "Quête terminée";
	}
	bool HasStyle() const { return Step >= Done; }
	std::string Objective() const
	{
		if (!Accepted) return StepText(0);
		if (Step >= Done) return "Quête terminée";
		std::string S = StepText(Step);
		if (Step == 4) S += " (" + std::to_string(3 - TrialLeft) + "/3)";
		return S;
	}
	void Accept() { if (!Accepted) { Accepted = true; Step = 1; } }
	void NearCircle() { if (Accepted && Step == 1) Step = 2; }
	void RitualDone() { if (Step < 3) Step = 3; if (!Accepted) Accepted = true; }
	void StartTrial() { if (!TrialActive && !HasStyle()) { TrialActive = true; TrialLeft = 3; Step = 4; } }
	void AbandonTrial() { TrialActive = false; Step = 3; }
	/** Mannequin détruit : compte seulement avec le style Épée. Vrai s'il a compté. */
	bool DummyDestroyed(bool bSword) { if (!TrialActive || !bSword || TrialLeft <= 0) return false; if (--TrialLeft == 0) Step = 5; return true; }
	/** Fin de l'initiation : vrai si la récompense doit être donnée. */
	bool FinishTrial() { if (!TrialActive || TrialLeft > 0) return false; TrialActive = false; Step = Done; return true; }
	Json ToJson() const { Json J = Json::MakeObject(); J.Set("accepted", Accepted); J.Set("step", Step); J.Set("trial_left", TrialLeft); J.Set("trial_active", TrialActive); J.Set("main", MainAccepted); return J; }
	void FromJson(const Json& J)
	{
		Accepted = J.Get("accepted").Truthy(); Step = static_cast<int>(J.Get("step").ToInt()); MainAccepted = J.Get("main").Truthy();
		TrialLeft = J.Has("trial_left") ? static_cast<int>(J.Get("trial_left").ToInt()) : 3; TrialActive = J.Get("trial_active").Truthy();
	}
};

} // namespace velorne
