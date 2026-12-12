#include "VelorneAerial.h"
#include "VelorneHero.h"
#include <algorithm>
#include <cmath>

namespace velorne {

namespace {
double AirNum(const Json& O, const char* K, double Def) { const Json& V = O.Get(K); return V.IsNumber() ? V.AsNumber() : Def; }
bool AirBool(const Json& O, const char* K, bool Def) { const Json& V = O.Get(K); return V.IsBool() ? V.AsBool() : Def; }
std::string AirStr(const Json& O, const char* K) { const Json& V = O.Get(K); return V.IsString() ? V.AsString() : std::string(); }

AerialProfile ReadProfile(const std::string& Id, const Json& O) {
	AerialProfile P; P.Id = Id;
	P.Name = AirStr(O, "nom"); if (P.Name.empty()) P.Name = Id;
	P.Text = AirStr(O, "texte");
	P.Flight = AirBool(O, "vol", false);
	const std::string H = AirStr(O, "maintien");
	P.StableHover = H != "temporaire";
	P.HoverMax = AirNum(O, "maintien_max_s", 0); P.SinkRate = AirNum(O, "perte_m_s", 0);
	P.Ceiling = AirNum(O, "plafond_m", 7); P.Climb = AirNum(O, "montee_m_s", 3); P.AirSpeed = AirNum(O, "vitesse_m_s", 5); P.Boost = AirNum(O, "acceleration", 1.5);
	const Json& C = O.Get("conso");
	P.DrainHover = AirNum(C, "maintien", 5); P.DrainMove = AirNum(C, "deplacement", 8); P.DrainBoost = AirNum(C, "acceleration", 14);
	P.DrainClimb = AirNum(C, "montee", 8); P.DrainGlide = AirNum(C, "plane", 3);
	P.GlideFall = AirNum(O, "plane_chute_m_s", 3); P.DiveSpeed = AirNum(O, "plongee_m_s", 12);
	const Json& D = O.Get("esquive");
	P.DodgeCost = AirNum(D, "cout", 0); P.DodgeDist = AirNum(D, "distance_m", 5); P.DodgeTime = std::max(0.05, AirNum(D, "duree_s", 0.3));
	P.DodgeIframes = std::min(AirNum(D, "protection_s", 0.18), P.DodgeTime);   // jamais invulnérable plus longtemps que l'esquive
	P.DodgeCooldown = AirNum(D, "recuperation_s", 0.7);
	P.DodgeUp = AirBool(D, "montante", false); P.DodgeDive = AirBool(D, "plongeante", false);
	P.Recovery = AirBool(O, "recuperation_chute", false); P.RecoveryCost = AirNum(O, "cout_recuperation", 20);
	P.Ceiling = std::max(1.0, P.Ceiling); P.GlideFall = std::max(0.3, P.GlideFall);
	return P;
}
} // namespace

bool AerialRules::LoadJson(const Json& J, std::string* Error) {
	Profiles.clear(); MagicProfile.clear();
	if (!J.IsObject()) { if (Error) *Error = "aerien.json : objet attendu"; return false; }
	Universal = AirBool(J, "vol_universel", false);
	LearnLevel = static_cast<int>(AirNum(J, "niveau_vol_appris", 15));
	LearnQuest = J.Has("mission_vol") ? J.Get("mission_vol").Str() : std::string();
	FallStunHeight = AirNum(J, "seuil_chute_m", 4.0); FallStun = AirNum(J, "etourdissement_chute_s", 0.6);
	MeleeVerticalReach = AirNum(J, "portee_verticale_corps_a_corps_m", 2.5); TakeoffRatio = AirNum(J, "decollage_reserve_min", 0.25);
	for (const auto& KV : J.Get("profils").Members()) if (KV.second.IsObject()) Profiles[KV.first] = ReadProfile(KV.first, KV.second);
	for (const auto& KV : J.Get("magies").Members()) if (KV.second.IsString() && Profiles.count(KV.second.AsString())) MagicProfile[KV.first] = KV.second.AsString();
	if (!Profiles.count("aucun") || !Profiles.count("appris")) { if (Error) *Error = "aerien.json : profils « aucun » et « appris » requis"; return false; }
	return true;
}

AerialProfile AerialRules::ProfileFor(const std::string& Magic, int Level) const {
	auto Get = [this](const std::string& Id) { auto It = Profiles.find(Id); return It == Profiles.end() ? AerialProfile() : It->second; };
	AerialProfile Own = Get("aucun");
	if (!Magic.empty()) { auto It = MagicProfile.find(Magic); if (It != MagicProfile.end()) Own = Get(It->second); }
	if (Own.Flight) return Own;
	if (Universal && Profiles.count("universel")) {   // lévitation d'avant pour tous (aucune capacité retirée)
		AerialProfile U = Get("universel");
		U.GlideFall = std::min(U.GlideFall, Own.GlideFall);
		if (Own.Recovery) { U.Recovery = true; U.RecoveryCost = std::min(U.RecoveryCost, Own.RecoveryCost); }
		return U;
	}
	const bool CanLearn = LearnQuest.empty() ? Level >= LearnLevel : Learned;   // vol appris par la mission spéciale (sinon par le niveau)
	if (Magic.empty() || !CanLearn) return Own;
	// vol appris : la magie garde ses particularités (plané, rattrapage de chute) ; le vol vient de l'apprentissage
	AerialProfile L = Get("appris");
	L.GlideFall = std::min(L.GlideFall, Own.GlideFall);
	L.DrainGlide = std::min(L.DrainGlide, Own.DrainGlide);
	if (Own.Recovery) { L.Recovery = true; L.RecoveryCost = std::min(L.RecoveryCost, Own.RecoveryCost); }
	if (Own.Id != "aucun") { L.Id = Own.Id + "+appris"; L.Name = Own.Name + " et vol appris"; }
	return L;
}

const char* AerialMotion::Name(AirState S) {
	switch (S) {
	case AirState::Ground: return "au sol";
	case AirState::Ascension: return "ascension";
	case AirState::Hover: return "maintien";
	case AirState::Dive: return "plongée";
	case AirState::Dodge: return "esquive aérienne";
	case AirState::Glide: return "chute contrôlée";
	default: return "chute";
	}
}

void AerialMotion::SetProfile(const AerialProfile& Np) {
	const bool WasFlight = P.Flight;
	P = Np;
	if (Flying() && !P.Flight) { St = AirState::Glide; Message = "Vol impossible avec cette magie : chute contrôlée"; }
	else if (!WasFlight && P.Flight && P.Id.find("appris") != std::string::npos) Message = "Tu as appris à voler (touche V, Espace maintenu en l'air)";
}

bool AerialMotion::Takeoff(bool OnFloor, double Z, HeroStamina& E) {
	if (Flying()) return false;
	if (!P.Flight) { Message = "Ta magie ne permet pas de voler"; return false; }
	if (Forbidden) { Message = "Vol impossible ici"; return false; }
	if (E.Exhausted || E.Value < E.Max * TakeoffRatio) { Message = "Pas assez d'énergie de lévitation pour décoller"; return false; }
	(void)OnFloor;
	St = AirState::Ascension; HoverT = 0; FallTopZ = Z;
	return true;
}

void AerialMotion::Toggle(bool OnFloor, double Z, HeroStamina& E) {
	if (Flying()) { St = AirState::Glide; FallTopZ = Z; Message = "Fin du vol : chute contrôlée"; return; }
	Takeoff(OnFloor, Z, E);
}

void AerialMotion::LeaveGround(double Z) { if (St == AirState::Ground) { St = AirState::Fall; FallTopZ = Z; } }

double AerialMotion::Dodge(int Dir, HeroStamina& E) {
	if (!Flying() || St == AirState::Dodge || !P.CanDodge() || DodgeCd > 0.0) return -1.0;
	if (Dir == 1 && !P.DodgeUp) Dir = 0;
	if (Dir == 2 && !P.DodgeDive) Dir = 0;
	if (!E.Spend(P.DodgeCost)) { Message = "Pas assez d'énergie pour esquiver en vol"; return -1.0; }
	const double V = P.DodgeDist / P.DodgeTime;
	St = AirState::Dodge; DodgeT = P.DodgeTime; Iframes = P.DodgeIframes; DodgeCd = P.DodgeCooldown + P.DodgeTime;
	DodgeVz = Dir == 1 ? V * 0.8 : (Dir == 2 ? -V * 0.8 : 0.0);
	return Dir == 0 ? V : V * 0.6;
}

double AerialMotion::DrainNow(const AirInput& In) const {
	switch (St) {
	case AirState::Ascension: return P.DrainClimb;
	case AirState::Hover: return In.Boost && In.Moving ? P.DrainBoost : (In.Moving ? P.DrainMove : P.DrainHover);
	case AirState::Dive: return P.DrainHover;
	case AirState::Glide: return P.DrainGlide;
	default: return 0.0;
	}
}

double AerialMotion::SecondsLeft(const HeroStamina& E, const AirInput& In) const {
	const double D = DrainNow(In);
	return D > 0.0 ? E.Value / D : -1.0;
}

double AerialMotion::Step(double Dt, const AirInput& In, HeroStamina& E, double FallStunHeight, double FallStun, double& LandStun) {
	LandStun = 0;
	Clock += Dt;
	DodgeCd = std::max(0.0, DodgeCd - Dt); Iframes = std::max(0.0, Iframes - Dt);
	auto Land = [&](bool Subie) {
		const double H = FallTopZ - In.Z;
		if (Subie && H >= FallStunHeight) { LandStun = FallStun; Message = "Chute subie : réception difficile"; }
		St = AirState::Ground; HoverT = 0;
	};
	auto ToFall = [&](const char* Why) { St = AirState::Fall; FallTopZ = std::max(FallTopZ, In.Z); if (Why) Message = Why; };
	if (Flying() && Forbidden) { St = AirState::Glide; FallTopZ = In.Z; Message = "Zone interdite au vol : descente"; }
	switch (St) {
	case AirState::Ground:
		if (!In.OnFloor) LeaveGround(In.Z);
		return 0.0;
	case AirState::Dodge:
		DodgeT -= Dt;
		if (DodgeT <= 0.0) { St = AirState::Hover; DodgeVz = 0; }
		if (In.OnFloor && DodgeVz < 0.0) { Land(false); return 0.0; }
		return (In.Altitude >= P.Ceiling && DodgeVz > 0.0) ? 0.0 : DodgeVz;
	case AirState::Ascension:
		if (!In.Up || In.Altitude >= P.Ceiling) { St = AirState::Hover; HoverT = 0; return 0.0; }
		if (!E.Drain(P.DrainClimb, Dt)) { ToFall("Énergie de lévitation épuisée : chute"); return -1.0; }
		return Dt > 0.0 ? std::min(P.Climb, (P.Ceiling - In.Altitude) / Dt) : P.Climb;   // pas de dépassement du plafond
	case AirState::Hover: {
		if (In.Up && !In.Attacking && In.Altitude < P.Ceiling) { St = AirState::Ascension; return P.Climb; }
		if (In.Down && In.Boost && In.Altitude > 0.3) { St = AirState::Dive; return -P.DiveSpeed; }
		if (!E.Drain(DrainNow(In), Dt)) { ToFall("Énergie de lévitation épuisée : chute"); return -1.0; }
		if (In.OnFloor && In.Down) { Land(false); return 0.0; }
		if (In.Down) return -P.Climb;                                   // descente contrôlée
		if (In.Attacking) return 0.0;                                    // suspension pendant une attaque
		HoverT += Dt;
		if (!P.StableHover && HoverT > P.HoverMax) return -P.SinkRate;  // maintien temporaire : perte progressive d'altitude
		return In.Altitude >= P.Ceiling - 0.05 ? std::min(0.0, std::sin(Clock * 3.3) * 0.15) : std::sin(Clock * 3.3) * 0.15;
	}
	case AirState::Dive:
		if (In.OnFloor) { Land(false); return 0.0; }
		if (!In.Down) { St = AirState::Hover; return 0.0; }
		E.Drain(P.DrainHover, Dt);
		return -P.DiveSpeed;
	case AirState::Glide:
		if (In.OnFloor) { Land(false); return 0.0; }
		if (P.Flight && In.Up && E.Value >= E.Max * TakeoffRatio && !E.Exhausted) { St = AirState::Ascension; return P.Climb; }   // reprise du vol
		if (!E.Drain(P.DrainGlide, Dt)) { ToFall("Énergie de lévitation épuisée : chute"); return -1.0; }
		return -P.GlideFall;
	case AirState::Fall:
		if (In.OnFloor) { Land(true); return 0.0; }
		FallTopZ = std::max(FallTopZ, In.Z);
		if (In.Up && In.Falling && !E.Exhausted && E.Value > 0.0) {
			// Espace maintenu au sommet du saut : les magies qui volent prennent leur envol (saut suivi d'une ascension)
			if (P.Flight && !Forbidden && E.Value >= E.Max * TakeoffRatio) { St = AirState::Ascension; HoverT = 0; return P.Climb; }
			// rattrapage : les profils qui le permettent payent un coût fixe ; sinon Espace maintenu = chute contrôlée (plané)
			if (P.Recovery && FallTopZ - In.Z > 1.0) { if (E.Spend(P.RecoveryCost)) { St = AirState::Glide; FallTopZ = In.Z; Message = "Chute rattrapée"; return -P.GlideFall; } }
			else { St = AirState::Glide; FallTopZ = In.Z; return -P.GlideFall; }
		}
		return -99.0;   // chute libre : la gravité du moteur s'applique
	}
	return 0.0;
}

} // namespace velorne
