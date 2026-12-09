#include "VelorneTrajectory.h"
#include <algorithm>
#include <cmath>

namespace velorne {

namespace {
constexpr double TjPi = 3.14159265358979323846;
double TjDeg(double d) { return d * TjPi / 180.0; }
double TjNum(const Json& O, const char* K, double Def) { return O.Has(K) ? O.Get(K).ToFloat() : Def; }
Vec3 TjBezier(const Vec3& A, const Vec3& B, const Vec3& C, double t) {
	const double u = 1.0 - t;
	return A * (u * u) + B * (2.0 * u * t) + C * (t * t);
}
Vec3 TjBezierTangent(const Vec3& A, const Vec3& B, const Vec3& C, double t) {
	return (B - A) * (2.0 * (1.0 - t)) + (C - B) * (2.0 * t);
}
double TjAngleBetween(const Vec3& A, const Vec3& B) {
	const double la = A.Length(), lb = B.Length();
	if (la <= 0.0 || lb <= 0.0) return 0.0;
	return std::acos(std::clamp(A.Dot(B) / (la * lb), -1.0, 1.0));
}
}

TrajKind TrajectoryRules::KindFrom(const std::string& S) {
	if (S == "courbe") return TrajKind::Curve;
	if (S == "multiple") return TrajKind::Multiple;
	if (S == "embranchements") return TrajKind::Branch;
	if (S == "poursuite") return TrajKind::Pursuit;
	return TrajKind::Direct;
}
const char* TrajectoryRules::KindName(TrajKind K) {
	switch (K) {
	case TrajKind::Curve: return "courbe";
	case TrajKind::Multiple: return "multiple";
	case TrajKind::Branch: return "embranchements";
	case TrajKind::Pursuit: return "poursuite";
	default: return "directe";
	}
}

bool TrajectoryRules::LoadJson(const Json& J, std::string* Error) {
	if (!J.IsObject() || !J.Get("trajectoires").IsObject()) { if (Error) *Error = "objet « trajectoires » absent"; return false; }
	Specs.clear(); ByArchetype.clear(); ByWord.clear();
	for (const auto& KV : J.Get("trajectoires").Members()) {
		const Json& O = KV.second;
		TrajSpec S;
		S.Id = KV.first;
		S.Name = O.Has("nom") ? O.Get("nom").Str() : KV.first;
		S.Kind = KindFrom(O.Has("type") ? O.Get("type").Str() : KV.first);
		S.Speed = std::max(1.0, TjNum(O, "vitesse", S.Speed));
		S.Life = std::clamp(TjNum(O, "duree", S.Life), 0.1, 6.0);   // jamais de poursuite sans fin
		S.Radius = std::max(0.1, TjNum(O, "rayon", S.Radius));
		S.Range = std::max(1.0, TjNum(O, "portee", S.Range));
		S.Curve = TjNum(O, "courbure", S.Curve);
		S.Drift = std::max(0.0, TjNum(O, "suivi_max", S.Drift));
		S.Count = std::clamp(static_cast<int>(TjNum(O, "nombre", S.Count)), 1, 12);
		S.Spread = std::clamp(TjNum(O, "ouverture", S.Spread), 0.0, 180.0);
		S.TurnRate = std::clamp(TjNum(O, "virage", S.TurnRate), 0.0, 8.0);
		S.LoseAngle = std::clamp(TjNum(O, "angle_perte", S.LoseAngle), 5.0, 180.0);
		S.Branches = std::clamp(static_cast<int>(TjNum(O, "branches", S.Branches)), 0, 8);
		S.BranchRange = std::max(0.5, TjNum(O, "portee_branche", S.BranchRange));
		S.BranchMult = std::clamp(TjNum(O, "mult_branche", S.BranchMult), 0.0, 2.0);
		S.Mult = std::clamp(TjNum(O, "mult", S.Mult), 0.0, 3.0);
		Specs[S.Id] = S;
	}
	for (const auto& KV : J.Get("par_archetype").Members())
		if (Specs.count(KV.second.Str())) ByArchetype[KV.first] = KV.second.Str();
	for (const auto& KV : J.Get("par_mot").Members())
		if (Specs.count(KV.second.Str())) ByWord.emplace_back(KV.first, KV.second.Str());
	return true;
}

const TrajSpec* TrajectoryRules::For(const std::string& Archetype, const std::string& LowerText) const {
	auto ItA = ByArchetype.find(Archetype);
	if (ItA == ByArchetype.end()) return nullptr;   // archétype non concerné (zone, nova, soin…)
	for (const auto& W : ByWord)
		if (LowerText.find(W.first) != std::string::npos) return &Specs.at(W.second);
	return &Specs.at(ItA->second);
}

Vec3 TrajectoryMotion::Rotate(const Vec3& V, double Yaw) {
	const double c = std::cos(Yaw), s = std::sin(Yaw);
	return {V.X * c - V.Y * s, V.X * s + V.Y * c, V.Z};
}

std::vector<TrajShot> TrajectoryMotion::Launch(const TrajSpec& S, const Vec3& From, const Vec3& Dir0, int Target, const Vec3* TargetPos, double Side) {
	std::vector<TrajShot> Out;
	Vec3 Dir = Dir0.Normalized();
	if (Dir.Length() <= 0.0) Dir = {1, 0, 0};
	if (TargetPos) { const Vec3 D = (*TargetPos - From).Normalized(); if (D.Length() > 0.0) Dir = D; }
	auto Base = [&](const Vec3& D) {
		TrajShot Sh; Sh.Pos = Sh.Prev = Sh.P0 = From; Sh.Vel = D * S.Speed; Sh.Life = S.Life; Sh.Mult = S.Mult;
		Sh.Target = TargetPos ? Target : -1; Sh.Locked = TargetPos != nullptr;
		return Sh;
	};
	auto MakeCurve = [&](TrajShot& Sh, double Lateral) {
		const Vec3 End = TargetPos ? *TargetPos : From + Dir * S.Range;
		const double Dist = std::max(1.0, End.DistanceTo(From));
		Vec3 SideV = Dir.Cross(Vec3{0, 0, 1}).Normalized();
		if (SideV.Length() <= 0.0) SideV = {0, 1, 0};
		const Vec3 Mid = (From + End) * 0.5;
		Sh.Curved = true; Sh.P2 = End;
		Sh.P1 = Mid + SideV * (Lateral * Dist) + Vec3{0, 0, std::fabs(Lateral) * Dist * 0.35};
		Sh.Flight = Dist / S.Speed * (1.0 + std::fabs(Lateral) * 0.6);   // un arc est plus long qu'une ligne
		Sh.Vel = TjBezierTangent(Sh.P0, Sh.P1, Sh.P2, 0.0).Normalized() * S.Speed;
	};
	switch (S.Kind) {
	case TrajKind::Curve: {
		TrajShot Sh = Base(Dir); MakeCurve(Sh, S.Curve * (Side >= 0.0 ? 1.0 : -1.0)); Out.push_back(Sh);
		break;
	}
	case TrajKind::Multiple: {
		const int N = std::max(1, S.Count);
		for (int i = 0; i < N; ++i) {
			const double k = N == 1 ? 0.0 : (static_cast<double>(i) / (N - 1)) * 2.0 - 1.0;   // -1 … 1
			TrajShot Sh = Base(Rotate(Dir, TjDeg(S.Spread) * 0.5 * k));
			if (TargetPos) MakeCurve(Sh, (std::fabs(S.Curve) + 0.1) * k);   // éventail qui converge vers la cible par des arcs différents
			Out.push_back(Sh);
		}
		break;
	}
	default:
		Out.push_back(Base(Dir));
		break;
	}
	return Out;
}

void TrajectoryMotion::Advance(TrajShot& Sh, const TrajSpec& S, double Dt, const Vec3* TargetPos) {
	Sh.Prev = Sh.Pos;
	Sh.T += Dt;
	if (Sh.T >= Sh.Life) { Sh.Done = true; return; }
	if (Sh.Curved && Sh.T < Sh.Flight) {
		if (Sh.Locked && TargetPos) {   // l'extrémité suit la cible, mais pas plus vite que Drift
			const Vec3 D = *TargetPos - Sh.P2;
			const double L = D.Length(), Mx = S.Drift * Dt;
			Sh.P2 = L <= Mx ? *TargetPos : Sh.P2 + D * (Mx / L);
		}
		const double t = std::min(1.0, Sh.T / Sh.Flight);
		Sh.Pos = TjBezier(Sh.P0, Sh.P1, Sh.P2, t);
		const Vec3 Tg = TjBezierTangent(Sh.P0, Sh.P1, Sh.P2, t);
		if (Tg.Length() > 0.0) Sh.Vel = Tg.Normalized() * S.Speed;
		return;
	}
	const bool Homing = S.Kind == TrajKind::Pursuit || (S.Kind == TrajKind::Branch);
	if (Homing && Sh.Locked && TargetPos && S.TurnRate > 0.0) {
		const Vec3 Want = (*TargetPos - Sh.Pos);
		const double A = TjAngleBetween(Sh.Vel, Want);
		if (A > TjDeg(S.LoseAngle)) Sh.Locked = false;   // la cible a esquivé : le projectile continue tout droit
		else if (A > 1e-6) {
			const double Step = std::min(1.0, S.TurnRate * Dt / A);
			const Vec3 V = Sh.Vel.Normalized(), W = Want.Normalized();
			Sh.Vel = (V + (W - V) * Step).Normalized() * S.Speed;
		}
	}
	Sh.Pos = Sh.Pos + Sh.Vel * Dt;
}

void TrajSpell::Update(CombatWorld& W, double Dt) {
	std::vector<TrajShot> Born;
	for (TrajShot& Sh : Shots) {
		if (Sh.Done) continue;
		const Vec3* Tp = nullptr; Vec3 Tc;
		if (Sh.Target >= 0 && Sh.Target < static_cast<int>(W.Targets.size()) && !W.Targets[Sh.Target].Dead) { Tc = TargetCenter(W.Targets[Sh.Target]); Tp = &Tc; }
		else Sh.Locked = false;
		TrajectoryMotion::Advance(Sh, Spec, Dt, Tp);
		if (Sh.Done) continue;
		if (Sh.Pos.Z < FloorZ - 0.3) { Sh.Done = true; continue; }
		for (CombatTarget& E : W.Targets) {
			if (E.Dead || std::find(Sh.Hit.begin(), Sh.Hit.end(), E.Id) != Sh.Hit.end()) continue;
			if (Sh.Gen > 0 && E.Id != Sh.Target) continue;   // une branche ne touche que l'adversaire qu'elle vise
			if (TargetCenter(E).DistanceTo(Sh.Pos) > Spec.Radius + E.RadiusM) continue;
			Sh.Hit.push_back(E.Id); ++Hits;
			if (OnHit) OnHit(W, E, Sh.Mult);
			Sh.Done = true;
			// embranchements : au premier impact, des branches partent vers les autres adversaires proches
			if (Spec.Kind == TrajKind::Branch && Sh.Gen == 0 && Spec.Branches > 0) {
				std::vector<std::pair<double, int>> Near;
				for (const CombatTarget& O : W.Targets)
					if (!O.Dead && O.Id != E.Id) { const double D = TargetCenter(O).DistanceTo(Sh.Pos); if (D <= Spec.BranchRange) Near.emplace_back(D, O.Id); }
				std::sort(Near.begin(), Near.end());
				for (int k = 0; k < Spec.Branches && k < static_cast<int>(Near.size()); ++k) {
					const Vec3 Tn = TargetCenter(W.Targets[Near[k].second]);
					TrajShot B; B.Pos = B.Prev = B.P0 = Sh.Pos; B.Vel = (Tn - Sh.Pos).Normalized() * Spec.Speed;
					B.Life = Spec.Life * 0.6; B.Mult = Sh.Mult * Spec.BranchMult; B.Target = Near[k].second; B.Locked = true; B.Gen = 1;
					B.Hit = Sh.Hit; B.Spawned = true;
					Born.push_back(B);
				}
			}
			break;
		}
	}
	for (TrajShot& B : Born) Shots.push_back(B);
	bool Any = false;
	for (const TrajShot& Sh : Shots) if (!Sh.Done) { Any = true; Pos = Sh.Pos.XY(); break; }
	if (!Any) Dead = true;
}

SpellInstance* CastTrajectory(CombatWorld& W, const TrajSpec& S, const std::string& SkillId, const Vec3& From, const Vec3& Dir, int Target,
	double FloorZ, std::function<void(CombatWorld&, CombatTarget&, double)> OnHit) {
	auto Sp = std::make_unique<TrajSpell>();
	Sp->Spec = S; Sp->SkillId = SkillId; Sp->FloorZ = FloorZ; Sp->OnHit = std::move(OnHit);
	Sp->Life = S.Life + 2.0; Sp->Pos = From.XY();
	Vec3 Tc; const Vec3* Tp = nullptr;
	if (Target >= 0 && Target < static_cast<int>(W.Targets.size()) && !W.Targets[Target].Dead) { Tc = TargetCenter(W.Targets[Target]); Tp = &Tc; }
	Sp->Shots = TrajectoryMotion::Launch(S, From, Dir, Target, Tp, W.Rand01() < 0.5 ? -1.0 : 1.0);
	return W.AddSpell(std::move(Sp));
}

} // namespace velorne
