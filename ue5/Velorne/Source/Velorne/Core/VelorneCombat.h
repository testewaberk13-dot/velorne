// Noyau de combat (logique pure) : équivalent de godot/scripts/combat/combat_world.gd, combat_target.gd, combat_caster.gd
// (formules du jeu web gelé, commit 08c7b12 : strikeEnemy, innateHit, damageEnemy, réactions de combos.js, brûlure).
#pragma once
#include "VelorneRandom.h"
#include <functional>
#include <map>
#include <string>
#include <vector>

namespace velorne {

struct Vec2 {
	double X = 0, Y = 0;
	Vec2 operator+(const Vec2& o) const { return {X + o.X, Y + o.Y}; }
	Vec2 operator-(const Vec2& o) const { return {X - o.X, Y - o.Y}; }
	Vec2 operator*(double k) const { return {X * k, Y * k}; }
	double Length() const;
	Vec2 Normalized() const;
	double DistanceTo(const Vec2& o) const { return (*this - o).Length(); }
};

struct CombatTarget {
	int Id = 0;
	Vec2 Pos;
	double RadiusM = 0.4;
	std::map<std::string, double> Resistances;
	double Hp = 1, MaxHp = 1;
	bool IsBoss = false, IsHeavy = false, Dead = false;
	double Burn = 0, BurnTick = 0, SlowT = 0, RootT = 0, Stun = 0, CurseUntil = -1;
	double Poison = 0, ReactUntil = -1;
	Vec2 Kb;
};

struct CombatCaster {
	Vec2 Pos;
	double BaseMag = 10, BaseAtk = 10, Crit = 0, CritDmg = 1.5;
	double Mp = 100, MaxMp = 100, Ult = 0;
	std::map<std::string, double> Buffs;      // nom -> instant de fin
	std::map<std::string, double> Cooldowns;
	bool HasBuff(const std::string& name, double now) const;
	double Mag(double now) const { return BaseMag * (HasBuff("volcan", now) ? 1.2 : 1.0); }
	double Atk(double now) const { return BaseAtk * (HasBuff("volcan", now) ? 1.25 : 1.0); }
	void TickCooldowns(double dt);
};

struct CombatLogEntry {
	double T = 0; int Target = 0; double Dmg = 0; std::string El, Reaction, Src; double Kb = 0, Stun = 0; bool Crit = false;
};

class CombatWorld {
public:
	static constexpr double PxPerM = 32.0;
	static constexpr double LegacyHurtOffsetM = 8.0 / 32.0;
	static constexpr double BurnDuration = 3.0, BurnTickS = 0.5, BurnFlat = 3.0, BurnMag = 0.12;

	double Time = 0;
	std::vector<CombatTarget> Targets;
	CombatCaster Caster;
	std::vector<CombatLogEntry> Log;
	IRandom* Rng = nullptr;
	// Appelé sur un coup d'arme quand « fourreau » ou « volcan » est actif (FireSkills.on_weapon_hit).
	std::function<void(CombatWorld&, CombatTarget&)> OnWeaponHitFire;

	static double Px(double v) { return v / PxPerM; }
	double Rand01() { return Rng ? Rng->Next01() : 0.5; }
	double Rnd(double a, double b) { return a + (b - a) * Rand01(); }
	int AddTarget(const CombatTarget& t);
	bool InCircle(const CombatTarget& t, const Vec2& p, double r) const;
	void Later(double delayS, std::function<void()> fn);
	void Step(double dt);
	double Damage(CombatTarget& e, double dmg, bool crit, Vec2 dir, double kb, double stun, const std::string& el);
	double Strike(CombatTarget& e, double mult, bool magic, const std::string& el, double kb = 120.0, double stun = 0.0, bool noProc = false);
	void InnateHit(CombatTarget& e, double mult, const std::string& status, int familyTier, const std::string& el, double kb, double stun = 0.0, bool noProc = false);
	void ApplyStatus(CombatTarget& e, const std::string& st);

private:
	double Reaction(CombatTarget& e, double dmg, const std::string& el);
	struct Delayed { double T; std::function<void()> Fn; };
	std::vector<Delayed> LaterQueue;
	std::string Source = "sort";
};

} // namespace velorne
