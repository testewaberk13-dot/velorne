#include "VelorneDragonArena.h"
#include <algorithm>
#include <cmath>

namespace velorne {

namespace {
	bool Has(const std::string& S, const char* W) { return S.find(W) != std::string::npos; }
	double Dist(const Vec2& A, const Vec2& B) { return std::hypot(A.X - B.X, A.Y - B.Y); }
}

DragonArena::Kind DragonArena::KindOf(const std::string& F)
{
	if (Has(F, "varkharys")) return Kind::Varkharys;
	if (Has(F, "neragor")) return Kind::Neragor;
	if (Has(F, "tharzul")) return Kind::Tharzul;
	return Kind::None;
}

double DragonArena::Rnd() { Seed = Seed * 1664525u + 1013904223u; return (Seed >> 8) / 16777216.0; }

void DragonArena::AddSafeNear(const Vec2& Hero, int N)
{
	for (int i = 0; i < N; ++i)
	{
		const double A = Rnd() * 6.283185307, R = 3.0 + Rnd() * 3.5;   // atteignable à pied pendant l'annonce (2,8 s × 4,5 m/s)
		Safe.push_back({{Hero.X + std::cos(A) * R, Hero.Y + std::sin(A) * R}, SafeR, 4.0, true, K == Kind::Varkharys ? "ombre" : "paratonnerre"});
	}
}

bool DragonArena::IsSafe(const Vec2& P) const
{
	for (const Marker& S : Safe) if (S.Safe && Dist(P, S.At) <= S.R) return true;
	return false;
}

void DragonArena::OnPattern(const std::string& N, int Phase, const Vec2& Hero, const Vec2& Boss, const Vec2& Dir)
{
	Submerged = false;
	if (K == Kind::Varkharys)
	{
		if (Has(N, "zénith") || Has(N, "Zénith") || Has(N, "Éclipse") || Has(N, "Cœur solaire"))
		{
			Safe.erase(std::remove_if(Safe.begin(), Safe.end(), [](const Marker& M) { return M.Name == "ombre"; }), Safe.end());
			AddSafeNear(Hero, 3);
			Zones.push_back({Hero, 0, 2.8, 1.1, true, "zenith"});
		}
		if (Phase >= 2 && (Has(N, "Rayon") || Has(N, "Souffle")))
			for (int i = 0; i < 4; ++i) Fire.push_back({{Boss.X + Dir.X * (3.0 + 3.0 * i), Boss.Y + Dir.Y * (3.0 + 3.0 * i)}, 1.3, 6.0, false, "sol_brulant"});
	}
	else if (K == Kind::Neragor)
	{
		if (Has(N, "Chasse verticale") || Has(N, "Voile") || Has(N, "Noyade")) Submerged = true;
		if (Has(N, "Courants") || Has(N, "Fléau")) { PullT = 4.0; PullAt = Boss + (Hero - Boss).Normalized() * 30.0; }   // courant qui repousse
		if (Phase >= 3 && (Has(N, "Puits") || Has(N, "Fléau")))
		{
			PullAt = Hero + (Boss - Hero).Normalized() * 2.0; PullT = 4.0;   // tourbillon qui attire
			Zones.push_back({PullAt, 2.2, 1.6, 0.7, false, "tourbillon"}); Zones.push_back({PullAt, 2.2, 3.2, 0.7, false, "tourbillon"});
		}
	}
	else if (K == Kind::Tharzul)
	{
		if (Phase >= 2 && (Has(N, "Foudre") || Has(N, "Éclair")))
			for (int i = 0; i < 2; ++i) Safe.push_back({{Hero.X + (Rnd() - 0.5) * 6.0, Hero.Y + (Rnd() - 0.5) * 6.0}, SafeR, 14.0, true, "paratonnerre"});
		if (Has(N, "Orage suspendu") || Has(N, "Cœur d'orage") || Has(N, "Briseur"))
		{
			const double Reach = HeroWalk * 3.0 * 0.8;
			bool bAny = false; for (const Marker& S : Safe) if (S.Name == "paratonnerre" && Dist(S.At, Hero) <= Reach) bAny = true;
			if (!bAny) { const double A = Rnd() * 6.283185307; Safe.push_back({{Hero.X + std::cos(A) * 5.0, Hero.Y + std::sin(A) * 5.0}, SafeR, 14.0, true, "paratonnerre"}); }
			Zones.push_back({Hero, 0, 3.0, 1.2, true, "jugement"});
		}
	}
}

DragonArena::Out DragonArena::Step(double Dt, int Phase, const Vec2& Hero)
{
	Out O;
	for (Marker& S : Safe) S.T -= Dt;
	Safe.erase(std::remove_if(Safe.begin(), Safe.end(), [](const Marker& M) { return M.T <= 0.0; }), Safe.end());
	for (Marker& F : Fire) { F.T -= Dt; if (Dist(Hero, F.At) < F.R) O.Hits.push_back({0.25 * Dt, "sol_brulant"}); }
	Fire.erase(std::remove_if(Fire.begin(), Fire.end(), [](const Marker& M) { return M.T <= 0.0; }), Fire.end());
	for (Pending& Z : Zones)
	{
		Z.T -= Dt;
		if (Z.T > 0.0) continue;
		const bool bHit = Z.Everywhere ? !IsSafe(Hero) : Dist(Hero, Z.At) < Z.R;
		if (bHit) O.Hits.push_back({Z.K, Z.Name});
	}
	Zones.erase(std::remove_if(Zones.begin(), Zones.end(), [](const Pending& Z) { return Z.T <= 0.0; }), Zones.end());
	// forces : courant / tourbillon (Néragor), vent tournant (Tharz'ul phase 3)
	Vec2 Push;
	if (PullT > 0.0) { PullT -= Dt; const Vec2 D = PullAt - Hero; if (D.Length() > 0.5) Push = Push + D.Normalized() * 2.0; }
	if (K == Kind::Tharzul && Phase >= 3) { WindA += Dt * 0.35; Push = Push + Vec2{std::cos(WindA), std::sin(WindA)} * 1.6; }
	if (Push.Length() > MaxPush) Push = Push.Normalized() * MaxPush;
	O.Push = Push;
	// charge statique : immobile plus de 2 s → éclair annoncé sous le héros
	if (K == Kind::Tharzul && Phase >= 2)
	{
		StillT = (HasLast && Dist(Hero, LastHero) < 0.6 * Dt + 0.01) ? StillT + Dt : 0.0;
		if (StillT > 2.0) { StillT = 0.0; Zones.push_back({Hero, 1.8, 1.1, 0.6, false, "charge_statique"}); O.Messages.push_back("La charge statique s'accumule : bouge !"); }
	}
	LastHero = Hero; HasLast = true;
	return O;
}

} // namespace velorne
