// Noyau de combat (logique pure) : équivalent de godot/scripts/combat/combat_world.gd, combat_target.gd, combat_caster.gd
// (formules du jeu web gelé, commit 08c7b12 : strikeEnemy, innateHit, damageEnemy, réactions de combos.js, brûlure).
#pragma once
#include "VelorneRandom.h"
#include <functional>
#include <map>
#include <memory>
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
	double Dot(const Vec2& o) const { return X * o.X + Y * o.Y; }
	double Cross(const Vec2& o) const { return X * o.Y - Y * o.X; }
	Vec2 Lerp(const Vec2& o, double t) const { return {X + (o.X - X) * t, Y + (o.Y - Y) * t}; }
};

/** Point ou vecteur en mètres dans l'espace (x, y : plan du sol ; z : hauteur). Combat aérien. */
struct Vec3 {
	double X = 0, Y = 0, Z = 0;
	Vec3 operator+(const Vec3& o) const { return {X + o.X, Y + o.Y, Z + o.Z}; }
	Vec3 operator-(const Vec3& o) const { return {X - o.X, Y - o.Y, Z - o.Z}; }
	Vec3 operator*(double k) const { return {X * k, Y * k, Z * k}; }
	double Length() const;
	Vec3 Normalized() const;
	double Dot(const Vec3& o) const { return X * o.X + Y * o.Y + Z * o.Z; }
	Vec3 Cross(const Vec3& o) const { return {Y * o.Z - Z * o.Y, Z * o.X - X * o.Z, X * o.Y - Y * o.X}; }
	double DistanceTo(const Vec3& o) const { return (*this - o).Length(); }
	Vec2 XY() const { return {X, Y}; }
	static Vec3 Of(const Vec2& p, double z) { return {p.X, p.Y, z}; }
};

struct CombatTarget {
	int Id = 0;
	Vec2 Pos;
	double Z = 0;            // hauteur du centre (m) : portée verticale des coups en vol
	double Alt = 0;          // hauteur au-dessus du sol (m) : ennemis volants hors d'atteinte des effets au sol
	double RadiusM = 0.4;
	std::map<std::string, double> Resistances;
	double Hp = 1, MaxHp = 1;
	bool IsBoss = false, IsHeavy = false, Dead = false;
	double Burn = 0, BurnTick = 0, SlowT = 0, RootT = 0, Stun = 0, CurseUntil = -1;
	double Poison = 0, ReactUntil = -1;
	bool Harmless = false;   // mannequin d'entraînement (maîtrise d'arme réduite)
	bool Winding = false;    // arme une attaque (interception de la lance)
	Vec2 Kb;
};

struct CombatCaster {
	Vec2 Pos;
	double BaseMag = 10, BaseAtk = 10, Crit = 0, CritDmg = 1.5;
	double Mp = 100, MaxMp = 100, Ult = 0;
	double PhysMult = 1.0, MagMult = 1.0;     // progression V1.0 : 1 + bonus de Force × affinité de l'arme ; 1 + bonus de Magie
	std::map<std::string, double> Buffs;      // nom -> instant de fin
	std::map<std::string, double> Cooldowns;
	bool ManaThrift = false;
	Vec2 DodgeVel;                            // vitesse d'esquive (m/s), pour les flammes de Cœur du volcan
	double Z = 0;                             // hauteur du centre du lanceur (m)
	bool Airborne = false;                    // en vol : trajectoires aériennes, effets centrés sur le lanceur en 3D
	double FloorZ = 0;                        // hauteur du sol sous le lanceur (m)
	double VolcanIcdUntil = -1.0;
	bool HasBuff(const std::string& name, double now) const;
	double Mag(double now) const { return BaseMag * MagMult * (HasBuff("volcan", now) ? 1.2 : 1.0); }
	double Atk(double now) const { return BaseAtk * PhysMult * (HasBuff("volcan", now) ? 1.25 : 1.0); }
	void TickCooldowns(double dt);
};

class CombatWorld;
struct TrajectoryRules;

// Instance active d'un sort (équivalent de SpellInstance / objet mfx du jeu web) : avance à chaque pas.
struct SpellInstance {
	std::string SkillId;
	double T = 0, Life = 1;
	bool Dead = false;
	Vec2 Pos;
	virtual ~SpellInstance() = default;
	virtual void Update(CombatWorld&, double) {}
	virtual bool IsTrajectory() const { return false; }   // TrajSpell (sans RTTI : Unreal compile sans dynamic_cast)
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
	std::vector<std::unique_ptr<SpellInstance>> Spells;
	std::function<bool(const Vec2&)> IsSolid;   // murs ; aucun par défaut
	const TrajectoryRules* Trajectories = nullptr;   // trajectoires aériennes (trajectoires.json) ; aucune : comportement d'avant
	static constexpr double GroundReach = 3.5;  // un effet posé au sol n'atteint pas une cible volant plus haut (m)
	// Appelé sur un coup d'arme quand « fourreau » ou « volcan » est actif (FireSkills.on_weapon_hit).
	std::function<void(CombatWorld&, CombatTarget&)> OnWeaponHitFire;

	static double Px(double v) { return v / PxPerM; }
	double Rand01() { return Rng ? Rng->Next01() : 0.5; }
	double Rnd(double a, double b) { return a + (b - a) * Rand01(); }
	int AddTarget(const CombatTarget& t);
	bool InCircle(const CombatTarget& t, const Vec2& p, double r) const;
	void Later(double delayS, std::function<void()> fn);
	SpellInstance* AddSpell(std::unique_ptr<SpellInstance> s) { Spells.push_back(std::move(s)); return Spells.back().get(); }
	bool Solid(const Vec2& p) const { return IsSolid && IsSolid(p); }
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
