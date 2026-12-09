// Ennemis volants (combat aérien V1.0, § 10 ; statut : proposition à valider), indépendants d'Unreal.
// Six familles de comportements : prédateur, tireur, intercepteur, lourd, essaim, gardien.
// Les fiches existantes (ia « flyer » et « swooper » d'ennemis.json : chauves-souris, harpies, sylphes, frelons…)
// reçoivent un rôle par aerien_ennemis.json ; leurs PV et dégâts restent ceux de la fiche (aucun gonflement).
// Équité : chaque attaque s'annonce (armé), le corps à corps a une portée en 3D, le déséquilibre fait perdre de
// l'altitude (ouverture), l'essaim ne lance pas plus de MaxAttackers assauts à la fois.
#pragma once
#include "VelorneCombat.h"
#include "VelorneJson.h"
#include <functional>
#include <map>
#include <string>
#include <vector>

namespace velorne {

enum class AirRole { Predator, Shooter, Interceptor, Heavy, Swarm, Guardian };

struct AirEnemyProfile {
	AirRole Role = AirRole::Predator;
	std::string Id = "predateur", Name = "Prédateur aérien", Color = "jaune";
	double Altitude = 3.5;        // hauteur de croisière au-dessus du sol (m)
	double Detect = 14, Leash = 28;
	double Speed = 6, Accel = 14, StrikeSpeed = 13;
	double KeepDist = 4;          // distance d'attente (tireur : distance de tir)
	double Reach = 1.6;           // portée du coup au contact (3D)
	double Windup = 0.6, StrikeTime = 0.55, Recover = 0.5, Cooldown = 2.2;
	double RetreatDist = 8, RetreatTime = 1.3;
	double ShotSpeed = 10; int Shots = 1; double ShotSpread = 0;   // degrés
	double LeadTime = 0;          // intercepteur : anticipation de la position du héros (s)
	double PoiseRatio = 0.15, StaggerTime = 1.2, StaggerDrop = 2.0;
	double GuardRadius = 0, AltHigh = 7, AltLow = 2.5, AltSwitch = 4;   // gardien
	double DamageMult = 1.0;
};

struct AirEnemyRules {
	int MaxAttackers = 2;                                       // essaim : assauts simultanés
	std::map<std::string, AirEnemyProfile> Roles;               // identifiant du rôle -> profil
	std::map<std::string, std::string> ByEnemy;                 // identifiant d'ennemi -> rôle
	std::map<std::string, std::string> ByAi;                    // ia de la fiche (flyer, swooper) -> rôle par défaut
	bool LoadJson(const Json& J, std::string* Error = nullptr);
	/** Vrai si la fiche est un ennemi volant (rôle connu par identifiant ou par ia). */
	bool IsFlyer(const std::string& EnemyId, const std::string& Ai) const;
	AirEnemyProfile For(const std::string& EnemyId, const std::string& Ai) const;
	static AirRole RoleFrom(const std::string& S);
	static const char* RoleName(AirRole R);
};

/** Jetons d'assaut partagés par un essaim (et par tous les volants d'une région). */
struct AirCoordinator {
	int MaxAttackers = 2;
	std::vector<int> Holders;
	bool Take(int Id);
	void Release(int Id);
	bool Holds(int Id) const;
};

struct AirStrike { double Dmg; std::string Color; std::string Kind; };

class AirBrain {
public:
	enum class S { Hover, Approach, Windup, Strike, Recover, Retreat, Shoot, Stagger, Return, Dead };
	static const char* Name(S State);

	AirEnemyProfile P;
	double Damage = 6, MaxHp = 1;
	bool Boss = false;
	int Id = 0, Slot = 0, SlotCount = 1;
	AirCoordinator* Coord = nullptr;
	Vec3 Home, Guard, Pos, Vel, Facing{1, 0, 0};
	S St = S::Hover;
	double T = 0, Cd = 0, StaggerT = 0, PoiseAcc = 0, PoiseT = 0, Clock = 0;
	bool Aggro = false, StrikeHit = false, HighGuard = true;
	Vec3 StrikeDir, StrikeAim;
	int Strikes = 0, Volleys = 0;

	std::function<void(const AirStrike&)> OnStrike;                  // coup au contact (le moteur applique ReceiveHit)
	std::function<void(Vec3 From, Vec3 Dir, double Speed)> OnShoot;  // projectile

	void Setup(const AirEnemyProfile& Prof, const Vec3& HomePos, double Dmg, double MaxHpV, bool IsBoss);
	/** Dégâts reçus : menace et équilibre. Renvoie vrai si l'ennemi est déséquilibré. */
	bool OnDamaged(double Dmg);
	void Stagger(double Seconds);
	/** Un pas. Hero : centre du héros ; GroundZ : sol sous l'ennemi ; Stun : étourdissement du monde de combat.
	    Renvoie la nouvelle position (le moteur la corrige s'il rencontre un obstacle, puis la recopie dans Pos). */
	Vec3 Step(double Dt, const Vec3& Hero, const Vec3& HeroVel, bool HeroAlive, double GroundZ, double Stun, bool Dead);
	bool Telegraphing() const { return St == S::Windup; }
	/** Altitude visée au-dessus du sol (gardien : alternance haute et basse). */
	double CruiseAltitude() const;

private:
	void Set(S N);
	bool Engaged(const Vec3& Hero) const;
	Vec3 SteerTo(const Vec3& Goal, double MaxSpeed, double Dt);
	Vec3 SlotPoint(const Vec3& Hero, double Radius) const;
	void ReleaseToken();
};

/** Projectiles tirés en 3D (volants, et tireurs au sol contre un héros en vol). */
struct AirShot { Vec3 Pos, Vel; double R = 0.35, Life = 3.5, Dmg = 0; std::string Color = "jaune"; bool Done = false; };
class AirShots {
public:
	std::vector<AirShot> Items;
	std::function<bool(const Vec3&)> IsSolid;
	void Shoot(const Vec3& From, const Vec3& Dir, double Speed, double Dmg, const std::string& Color);
	/** Avance ; Hit est appelé pour chaque tir qui atteint le héros (centre Hero, rayon HeroR, demi-hauteur HeroHalf). */
	void Step(double Dt, const Vec3& Hero, double HeroR, double HeroHalf, const std::function<void(const AirShot&)>& Hit);
};

} // namespace velorne
