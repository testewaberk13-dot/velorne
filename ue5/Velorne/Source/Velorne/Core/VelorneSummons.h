// Invocations (M-01 à M-05 de Godot), indépendantes d'Unreal : deux emplacements, 60 s d'attente après la mort d'une
// créature, trois types (Chasseur, Bouclier, Mage) avec leur coût et leur capacité, énergie (60 au départ, 4 par seconde,
// 100 au plus, 15 par ennemi vaincu). Distances en px du prototype (32 px = 1 m).
#pragma once
#include <string>
#include <vector>

namespace velorne {

struct SummonType {
	std::string Id, Speed, Ability, AbilityDesc;
	double Hp, Damage, AttackInterval, MoveSpeed, AttackRange, AoeRadius, SlowOnHit, Cost, AbilityCost, AbilityCooldown;
	bool Ranged;
	static const std::vector<SummonType>& All();
	static const SummonType* Find(const std::string& id);
};

class SummonSlots {
public:
	static constexpr int MaxSlots = 2;
	static constexpr double RespawnDelay = 60.0;
	static constexpr double EnergyMax = 100, EnergyStart = 60, EnergyRegen = 4, EnergyPerKill = 15;
	std::string Ids[MaxSlots];
	double Cooldowns[MaxSlots] = {0, 0};
	double Energy = EnergyStart;
	bool Active(int s) const { return s >= 0 && s < MaxSlots && !Ids[s].empty(); }
	int FirstAvailable() const { for (int i = 0; i < MaxSlots; ++i) if (Ids[i].empty() && Cooldowns[i] <= 0.0) return i; return -1; }
	/** Invoque si un emplacement est libre et l'énergie suffit ; renvoie l'emplacement ou -1 (raison dans why). */
	int Summon(const std::string& id, std::string* why = nullptr);
	bool Kill(int s);
	void Step(double dt);
	void OnEnemyKilled() { Energy = Energy + EnergyPerKill > EnergyMax ? EnergyMax : Energy + EnergyPerKill; }
	bool SpendAbility(double cost) { if (Energy < cost) return false; Energy -= cost; return true; }
};

} // namespace velorne
