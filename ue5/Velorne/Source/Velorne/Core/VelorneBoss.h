// Vélorne — cadre commun des boss (dossier PvE v1.2, partie IV.1), indépendant d'Unreal.
// Patterns pilotés par données JSON, machine d'états Anticipation → Actif → Récupération,
// directeur avec anti-répétition, budget de pression et respirations, pas fixe (indépendant des images/s),
// et module « ombre à retard fixe » de Vaelor (OmbreRetard).
#pragma once
#include "VelorneCombat.h"
#include "VelorneJson.h"
#include "VelorneRandom.h"
#include <functional>
#include <string>
#include <vector>

namespace velorne {
namespace boss {

enum class Forme { Arc, Cone, Ligne, Cercle, Anneau };

struct VolumeDef {
	Forme Type = Forme::Arc;
	double Longueur = 0, Largeur = 0, Angle = 0, Rayon = 0, RayonInt = 0, Decalage = 0;
	double Debut = 0, Fin = 0;        // relatifs au début du temps actif ; Fin peut dépasser l'actif (zone persistante)
	bool SuitBoss = false;            // le volume suit le corps du boss pendant l'actif (charge, poussée)
	std::string Ancre = "boss";       // "boss", "joueur" (position au début de l'anticipation), "prediction" (Kragh), "point"
	Vec2 Point;                       // ancre "point" : position fixe dans l'arène
	double Dx = 0, Dy = 0;            // décalage dans le repère du boss (avant, gauche) après l'ancre
	double Rotation = 0;              // rotation de la direction (degrés), pour les éventails et les croix
	bool Mensonge = false;            // télégraphe mensonger (Azhar) : visible, sans dégâts
};

struct TempsDef {
	std::string Nom;
	double Anticipation = 0, Actif = 0, Recuperation = 0;
	double Suivi = 0;                  // rotation max (degrés/s) pendant l'anticipation ; 0 pendant l'actif
	double Avance = 0;                 // déplacement vers l'avant pendant l'actif (mètres)
	bool Interruptible = false;
	bool Ombre = true;                 // ce temps est rejoué par l'ombre (si le pattern l'est)
	bool Garde = false;                // garde : les coups reçus pendant l'actif sont bloqués et notés
	bool SiTouche = false;             // temps joué seulement si la garde précédente a été frappée (riposte)
	bool ArretObstacle = false;        // une charge s'arrête sur un obstacle de l'arène
	double RecupObstacle = 0;          // récupération ajoutée quand la charge heurte un obstacle
	std::string Branche;               // temps d'une branche (feinte) : une seule branche est jouée
	bool ViserPrediction = false;      // l'anticipation vise la position prédite du joueur (Kragh)
	int Teleport = -1;                 // au début de l'actif, le boss réapparaît au point d'arène indiqué (Azhar)
	double Degats = 1.0;               // multiplicateur des dégâts de base du boss (champ « degats »)
	std::string Couleur;               // télégraphe : rouge (non gardable), jaune (parable), bleu (esquivable) ; vide = selon la forme
	std::vector<VolumeDef> Volumes;
};

struct PatternDef {
	std::string Id, Nom, Mode = "normal";   // "normal" | "duel_volonte" (VAE-10)
	std::vector<int> Phases;
	double Poids = 1, Cooldown = 0, Pression = 1;
	double DistMin = 0, DistMax = 1e9;
	double AngleMin = 0, AngleMax = 180;     // angle du joueur par rapport à l'avant du boss (degrés)
	std::vector<std::string> InterditApres;  // ne suit jamais directement ces patterns
	bool Reactif = false;                    // jamais choisi par le directeur : déclenché par une règle (ex. GRK-08)
	bool EnregistreOmbre = false;            // l'ombre rejoue ce pattern (patterns d'épée)
	std::vector<std::string> Prerequis;      // patterns qui doivent avoir été vus dans la tentative
	std::vector<TempsDef> Temps;
	bool Autorise(int phase) const;
};

// Danger auxiliaire à point fixe (ex. VAE-11 Œil du Vide) : ne s'active que pendant la récupération finale d'un pattern.
struct AuxiliaireDef {
	std::string Id, Nom;
	std::vector<int> Phases;
	std::vector<Vec2> Points;          // points d'apparition fixes de l'arène
	double Anticipation = 0.6, Actif = 0.25, Cooldown = 6, Longueur = 20, Largeur = 0.6;
	bool BloqueParBornes = true;       // une borne entre l'œil et le joueur coupe la ligne
	bool Autorise(int phase) const;
};

struct BossDef {
	std::string Id, Nom;
	double PvMax = 1000, MinLecture = 0.35, Grace = 1.0, BudgetPression = 3, Respiration = 1.5;
	double RetardOmbre = 0, DistanceIdeale = 3, Vitesse = 3, Rotation = 180;
	double SeuilInterruption = 50, DureeChancelle = 1.2, DureeTransition = 1.5;
	int PhaseOmbre = 99;                     // phase à partir de laquelle l'ombre rejoue
	std::vector<double> Seuils;              // fractions de PV qui déclenchent les phases suivantes (décroissantes)
	std::vector<PatternDef> Patterns;
	std::vector<AuxiliaireDef> Auxiliaires;
	// Garde frontale persistante (Grakhul) : bloque les coups venus de face hors des temps actifs ;
	// au-delà du seuil de coups bloqués, le pattern de contre est joué en priorité.
	struct GardeFrontale {
		bool Active = false; double Angle = 120, Seuil = 4, Decroissance = 0.5;
		std::vector<int> PhasesContre; std::string PatternContre;
	} Garde;
	double RayonBorne = 0.6;
	double HorizonPrediction = 0.6, DistancePredictionMax = 4.0;   // lecture de fuite (Kragh)
	std::vector<Vec2> PointsArene;   // points fixes de l'arène (téléportations, ancres)
	bool Load(const Json& j, std::string* erreur);   // vérifie aussi les règles d'équité
	const PatternDef* Trouver(const std::string& id) const;
};

struct VolumeActif {
	VolumeDef Def;
	std::string Pattern, Source;             // Source : "boss" ou "ombre"
	Vec2 Origine, Direction;
	double Debut = 0, Fin = 0;
	bool ToucheJoueur = false, ToucheBoss = false, PeutToucherBoss = false;
	bool ViseJoueur = false;                 // écho de VAE-10 : orienté vers le joueur au moment où il part
	double Degats = 1.0;                     // multiplicateur du temps qui a ouvert ce volume
	std::string Couleur = "bleu";            // couleur du télégraphe (règle des coups reçus du héros)
};

/** Couleur par défaut d'un volume : zones et lignes esquivables (bleu), arcs et cônes parables (jaune). */
std::string CouleurParDefaut(Forme f);

struct Evenement { double T; std::string Type, Pattern; };

struct VueJoueur { Vec2 Pos; Vec2 Vel; double Rayon = 0.4; bool SeReleve = false; };   // Vel : vitesse observable (m/s)

bool Contient(const VolumeActif& v, const Vec2& p, double rayon);

enum class Etat { Respiration, Anticipation, Actif, Recuperation, Chancelle, Transition, Mort };
const char* NomEtat(Etat e);

class Cerveau {
public:
	Cerveau(const BossDef& def, IRandom& hasard);
	void PlacerArene(Vec2 posBoss, std::vector<Vec2> pointsOmbre, std::vector<Vec2> bornes);
	void PlacerObstacles(std::vector<Vec2> obstacles, double rayon) { Obstacles = std::move(obstacles); RayonObstacle = rayon; }
	void Avancer(double dt, const VueJoueur& joueur);   // découpe en pas fixes de 1/60 s
	void InfligerAuBoss(double degats);
	// Avec la position de l'attaquant : la garde frontale peut bloquer. Renvoie vrai si le coup est bloqué.
	bool InfligerAuBossDepuis(double degats, const Vec2& depuis);
	double CoupsDansGarde() const { return CompteurGarde; }

