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
