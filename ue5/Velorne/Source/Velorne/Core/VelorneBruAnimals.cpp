#include "VelorneBruAnimals.h"
#include <algorithm>
#include <cmath>

namespace velorne {

namespace {
double AnClamp(double V, double A, double B) { return std::max(A, std::min(B, V)); }
double AnLerp(double A, double B, double T) { return A + (B - A) * T; }
}

Critter& BruAnimals::Add(const std::string& Kind, const std::string& Beh, double X, double Z, double Speed)
{
	Critter A; A.Kind = Kind; A.Beh = Beh; A.Lx = X; A.Lz = Z; A.Speed = Speed; A.T = R() * 10.0;
	C.push_back(A);
	return C.back();
}

Critter* BruAnimals::Find(const std::string& Id) { for (Critter& A : C) if (A.Id == Id) return &A; return nullptr; }
const Critter* BruAnimals::Find(const std::string& Id) const { for (const Critter& A : C) if (A.Id == Id) return &A; return nullptr; }

void BruAnimals::Setup(const Json& D)
{
	C.clear(); FoxVanished = false;
	const Json& Coop = D.Get("coop"); const Json& Pen = D.Get("pen");
	for (int I = 0; I < 6; ++I)
	{
		const double X = AnLerp(Coop.Get("x0").ToFloat(), Coop.Get("x1").ToFloat(), R()), Z = AnLerp(Coop.Get("z0").ToFloat(), Coop.Get("z1").ToFloat(), R());
		Critter& A = Add("poule", "peck", X, Z, 0.9);
		A.Ax0 = Coop.Get("x0").ToFloat(); A.Ax1 = Coop.Get("x1").ToFloat(); A.Az0 = Coop.Get("z0").ToFloat(); A.Az1 = Coop.Get("z1").ToFloat(); A.Tinted = I % 3 == 0;
	}
	for (int I = 0; I < 5; ++I)
	{
		const double X0 = Pen.Get("x0").ToFloat(), X1 = Pen.Get("x1").ToFloat(), Z0 = Pen.Get("z0").ToFloat(), Z1 = Pen.Get("z1").ToFloat();
		const double X = AnLerp(X0 + 1, X1 - 1, R()), Z = AnLerp(Z0 + 1, Z1 - 1, R());
		Critter& A = Add("mouton", "graze", X, Z, 0.55);
		A.Ax0 = X0; A.Ax1 = X1; A.Az0 = Z0; A.Az1 = Z1; A.Scale = 0.9 + R() * 0.25; A.Tinted = I == 3;
	}
	{ const Json& E = D.Get("ecurie"); Critter& A = Add("cheval", "horse", E.Get("x").ToFloat(), E.Get("z").ToFloat(), 0.4); A.HomeX = A.Lx; A.HomeZ = A.Lz; }
	const Json& P = D.Get("pond"); Pond[0] = P.Get("x").ToFloat(); Pond[1] = P.Get("z").ToFloat(); Pond[2] = P.Get("r").ToFloat();
	for (int I = 0; I < 3; ++I) { Critter& A = Add("canard", "duck", Pond[0], Pond[1], 0.25); A.Ang = I * 0.5; A.Rad = 2.2; A.Swim = true; A.Tinted = I == 2; }
	for (int I = 0; I < 7; ++I)
	{
		const double Ang = R() * 6.28, Rad = 3.6 + R() * 2.8;
		Critter& A = Add("oiseau", "bird", std::cos(Ang) * Rad, std::sin(Ang) * Rad, 1.0); A.Hx = A.Lx; A.Hz = A.Lz;
	}
	for (const Json& B : D.Get("buildings").Items())
		if (B.Get("id").Str() == "auberge")
		{   // L2W(auberge, 2,4 ; d/2 + 0,9) : repère local du bâtiment → village
			const double Rot = B.Get("rot").ToFloat(), Lx = 2.4, Lz = B.Get("d").ToFloat() / 2.0 + 0.9;
			const double X = B.Get("x").ToFloat() + Lx * std::cos(Rot) + Lz * std::sin(Rot), Z = B.Get("z").ToFloat() - Lx * std::sin(Rot) + Lz * std::cos(Rot);
			Critter& A = Add("chat", "cat", X, Z, 1.1); A.HomeX = X; A.HomeZ = Z; A.Id = "mousse";
		}
	{ Critter& A = Add("chien", "dog", 2, -4, 2.4); A.Id = "pataud"; }
	{ Critter& A = Add("renard", "fox", 39, 1.5, 3.4); A.Id = "renard"; A.Wp = {{39, 1.5}, {43.5, 5.5}, {42.5, 10.5}, {41.5, 13.7}}; }
}

bool BruAnimals::Step(Critter& A, double Tx, double Tz, double Sp, double Dt)
{
	const double Dx = Tx - A.Lx, Dz = Tz - A.Lz, D = std::hypot(Dx, Dz);
	if (D < 0.05) { A.Vx = 0; A.Vz = 0; return true; }
	const double S = std::min(D, Sp * Dt); A.Vx = Dx / D; A.Vz = Dz / D; A.Lx += Dx / D * S; A.Lz += Dz / D * S;
	return false;
}

bool BruAnimals::PetCat(double Px, double Pz)
{
	Critter* Cat = Find("mousse");
	if (!Cat || !Cat->Visible || std::hypot(Cat->Lx - Px, Cat->Lz - Pz) >= 1.3) return false;
	Cat->Follow = 45.0; Cat->Bubble = "Rrrr… rrr…"; Cat->BubbleT = 3.0;
	return true;
}

void BruAnimals::Update(double Dt, const BruView& V)
{
	const double H = V.Hour;
	for (Critter& A : C)
	{
		A.T += Dt; A.St -= Dt;
		if (A.BubbleT > 0.0) { A.BubbleT -= Dt; if (A.BubbleT <= 0.0) A.Bubble.clear(); }
		const double Pd = std::hypot(A.Lx - V.Px, A.Lz - V.Pz);
		auto Frame = [&A](int F) { A.Frame = F; };
		if (A.Beh == "peck" || A.Beh == "graze")
		{
			if (Pd < 2.2 && A.Beh == "peck")
			{
				const double Ang = std::atan2(A.Lx - V.Px, A.Lz - V.Pz);
				A.Tx = AnClamp(A.Lx + std::sin(Ang) * 1.5, A.Ax0 + 0.3, A.Ax1 - 0.3); A.Tz = AnClamp(A.Lz + std::cos(Ang) * 1.5, A.Az0 + 0.3, A.Az1 - 0.3); A.HasTarget = true; A.State = "walk"; A.St = 1.0;
			}
			if (A.St <= 0.0)
			{
				if (A.State == "walk" || R() < 0.4) { A.State = "eat"; A.St = 1.5 + R() * 3.0; }
				else
				{
					A.State = "walk"; A.St = 4.0; A.HasTarget = true;
					A.Tx = AnClamp(A.Lx + (R() - 0.5) * 3, A.Ax0 + 0.3, A.Ax1 - 0.3); A.Tz = AnClamp(A.Lz + (R() - 0.5) * 3, A.Az0 + 0.3, A.Az1 - 0.3);
				}
				if (A.Beh == "graze" && R() < 0.08) { A.Bubble = "Bêê…"; A.BubbleT = 2.0; }
				if (A.Beh == "peck" && R() < 0.05) { A.Bubble = "Cot !"; A.BubbleT = 1.5; }
			}
			if (A.State == "walk" && A.HasTarget) { if (Step(A, A.Tx, A.Tz, A.Speed, Dt)) A.St = 0.0; Frame(static_cast<int>(A.T * 6) % 2); }
			else { A.Vx = 0; A.Vz = 0; Frame(static_cast<int>(A.T * (A.Beh == "peck" ? 3.0 : 0.8)) % 2 ? 2 : 0); }
		}
		else if (A.Beh == "horse")
		{
			Frame(static_cast<int>(A.T * 0.7) % 2);
			if (A.St <= 0.0) { A.St = 5.0 + R() * 6.0; A.Tx = A.HomeX + (R() - 0.5) * 1.2; A.Tz = A.HomeZ + (R() - 0.5) * 0.6; A.HasTarget = true; }
			Step(A, A.HasTarget ? A.Tx : A.Lx, A.HasTarget ? A.Tz : A.Lz, 0.4, Dt);
		}
		else if (A.Beh == "duck")
		{
			A.Ang += Dt * A.Speed * (1.0 + std::sin(A.T * 0.3) * 0.3);
			const double Rad = A.Rad + std::sin(A.T * 0.21) * 0.6;
			const double Nx = Pond[0] + std::cos(A.Ang) * Rad, Nz = Pond[1] + std::sin(A.Ang) * Rad * 0.85;
			A.Vx = Nx - A.Lx; A.Vz = Nz - A.Lz; A.Lx = Nx; A.Lz = Nz; Frame(static_cast<int>(A.T * 2) % 2);
		}
		else if (A.Beh == "bird")
		{
			if (A.State == "fly")
			{
				A.Fly += Dt * 3.5; Step(A, A.Fx, A.Fz, 5.0, Dt); Frame(2);
				if (A.St <= 0.0) A.State = "back";
			}
			else if (A.State == "back")
			{
				A.Fly = std::max(0.0, A.Fly - Dt * 2.5);
				if (Step(A, A.Hx, A.Hz, 4.0, Dt) && A.Fly <= 0.0) A.State = "idle";
				Frame(2);
			}
			else
			{
				A.Fly = 0.0;
				if (Pd < 3.2)
				{
					A.State = "fly"; A.St = 10.0 + R() * 8.0;
					const double Ang = std::atan2(A.Lx - V.Px, A.Lz - V.Pz) + (R() - 0.5);
					A.Fx = A.Lx + std::sin(Ang) * 25.0; A.Fz = A.Lz + std::cos(Ang) * 25.0;
				}
				else
				{
					if (A.St <= 0.0) { A.St = 0.6 + R() * 1.6; A.Hop = R() < 0.5; A.Tx = A.Lx + (R() - 0.5) * 0.8; A.Tz = A.Lz + (R() - 0.5) * 0.8; A.HasTarget = true; }
					if (A.Hop && A.HasTarget) Step(A, A.Tx, A.Tz, 0.8, Dt);
					Frame(static_cast<int>(A.T * 4) % 2);
				}
			}
		}
		else if (A.Beh == "cat")
		{
			const bool Day = H > 8.0 && H < 19.0;
			if (A.Follow > 0.0)
			{
				A.Follow -= Dt;
				if (Pd > 1.6) { Step(A, V.Px - std::sin(V.HeroFace) * 1.0, V.Pz - std::cos(V.HeroFace) * 1.0, std::min(3.2, 1.0 + Pd), Dt); Frame(static_cast<int>(A.T * 8) % 2); }
				else Frame(3);
			}
			else if (Day)
			{
				if (std::hypot(A.Lx - A.HomeX, A.Lz - A.HomeZ) > 0.2) { Step(A, A.HomeX, A.HomeZ, A.Speed, Dt); Frame(static_cast<int>(A.T * 7) % 2); }
				else Frame(2);
			}
			else
			{
				if (A.St <= 0.0)
				{
					A.St = 4.0 + R() * 6.0;
					const double Ang = R() * 6.28, Rad = 2.0 + R() * 6.0;
					const double X = A.HomeX + std::cos(Ang) * Rad, Z = A.HomeZ + std::sin(Ang) * Rad;
					if (!V.Walkable || V.Walkable(X, Z)) { A.Tx = X; A.Tz = Z; A.HasTarget = true; }
				}
				if (A.HasTarget && !Step(A, A.Tx, A.Tz, A.Speed, Dt)) Frame(static_cast<int>(A.T * 7) % 2); else Frame(3);
			}
		}
		else if (A.Beh == "dog")
		{
			if (!V.HasGuard) continue;
			const double Dtx = V.Gx - std::sin(V.Gf) * 1.3 + 0.6, Dtz = V.Gz - std::cos(V.Gf) * 1.3;
			const double D = std::hypot(Dtx - A.Lx, Dtz - A.Lz);
			if (D > 0.4) { Step(A, Dtx, Dtz, std::min(4.0, 1.0 + D * 1.2), Dt); Frame(static_cast<int>(A.T * 9) % 2); }
			else Frame(2);
			A.Visible = V.GuardShown;
			if (Pd < 2.0 && R() < Dt * 0.3) { A.Bubble = "Waf !"; A.BubbleT = 1.2; }
		}
		else if (A.Beh == "fox")
		{
			if (!InWinterFoxHours(H) || V.FoxFound)
			{ A.Visible = false; A.Lx = A.Wp[0].first; A.Lz = A.Wp[0].second; A.Wi = 0; continue; }
			if (A.Wi >= static_cast<int>(A.Wp.size())) { A.Visible = false; continue; }
			A.Visible = true;
			const auto& W = A.Wp[static_cast<size_t>(A.Wi)];
			if (std::hypot(W.first - A.Lx, W.second - A.Lz) < 0.15)
			{
				Frame(2);
				if (Pd < 6.5)
				{
					if (A.Wi < static_cast<int>(A.Wp.size()) - 1) ++A.Wi;
					else { A.Visible = false; A.Wi = static_cast<int>(A.Wp.size()); FoxVanished = true; }
				}
			}
			else { Step(A, W.first, W.second, A.Speed, Dt); Frame(static_cast<int>(A.T * 10) % 2); }
		}
	}
}

} // namespace velorne
