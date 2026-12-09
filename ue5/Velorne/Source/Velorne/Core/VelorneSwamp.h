// Marécages (SwampSystem de Godot, P11-M), indépendants d'Unreal : marée, types de terrain, boue (enlisement), eau peu
// profonde (sangsues), tourbière (gaz). Pas migrés pour l'instant : barque, île engloutie, passerelle, feux-follets.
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

private:
	const RegionData* D = nullptr;
	std::vector<float> Dist, DryDist;
	void Bfs(std::vector<float>& D2, std::vector<int>& Q, bool IntoWater);
};

} // namespace velorne
