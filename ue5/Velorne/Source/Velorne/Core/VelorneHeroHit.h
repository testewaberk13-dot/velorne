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
};

struct HeroHitResult {
	std::string Result = "touche"; // esquive | parade | garde | garde_brisee | touche
	double Dmg = 0;
	double StaminaAfter = 0;
	bool ExhaustedAfter = false;
	double StunApplied = 0;       // étourdissement subi (garde brisée)
	double AttackerStagger = 0;   // déséquilibre de l'attaquant (parade)
};

constexpr double GuardMultDefault = 0.3, GuardMultBlue = 0.6, GuardStamina = 0.8, GuardBreakStun = 0.8, ParryStagger = 1.2;

HeroHitResult ResolveHeroHit(const HeroDefense& h, double dmg, const std::string& color);

} // namespace velorne
