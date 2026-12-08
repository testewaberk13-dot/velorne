// Alphas qui commandent des meutes (PackAlpha + AlphaManager de Godot, P12). Règles indépendantes d'Unreal :
// choix de l'attaque (jamais plus de 2 fois la même d'affilée, 5 attaques, 2 phases), ordres à la meute, signal
// interruptible, renforts, aura qui s'estompe avec la distance, mort de l'alpha (meute désorganisée).
#pragma once
#include <string>
#include <vector>
#include "VelorneRandom.h"

namespace velorne {

struct AlphaDef {
	std::string Id, Name, Region, Member, Boss, Signal, Reward, Hidden, Title;
	int N = 0; bool Marine = false; std::vector<std::string> Attacks;
	double NearX = 0, NearY = 0;   // point de repaire souhaité dans la région (m, repère Godot)
};

const std::vector<AlphaDef>& AlphaDefs();
const AlphaDef* FindAlpha(const std::string& Id);

struct PackState {
	const AlphaDef* D = nullptr;
	int Phase = 1, Reinforcements = 2;
	std::vector<std::string> Last;
	double SignalT = -1.0, AuraR = 10.0;
	std::string Order;
	bool Alive = true, Disorganized = false;

	explicit PackState(const AlphaDef* Def = nullptr) : D(Def) {}
	std::string NextAttack(IRandom& R);
	/** Lance le signal (hurlement, cri...) : la meute répond dans 2 s sauf interruption. */
	void StartSignal() { SignalT = 2.0; }
	bool InterruptSignal() { if (SignalT <= 0.0) return false; SignalT = -1.0; return true; }
	/** Bonus de l'aura pour un membre à Dist mètres de l'alpha : 0,3 au contact, 0 à AuraR. */
	double AuraBonus(double Dist) const;
	void Die() { Alive = false; Disorganized = true; }
	struct Out { std::string Order; int Spawn = 0; bool Phase2 = false; };
	/** Un pas de simulation. Lost = membres perdus ; Alive = membres vivants ; HeroDist = distance héros-alpha (m). */
	Out Step(double Dt, double HeroDist, bool HeroSafe, int AliveMembers, int Lost, bool TargetBelowHalf);
};

} // namespace velorne
