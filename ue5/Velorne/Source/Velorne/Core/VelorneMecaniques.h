// Mécaniques de zone validées le 12/12/2026 (froid, chaleur, courants, marées, montures, mirages, alternance Lumière/Ombre),
// indépendantes d'Unreal. Tout est déterministe depuis l'heure de jeu (serveur) et lu dans fiches/mecaniques.json :
// aucune simulation, des volumes statiques, un calcul par pas (voir narratif/refonte/00_CONVENTIONS_ET_INCOHERENCES.md).
#pragma once
#include "VelorneJson.h"
#include <string>
#include <vector>

namespace velorne {

struct MecZone { std::string Id, Type; double X0 = 0, Y0 = 0, X1 = 0, Y1 = 0, Valeur = 0, Px = 0, Py = 0, R = 0; bool Contient(double x, double y) const { return x >= X0 && x < X1 && y >= Y0 && y < Y1; } };
struct MecAbri { double X = 0, Y = 0, R = 0; };

/** Effets cumulés sur le héros à un point et un instant donnés. */
struct MecEffets {
	double EnduranceDrainPs = 0;   // froid : endurance perdue par seconde (en plus de la récupération normale annulée)
	double PvPertePs = 0;          // chaleur : fraction des PV max perdue par seconde (appliquée par pas de 0,5 s)
	double PousseX = 0, PousseY = 0; // courants : vitesse de poussée (m/s)
	double VitesseMult = 1;        // montures (si montée), eau, etc.
	double DegatsSubis = 1, DegatsInfliges = 1, RegenPvPs = 0; // alternance Lumière/Ombre
	bool Lumiere = true;           // phase d'alternance courante (si la région en a une)
	bool Froid = false, Chaleur = false, Courant = false, Abrite = false;
	double Maree = 0.5;            // 0 (basse) .. 1 (haute)
};

class Mecaniques {
public:
	bool Load(const Json& data);
	bool LoadFile(const std::string& path);
	/** Alternance : vrai en phase Lumière. Période et part de lumière lues dans les données. */
	bool Lumiere(double t) const;
	/** Hauteur de marée normalisée 0..1 (sinusoïde de période Maree.periode). */
	double Maree(double t) const;
	bool MareeBasse(double t) const { return Maree(t) < SeuilBasse; }
	/** Mirages : décor trompeur actif aux heures indiquées ; réel quand le héros est à moins de RevelationDist. */
	bool MirageActif(double heureJeu) const { return heureJeu >= MirageDe && heureJeu < MirageA; }
	bool MirageReel(double dist) const { return dist <= RevelationDist; }
	/** Effets au point (x, y) à l'instant t ; monte = héros à dos de monture. */
	MecEffets Evaluer(double x, double y, double t, bool monte = false, const std::string& region = "") const;
	/** Une monture est utilisable ici (pas en intérieur, ni en marais, ni en zone froide profonde) : */
	bool MontureAutorisee(double x, double y) const;

	std::vector<MecZone> Zones; std::vector<MecAbri> Abris;
	double AltPeriode = 480, AltLumiere = 0.5, MareePeriode = 720, SeuilBasse = 0.25, MirageDe = 11, MirageA = 16, RevelationDist = 4, MontureMult = 1.6;
	std::vector<std::string> AltRegions;
	struct Phase { double SubisMult = 1, InfligesMult = 1, RegenPv = 0; } PLumiere, POmbre;
};

} // namespace velorne
