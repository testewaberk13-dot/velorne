#include "VelorneAirBoss.h"
#include <algorithm>
#include <cmath>

namespace velorne {

namespace { double AbNum(const Json& O, const char* K, double Def) { return O.Has(K) ? O.Get(K).ToFloat() : Def; } }

bool AirBossDef::AirPhase(int Phase) const { return std::find(AirPhases.begin(), AirPhases.end(), Phase) != AirPhases.end(); }

bool AirBossRules::LoadJson(const Json& J, std::string* Error) {
	if (!J.IsObject() || !J.Get("boss").IsObject()) { if (Error) *Error = "objet « boss » absent"; return false; }
	Bosses.clear();
	for (const auto& KV : J.Get("boss").Members()) {
		const Json& O = KV.second;
		AirBossDef D; D.Id = KV.first;
		for (const Json& P : O.Get("phases_aeriennes").Items()) D.AirPhases.push_back(static_cast<int>(P.ToInt()));
		D.Altitude = std::clamp(AbNum(O, "altitude", D.Altitude), 2.0, 30.0);
		D.Climb = std::max(0.5, AbNum(O, "montee", D.Climb));
		D.Descent = std::max(0.5, AbNum(O, "descente", D.Descent));
		D.DiveWindup = std::max(0.9, AbNum(O, "annonce_plongee", D.DiveWindup));   // équité : au moins 0,9 s
		D.DiveSpeed = std::max(4.0, AbNum(O, "vitesse_plongee", D.DiveSpeed));
		D.DiveReach = std::max(0.5, AbNum(O, "portee_plongee", D.DiveReach));
		D.DiveMult = std::clamp(AbNum(O, "mult_plongee", D.DiveMult), 0.1, 2.0);
		D.DiveCooldown = std::max(2.0, AbNum(O, "recharge_plongee", D.DiveCooldown));
		D.DiveLow = std::max(0.5, AbNum(O, "fenetre_apres_plongee", D.DiveLow));
		D.Grounded = std::max(0.5, AbNum(O, "contre_au_sol", D.Grounded));
		D.AntiAirDelay = std::max(1.0, AbNum(O, "riposte_apres", D.AntiAirDelay));
		D.AntiAirWindup = std::max(0.9, AbNum(O, "annonce_riposte", D.AntiAirWindup));
		D.AntiAirRadius = std::max(0.5, AbNum(O, "rayon_riposte", D.AntiAirRadius));
		D.AntiAirMult = std::clamp(AbNum(O, "mult_riposte", D.AntiAirMult), 0.1, 2.0);
		D.AntiAirCooldown = std::max(2.0, AbNum(O, "recharge_riposte", D.AntiAirCooldown));
		Bosses[D.Id] = D;
	}
	return true;
}

const AirBossDef* AirBossRules::Find(const std::string& BossFile) const {
	std::string K = BossFile;
	if (K.size() > 5 && K.substr(K.size() - 5) == ".json") K = K.substr(0, K.size() - 5);
	auto It = Bosses.find(K);
	return It == Bosses.end() ? nullptr : &It->second;
}

const char* AirBossLayer::ModeName(Mode Md) {
	switch (Md) {
	case Mode::Rising: return "s'envole";
	case Mode::Air: return "en vol";
	case Mode::DiveWindup: return "prépare une plongée";
	case Mode::Diving: return "plonge";
	case Mode::Low: return "à portée";
	case Mode::Landing: return "se pose";
	case Mode::Grounded: return "cloué au sol";
	default: return "au sol";
	}
}

bool AirBossLayer::VolumesReach(double HeroAlt) const {
	if (Alt > 1.0) return HeroAlt <= Alt + 2.0;   // souffle depuis le ciel : atteint tout ce qui est sous le boss (et un peu au-dessus)
	return HeroAlt <= D.GroundReach;
}

bool AirBossLayer::OnParry() {
	if (M != Mode::Diving && M != Mode::DiveWindup) return false;
	if (M == Mode::DiveWindup) return false;   // seule la plongée elle-même se pare
	M = Mode::Grounded; T = 0; ++Counters;
	return true;
}

AirBossLayer::Out AirBossLayer::Step(double Dt, int Phase, boss::Etat Etat, const Vec2& Boss, const Vec2& Hero, double HeroAlt) {
	Out O;
	T += Dt;
	if (DiveCd > 0.0) DiveCd -= Dt;
	if (AntiAirCd > 0.0) AntiAirCd -= Dt;
	const bool Dead = Etat == boss::Etat::Mort;
	const bool WantAir = !Dead && D.AirPhase(Phase) && Etat != boss::Etat::Chancelle && Etat != boss::Etat::Recuperation;
	auto Toward = [&](double Goal, double Rate) {
		if (Alt < Goal) Alt = std::min(Goal, Alt + Rate * Dt); else Alt = std::max(Goal, Alt - Rate * Dt);
	};

	switch (M) {
	case Mode::Ground:
		Toward(0.0, D.Descent);
		if (WantAir) { M = Mode::Rising; T = 0; O.Messages.push_back("prend son envol"); }
		break;
	case Mode::Rising:
		Toward(D.Altitude, D.Climb);
		if (!WantAir) { M = Mode::Landing; T = 0; }
		else if (Alt >= D.Altitude - 0.01) { M = Mode::Air; T = 0; }
		break;
	case Mode::Air:
		Toward(D.Altitude, D.Climb);
		if (!WantAir) { M = Mode::Landing; T = 0; O.Messages.push_back("redescend : fenêtre d'attaque"); }
		else if (DiveCd <= 0.0 && Etat == boss::Etat::Respiration) {
			M = Mode::DiveWindup; T = 0; DiveTo = Hero; O.Messages.push_back("se prépare à plonger");
		}
		break;
	case Mode::DiveWindup:   // annonce : le point d'impact suit le héros puis se fige 0,3 s avant la fin
		if (T < D.DiveWindup - 0.3) DiveTo = Hero;
		O.Telegraph = true; O.TelegraphAt = DiveTo; O.TelegraphR = D.DiveReach;
		if (T >= D.DiveWindup) { M = Mode::Diving; T = 0; DiveFrom = Boss; DiveFromAlt = Alt; DiveHitDone = false; ++Dives; }
		break;
	case Mode::Diving: {
		const double Dist = std::max(0.5, std::hypot((DiveTo - DiveFrom).Length(), DiveFromAlt));
		const double K = std::min(1.0, T * D.DiveSpeed / Dist);
		O.HasPos = true; O.Pos = DiveFrom.Lerp(DiveTo, K);
		Alt = DiveFromAlt * (1.0 - K) + 0.5 * K;
		if (!DiveHitDone && K >= 0.85) {
			DiveHitDone = true;
			if ((Hero - DiveTo).Length() <= D.DiveReach && HeroAlt <= Alt + 2.5) O.Hits.push_back({D.DiveMult, "Plongée"});
		}
		if (K >= 1.0) { M = Mode::Low; T = 0; DiveCd = D.DiveCooldown; O.Messages.push_back("reste à portée après sa plongée"); }
		break;
	}
	case Mode::Low:   // fenêtre d'attaque après une plongée
		Toward(0.5, D.Descent);
		if (T >= D.DiveLow) { M = WantAir ? Mode::Rising : Mode::Ground; T = 0; }
		break;
	case Mode::Grounded:   // contre : cloué au sol
		Toward(0.0, D.Descent * 2.0);
		if (T >= D.Grounded) { M = WantAir ? Mode::Rising : Mode::Ground; T = 0; DiveCd = std::max(DiveCd, D.DiveCooldown); }
		break;
	case Mode::Landing:
		Toward(0.0, D.Descent);
		if (Alt <= 0.01) { M = Mode::Ground; T = 0; }
		else if (WantAir && T > 1.0) { M = Mode::Rising; T = 0; }
		break;
	}

	// riposte anti-aérienne : un héros qui reste hors d'atteinte au-dessus d'un boss au sol reçoit une colonne annoncée
	const bool TooHigh = !Dead && Alt <= 1.0 && HeroAlt > D.GroundReach;
	HighT = TooHigh ? HighT + Dt : 0.0;
	if (!AntiPending && HighT >= D.AntiAirDelay && AntiAirCd <= 0.0) { AntiPending = true; AntiAt = Hero; AntiT = 0.0; O.Messages.push_back("vise le ciel"); }
	if (AntiPending) {
		AntiT += Dt;
		O.Telegraph = true; O.TelegraphAt = AntiAt; O.TelegraphR = D.AntiAirRadius;
		if (AntiT >= D.AntiAirWindup) {
			AntiPending = false; AntiAirCd = D.AntiAirCooldown; HighT = 0.0; ++AntiAirs;
			if ((Hero - AntiAt).Length() <= D.AntiAirRadius) O.Hits.push_back({D.AntiAirMult, "Colonne ascendante"});
		}
	}
	O.Altitude = Alt;
	return O;
}

} // namespace velorne
