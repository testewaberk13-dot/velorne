// Budget de chargement du décor : la carte graphique intégrée (Intel HD 520) plante (DXGI HUNG) si une région affiche tout d'un coup.
// Règles pures, testées hors Unreal (test_chargement) puis utilisées par VelorneRegionActor.
#pragma once
#include <algorithm>

namespace velorne {

struct LoadBudget
{
	static constexpr int MaxPerMesh = 3000;        // au-delà, on garde une instance sur N
	static constexpr float StartDelay = 1.5f;      // attente avant le premier groupe
	static constexpr float RampSeconds = 40.f;     // durée de l'accélération
	static constexpr float SlowWait = 0.4f;        // attente entre deux groupes au tout début

	/** Pas d'échantillonnage : 1 = tout garder. */
	static int Stride(int Total) { return Total > MaxPerMesh ? (Total + MaxPerMesh - 1) / MaxPerMesh : 1; }
	/** Distance de disparition (cm) : les petits objets disparaissent plus près. */
	static float CullFor(float RadiusCm, float GroupCull)
	{
		if (RadiusCm < 60.f) return std::min(GroupCull, 1800.f);
		if (RadiusCm < 250.f) return std::min(GroupCull, 3500.f);
		return GroupCull;
	}
	/** Attente avant le prochain lot et nombre de groupes à construire, selon le temps écoulé depuis le début. */
	struct Pace { float Wait; int Groups; };
	static Pace PaceAt(float ElapsedSeconds)
	{
		const float Ramp = std::clamp(ElapsedSeconds / RampSeconds, 0.f, 1.f);
		return {SlowWait * (1.f - Ramp), 1 + static_cast<int>(Ramp * 3.f)};
	}
};

} // namespace velorne
