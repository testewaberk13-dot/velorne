// Océan (OceanSystem et OceanSurface de Godot, P11-O), indépendant d'Unreal : houle, bateau, sites de plongée,
// air et pression, zones sûres marines, événements en mer, sauvegarde. Mètres du monde du jeu (x, z au sol, y en haut).
#pragma once
#include <functional>
#include <map>
#include <string>
#include <vector>
#include "VelorneJson.h"

namespace velorne {

struct OceanSite { std::string Id, Region, Zone, Name, Danger, Reward, Hint, Alpha; double EntryX = 0, EntryZ = 0, Depth = 0; };
const std::vector<OceanSite>& OceanSites();
const OceanSite* FindOceanSite(const std::string& Id);

struct OceanSurface {
	static constexpr double BaseY = -0.35;
	double Wind = 0.5; bool Storm = false;
	double Amplitude() const { return (0.6 + Wind * 1.4) * (Storm ? 2.2 : 1.0); }
	double Height(double X, double Z, double T) const;
};

class Ocean {
public:
	static constexpr double AirBase = 45.0, LampDepth = 30.0, PressureDepth = 40.0, SafeR = 14.0;
	OceanSurface Surf;
	double T = 0;
	// bateau
	bool OnBoat = false, HasBoat = false; double BoatX = 0, BoatZ = 0, BoatVx = 0, BoatVz = 0, Heading = 0, BoatHp = 100;
	// plongée
	std::string Site; double Air = AirBase, AirMax = AirBase, Depth = 0, NoAir = 0; bool AssistBreath = false;
	std::map<std::string, bool> Found;
	std::map<std::string, double> EntryX, EntryZ;   // entrée posée sur l'eau la plus proche (CHOIX 81)
	double EventsT = 120.0;

	static bool MarineSafe(double X, double Z);
	double SiteEntryX(const std::string& Id) const;
	double SiteEntryZ(const std::string& Id) const;
	std::string NearestSite(double X, double Z, double R) const;
	/** Poches d'air du site, relatives au fond (x, y, z) : tous les 50 m le long du chemin principal, une sur l'alternatif. */
	static std::vector<std::vector<double>> Pockets(const OceanSite& S);
	/** Récompense au bout du chemin principal (100 m), relative au fond. */
	static double RewardZ() { return 100.0; }

	struct Out { double Damage = 0; bool ForcedSurface = false; std::vector<std::string> Messages; };
	void SpawnBoat(double X, double Z) { HasBoat = true; BoatX = X; BoatZ = Z; BoatVx = BoatVz = 0; }
	/** Pilotage : poussée, gouvernail, inertie, vitesse limitée par le vent ; Reef(x, z) vrai sur un récif. */
	Out BoatStep(double Dt, double Thrust, double Rudder, const std::function<bool(double, double)>& Reef);
	double BoatY() const { return Surf.Height(BoatX, BoatZ, T); }
	bool Dive(const std::string& Id);
	void Surface() { Site.clear(); Depth = 0; Air = AirMax; NoAir = 0; }
	/** Sous l'eau : profondeur donnée, air (plus vite en effort), pression sans scaphandre, remontée forcée sans air. */
	Out UnderwaterStep(double Dt, double DepthNow, bool Effort, bool InPocket, bool Scaphandre);
	bool UseAirItem(int& Charges);
	bool NeedsLamp(bool HasLamp) const { return Depth > LampDepth && !HasLamp; }
	/** Événement en mer (bateau, hors zone sûre) : « tempete », « monstre », « abordage » (de nuit) ou vide. */
	std::string MarineEvent(double Dt, bool Night, unsigned& Seed, std::vector<std::string>& Messages);
	/** Récompense du site (une fois) : identifiant de l'objet, ou vide. */
	std::string TakeReward(const std::string& Id);
	Json ToJson() const;
	void FromJson(const Json& J);
};

} // namespace velorne
