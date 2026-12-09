// Coups reçus par le héros : équivalent de DamageSystem.hit_hero (godot/scripts/phase1/damage_system.gd).
// Télégraphes : rouge = non gardable, jaune = parable, bleu = esquivable.
#pragma once
#include <string>

namespace velorne {

struct HeroDefense {
	bool Dead = false;
	double Iframes = 0;           // invulnérabilité de l'esquive restante
	bool Guarding = false;
	bool InParryWindow = false;
	double GuardMult = 0.3;       // selon l'arme (GUARD_MULT par défaut)
	double Stamina = 100;
	bool Exhausted = false;
	double DamageTakenMult = 1.0; // bouclier des compétences de renforcement
	// Arsenal V1 (dossiers d'armes, 09/12/2026) : parade de précision à trois résultats et défense active du bouclier
	bool InNormalParryWindow = false;   // parade normale (0 = règle d'avant : pas de parade normale)
	double ParryCostPerfect = 0, ParryCostNormal = 0;   // endurance (Partie 3 § 13 : 8 et 12)
	bool ShieldMode = false;            // bouclier : la stabilité remplace l'endurance pour bloquer
	double Stability = 0;               // stabilité défensive restante
};

struct HeroHitResult {
	std::string Result = "touche"; // esquive | parade | parade_normale | deviation | garde | garde_brisee | touche
	double Dmg = 0;
	double StaminaAfter = 0;
	bool ExhaustedAfter = false;
	double StunApplied = 0;       // étourdissement subi (garde brisée)
	double AttackerStagger = 0;   // déséquilibre de l'attaquant (parade)
	double StabilityAfter = 0;    // bouclier
};

constexpr double GuardMultDefault = 0.3, GuardMultBlue = 0.6, GuardStamina = 0.8, GuardBreakStun = 0.8, ParryStagger = 1.2;
constexpr double NormalParryStagger = 0.3, DeviationStagger = 0.6, ShieldBlueMin = 0.45, ShieldBluePressure = 1.3, DeviationPressure = 0.3;

HeroHitResult ResolveHeroHit(const HeroDefense& h, double dmg, const std::string& color);

} // namespace velorne
