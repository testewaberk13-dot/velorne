#include "VelorneSwamp.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace velorne {

const std::vector<std::pair<double, double>>& SwampModel::Peat()
{
	static const std::vector<std::pair<double, double>> P = {{20, 112}, {74, 118}, {30, 132}, {84, 96}};
	return P;
}

const std::vector<std::pair<std::string, int>>& SwampModel::Shop()
{
	static const std::vector<std::pair<std::string, int>> S = {{"bottes", 120}, {"sels", 25}, {"perche", 40}, {"lanterne", 60}, {"planche", 15}};
	return S;
}

void SwampModel::Bfs(std::vector<float>& Dd, std::vector<int>& Q, bool IntoWater)
{
	size_t Head = 0;
	while (Head < Q.size())
	{
		const int K = Q[Head++];
		if (Dd[K] >= 4.0f) continue;
		const int I = K % D->Nx, J = K / D->Nx;
		static const int O[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
		for (const auto& o : O)
		{
			const int A = I + o[0], C = J + o[1];
			if (A < 0 || C < 0 || A >= D->Nx || C >= D->Nz) continue;
			const int K2 = C * D->Nx + A;
			const bool Wat = D->Water[K2] == 1;
			if ((IntoWater ? Wat : !Wat) && Dd[K2] > Dd[K] + static_cast<float>(D->Step)) { Dd[K2] = Dd[K] + static_cast<float>(D->Step); Q.push_back(K2); }
		}
	}
}

void SwampModel::Setup(const RegionData& R)
{
	D = &R;
	const size_t N = static_cast<size_t>(R.Nx) * static_cast<size_t>(R.Nz);
	if (R.Water.size() < N) { D = nullptr; return; }
	const float Inf = std::numeric_limits<float>::infinity();
	Dist.assign(N, Inf); DryDist.assign(N, Inf);
	std::vector<int> Qa, Qb;
	for (size_t k = 0; k < N; ++k)
	{
		if (R.Water[k] == 1) { Dist[k] = 0.f; Qa.push_back(static_cast<int>(k)); DryDist[k] = Inf; }
		else { Dist[k] = Inf; DryDist[k] = 0.f; Qb.push_back(static_cast<int>(k)); }
	}
	Bfs(Dist, Qa, false);       // cases de terre : distance à l'eau
	Bfs(DryDist, Qb, true);     // cases d'eau : distance à la terre ferme
	// île engloutie : case d'eau la plus éloignée de la terre (dans la limite du BFS)
	HasIsland = false; float Best = -1.f;
	std::vector<std::pair<double, double>> Ws;
	for (size_t k = 0; k < N; ++k)
	{
		if (R.Water[k] != 1) continue;
		const double X = R.X0 + static_cast<double>(k % static_cast<size_t>(R.Nx)) * R.Step, Z = R.Z0 + static_cast<double>(k / static_cast<size_t>(R.Nx)) * R.Step;
		if (!R.Covers(X, Z)) continue;
		Ws.push_back({X, Z});
		if (DryDist[k] < Inf && DryDist[k] > Best) { Best = DryDist[k]; IslandX = X; IslandZ = Z; HasIsland = true; }
	}
	// barque : deux pontons aux extrémités de la plus longue étendue d'eau
	Docks.clear(); HasPlank = false;
	if (Ws.size() >= 4)
	{
		std::pair<double, double> A = Ws[0], B = Ws[0];
		for (const auto& P : Ws) { if (P.first + P.second < A.first + A.second) A = P; if (P.first + P.second > B.first + B.second) B = P; }
		for (const auto& E : {A, B})
		{
			double Lx = 0, Lz = 0;
			if (R.NearestReachable(E.first, E.second, 10.0, Lx, Lz)) Docks.push_back({Lx, Lz, E.first, E.second});
		}
		if (!Docks.empty()) { HasPlank = true; PlankX = (Docks[0].LandX + Docks[0].WaterX) * 0.5; PlankZ = (Docks[0].LandZ + Docks[0].WaterZ) * 0.5; }
	}
}

std::vector<std::pair<double, double>> SwampModel::RootSpots(int Count) const
{
	std::vector<std::pair<double, double>> Spots;
	if (!D) return Spots;
	for (size_t k = 0; k < DryDist.size() && static_cast<int>(Spots.size()) < Count; ++k)
	{
		if (D->Water[k] != 1 || DryDist[k] > 1.0f || k % 97 != 0) continue;
		const double X = D->X0 + static_cast<double>(k % static_cast<size_t>(D->Nx)) * D->Step, Z = D->Z0 + static_cast<double>(k / static_cast<size_t>(D->Nx)) * D->Step;
		if (D->Covers(X, Z)) Spots.push_back({X, Z});
	}
	return Spots;
}

bool SwampModel::StepOnPlank(double X, double Z)
{
	if (!HasPlank || PlankRepaired || PlankBroken || std::hypot(X - PlankX, Z - PlankZ) >= 0.6) return false;
	PlankBroken = true;
	return true;
}

std::string SwampModel::TerrainAt(double X, double Z) const
{
	if (!D || !D->Covers(X, Z)) return "berge";
	for (const auto& P : Peat()) if (std::hypot(X - P.first, Z - P.second) < PeatR) return "tourbiere";
	const int K = D->Cell(X, Z);
	if (K < 0 || K >= static_cast<int>(Dist.size())) return "berge";
	if (D->Water[K] == 1) return (Level < Low && DryDist[K] <= 1.5f) ? "boue" : "eau";
	const double Reach = Level > High ? 3.0 : 1.5;
	return Dist[K] <= Reach ? "peu_profonde" : "berge";
}

SwampModel::Out SwampModel::Step(const In& I)
{
	Out O;
	T = std::fmod(T + I.Dt, CycleS);
	Level = 0.5 + 0.5 * std::sin(2.0 * 3.14159265358979323846 * T / CycleS);
	const bool Open = Level < Low;
	if (Open != MudOpen) { MudOpen = Open; O.Messages.push_back(Open ? "Marée basse : les bords des chenaux sont découverts (boue)." : "La marée monte : les chenaux se remplissent."); }
	if (!D || !D->Covers(I.X, I.Z)) return O;
	const std::string K2 = TerrainAt(I.X, I.Z);
	if (K2 != Kind)
	{
		Kind = K2;
		if (Kind == "peu_profonde") O.Messages.push_back("Eau peu profonde : tu avances plus lentement. Attention aux sangsues.");
		else if (Kind == "boue") O.Messages.push_back("Boue épaisse : ne reste pas immobile.");
		else if (Kind == "tourbiere") O.Messages.push_back("Des bulles vertes remontent de la tourbière… du gaz.");
	}
	double Spd = Kind == "berge" ? 1.0 : (Kind == "peu_profonde" ? 0.7 : (Kind == "boue" ? 0.45 : (Kind == "tourbiere" ? 0.8 : 1.0)));
	if (Kind == "boue")
	{
		if (I.Bottes) Spd = 0.7;
		StillT = I.Moving ? 0.0 : StillT + I.Dt;
		if (StillT > 3.0) Sink = std::min(1.0, Sink + I.Dt * 0.25);
		else if (I.Moving) Sink = std::max(0.0, Sink - I.Dt * 0.5);
		Spd *= 1.0 - Sink * 0.85;
		if (Sink > 0.5 && static_cast<int>(std::fmod(T * 2.0, 6.0)) == 0) O.Messages.push_back("Tu t'enlises ! Bouge, ou sers-toi de la perche.");
	}
	else { Sink = 0; StillT = 0; }
	if (Kind == "peu_profonde") { LeechT += I.Dt; if (LeechT > 4.0 && !I.Sels) O.Damage += 1.0 * I.Dt; }
	else LeechT = 0;
	if (Kind == "tourbiere") { Gas = std::min(1.0, Gas + I.Dt * 0.2); if (Gas > 0.6) O.Damage += 2.0 * I.Dt; }
	else Gas = std::max(0.0, Gas - I.Dt * 0.4);
	O.Speed = Spd;
	return O;
}

} // namespace velorne
