#include "VelorneRegion.h"
#include <algorithm>
#include <cmath>

namespace velorne {

bool Base64Decode(const std::string& in, std::vector<unsigned char>& out) {
	static int T[256]; static bool init = false;
	if (!init) { for (int& t : T) t = -1; const char* a = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"; for (int i = 0; i < 64; ++i) T[(unsigned char)a[i]] = i; init = true; }
	out.clear(); out.reserve(in.size() * 3 / 4);
	int val = 0, bits = -8;
	for (unsigned char c : in) {
		if (c == '=') break;
		if (T[c] < 0) { if (c == '\n' || c == '\r' || c == ' ') continue; return false; }
		val = (val << 6) | T[c]; bits += 6;
		if (bits >= 0) { out.push_back(static_cast<unsigned char>((val >> bits) & 0xFF)); bits -= 8; }
	}
	return true;
}

InstanceXf GodotToUnreal(const double e[12]) {
	// colonnes Godot : bx = (e0,e1,e2), by = (e3,e4,e5), bz = (e6,e7,e8), origine (e9,e10,e11) ; S échange y et z.
	InstanceXf o;
	o.AxisX = Vec3{e[0], e[2], e[1]};    // S·bx
	o.AxisY = Vec3{e[6], e[8], e[7]};    // S·bz
	o.AxisZ = Vec3{e[3], e[5], e[4]};    // S·by
	o.Origin = Vec3{e[9], e[11], e[10]};
	return o;
}

bool RegionData::Load(const Json& r, std::string* err) {
	if (!r.IsObject()) { if (err) *err = "région illisible"; return false; }
	Id = r.Get("id").Str(); Name = r.Get("name").Str(); Music = r.Get("music").Str(); WaterKind = r.Get("water_kind").Str();
	Dark = r.Get("dark").ToFloat(); Procedural = r.Get("procedural").Truthy();
	const Json& rc = r.Get("rect");
	if (rc.Size() == 4) { RectX0 = rc[0].ToFloat(); RectY0 = rc[1].ToFloat(); RectX1 = rc[2].ToFloat(); RectY1 = rc[3].ToFloat(); }
	X0 = r.Get("x0").ToFloat(); Z0 = r.Get("z0").ToFloat(); Step = r.GetOr("step", 0.5).ToFloat();
	Nx = static_cast<int>(r.Get("nx").ToInt()); Nz = static_cast<int>(r.Get("nz").ToInt());
	H.assign(static_cast<size_t>(Nx) * Nz, 0.f);
	const Json& hs = r.Get("heights");
	for (int j = 0; j < Nz && j < (int)hs.Size(); ++j) { const Json& row = hs[j]; for (int i = 0; i < Nx && i < (int)row.Size(); ++i) H[j * Nx + i] = static_cast<float>(row[i].ToFloat()); }
	if (r.Has("blocked_b64")) Base64Decode(r.Get("blocked_b64").Str(), Blocked);
	if (r.Has("water_b64")) Base64Decode(r.Get("water_b64").Str(), Water);
	if (r.Has("reach_b64")) Base64Decode(r.Get("reach_b64").Str(), Reach);
	for (const Json& s : r.Get("spawns").Items())
		Spawns.push_back({s.Get("kind").Str(), s.Get("x").ToFloat(), s.Get("y").ToFloat(), s.Get("r").ToFloat(), static_cast<int>(s.GetOr("n", 1).ToInt()), s.Get("boss").Truthy()});
	for (const Json& n : r.Get("npcs").Items()) {
		RegionNpc p; p.Name = n.Get("name").Str(); p.Look = n.Get("look").Str(); p.Role = n.Get("role").Str(); p.Saga = n.Get("saga").Str();
		p.Dragon = n.Has("dragon") ? n.Get("dragon").Str() : ""; p.Taille = n.GetOr("taille", 1.0).ToFloat(); p.X = n.Get("x").ToFloat(); p.Y = n.Get("y").ToFloat();
		Npcs.push_back(p);
	}
	for (const Json& c : r.Get("chests").Items()) {
		RegionChest ch; ch.X = c.Get("x").ToFloat(); ch.Y = c.Get("y").ToFloat();
		for (const Json& it : c.Get("items").Items()) ch.Items.push_back(it.Str());
		Chests.push_back(ch);
	}
	const Json& t = r.Get("travel");
	if (t.IsObject()) { Travel.Present = true; Travel.Id = t.Get("id").Str(); Travel.Name = t.Get("n").Str(); Travel.X = t.Get("x").ToFloat(); Travel.Y = t.Get("y").ToFloat(); }
	Extra = Json::MakeObject();
	for (const char* k : {"sol_couleur", "mousse_couleur", "decor", "zones", "murs", "village"}) if (r.Has(k)) Extra.Set(k, r.Get(k));
	return true;
}

bool RegionData::LoadInstances(const Json& j) {
	Groups.clear();
	const Json& list = j.Get("instances");
	for (const Json& it : list.Items()) {
		const std::string mesh = it.Get("mesh").Str();
		auto g = std::find_if(Groups.begin(), Groups.end(), [&](const InstanceGroup& x) { return x.Mesh == mesh; });
		if (g == Groups.end()) { Groups.push_back({mesh, {}}); g = Groups.end() - 1; }
		const Json& xs = it.Get("xf"); const Json& cs = it.Get("colors");
		for (size_t k = 0; k < xs.Size(); ++k) {
			const Json& e = xs[k];
			if (e.Size() < 12) continue;
			double v[12]; for (int q = 0; q < 12; ++q) v[q] = e[q].ToFloat();
			InstanceXf x = GodotToUnreal(v);
			if (cs.IsArray() && k < cs.Size() && cs[k].Size() >= 3) { x.HasColor = true; x.R = (float)cs[k][0].ToFloat(); x.G = (float)cs[k][1].ToFloat(); x.B = (float)cs[k][2].ToFloat(); }
			g->Items.push_back(x);
		}
	}
	return true;
}

size_t RegionData::InstanceCount() const { size_t n = 0; for (const auto& g : Groups) n += g.Items.size(); return n; }

int RegionData::Cell(double x, double y) const {
	const int i = static_cast<int>(std::lround((x - X0) / Step)), j = static_cast<int>(std::lround((y - Z0) / Step));
	if (i < 0 || j < 0 || i >= Nx || j >= Nz) return -1;
	return j * Nx + i;
}

double RegionData::Height(double x, double y) const {
	if (Nx < 2 || Nz < 2) return 0.0;
	const double fx = std::clamp((x - X0) / Step, 0.0, Nx - 1.001), fz = std::clamp((y - Z0) / Step, 0.0, Nz - 1.001);
	const int i = static_cast<int>(fx), j = static_cast<int>(fz); const double tx = fx - i, tz = fz - j;
	auto L = [](double a, double b, double t) { return a + (b - a) * t; };
	return L(L(H[j * Nx + i], H[j * Nx + i + 1], tx), L(H[(j + 1) * Nx + i], H[(j + 1) * Nx + i + 1], tx), tz);
}

bool RegionData::NearestReachable(double x, double y, double maxR, double& ox, double& oy, const std::function<bool(double, double)>& ok) const {
	for (double r = 0.0; r <= maxR; r += Step) {
		const int n = std::max(1, static_cast<int>(r * 6.0));
		for (int k = 0; k < n; ++k) {
			const double a = 6.283185307179586 * k / n, px = x + std::cos(a) * r, py = y + std::sin(a) * r;
			if (IsReachable(px, py) && Covers(px, py) && (!ok || ok(px, py))) { ox = px; oy = py; return true; }
		}
	}
	return false;
}

std::vector<RegionData::WallRun> RegionData::WallRuns() const {
	std::vector<WallRun> out;
	for (int j = 0; j < Nz; ++j) {
		const double y = Z0 + j * Step;
		if (y < RectY0 || y > RectY1) continue;
		int i = 0;
		while (i < Nx) {
			const double x = X0 + i * Step;
			if (j * Nx + i < (int)Blocked.size() && Blocked[j * Nx + i] == 1 && x >= RectX0 && x <= RectX1) {
				const int i0 = i;
				while (i < Nx && Blocked[j * Nx + i] == 1 && X0 + i * Step <= RectX1) ++i;
				out.push_back({X0 + i0 * Step - Step * 0.5, X0 + i * Step - Step * 0.5, y});
			} else ++i;
		}
	}
	return out;
}

std::vector<std::pair<double, double>> RegionData::WaterTiles() const {
	std::vector<std::pair<double, double>> out;
	for (int j = 0; j < Nz - 1; j += 2) for (int i = 0; i < Nx - 1; i += 2)
		if (j * Nx + i < (int)Water.size() && Water[j * Nx + i] == 1) out.push_back({X0 + i * Step, Z0 + j * Step});
	return out;
}

const RegionRect* RegionIndex::At(double x, double y) const {
	for (const auto& r : Regions) if (x >= r.X0 && x <= r.X1 && y >= r.Y0 && y <= r.Y1) return &r;
	return nullptr;
}

std::vector<std::string> RegionIndex::Wanted(double x, double y, double margin) const {
	std::vector<std::string> out;
	for (const auto& r : Regions)
		if (x >= r.X0 - margin && x <= r.X1 + margin && y >= r.Y0 - margin && y <= r.Y1 + margin) out.push_back(r.Id);
	return out;
}

} // namespace velorne