	// État lisible (debug, rendu, tests)
	Etat EtatCourant() const { return E; }
	const PatternDef* PatternCourant() const { return Courant; }
	const TempsDef* TempsCourant() const { return Courant ? &Courant->Temps[IndexTemps] : nullptr; }
	int Phase() const { return PhaseCourante; }
	double Pv() const { return PvCourants; }
	double Temps() const { return T; }
	double Pression() const { return PressionRestante; }
	Vec2 Position() const { return Pos; }
	Vec2 Direction() const { return Dir; }
	const std::vector<VolumeActif>& Volumes() const { return Actifs; }
	std::vector<Evenement> Journal;

	std::function<void(const VolumeActif&)> SurToucheJoueur;
	std::function<void(const VolumeActif&)> SurToucheBoss;

	static constexpr double Pas = 1.0 / 60.0;

private:
	void PasFixe(const VueJoueur& j);
	void Choisir(const VueJoueur& j);
	void EntrerTemps(size_t i);
	void OuvrirVolumes(const VueJoueur& j);
	void Tourner(const Vec2& cible, double degParS);
	void Noter(const std::string& type, const std::string& pattern = "");

	const BossDef& Def;
	IRandom& Hasard;
	double T = 0, Accu = 0, FinEtat = 0, GraceJusqua = 0, CumulInterruption = 0;
	double PvCourants = 0, PressionRestante = 0;
	int PhaseCourante = 1;
	Etat E = Etat::Respiration;
	Vec2 Pos, Dir{1, 0};
	const PatternDef* Courant = nullptr;
	size_t IndexTemps = 0;
	double DebutActif = 0;
	bool VolumesOuverts = false;
	bool FrappeEnGarde = false;
	double CompteurGarde = 0;
	std::string BrancheChoisie;
	std::vector<Vec2> Obstacles;
	double RayonObstacle = 0.5;
	bool GardeFermee() const;
	void Lancer(const PatternDef* p, const VueJoueur& j);
	Vec2 PosJoueurAuChoix, PosJoueurAnticipation;
	Vec2 Prediction(const VueJoueur& j) const;
	std::vector<std::string> Derniers;       // mémoire des trois derniers patterns
	std::vector<std::string> Vus;
	std::vector<std::pair<std::string, double>> Recharges;
	std::vector<Vec2> PointsOmbre, Bornes;
	std::vector<VolumeActif> Actifs;
	void LancerAuxiliaire(const VueJoueur& j);
	void AnnulerAuxiliaires();
	std::vector<std::pair<std::string, double>> RechargesAux;
	struct AuxPrevu { VolumeActif V; double A; };
	std::vector<AuxPrevu> AuxPrevus;
	struct EchoPrevu { VolumeActif V; double A; };
	std::vector<EchoPrevu> Echos;
};

} // namespace boss
} // namespace velorne
