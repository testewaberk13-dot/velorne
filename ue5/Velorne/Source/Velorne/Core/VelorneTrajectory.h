// Trajectoires d'énergie des attaques magiques (combat aérien V1.0, § 7 ; statut : proposition à valider).
// Directe, courbe, multiple, à embranchements, poursuite limitée. Indépendant d'Unreal.
// Utilisées quand le lanceur vole ou vise une cible en hauteur ; au sol contre une cible au sol, les sorts gardent
// leur comportement d'avant. Aucune trajectoire ne poursuit indéfiniment : durée de vie, virage plafonné, perte de
// la cible si elle sort du cône (esquive), extrémité d'une courbe qui ne suit la cible qu'à vitesse limitée.
#pragma once
#include "VelorneCombat.h"
#include "VelorneJson.h"
#include <functional>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace velorne {

enum class TrajKind { Direct, Curve, Multiple, Branch, Pursuit };

struct TrajSpec {
	std::string Id = "directe", Name = "Directe";
	TrajKind Kind = TrajKind::Direct;
	double Speed = 16, Life = 1.6, Radius = 0.5, Range = 18;   // m/s, s, m (rayon de touche), m (portée sans cible)
	double Curve = 0.35;          // courbe : écart latéral du point de contrôle (fraction de la distance)
	double Drift = 3.0;           // courbe : vitesse max (m/s) à laquelle l'extrémité suit une cible qui bouge
	int Count = 1;                // multiple : nombre de projectiles
	double Spread = 40;           // multiple : ouverture totale de l'éventail (degrés)
	double TurnRate = 2.4;        // poursuite : virage max (rad/s)
	double LoseAngle = 75;        // poursuite : la cible est perdue si elle sort de ce cône (degrés)
	int Branches = 3;             // embranchements : nombre de branches au premier impact
	double BranchRange = 7, BranchMult = 0.6;
	double Mult = 1.0;            // multiplicateur des dégâts par projectile
};

struct TrajectoryRules {
	std::map<std::string, TrajSpec> Specs;                        // identifiant -> réglages
	std::map<std::string, std::string> ByArchetype;               // archétype de sort (proj, chain, rain, beam…) -> identifiant
	std::vector<std::pair<std::string, std::string>> ByWord;      // mot du rôle ou de la mécanique -> identifiant (prioritaire)
	bool LoadJson(const Json& J, std::string* Error = nullptr);
	/** Trajectoire d'un sort (archétype, texte en minuscules), ou nullptr : le sort garde sa forme d'avant. */
	const TrajSpec* For(const std::string& Archetype, const std::string& LowerText) const;
	static TrajKind KindFrom(const std::string& S);
	static const char* KindName(TrajKind K);
};

/** Un projectile en vol. */
struct TrajShot {
	Vec3 Pos, Prev, Vel, P0, P1, P2;
	double T = 0, Flight = 1, Life = 1.6, Mult = 1;
	int Target = -1, Gen = 0;
	bool Locked = false, Curved = false, Done = false, Spawned = false;
	std::vector<int> Hit;          // cibles déjà touchées par ce projectile (embranchements : la branche ne revient pas)
};

/** Mouvement pur (testable) : lancement et avance d'un projectile. TargetPos : centre actuel de la cible, ou nullptr. */
struct TrajectoryMotion {
	static std::vector<TrajShot> Launch(const TrajSpec& S, const Vec3& From, const Vec3& Dir, int Target, const Vec3* TargetPos, double Side = 1.0);
	static void Advance(TrajShot& Shot, const TrajSpec& S, double Dt, const Vec3* TargetPos);
	static Vec3 Rotate(const Vec3& V, double Yaw);   // rotation autour de la verticale
};

/** Sort à trajectoire (instance active du monde de combat). Hit : applique les dégâts (multiplicateur du projectile). */
struct TrajSpell : SpellInstance {
	TrajSpec Spec;
	std::vector<TrajShot> Shots;
	double FloorZ = -1e9;          // sol sous le lanceur : un projectile qui s'enfonce dessous disparaît
	std::function<void(CombatWorld&, CombatTarget&, double)> OnHit;
	int Hits = 0;
	void Update(CombatWorld& W, double Dt) override;
	bool IsTrajectory() const override { return true; }
};

SpellInstance* CastTrajectory(CombatWorld& W, const TrajSpec& S, const std::string& SkillId, const Vec3& From, const Vec3& Dir, int Target,
	double FloorZ, std::function<void(CombatWorld&, CombatTarget&, double)> OnHit);

/** Centre 3D d'une cible du monde de combat. */
inline Vec3 TargetCenter(const CombatTarget& T) { return Vec3::Of(T.Pos, T.Z); }

} // namespace velorne
