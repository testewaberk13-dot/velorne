// Les 7 styles d'armes de Vélorne (épée, sabre/katana, arc, faux, bouclier, dagues, lance), indépendants d'Unreal.
// Équivalent de godot/scripts/phase1/weapon_style_system.gd (règles de frappe de doAttackHit, js/player.js) :
// rythme, allonge, angle, recul, étourdissement, combos, lourde, ruée « iai » du katana, synergie Épée + Feu,
// garde, parade et coût d'esquive par style. Données : styles.json, objets.json, armes_depart.json, synergies.json.
#pragma once
#include "VelorneCombat.h"
#include "VelorneJson.h"
#include <map>
#include <string>
#include <vector>

namespace velorne {

struct StyleTuning { double Dur, Lunge, DodgeCost, Guard, Parry, Charge; };

struct WeaponStyleDef {
	std::string Id, DisplayName;
	std::vector<std::string> Combos;
	double Arc = 1.0;
	bool Ranged = false;
	StyleTuning Tune{};
};

struct WeaponDef { std::string Id, DisplayName; double BaseDamage = 0, AttackSpeed = 1, AttackRange = 0, Crit = 0, CritDmg = 1.5; };

struct SynergyDef { std::string Id, Trigger, DisplayName; int ManaCost = 0; double InternalCooldownS = 0; };

class WeaponSystem {
public:
	static const char* const Order[8];   // 7 styles d'origine + épée lourde (arsenal V1)
	static constexpr double ComboWindow = 0.6, AtkBase = 18.0, PxPerM = 32.0, Hitstop = 0.06;

	std::map<std::string, WeaponStyleDef> Styles;
	std::map<std::string, WeaponDef> StartWeapons;   // style -> arme de départ
	std::map<std::string, SynergyDef> Synergies;     // "style:famille"
	std::string Current = "epee";
	int Combo = 0;
	double ComboT = 0, Busy = 0, SynCd = 0;
	bool Queued = false;

	bool Load(const std::string& fichesDir, std::string* error = nullptr);
	bool LoadJson(const Json& styles, const Json& objets, const Json& depart, const Json& synergies);
	const WeaponStyleDef& Style() const { return Styles.at(Current); }
	const WeaponDef& Weapon() const { return StartWeapons.at(Current); }
	void Equip(const std::string& id, CombatCaster& caster);
	void NextStyle(CombatCaster& caster);

	double SwingTime() const;
	double ReachM(bool heavy) const;
	double HalfArc(bool heavy) const;
	double Knockback(bool heavy) const;
	double Stun(bool heavy) const;
	double HeavyMult() const { return 1.6 + Style().Tune.Charge * 1.4; }
	double GuardMult() const { return Style().Tune.Guard; }
	double ParryWindow() const { return Style().Tune.Parry; }
	double DodgeCostMult() const { return Style().Tune.DodgeCost; }

	void Physics(double dt);
	// Coup léger (enchaîne le combo) ou lourd. Renvoie l'étape du combo jouée, ou -1 si le coup est refusé (coup en cours).
	int StartAttack(bool heavy);
	// Frappe au corps à corps depuis « from » vers l'angle « aim » (radians, plan du sol) : touche les cibles à portée et dans l'angle.
	int MeleeHit(CombatWorld& w, Vec2 from, double aim, bool heavy, double mult);
	// Katana, lourde : ruée de 4 m qui tranche tout sur le trajet (le déplacement du héros est fait par le moteur).
	int Iai(CombatWorld& w, Vec2 from, double aim);
	// Arc : tire une flèche (P1Arrow) : vol droit 330 px/s (420 en lourde), rayon 6 px, perce en tir lourd (× 1,6 + charge × 1,2), 0,9 s de vie.
	SpellInstance* Shoot(CombatWorld& w, Vec2 from, double aim, bool heavy);
	std::vector<std::string> Messages;

private:
	void SynergyHeavy(CombatWorld& w, CombatTarget& e);
};

} // namespace velorne
