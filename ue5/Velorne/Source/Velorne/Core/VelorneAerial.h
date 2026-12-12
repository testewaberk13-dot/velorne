// Combat aérien V1.0 (dossier du 09/12/2026, statut : proposition à valider), indépendant d'Unreal.
// États explicites : au sol, ascension, maintien, plongée, esquive, chute contrôlée (plané), chute subie.
// Ressource : l'énergie de lévitation existante (HeroState::Lev) sert d'« énergie aérienne » ; aucun attribut nouveau.
// Le vol n'est pas universel : il dépend du profil aérien de la magie, ou du vol appris tardivement (aerien.json).
#pragma once
#include "VelorneJson.h"
#include <map>
#include <string>

namespace velorne {

struct HeroStamina;

/** Profil aérien d'une magie (ou « aucun », « appris »). Valeurs de aerien.json. */
struct AerialProfile {
	std::string Id = "aucun", Name = "Aucune mobilité aérienne", Text;
	bool Flight = false;              // décollage, ascension et maintien en altitude
	bool StableHover = true;          // maintien stable ; sinon maintien temporaire (HoverMax) puis perte progressive
	double HoverMax = 0, SinkRate = 0;
	double Ceiling = 7, Climb = 3, AirSpeed = 5, Boost = 1.5;
	double DrainHover = 5, DrainMove = 8, DrainBoost = 14, DrainClimb = 8, DrainGlide = 3;
	double GlideFall = 3, DiveSpeed = 12;
	double DodgeCost = 0, DodgeDist = 5, DodgeTime = 0.3, DodgeIframes = 0.18, DodgeCooldown = 0.7;   // DodgeCost 0 : pas d'esquive aérienne
	bool DodgeUp = false, DodgeDive = false;
	bool Recovery = false;            // rattraper une chute subie avant l'impact
	double RecoveryCost = 20;
	bool CanDodge() const { return DodgeCost > 0.0; }
};

/** Règles générales et profils (aerien.json). */
struct AerialRules {
	bool Universal = false;           // vrai : tout le monde vole avec le profil « appris » (comportement d'avant)
	int LearnLevel = 15;              // repli si aucune mission de vol n'est définie (proposition)
	std::string LearnQuest;           // mission spéciale (milieu du jeu) qui apprend le vol ; vide = niveau LearnLevel
	bool Learned = false;             // la mission de vol est terminée (renseigné par le jeu)
	double FallStunHeight = 4.0, FallStun = 0.6, MeleeVerticalReach = 2.5, TakeoffRatio = 0.25;
	std::map<std::string, AerialProfile> Profiles;
	std::map<std::string, std::string> MagicProfile;   // famille de magie -> profil
	bool LoadJson(const Json& J, std::string* Error = nullptr);
	/** Profil du personnage : magie actuelle (vide : pas encore éveillée) et niveau. */
	AerialProfile ProfileFor(const std::string& Magic, int Level) const;
};

enum class AirState { Ground, Ascension, Hover, Dive, Dodge, Glide, Fall };

struct AirInput {
	bool OnFloor = true;
	double Z = 0;          // altitude absolue (m), pour la hauteur de chute
	double Altitude = 0;   // hauteur au-dessus du sol (m)
	bool Up = false, Down = false, Boost = false, Moving = false, Attacking = false;
	bool Falling = true;    // vitesse verticale négative (sommet du saut dépassé)
};

class AerialMotion {
public:
	AerialProfile P;
	AirState St = AirState::Ground;
	double HoverT = 0, DodgeT = 0, DodgeCd = 0, Iframes = 0, Clock = 0, DodgeVz = 0;
	double FallTopZ = 0;                 // point le plus haut de la chute en cours
	bool Forbidden = false;
	std::string Message;
	double TakeoffRatio = 0.25;

	static const char* Name(AirState S);
	bool Flying() const { return St == AirState::Ascension || St == AirState::Hover || St == AirState::Dive || St == AirState::Dodge; }
	bool InAir() const { return St != AirState::Ground; }
	/** Change de profil (magie remplacée, vol appris) ; en vol sans le droit de voler : chute contrôlée. */
	void SetProfile(const AerialProfile& Np);
	void Reset() { const AerialProfile Keep = P; *this = AerialMotion(); P = Keep; }

	/** Décollage depuis le sol ou en l'air après un saut (ascension). */
	bool Takeoff(bool OnFloor, double Z, HeroStamina& E);
	/** Touche de vol : décolle, ou quitte le vol (chute contrôlée). */
	void Toggle(bool OnFloor, double Z, HeroStamina& E);
	/** Le personnage quitte le sol sans voler (saut, rebord) : chute, contrôlée si Espace est maintenu. */
	void LeaveGround(double Z);
	/** Esquive aérienne : Dir 0 horizontale, 1 ascendante, 2 plongeante. Renvoie la vitesse horizontale (m/s) ou -1 si refusée. */
	double Dodge(int Dir, HeroStamina& E);
	/** Vitesse verticale (m/s) pour ce pas. Renvoie aussi, par Landed, l'étourdissement à l'atterrissage (s). */
	double Step(double Dt, const AirInput& In, HeroStamina& E, double FallStunHeight, double FallStun, double& LandStun);
	/** Multiplicateur de la vitesse horizontale de vol (accélération). */
	double SpeedMult(bool Boost) const { return Boost && Flying() ? P.Boost : 1.0; }
	/** Consommation actuelle (par seconde) et secondes de vol restantes : pour anticiper la redescente. */
	double DrainNow(const AirInput& In) const;
	double SecondsLeft(const HeroStamina& E, const AirInput& In) const;
};

} // namespace velorne
