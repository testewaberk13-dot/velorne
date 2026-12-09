// Géographie : régions, plus court chemin des routes, routes nommées (données réelles du jeu).
#include "../Velorne/Source/Velorne/Core/VelorneWorldNet.h"
#include <cstdio>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s\n", m); } } while (0)
int main() {
	Json G, R; std::string e;
	if (!Json::ParseFile("../Velorne/Content/Data/monde/regions.json", G, &e) || !Json::ParseFile("../Velorne/Content/Data/monde/roads.json", R, &e)) { std::printf("données introuvables : %s\n", e.c_str()); return 1; }
	WorldGeo Geo; CHECK(Geo.Load(G), "regions.json chargé"); CHECK(Geo.Regions.size() == 21 && Geo.Passages.size() == 28 && Geo.Travel.size() == 21, "21 régions, 28 passages, 21 relais");
	CHECK(Geo.RegionAt({150, 30}) == "desert" && Geo.RegionAt({240, 40}) == "neige", "région d'un point");
	auto r = Geo.Route("desert", "neige"); CHECK(r.size() == 2 && r.front() == "desert" && r.back() == "neige", "desert -> neige direct");
	CHECK(Geo.Route("cote", "plaines").size() >= 2, "route de région cote -> plaines");
	RoadNet Net; CHECK(Net.Load(R, &Geo) && Net.Roads.size() == 39 && Net.Pts.size() > 500, "39 chemins chargés");
	P2 a = Geo.StopPoint("plaines"), b = Geo.StopPoint("oasis");
	auto path = Net.Route(a, b); CHECK(path.size() >= 2 && path.front().X == a.X && path.back().X == b.X, "itinéraire départ et arrivée");
	CHECK(RoadNet::Length(path) >= Dist(a, b) - 1e-6, "chemin jamais plus court que la ligne droite");
	CHECK(Net.DistanceToRoad({48, 12}) < 1.0, "point du premier chemin sur la route");
	NamedRoutes NR; NR.Build(Geo, Net); CHECK(NR.Built.size() == 5, "5 routes nommées");
	for (auto& n : NR.Built) { std::printf("  %s : %zu tronçons, %.0f m, hors route %.0f m, régions %zu\n", n.Id.c_str(), n.Legs.size(), n.Length, n.Offroad, n.Regions.size()); CHECK(!n.Legs.empty() && n.Length > 0, "route non vide"); }
	{ const NamedRoute& g = NR.Built[0]; auto has = [&](const char* x) { for (auto& q : g.Regions) if (q == x) return true; return false; };
	  CHECK(has("forest") && has("cote") && has("plaines"), "Royale : Côte des Épaves, Brumeval, Plaines d'Or (équivalence Godot)"); CHECK(g.Offroad == 0.0, "Royale : entièrement sur les chemins (équivalence Godot)");
	  for (auto& b : NR.Built) { CHECK(b.Regions.front() == b.Stops.front() && b.Regions.back() == b.Stops.back(), "régions : départ et arrivée = étapes"); for (size_t i = 0; i + 1 < b.Regions.size(); ++i) CHECK(b.Regions[i] != b.Regions[i + 1], "pas deux fois la même région d'affilée"); }
	  auto at = NR.RoutesAt({48, 80}); bool f = false; for (auto& x : at) f |= x == "grande_route_royale"; CHECK(f, "(48,80) sur la Grande Route Royale (équivalence Godot)");
	  CHECK(NR.RoutesAt({20, 20}).empty(), "cimetière (20,20) : aucune route nommée (équivalence Godot)");
	  CHECK(Net.Connected({48, 66}, {40, 173}), "Brumeval -> Port-Épave par le marais (équivalence Godot)"); }
	int hits = 0; for (auto& n : NR.Built) for (auto& l : n.Legs) if (l.Road && l.Path.size() > 4) { auto at = NR.RoutesAt(l.Path[l.Path.size() / 2]); bool f = false; for (auto& x : at) f |= x == n.Id; hits += f; }
	CHECK(hits > 0, "un point d'une route nommée en fait partie"); CHECK(NR.RoutesAt({-500, -500}).empty(), "loin de tout : aucune route");
	std::printf("routes nommées : %d ok, %d échec\n", ok, ko); return ko ? 1 : 0; }
