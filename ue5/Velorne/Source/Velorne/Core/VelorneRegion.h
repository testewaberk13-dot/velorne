// Régions du monde, indépendantes d'Unreal : relief, masques (bloqué, eau, atteignable), points d'apparition, PNJ, coffres,
// voyage, et placements des objets (instances). Référence : godot/scripts/monde/region_node.gd, region_manager.gd.
// Repère : x Godot = x, z Godot = y (plan du sol, mètres), y Godot = hauteur.
#pragma once
#include <string>
#include <vector>
#include "VelorneCombat.h"
#include "VelorneJson.h"

namespace velorne {

// Vec3 : défini dans VelorneCombat.h (combat aérien)

struct RegionSpawn { std::string Kind; double X = 0, Y = 0, R = 0; int N = 1; bool Boss = false; };
struct RegionNpc { std::string Name, Look, Role, Saga, Dragon; double X = 0, Y = 0, Taille = 1; };
struct RegionChest { double X = 0, Y = 0; std::vector<std::string> Items; };
struct RegionTravel { std::string Id, Name; double X = 0, Y = 0; bool Present = false; };

/** Une instance d'objet, déjà dans le repère Unreal : axes (avec l'échelle) et origine en mètres (X, Y au sol, Z hauteur). */
struct InstanceXf { Vec3 AxisX, AxisY, AxisZ, Origin; float R = 1, G = 1, B = 1; bool HasColor = false; };
struct InstanceGroup { std::string Mesh; std::vector<InstanceXf> Items; };

bool Base64Decode(const std::string& in, std::vector<unsigned char>& out);
/** Transformation Godot (base en colonnes x, y, z puis origine : 12 nombres) → repère Unreal (échange y ↔ z). */
InstanceXf GodotToUnreal(const double e[12]);

class RegionData {
public:
	std::string Id, Name, Music, WaterKind;
	double RectX0 = 0, RectY0 = 0, RectX1 = 0, RectY1 = 0, Dark = 0;
	double X0 = 0, Z0 = 0, Step = 0.5; int Nx = 0, Nz = 0;
	bool Procedural = false;
	std::vector<float> H;
	std::vector<unsigned char> Blocked, Water, Reach;
	std::vector<RegionSpawn> Spawns; std::vector<RegionNpc> Npcs; std::vector<RegionChest> Chests; RegionTravel Travel;
	std::vector<InstanceGroup> Groups;
	Json Extra;   // champs propres aux régions procédurales (Monde des Dragons : sol, décors)

	bool Load(const Json& region, std::string* err = nullptr);
	bool LoadInstances(const Json& instances);
	int Cell(double x, double y) const;
	bool Covers(double x, double y) const { return x >= RectX0 && x <= RectX1 && y >= RectY0 && y <= RectY1; }
	double Height(double x, double y) const;
	bool IsBlocked(double x, double y) const { const int c = Cell(x, y); return c < 0 || (c < (int)Blocked.size() && Blocked[c] == 1); }
	bool IsWater(double x, double y) const { const int c = Cell(x, y); return c >= 0 && c < (int)Water.size() && Water[c] == 1; }
	bool IsReachable(double x, double y) const { const int c = Cell(x, y); return c >= 0 && c < (int)Reach.size() && Reach[c] == 1; }
	/** Case atteignable la plus proche (spirale), avec un filtre facultatif ; faux si rien dans le rayon. */
	bool NearestReachable(double x, double y, double maxR, double& ox, double& oy, const std::function<bool(double, double)>& ok = {}) const;
	/** Cases bloquées regroupées par ligne (murs de collision) : x0, x1, y (mètres). */
	struct WallRun { double XA, XB, Y; };
	std::vector<WallRun> WallRuns() const;
	/** Carreaux d'eau de 1 m (un sur deux cases, comme Godot) : centres. */
	std::vector<std::pair<double, double>> WaterTiles() const;
	size_t InstanceCount() const;
};

/** Index des régions (rectangles) pour savoir où est le héros et quoi charger. */
struct RegionRect { std::string Id, Name; double X0, Y0, X1, Y1; };
class RegionIndex {
public:
	std::vector<RegionRect> Regions;
	void Add(const RegionData& r) { Regions.push_back({r.Id, r.Name, r.RectX0, r.RectY0, r.RectX1, r.RectY1}); }
	const RegionRect* At(double x, double y) const;
	/** Régions à garder chargées : celle du héros et celles à moins de « marge » mètres de lui. */
	std::vector<std::string> Wanted(double x, double y, double margin) const;
};

} // namespace velorne
