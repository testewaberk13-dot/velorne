#include "VelorneWorldNet.h"
#include <algorithm>
#include <cmath>
#include <functional>
#include <limits>
#include <queue>

namespace velorne {

static double SegDist(const P2& p, const P2& a, const P2& b)
{
	const double dx = b.X - a.X, dy = b.Y - a.Y, L = dx * dx + dy * dy;
	double t = L > 0 ? ((p.X - a.X) * dx + (p.Y - a.Y) * dy) / L : 0.0;
	t = std::clamp(t, 0.0, 1.0);
	return Dist(p, P2{a.X + dx * t, a.Y + dy * t});
}

bool WorldGeo::Load(const Json& J)
{
	Regions.clear(); Passages.clear(); Travel.clear();
	if (!J.Has("zones") || !J.Has("passages")) return false;
	MapW = J.Get("map").Get("w").ToFloat(); MapH = J.Get("map").Get("h").ToFloat();
	std::vector<std::string> Ids; for (const Json& R : J.Get("regions").Items()) Ids.push_back(R.Str());
	for (const Json& Z : J.Get("zones").Items())
	{
		const std::string Id = Z.Get("id").Str();
		if (std::find(Ids.begin(), Ids.end(), Id) == Ids.end() || Find(Id)) continue;
		Regions.push_back({Id, Z.Get("name").Str(), Z.Get("x0").ToFloat(), Z.Get("y0").ToFloat(), Z.Get("x1").ToFloat(), Z.Get("y1").ToFloat()});
	}
	for (const Json& P : J.Get("passages").Items())
		Passages.push_back({P.Get("a").Str(), P.Get("b").Str(), P.Get("axis").Str(), P.Get("at").ToFloat(), P.Get("from").ToFloat(), P.Get("to").ToFloat(), P.Get("gate").Truthy()});
	for (const Json& T : J.Get("travel").Items()) Travel.push_back({T.Get("id").Str(), T.Get("name").Str(), T.Get("x").ToFloat(), T.Get("y").ToFloat()});
	return !Regions.empty();
}

std::string WorldGeo::RegionAt(const P2& p) const
{
	for (const GeoRegion& R : Regions) if (R.Has(p)) return R.Id;
	return std::string();
}

const GeoRegion* WorldGeo::Find(const std::string& Id) const
{
	for (const GeoRegion& R : Regions) if (R.Id == Id) return &R;
	return nullptr;
}

std::vector<std::string> WorldGeo::Route(const std::string& From, const std::string& To, bool GateOpen) const
{
	std::map<std::string, std::string> Prev; Prev[From] = std::string();
	std::vector<std::string> Q{From};
	for (size_t qi = 0; qi < Q.size(); ++qi)
	{
		const std::string C = Q[qi]; if (C == To) break;
		for (const GeoPassage& P : Passages)
		{
			if (P.Gate && !GateOpen) continue;
			const std::string* N = P.A == C ? &P.B : (P.B == C ? &P.A : nullptr);
			if (N && !Prev.count(*N)) { Prev[*N] = C; Q.push_back(*N); }
		}
	}
	if (!Prev.count(To)) return {};
	std::vector<std::string> Out{To};
	while (Out.front() != From) Out.insert(Out.begin(), Prev[Out.front()]);
	return Out;
}

P2 WorldGeo::StopPoint(const std::string& Region) const
{
	const GeoRegion* R = Find(Region);
	if (R) for (const GeoTravel& T : Travel) if (R->Has(P2{T.X, T.Y})) return P2{T.X, T.Y};
	return R ? P2{(R->X0 + R->X1) * 0.5, (R->Y0 + R->Y1) * 0.5} : P2{};
}

// ----------------------------------------------------------------------------------------------- RoadNet

void RoadNet::Link(int i, int j)
{
	if (i == j) return;
	if (std::find(Adj[i].begin(), Adj[i].end(), j) == Adj[i].end()) { Adj[i].push_back(j); Adj[j].push_back(i); }
}

bool RoadNet::Load(const Json& J, const WorldGeo* Geo)
{
	Roads.clear(); Pts.clear(); RoadOf.clear(); Adj.clear();
	if (!J.Has("roads")) return false;
	for (const Json& R : J.Get("roads").Items())
	{
		Road Rd; Rd.Id = R.Get("id").Str(); Rd.W = R.Get("w").ToFloat();
		for (const Json& Q : R.Get("pts").Items()) Rd.Pts.push_back({Q[0].ToFloat(), Q[1].ToFloat()});
		Roads.push_back(std::move(Rd));
	}
	for (size_t ri = 0; ri < Roads.size(); ++ri)
	{
		int Prev = -1; const auto& P = Roads[ri].Pts;
		for (size_t k = 0; k + 1 < P.size(); ++k)
		{
			const int N = std::max(1, static_cast<int>(std::ceil(Dist(P[k], P[k + 1]) / Step)));
			for (int s = (k == 0 ? 0 : 1); s <= N; ++s)
			{
				const double t = static_cast<double>(s) / N; const int Id = static_cast<int>(Pts.size());
				Pts.push_back({P[k].X + (P[k + 1].X - P[k].X) * t, P[k].Y + (P[k + 1].Y - P[k].Y) * t});
				RoadOf.push_back(static_cast<int>(ri)); Adj.emplace_back();
				if (Prev >= 0) Link(Prev, Id);
				Prev = Id;
			}
		}
	}
	const int N = static_cast<int>(Pts.size());
	for (int i = 0; i < N; ++i) for (int j = i + 1; j < N; ++j) if (RoadOf[i] != RoadOf[j] && Dist(Pts[i], Pts[j]) <= Join) Link(i, j);
	for (int i = 0; i < N; ++i)
	{   // bouts de route arrêtés au bord d'une place : raccord au point le plus proche de chaque autre route à moins de 14 m
		if (Adj[i].size() != 1) continue;
		std::map<int, std::pair<int, double>> Best;
		for (int j = 0; j < N; ++j)
		{
			const int R = RoadOf[j]; if (R == RoadOf[i]) continue;
			const double d = Dist(Pts[i], Pts[j]);
			if (d <= EndJoin && (!Best.count(R) || d < Best[R].second)) Best[R] = {j, d};
		}
		for (const auto& KV : Best) Link(i, KV.second.first);
	}
	if (Geo)
		for (const GeoPassage& Ps : Geo->Passages)
		{   // raccords aux passages : relie le point de route le plus proche de chaque côté (≤ 26 m du milieu, ≤ 34 m entre eux)
			const P2 Mid = Ps.Axis == "x" ? P2{Ps.At, (Ps.From + Ps.To) * 0.5} : P2{(Ps.From + Ps.To) * 0.5, Ps.At};
			const GeoRegion* Ra = Geo->Find(Ps.A); const GeoRegion* Rb = Geo->Find(Ps.B);
			if (!Ra || !Rb) continue;
			int Ba = -1, Bb = -1; double Da = 26.0, Db = 26.0;
			for (int i = 0; i < N; ++i)
			{
				const double d = Dist(Pts[i], Mid);
				if (d < Da && Ra->Has(Pts[i])) { Da = d; Ba = i; }
				if (d < Db && Rb->Has(Pts[i])) { Db = d; Bb = i; }
			}
			if (Ba < 0 || Bb < 0 || Dist(Pts[Ba], Pts[Bb]) > 34.0) continue;
			if (Path(Ba, Bb).empty()) Link(Ba, Bb);
		}
	return !Pts.empty();
}

int RoadNet::NearestId(const P2& p) const
{
	int Best = -1; double Bd = std::numeric_limits<double>::max();
	for (size_t i = 0; i < Pts.size(); ++i) { const double d = Dist(p, Pts[i]); if (d < Bd) { Bd = d; Best = static_cast<int>(i); } }
	return Best;
}

std::vector<int> RoadNet::Path(int s, int t) const
{
	if (s < 0 || t < 0) return {};
	if (s == t) return {s};
	std::vector<double> D(Pts.size(), std::numeric_limits<double>::max()); std::vector<int> Prev(Pts.size(), -1);
	using Item = std::pair<double, int>;
	std::priority_queue<Item, std::vector<Item>, std::greater<Item>> Q;
	D[s] = 0; Q.push({0.0, s});
	while (!Q.empty())
	{
		const Item It = Q.top(); Q.pop();
		if (It.first > D[It.second]) continue;
		if (It.second == t) break;
		for (int n : Adj[It.second])
		{
			const double nd = It.first + Dist(Pts[It.second], Pts[n]);
			if (nd < D[n]) { D[n] = nd; Prev[n] = It.second; Q.push({nd, n}); }
		}
	}
	if (Prev[t] < 0) return {};
	std::vector<int> Out{t};
	while (Out.back() != s) Out.push_back(Prev[Out.back()]);
	std::reverse(Out.begin(), Out.end());
	return Out;
}

bool RoadNet::Connected(const P2& a, const P2& b) const { return !Path(NearestId(a), NearestId(b)).empty(); }

std::vector<P2> RoadNet::Route(const P2& a, const P2& b) const
{
	std::vector<P2> Out{a};
	const std::vector<int> P = Path(NearestId(a), NearestId(b));
	for (int i : P) Out.push_back(Pts[i]);
	Out.push_back(b);
	return Out;
}

double RoadNet::Length(const std::vector<P2>& Path)
{
	double L = 0; for (size_t i = 0; i + 1 < Path.size(); ++i) L += Dist(Path[i], Path[i + 1]);
	return L;
}

double RoadNet::DistanceToRoad(const P2& p) const
{
	double Best = std::numeric_limits<double>::max();
	for (const Road& R : Roads) for (size_t k = 0; k + 1 < R.Pts.size(); ++k) Best = std::min(Best, SegDist(p, R.Pts[k], R.Pts[k + 1]));
	return Best;
}

// ----------------------------------------------------------------------------------------------- routes nommées

void NamedRoutes::Build(const WorldGeo& Geo, const RoadNet& Net)
{
	struct Def { const char* Id; const char* Name; std::vector<std::string> Stops; };
	const std::vector<Def> Defs = {
		{"grande_route_royale", "Grande Route Royale", {"cote", "forest", "plaines"}},
		{"route_caravanes_arkhan", "Route des Caravanes d'Arkhan", {"plaines", "oasis", "desert"}},
		{"voie_des_metaux", "Voie des Métaux", {"plaines", "monts", "hurlevents"}},
		{"voie_du_sel", "Voie du Sel", {"hurlevents", "fjord"}},
		{"souterrains", "Souterrains", {"mines", "lave", "temple"}},
	};
	Built.clear();
	for (const Def& D : Defs)
	{
		NamedRoute R; R.Id = D.Id; R.Name = D.Name; R.Stops = D.Stops; R.Regions = {D.Stops[0]};
		for (size_t i = 0; i + 1 < D.Stops.size(); ++i)
		{
			const P2 A = Geo.StopPoint(D.Stops[i]), B = Geo.StopPoint(D.Stops[i + 1]);
			const std::vector<std::string> Chain = Geo.Route(D.Stops[i], D.Stops[i + 1]);
			double Direct = 0; for (size_t k = 1; k < Chain.size(); ++k) Direct += Dist(Geo.StopPoint(Chain[k - 1]), Geo.StopPoint(Chain[k]));
			std::vector<P2> Path; if (Net.Connected(A, B)) Path = Net.Route(A, B);
			if (!Path.empty() && RoadNet::Length(Path) <= Direct * 1.6)
			{
				for (const P2& Q : Path) { const std::string Reg = Geo.RegionAt(Q); if (!Reg.empty() && Reg != R.Regions.back()) R.Regions.push_back(Reg); }
				if (R.Regions.back() != D.Stops[i + 1]) R.Regions.push_back(D.Stops[i + 1]);
				R.Length += RoadNet::Length(Path); R.Legs.push_back({D.Stops[i], D.Stops[i + 1], Path, true});
			}
			else
				for (size_t k = 1; k < Chain.size(); ++k)
				{
					const P2 Pa = Geo.StopPoint(Chain[k - 1]), Pb = Geo.StopPoint(Chain[k]);
					const bool Road = Net.Connected(Pa, Pb);
					const std::vector<P2> Lp = Road ? Net.Route(Pa, Pb) : std::vector<P2>{Pa, Pb};
					const double Ll = RoadNet::Length(Lp); R.Length += Ll; if (!Road) R.Offroad += Ll;
					R.Legs.push_back({Chain[k - 1], Chain[k], Lp, Road}); R.Regions.push_back(Chain[k]);
				}
		}
		Built.push_back(std::move(R));
	}
}

std::vector<std::string> NamedRoutes::RoutesAt(const P2& p, double D) const
{
	std::vector<std::string> Out;
	for (const NamedRoute& R : Built)
	{
		bool Hit = false;
		for (const NamedLeg& L : R.Legs)
		{
			if (!L.Road) continue;
			for (size_t i = 1; i + 2 < L.Path.size(); ++i) if (SegDist(p, L.Path[i], L.Path[i + 1]) <= D) { Hit = true; break; }
			if (Hit) break;
		}
		if (Hit) Out.push_back(R.Id);
	}
	return Out;
}

} // namespace velorne
