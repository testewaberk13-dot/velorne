// État du héros, indépendant d'Unreal : équivalent de Gauges (HealthComponent, StaminaComponent, StatusEffectComponent),
// de la mort / reprise de PlayerController3D et de la sauvegarde SaveSystem (godot/scripts/phase1/).
#pragma once
#include <map>
#include <string>
#include "VelorneHeroHit.h"
#include "VelorneJson.h"
#include "VelorneProgression.h"

namespace velorne {

struct HeroStamina {
	double Max = 100, Value = 100, Regen = 18, RegenDelay = 0.8, RecoverRatio = 0.25;
	bool Exhausted = false;
	double SinceUse = 99; bool Draining = false;
	static constexpr double CostSprint = 6, CostJump = 10, CostDodge = 25, CostFlight = 15;   // sprint et esquive : Partie 3 § 13 (valeurs de travail)
	bool Spend(double c);                 // dépense ponctuelle : refusée si épuisé ou insuffisant
	bool Drain(double perS, double dt);   // dépense continue : faux quand il n'y a plus rien
	void Step(double dt);
};

struct HeroHealth {
	double Max = 100, Value = 100, Regen = 2, RegenDelay = 5, SinceHit = 99;
	double Damage(double d);              // renvoie les dégâts réellement pris
	void Heal(double h);
	bool Dead() const { return Value <= 0.0; }
	void Step(double dt);
};

/** États du héros : burn (4 PV/s), slow, root, stun, eau (ralentit). */
struct HeroStatus {
	std::map<std::string, double> Effects;
	double BurnDps = 4;
	void Apply(const std::string& name, double duration);
	bool Has(const std::string& name) const;
	double SpeedMult() const;
	void Step(double dt, HeroHealth& health);
};

/** Lévitation limitée (LevitationComponent, P1-06) : décollage depuis le sol (endurance ≥ 25 %), vol stationnaire,
 *  montée et descente, 15 d'endurance par seconde, descente planée quand la jauge est vide, plafond à 7 m, zones interdites. */
struct HeroLevitation {
	enum class State { Ground, Takeoff, Hover, Glide };
	State St = State::Ground;
	double DrainPerS = HeroStamina::CostFlight;   // jauge de vol : 15/s d'endurance (Godot) ; énergie de lévitation : 5/s, 8/s en déplacement
	std::string ResourceName = "d'endurance";
	double TakeoffHeight = 2, Ceiling = 7, ClimbSpeed = 3, AirSpeed = 5, GlideFall = 2, MinStaminaRatio = 0.25, TakeoffTime = 0.45;
	bool Forbidden = false;
	double T = 0, TakeoffZ = 0, Clock = 0;
	std::string Message;                  // dernier message à afficher (vidé par l'appelant)
	bool Active() const { return St != State::Ground; }
	static const char* Name(State s);
	/** Appui sur la touche de vol : décolle depuis le sol, ou passe en descente planée. */
	void Toggle(bool onFloor, double z, HeroStamina& sta);
	bool TryTakeoff(bool onFloor, double z, HeroStamina& sta);
	/** Vitesse verticale (m/s) pour ce pas ; altitude = hauteur au-dessus du sol. */
	double VerticalVelocity(double dt, double z, double altitude, bool onFloor, bool up, bool down, HeroStamina& sta);
private:
	void Set(State s);
};

struct HeroState {
	HeroHealth Health; HeroStamina Stamina; HeroStatus Status;
	/** Énergie de lévitation (4e ressource, liée à l'Intelligence) : 100 de base, 5 par seconde au repos. */
	HeroStamina Lev{100, 100, 5, 0.5, 0.25};
	/** Progression V1.0 : niveau, XP, points et cinq attributs. */
	Progression Prog;
	// esquive (PlayerController3D) : durée, invulnérabilité, recharge
	double DodgeTime = 0.3, DodgeIframes = 0.35, DodgeCooldown = 0.6;
	double DodgeT = 0, DodgeCd = 0, Iframes = 0;
	// garde et parade (fenêtre selon l'arme)
	bool Guarding = false; double GuardT = 0, ParryWindow = 0.2, GuardMult = GuardMultDefault;
	double DamageTakenMult = 1.0;
	// Arsenal V1 : parade de précision (parfaite, normale, ratée) et défense active du bouclier
	double ParryNormalWindow = 0, ParryRecovery = 0, ParryLockT = 0;   // fenêtre normale (0 = absente), récupération après une parade ratée
	double ParryCostPerfect = 8, ParryCostNormal = 12, GuardCostMult = 1.0;
	bool GuardHit = false;                // la garde en cours a reçu un coup
	bool ShieldMode = false;
	double Stability = 0, StabilityMax = 0, StabilityRegen = 25, StabilityDelay = 1.0, SinceBlock = 99;
	std::string LastParry;                // dernier résultat défensif (affichage)
	// mort et reprise : 3 s après la mort, au point de reprise
	double RespawnDelay = 3, RespawnT = -1;
	int Deaths = 0;
	int Gold = 0, Kills = 0;
	int Level() const { return Prog.Level; }
	long long TotalXp() const { return Prog.TotalXp; }
	/** Ajoute de l'XP (courbe 100 × L^1,25) ; renvoie les niveaux gagnés et met à jour les réserves. */
	int GainXp(long long Xp);
	/** Recalcule PV, endurance et lévitation maximum depuis les attributs. Refill : remplit les jauges. */
	void ApplyProgression(bool Refill = false);

	bool Dead() const { return Health.Dead(); }
	bool CanAct() const { return !Dead() && !Status.Has("stun"); }
	bool Dodge(double costMult = 1.0);    // renvoie vrai si l'esquive part
	void SetGuard(bool on);
	bool Jump();                          // dépense l'endurance du saut
	/** Coup reçu (couleur du télégraphe) : esquive, parade, garde, garde brisée ou touché. */
	HeroHitResult ReceiveHit(double dmg, const std::string& color);
	/** Avance le temps ; renvoie vrai à l'instant où le héros reprend vie. */
	bool Step(double dt);
	void Respawn();
	void Reward(int xp, int gold);        // ennemi vaincu
};

/** Sauvegarde (clé vel_td_save_v1, positions web : 32 px = 1 m). Pos en mètres (x, y au sol, z hauteur). */
struct HeroSave {
	double X = 0, Y = 0, Z = 0, CamYaw = 0, CamPitch = 0, Mp = 100, Ult = 0;
	std::string Style = "epee", Magic = "feu", Date;
	int SelectedSpell = 1;
	Json Extra = Json::MakeObject();      // données des autres systèmes (village, narration, monde…)
};
Json SaveHero(const HeroState& h, const HeroSave& s);
bool LoadHero(const Json& j, HeroState& h, HeroSave& s);
constexpr const char* SaveKey = "vel_td_save_v1";

} // namespace velorne
