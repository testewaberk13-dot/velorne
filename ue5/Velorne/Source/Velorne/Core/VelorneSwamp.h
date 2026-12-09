// Marécages (SwampSystem de Godot, P11-M), indépendants d'Unreal : marée, types de terrain, boue (enlisement), eau peu
// profonde (sangsues), tourbière (gaz), barque entre deux pontons, île engloutie (marée basse, la nuit), passerelle à planche
// pourrie, feux-follets (nuit, au-dessus des tourbières).
#pragma once
#include <map>
#include <string>
#include <vector>
#include "VelorneRegion.h"

namespace velorne {

class SwampModel {
public:
	static constexpr double CycleS = 480.0, Low = 0.35, High = 0.65, PeatR = 4.0;
	/** Nappes de tourbière (m, repère du monde). */
	static const std::vector<std::pair<double, double>>& Peat();
	/** Boutique de Gobo le passeur : objet → prix. */
	static const std::vector<std::pair<std::string, int>>& Shop();

	double T = 0, Level = 0.5, StillT = 0, Sink = 0, LeechT = 0, Gas = 0;
	std::string Kind = "berge";
	bool MudOpen = false;

	/** Prépare les distances à l'eau et à la terre ferme (BFS limité à 4 m) depuis la grille de la région. */
	void Setup(const RegionData& R);
	bool Ready() const { return D != nullptr; }
	std::string TerrainAt(double X, double Z) const;
	bool IsNight(double Hour) const { return Hour >= 20.0 || Hour < 6.0; }

	struct In { double X = 0, Z = 0, Dt = 0, Hour = 9; bool Moving = false, Bottes = false, Sels = false, Perche = false; };
	struct Out { double Speed = 1.0, Damage = 0.0; std::vector<std::string> Messages; };
	Out Step(const In& I);
	/** Perche : se dégage de la boue. */
	bool UsePole() { if (Kind == "boue" && Sink > 0.2) { Sink = 0; StillT = 0; return true; } return false; }

	// lieux calculés par Setup (m)
	struct Dock { double LandX = 0, LandZ = 0, WaterX = 0, WaterZ = 0; };
	std::vector<Dock> Docks;
	bool HasIsland = false; double IslandX = 0, IslandZ = 0;
	bool HasPlank = false; double PlankX = 0, PlankZ = 0; bool PlankRepaired = false, PlankBroken = false;
	/** Île engloutie : émergée à marée basse, la nuit. */
	bool IslandOpen(double Hour) const { return Level < Low && IsNight(Hour); }
	/** Racines de vase : quelques cases de boue (bord des chenaux), hors zone sûre. */
	std::vector<std::pair<double, double>> RootSpots(int N) const;
	/** Barque : vrai si le point est sur l'eau de la région. */
	bool IsWater(double X, double Z) const { return D && D->IsWater(X, Z); }
	/** Passerelle : une planche pourrie cède sous le héros (retour au dernier point sûr). Vrai au moment où elle cède. */
	bool StepOnPlank(double X, double Z);
	bool RepairPlank() { if (!HasPlank || PlankRepaired) return false; PlankRepaired = true; PlankBroken = false; return true; }

private:
	const RegionData* D = nullptr;
	std::vector<float> Dist, DryDist;
	void Bfs(std::vector<float>& D2, std::vector<int>& Q, bool IntoWater);
};

} // namespace velorne
