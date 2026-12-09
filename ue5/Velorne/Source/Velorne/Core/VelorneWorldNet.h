// Géographie du monde (RegionManager, RoadNetwork et NamedRoutes de Godot), indépendante d'Unreal : régions de jeu3d,
// passages, relais de voyage, réseau des chemins (plus court chemin), routes nommées. Mètres du monde du jeu.
#pragma once
#include <cmath>
#include <map>
#include <string>
#include <vector>
#include "VelorneJson.h"

namespace velorne {

struct P2 { double X = 0, Y = 0; };
inline double Dist(const P2& a, const P2& b) { const double dx = a.X - b.X, dy = a.Y - b.Y; return std::sqrt(dx * dx + dy * dy); }

struct GeoRegion { std::string Id, Name; double X0 = 0, Y0 = 0, X1 = 0, Y1 = 0; bool Has(const P2& p) const { return p.X >= X0 && p.X < X1 && p.Y >= Y0 && p.Y < Y1; } };
struct GeoPassage { std::string A, B, Axis; double At = 0, From = 0, To = 0; bool Gate = false; };
struct GeoTravel { std::string Id, Name; double X = 0, Y = 0; };

class WorldGeo {
public:
	std::vector<GeoRegion> Regions;
	std::vector<GeoPassage> Passages;
	std::vector<GeoTravel> Travel;
	double MapW = 0, MapH = 0;
	/** Charge regions.json (zones des 21 régions, passages, relais de voyage). */
	bool Load(const Json& J);
	std::string RegionAt(const P2& p) const;
	const GeoRegion* Find(const std::string& Id) const;
	/** Plus court chemin entre deux régions par les passages (portes fermées exclues sauf GateOpen). Vide si aucun. */
	std::vector<std::string> Route(const std::string& From, const std::string& To, bool GateOpen = false) const;
	/** Point d'étape d'une région : son relais de voyage, sinon le centre. */
	P2 StopPoint(const std::string& Region) const;
};

class RoadNet {
public:
	static constexpr double Step = 3.0, Join = 2.5, EndJoin = 14.0;
	struct Road { std::string Id; double W = 1; std::vector<P2> Pts; };
	std::vector<Road> Roads;
	std::vector<P2> Pts;
	std::vector<int> RoadOf;
	/** Charge roads.json puis relie les passages entre régions. */
	bool Load(const Json& J, const WorldGeo* Geo = nullptr);
	int NearestId(const P2& p) const;
	bool Connected(const P2& a, const P2& b) const;
	/** Itinéraire par la route : départ, points de route, arrivée. Sans chemin : départ et arrivée seuls. */
	std::vector<P2> Route(const P2& a, const P2& b) const;
	static double Length(const std::vector<P2>& Path);
	double DistanceToRoad(const P2& p) const;
private:
	std::vector<std::vector<int>> Adj;
	void Link(int i, int j);
	std::vector<int> Path(int s, int t) const;
};

struct NamedLeg { std::string From, To; std::vector<P2> Path; bool Road = false; };
struct NamedRoute { std::string Id, Name; std::vector<std::string> Stops, Regions; std::vector<NamedLeg> Legs; double Length = 0, Offroad = 0; };

class NamedRoutes {
public:
	std::vector<NamedRoute> Built;
	void Build(const WorldGeo& Geo, const RoadNet& Net);
	/** Identifiants des routes nommées qui passent à moins de D mètres du point (tronçons de route réelle). */
	std::vector<std::string> RoutesAt(const P2& p, double D = 4.0) const;
};

} // namespace velorne
