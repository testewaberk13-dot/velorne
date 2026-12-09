#include "VelorneAirEnemy.h"
#include <algorithm>
#include <cmath>

namespace velorne {

namespace {
constexpr double AePi = 3.14159265358979323846;
double AeNum(const Json& O, const char* K, double Def) { return O.Has(K) ? O.Get(K).ToFloat() : Def; }
double AeFlat(const Vec3& A, const Vec3& B) { return (A.XY() - B.XY()).Length(); }
}

AirRole AirEnemyRules::RoleFrom(const std::string& S) {
	if (S == "tireur") return AirRole::Shooter;
	if (S == "intercepteur") return AirRole::Interceptor;
	if (S == "lourd") return AirRole::Heavy;
	if (S == "essaim") return AirRole::Swarm;
	if (S == "gardien") return AirRole::Guardian;
	return AirRole::Predator;
}
const char* AirEnemyRules::RoleName(AirRole R) {
	switch (R) {
	case AirRole::Shooter: return "tireur";
	case AirRole::Interceptor: return "intercepteur";
	case AirRole::Heavy: return "lourd";
	case AirRole::Swarm: return "essaim";
	case AirRole::Guardian: return "gardien";
	default: return "predateur";
	}
}

bool AirEnemyRules::LoadJson(const Json& J, std::string* Error) {
	if (!J.IsObject() || !J.Get("roles").IsObject()) { if (Error) *Error = "objet « roles » absent"; return false; }
	Roles.clear(); ByEnemy.clear(); ByAi.clear();
	MaxAttackers = std::clamp(static_cast<int>(AeNum(J, "assauts_simultanes", 2)), 1, 8);
	for (const auto& KV : J.Get("roles").Members()) {
		const Json& O = KV.second;
		AirEnemyProfile P;
		P.Id = KV.first; P.Role = RoleFrom(KV.first);
		P.Name = O.Has("nom") ? O.Get("nom").Str() : KV.first;
		P.Color = O.Has("couleur") ? O.Get("couleur").Str() : P.Color;
		P.Altitude = std::clamp(AeNum(O, "altitude", P.Altitude), 0.8, 30.0);
		P.Detect = std::max(1.0, AeNum(O, "detection", P.Detect));
		P.Leash = std::max(P.Detect, AeNum(O, "laisse", P.Leash));
		P.Speed = std::max(0.5, AeNum(O, "vitesse", P.Speed));
		P.Accel = std::max(1.0, AeNum(O, "acceleration", P.Accel));
		P.StrikeSpeed = std::max(P.Speed, AeNum(O, "vitesse_assaut", P.StrikeSpeed));
		P.KeepDist = std::max(0.5, AeNum(O, "distance", P.KeepDist));
		P.Reach = std::max(0.4, AeNum(O, "portee", P.Reach));
		P.Windup = std::max(0.3, AeNum(O, "arme", P.Windup));   // jamais d'attaque sans annonce
		P.StrikeTime = std::max(0.1, AeNum(O, "duree_assaut", P.StrikeTime));
		P.Recover = std::max(0.1, AeNum(O, "recuperation", P.Recover));
		P.Cooldown = std::max(0.3, AeNum(O, "recharge", P.Cooldown));
		P.RetreatDist = AeNum(O, "distance_retrait", P.RetreatDist);
		P.RetreatTime = AeNum(O, "duree_retrait", P.RetreatTime);
		P.ShotSpeed = std::max(1.0, AeNum(O, "vitesse_tir", P.ShotSpeed));
		P.Shots = std::clamp(static_cast<int>(AeNum(O, "tirs", P.Shots)), 1, 7);
		P.ShotSpread = std::clamp(AeNum(O, "ecart_tirs", P.ShotSpread), 0.0, 90.0);
		P.LeadTime = std::clamp(AeNum(O, "anticipation", P.LeadTime), 0.0, 2.0);
		P.PoiseRatio = std::clamp(AeNum(O, "equilibre", P.PoiseRatio), 0.02, 2.0);
		P.StaggerTime = std::clamp(AeNum(O, "desequilibre", P.StaggerTime), 0.1, 5.0);
		P.StaggerDrop = std::clamp(AeNum(O, "chute_desequilibre", P.StaggerDrop), 0.0, 10.0);
		P.GuardRadius = std::max(0.0, AeNum(O, "rayon_garde", P.GuardRadius));
		P.AltHigh = AeNum(O, "altitude_haute", P.AltHigh);
		P.AltLow = AeNum(O, "altitude_basse", P.AltLow);
		P.AltSwitch = std::max(0.5, AeNum(O, "changement_altitude", P.AltSwitch));
		P.DamageMult = std::clamp(AeNum(O, "mult_degats", P.DamageMult), 0.1, 3.0);
		Roles[P.Id] = P;
	}
	for (const auto& KV : J.Get("par_ennemi").Members()) if (Roles.count(KV.second.Str())) ByEnemy[KV.first] = KV.second.Str();
	for (const auto& KV : J.Get("par_ia").Members()) if (Roles.count(KV.second.Str())) ByAi[KV.first] = KV.second.Str();
	return !Roles.empty();
}

bool AirEnemyRules::IsFlyer(const std::string& EnemyId, const std::string& Ai) const {
	return ByEnemy.count(EnemyId) || ByAi.count(Ai);
}

AirEnemyProfile AirEnemyRules::For(const std::string& EnemyId, const std::string& Ai) const {
	auto It = ByEnemy.find(EnemyId);
	std::string R = It != ByEnemy.end() ? It->second : (ByAi.count(Ai) ? ByAi.at(Ai) : std::string("predateur"));
	auto Rt = Roles.find(R);
	return Rt != Roles.end() ? Rt->second : AirEnemyProfile{};
}

bool AirCoordinator::Take(int Id) {
	if (Holds(Id)) return true;
	if (static_cast<int>(Holders.size()) >= MaxAttackers) return false;
	Holders.push_back(Id);
	return true;
}
void AirCoordinator::Release(int Id) { Holders.erase(std::remove(Holders.begin(), Holders.end(), Id), Holders.end()); }
bool AirCoordinator::Holds(int Id) const { return std::find(Holders.begin(), Holders.end(), Id) != Holders.end(); }

const char* AirBrain::Name(S State) {
	switch (State) {
	case S::Hover: return "en vol";
	case S::Approach: return "approche";
	case S::Windup: return "prépare son attaque";
	case S::Strike: return "attaque";
	case S::Recover: return "se reprend";
	case S::Retreat: return "se retire";
	case S::Shoot: return "tire";
	case S::Stagger: return "déséquilibré";
	case S::Return: return "retourne à son nid";
	default: return "mort";
	}
}

void AirBrain::Setup(const AirEnemyProfile& Prof, const Vec3& HomePos, double Dmg, double MaxHpV, bool IsBoss) {
	P = Prof; Home = Guard = Pos = HomePos; Damage = Dmg * Prof.DamageMult; MaxHp = std::max(1.0, MaxHpV); Boss = IsBoss;
	St = S::Hover; T = 0; Cd = 1.0 + 0.37 * (Id % 5); Vel = {};
}

void AirBrain::Set(S N) {
	if (St == N) return;
	if (St == S::Strike || St == S::Windup) { if (N != S::Strike) ReleaseToken(); }
	St = N; T = 0;
}

void AirBrain::ReleaseToken() { if (Coord) Coord->Release(Id); }

double AirBrain::CruiseAltitude() const {
	if (P.Role == AirRole::Guardian) return HighGuard ? P.AltHigh : P.AltLow;
	return P.Altitude;
}

bool AirBrain::OnDamaged(double Dmg) {
	if (St == S::Dead) return false;
	Aggro = true;
	if (St == S::Hover || St == S::Return) Set(S::Approach);
	if (PoiseT <= 0.0) PoiseAcc = 0.0;
	PoiseT = 3.0;
	PoiseAcc += Dmg;
	if (PoiseAcc >= MaxHp * P.PoiseRatio * (Boss ? 3.0 : 1.0)) { PoiseAcc = 0.0; Stagger(P.StaggerTime); return true; }
	return false;
}

void AirBrain::Stagger(double Seconds) {
	if (St == S::Dead) return;
	ReleaseToken();
	StaggerT = Seconds * (Boss ? 0.5 : 1.0);
	St = S::Stagger; T = 0;
	Vel = Vel * 0.3 + Vec3{0, 0, -P.StaggerDrop / std::max(0.2, StaggerT)};   // perd de l'altitude : ouverture pour les armes de mêlée
}

bool AirBrain::Engaged(const Vec3& Hero) const {
	if (P.Role == AirRole::Guardian && P.GuardRadius > 0.0)   // le gardien ne quitte pas sa zone
		return AeFlat(Hero, Guard) <= P.GuardRadius && (Aggro || Hero.DistanceTo(Pos) <= P.Detect);
	if (Aggro) return Hero.DistanceTo(Home) <= P.Leash + P.Detect;
	return Hero.DistanceTo(Pos) <= P.Detect;
}

Vec3 AirBrain::SteerTo(const Vec3& Goal, double MaxSpeed, double Dt) {
	Vec3 D = Goal - Pos;
	const double L = D.Length();
	Vec3 Want = L > 0.05 ? D * (std::min(MaxSpeed, L * 2.5) / L) : Vec3{};
	Vec3 Dv = Want - Vel;
	const double Dl = Dv.Length(), Mx = P.Accel * Dt;
	if (Dl > Mx) Dv = Dv * (Mx / Dl);
	Vel = Vel + Dv;
	return Vel;
}

Vec3 AirBrain::SlotPoint(const Vec3& Hero, double Radius) const {
	const double A = (SlotCount > 0 ? (2.0 * AePi * Slot / SlotCount) : 0.0) + Clock * 0.45;   // l'essaim tourne autour du héros
	return {Hero.X + std::cos(A) * Radius, Hero.Y + std::sin(A) * Radius, Hero.Z + 1.2 + 0.6 * std::sin(Clock * 1.7 + Slot)};
}

Vec3 AirBrain::Step(double Dt, const Vec3& Hero, const Vec3& HeroVel, bool HeroAlive, double GroundZ, double Stun, bool Dead) {
	Clock += Dt; T += Dt;
	if (Cd > 0.0) Cd -= Dt;
	if (PoiseT > 0.0) PoiseT -= Dt;
	if (Dead && St != S::Dead) { ReleaseToken(); St = S::Dead; T = 0; }
	if (St == S::Dead) {   // chute
		Vel.X *= 0.95; Vel.Y *= 0.95; Vel.Z -= 9.8 * Dt;
		Pos = Pos + Vel * Dt;
		if (Pos.Z < GroundZ + 0.3) { Pos.Z = GroundZ + 0.3; Vel = {}; }
		return Pos;
	}
	if (P.Role == AirRole::Guardian && P.AltSwitch > 0.0 && std::fmod(Clock, P.AltSwitch * 2.0) < Dt) HighGuard = !HighGuard;
	const double Cruise = GroundZ + CruiseAltitude();
	auto Face = [this](const Vec3& D) { const Vec3 N = Vec3{D.X, D.Y, 0}.Normalized(); if (N.Length() > 0.0) Facing = N; };

	if (Stun > 0.0 && St != S::Stagger) { ReleaseToken(); St = S::Stagger; T = 0; StaggerT = std::max(StaggerT, Stun); }
	if (St == S::Stagger) {
		Vel.X *= 0.9; Vel.Y *= 0.9; Vel.Z = std::max(-6.0, Vel.Z - 2.0 * Dt);
		Pos = Pos + Vel * Dt;
		if (Pos.Z < GroundZ + 0.6) { Pos.Z = GroundZ + 0.6; Vel.Z = 0; }
		if (T >= StaggerT) { Set(S::Approach); Cd = std::max(Cd, 0.6); }
		return Pos;
	}

	const bool Fight = HeroAlive && Engaged(Hero);
	if (!Fight && St != S::Hover && St != S::Return) { ReleaseToken(); Aggro = false; Set(S::Return); }
	if (Pos.DistanceTo(Home) > P.Leash && St != S::Return) { ReleaseToken(); Aggro = false; Set(S::Return); }

	switch (St) {
	case S::Hover: {
		const Vec3 Orbit{Home.X + std::cos(Clock * 0.6 + Id) * 2.5, Home.Y + std::sin(Clock * 0.6 + Id) * 2.5, Cruise + 0.4 * std::sin(Clock * 1.3)};
		SteerTo(Orbit, P.Speed * 0.4, Dt);
		Face(Vel);
		if (Fight) Set(S::Approach);
		break;
	}
	case S::Return: {
		const Vec3 Goal{Home.X, Home.Y, Cruise};
		SteerTo(Goal, P.Speed, Dt); Face(Vel);
		if (Pos.DistanceTo(Goal) < 1.5) Set(S::Hover);
		else if (Fight && Pos.DistanceTo(Home) < P.Leash * 0.7) Set(S::Approach);
		break;
	}
	case S::Approach: {
		const Vec3 Pred = Hero + HeroVel * P.LeadTime;
		Vec3 Goal;
		const double Dist = Pos.DistanceTo(Hero);
		switch (P.Role) {
		case AirRole::Shooter: {   // garde ses distances, tourne autour du héros, monte au-dessus de lui
			Vec3 Away = Vec3{Pos.X - Hero.X, Pos.Y - Hero.Y, 0}.Normalized();
			if (Away.Length() <= 0.0) Away = {1, 0, 0};
			const Vec3 Side{-Away.Y, Away.X, 0};
			Goal = Hero + Away * P.KeepDist + Side * (2.0 * std::sin(Clock * 0.8 + Id));
			Goal.Z = std::max(Cruise, Hero.Z + 2.5);
			break;
		}
		case AirRole::Swarm: Goal = SlotPoint(Hero, P.KeepDist); break;
		case AirRole::Guardian: {   // s'interpose entre le héros et le centre de sa zone
			const Vec3 Mid = (Hero + Guard) * 0.5;
			Goal = {Mid.X, Mid.Y, Cruise};
			break;
		}
		case AirRole::Interceptor: {   // coupe la trajectoire : vise la position future du héros
			Goal = Pred + Vec3{0, 0, 1.5};
			break;
		}
		default: {   // prédateur, lourd : se place au-dessus du héros
			Vec3 Back = Vec3{Pos.X - Hero.X, Pos.Y - Hero.Y, 0}.Normalized();
			if (Back.Length() <= 0.0) Back = {1, 0, 0};
			Goal = Hero + Back * P.KeepDist;
			Goal.Z = std::max(Cruise, Hero.Z + 2.0);
			break;
		}
		}
		if (Goal.Z < GroundZ + 0.8) Goal.Z = GroundZ + 0.8;
		SteerTo(Goal, P.Speed, Dt);
		Face(Hero - Pos);
		const bool InRange = P.Role == AirRole::Shooter ? Dist <= P.KeepDist + 4.0 : Dist <= P.KeepDist + 2.5;
		if (Cd <= 0.0 && InRange) {
			const bool Token = !Coord || Coord->Take(Id);
			if (Token) { StrikeAim = P.Role == AirRole::Interceptor ? Pred : Hero; Set(S::Windup); }
		}
		break;
	}
	case S::Windup: {   // annonce : l'ennemi s'immobilise et se tourne vers sa cible
		Vel = Vel * std::pow(0.02, Dt);
		Face(Hero - Pos);
		StrikeAim = P.Role == AirRole::Interceptor ? Hero + HeroVel * P.LeadTime : Hero;
		if (T >= P.Windup) {
			if (P.Role == AirRole::Shooter) {
				Set(S::Shoot);
			} else {
				StrikeDir = (StrikeAim - Pos).Normalized();
				if (StrikeDir.Length() <= 0.0) StrikeDir = Facing;
				StrikeHit = false; St = S::Strike; T = 0;
			}
		}
		break;
	}
	case S::Shoot: {
		if (OnShoot) {
			const Vec3 D = (StrikeAim - Pos).Normalized();
			for (int i = 0; i < P.Shots; ++i) {
				const double K = P.Shots == 1 ? 0.0 : (static_cast<double>(i) / (P.Shots - 1)) * 2.0 - 1.0;
				const double A = K * P.ShotSpread * 0.5 * AePi / 180.0;
				const Vec3 R{D.X * std::cos(A) - D.Y * std::sin(A), D.X * std::sin(A) + D.Y * std::cos(A), D.Z};
				OnShoot(Pos, R, P.ShotSpeed);
			}
		}
		++Volleys;
		ReleaseToken();
		Cd = P.Cooldown;
		St = S::Recover; T = 0;
		break;
	}
	case S::Strike: {   // assaut : plongée ou percée en ligne, un seul coup par assaut
		Vel = StrikeDir * P.StrikeSpeed;
		if (!StrikeHit && Pos.DistanceTo(Hero) <= P.Reach) {
			StrikeHit = true; ++Strikes;
			if (OnStrike) OnStrike(AirStrike{Damage, P.Color, P.Role == AirRole::Heavy ? "lourd" : "assaut"});
		}
		if (Pos.Z + Vel.Z * Dt < GroundZ + 0.5) Vel.Z = 0.0;
		if (T >= P.StrikeTime || StrikeHit) {
			ReleaseToken();
			Cd = P.Cooldown;
			St = S::Recover; T = 0;
		}
		break;
	}
	case S::Recover: {   // fenêtre d'ouverture après l'attaque
		Vel = Vel * std::pow(0.05, Dt);
		if (T >= P.Recover) {
			if (P.RetreatTime > 0.0 && P.Role != AirRole::Heavy && P.Role != AirRole::Shooter) Set(S::Retreat);
			else Set(S::Approach);
		}
		break;
	}
	case S::Retreat: {   // prédateur, intercepteur, essaim : se retire puis revient
		Vec3 Away = Vec3{Pos.X - Hero.X, Pos.Y - Hero.Y, 0}.Normalized();
		if (Away.Length() <= 0.0) Away = Facing * -1.0;
		Vec3 Goal = Hero + Away * P.RetreatDist; Goal.Z = std::max(Cruise + 1.5, Hero.Z + 3.0);
		if (P.Role == AirRole::Guardian) { Goal = {Guard.X, Guard.Y, Cruise}; }
		SteerTo(Goal, P.Speed * 1.2, Dt);
		Face(Vel);
		if (T >= P.RetreatTime) Set(S::Approach);
		break;
	}
	default: break;
	}
	Pos = Pos + Vel * Dt;
	if (Pos.Z < GroundZ + 0.5) { Pos.Z = GroundZ + 0.5; if (Vel.Z < 0) Vel.Z = 0; }
	return Pos;
}

void AirShots::Shoot(const Vec3& From, const Vec3& Dir, double Speed, double Dmg, const std::string& Color) {
	AirShot S; S.Pos = From; S.Vel = Dir.Normalized() * Speed; S.Dmg = Dmg; S.Color = Color;
	if (S.Vel.Length() <= 0.0) return;
	Items.push_back(S);
}

void AirShots::Step(double Dt, const Vec3& Hero, double HeroR, double HeroHalf, const std::function<void(const AirShot&)>& Hit) {
	for (AirShot& S : Items) {
		if (S.Done) continue;
		S.Life -= Dt;
		S.Pos = S.Pos + S.Vel * Dt;
		if (S.Life <= 0.0 || (IsSolid && IsSolid(S.Pos))) { S.Done = true; continue; }
		// héros : capsule verticale (rayon HeroR, demi-hauteur HeroHalf)
		const double Dz = std::max(0.0, std::fabs(S.Pos.Z - Hero.Z) - HeroHalf);
		const double Dxy = (S.Pos.XY() - Hero.XY()).Length();
		if (std::sqrt(Dz * Dz + Dxy * Dxy) <= HeroR + S.R) { S.Done = true; if (Hit) Hit(S); }
	}
	Items.erase(std::remove_if(Items.begin(), Items.end(), [](const AirShot& S) { return S.Done; }), Items.end());
}

} // namespace velorne
