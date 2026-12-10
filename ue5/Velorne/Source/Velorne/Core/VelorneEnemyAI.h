// IA de combat des ennemis (EnemyAI, P1-09) indépendante d'Unreal : patrouille, alerte, poursuite, attaque télégraphiée
// (mêlée, charge, tir, frappe au sol), repli, fuite, déséquilibre, mort ; équilibre (poise) ; projectiles et zones ennemis.
// Référence : godot/scripts/phase1/enemy_ai.gd, p1_enemy.gd, damage_system.gd ; profils : brumeval_world.gd WILD_PROFILES.
#pragma once
#include <functional>
#include <string>
#include <vector>
#include "VelorneCombat.h"
#include "VelorneJson.h"

namespace velorne {

struct EnemyProfile {
	std::string Kind = "melee";   // melee | charge | shoot | slam
	std::string Color = "jaune";  // rouge (non gardable) | jaune (parable) | bleu (esquivable)
	double Detect = 9, WindupK = 1.6, Keep = 0, Flee = 0, Patrol = 2.5, Leash = 20;
	// forme d'attaque issue d'une fiche de pattern (valeurs proposées, « à valider ») ; 0 / vide = comportement historique
	std::string Forme, AttackName;   // arc_melee | charge | projectile | sequence | marquage_sol | secteur | generique | zone_centree
	double ArcDeg = 0, Reach = 0, Width = 0, MarkerR = 0, HitGap = 0.35, HitMult = 1.0;
	int Hits = 1;
	bool Centered = false;           // zone centrée sur la créature (aucun test de direction)
	static EnemyProfile ForKind(const std::string& kind, bool boss);   // WILD_PROFILES ; boss : frappe au sol rouge
};

/** Fiche de pattern d'une créature hors boss (patterns_creatures.json, 101 fiches). */
struct CreaturePattern {
	std::string Id, Name, Rank, Attack, Forme, Telegraph, Zone;
	bool Flying = false;
	static CreaturePattern FromRow(const Json& row);
};

/** Fiche utile d'un ennemi (table « ennemis » ; distances en px du jeu web, 32 px = 1 m). */
struct EnemyStats {
	std::string Id, Name, Ai;
	double Hp = 30, Damage = 6, Speed = 60, AttackRange = 0, AttackCooldown = 1.2, Windup = 0.3, Radius = 10;
	int Xp = 0, GoldMin = 0, GoldMax = 0;
	bool Boss = false, Elite = false;
	static EnemyStats FromRow(const Json& row);
};

/** Applique la forme d'attaque d'une fiche au profil (géométrie proposée à partir de la portée et de la vitesse de la fiche d'ennemi). */
EnemyProfile ApplyPattern(const EnemyProfile& base, const CreaturePattern& p, const EnemyStats& st);

/** Coup porté au héros par un ennemi (le moteur applique ReceiveHit). */
struct EnemyStrike { double Dmg; std::string Color; std::string Kind; };

class EnemyBrain {
public:
	enum class S { Patrol, Alert, Chase, Attack, Retreat, Flee, Stagger, Dead };
	static const char* Name(S s);

	EnemyStats Stats; EnemyProfile Prof;
	double RangeM = 1.2, Windup = 0.4, Cooldown = 1.2;
	Vec2 Home, Pos, Facing{1, 0};
	S St = S::Patrol;
	double T = 0, Cd = 0, StaggerT = 0, PoiseAcc = 0, PoiseT = 0, PoiseRatio = 0.2;
	bool HurtAggro = false, Fled = false, ChargeHit = false;
	Vec2 ChargeDir;
	int AttacksDone = 0, HitsDone = 0;
	std::vector<Vec2> PatrolPts; int PatrolI = 0; double PatrolWait = 0;
	std::function<bool(const Vec2&)> SafeZone;           // zone sûre (aucune poursuite)
	std::function<void(const EnemyStrike&)> OnStrike;     // coup direct (mêlée, charge)
	std::function<void(Vec2 from, Vec2 dir)> OnShoot;     // tir : projectile à 9 m/s
	std::function<void(Vec2 at, double r, double delay)> OnSlam;   // zone au sol sur le héros

	void Setup(const EnemyStats& st, const EnemyProfile& p, Vec2 home);
	/** Dégâts reçus (arme ou sort) : menace et équilibre. Renvoie vrai si l'ennemi est déséquilibré. */
	bool OnDamaged(double dmg, double maxHp, bool isBoss);
	void Stagger(double s, bool isBoss);
	/** Avance d'un pas ; renvoie la vitesse souhaitée (m/s) dans le plan du sol. t : état de la cible de combat liée. */
	Vec2 Step(double dt, const CombatTarget& t, Vec2 hero, bool heroAlive);
	/** Le télégraphe en cours (pour l'affichage) : vrai pendant l'armé d'une attaque. */
	bool Telegraphing() const { return St == S::Attack && T < Windup; }
private:
	void Set(S s);
	void BeginAttack(Vec2 to);
	Vec2 AttackStep(Vec2 to, double dist);
	void Face(Vec2 to) { if (to.Length() > 0.05) Facing = to.Normalized(); }
};

/** Projectiles et zones des ennemis (DamageSystem.Projectile et AreaEffect). */
struct EnemyHazard {
	enum class K { Projectile, Area } Kind = K::Projectile;
	Vec2 Pos, Vel; double R = 0.5, Delay = 0, Life = 3; double Dmg = 0; std::string Color = "jaune";
	bool Done = false;
};
class EnemyHazards {
public:
	std::vector<EnemyHazard> Items;
	std::function<bool(const Vec2&)> IsSolid;
	void Shoot(Vec2 from, Vec2 dir, double dmg, const std::string& color);
	void Area(Vec2 at, double r, double delay, double dmg, const std::string& color);
	/** Avance ; appelle hit pour chaque coup qui atteint le héros (rayon du héros heroR). */
	void Step(double dt, Vec2 hero, double heroR, const std::function<void(const EnemyHazard&)>& hit);
};

} // namespace velorne
