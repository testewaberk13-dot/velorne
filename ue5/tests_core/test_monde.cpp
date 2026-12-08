// Régions du monde : chargement des 21 régions exportées pour Godot, relief, masques, instances, index.
#include "../Velorne/Source/Velorne/Core/VelorneRegion.h"
#include <cmath>
#include <cstdio>
#include <dirent.h>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, ...) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : "); std::printf(__VA_ARGS__); std::printf("\n"); } } while (0)
static const std::string D = "../../godot/data/regions/";

int main() {
	{ std::vector<unsigned char> b; CHECK(Base64Decode("AQEA", b) && b.size() == 3 && b[0] == 1 && b[2] == 0, "base64"); }
	{ double e[12] = {1, 0, 0, 0, 2, 0, 0, 0, 3, 10, 0.5, 20}; InstanceXf x = GodotToUnreal(e);
	  CHECK(x.Origin.X == 10 && x.Origin.Y == 20 && x.Origin.Z == 0.5, "origine : x, z Godot au sol, y en hauteur");
	  CHECK(x.AxisZ.Z == 2 && x.AxisY.Y == 3 && x.AxisX.X == 1, "échelles échangées y ↔ z"); }
	RegionIndex idx; int n = 0; size_t inst = 0;
	DIR* dir = opendir(D.c_str()); struct dirent* de;
	std::vector<std::string> ids;
	while ((de = readdir(dir))) { std::string s = de->d_name; if (s[0] != '.' && s.find('.') == std::string::npos) ids.push_back(s); }
	closedir(dir);
	for (const auto& id : ids) {
		Json j; std::string err;
		if (!Json::ParseFile(D + id + "/region.json", j, &err)) { CHECK(false, "%s : %s", id.c_str(), err.c_str()); continue; }
		RegionData r; CHECK(r.Load(j, &err), "%s : chargement", id.c_str());
		++n; idx.Add(r);
		if (r.Procedural) continue;
		CHECK((int)r.H.size() == r.Nx * r.Nz && r.Nx > 10, "%s : relief %dx%d", id.c_str(), r.Nx, r.Nz);
		CHECK(r.Blocked.size() == r.H.size() && r.Water.size() == r.H.size() && r.Reach.size() == r.H.size(), "%s : masques à la taille de la grille", id.c_str());
		long reach = 0; for (unsigned char c : r.Reach) reach += c;
		CHECK(reach == j.Get("reach_count").ToInt(), "%s : %ld cases atteignables (attendu %lld)", id.c_str(), reach, j.Get("reach_count").ToInt());
		Json ij; CHECK(Json::ParseFile(D + id + "/instances.json", ij), "%s : instances lisibles", id.c_str());
		r.LoadInstances(ij);
		CHECK((long long)r.InstanceCount() == j.Get("instances").ToInt(), "%s : %zu instances (attendu %lld)", id.c_str(), r.InstanceCount(), j.Get("instances").ToInt());
		inst += r.InstanceCount();
		// relief : interpolation bilinéaire, égal à la grille sur un nœud
		const int i = r.Nx / 2, k = r.Nz / 2;
		CHECK(std::fabs(r.Height(r.X0 + i * r.Step, r.Z0 + k * r.Step) - r.H[k * r.Nx + i]) < 1e-4, "%s : hauteur sur un nœud", id.c_str());
		double ox, oy; CHECK(r.NearestReachable((r.RectX0 + r.RectX1) / 2, (r.RectY0 + r.RectY1) / 2, 40, ox, oy), "%s : une case atteignable près du centre", id.c_str());
		CHECK(!r.WallRuns().empty() || reach > 0, "%s : murs", id.c_str());
		CHECK(r.Travel.Present ? !r.Travel.Id.empty() : true, "%s : point de voyage", id.c_str());
	}
	CHECK(n == 21, "21 régions (%d)", n);
	std::printf("instances : %zu\n", inst);
	CHECK(inst > 30000, "instances chargées");
	const RegionRect* c = idx.At(40, 173); CHECK(c && c->Id == "cote", "le port de la Côte des Épaves est dans la région cote");
	CHECK(!idx.Wanted(40, 173, 10).empty(), "régions voulues autour du héros");
	std::printf("test_monde : %d vérifications réussies, %d échecs\n", ok, ko);
	return ko ? 1 : 0;
}
