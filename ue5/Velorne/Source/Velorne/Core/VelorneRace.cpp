#include "VelorneRace.h"
#include <algorithm>

namespace velorne {

static std::vector<RaceDef>& RacesMut() { static std::vector<RaceDef> R; return R; }
const std::vector<RaceDef>& Races() { return RacesMut(); }
std::string DefaultRaceId() { return "humain"; }

int LoadRaces(const std::string& Text)
{
	Json J; if (!Json::Parse(Text, J) || !J.IsArray()) return 0;
	std::vector<RaceDef>& V = RacesMut(); V.clear();
	for (const Json& E : J.Items()) {
		RaceDef R; R.Id = E.Get("id").AsString(); if (R.Id.empty()) continue;
		R.Name = E.Get("display_name").AsString(); R.Origin = E.Get("origin").AsString();
		for (const Json& T : E.Get("traits").Items()) R.Traits.push_back(T.AsString());
		for (const Json& T : E.Get("weaknesses").Items()) R.Weaknesses.push_back(T.AsString());
		for (const auto& KV : E.Get("resistances").Members()) R.Resist[KV.first] = KV.second.ToFloat();
		const Json X = E.Get("extra"); R.Short = X.Get("short").AsString();
		const Json A = X.Get("active"); R.ActiveId = A.Get("id").AsString(); R.ActiveName = A.Get("n").AsString(); R.ActiveDesc = A.Get("desc").AsString(); R.Cd = A.Get("cd").ToFloat();
		const Json M = X.Get("mods");
		R.ModAtk = M.Get("atk").ToFloat(); R.ModMag = M.Get("mag").ToFloat(); R.ModDefP = M.Get("defP").ToFloat(); R.ModMaxHp = M.Get("maxhp").ToFloat(); R.ModMaxMp = M.Get("maxmp").ToFloat();
		R.ModSpd = M.Get("spd").ToFloat(); R.ModCrit = M.Get("crit").ToFloat(); R.ModAcc = M.Get("acc").ToFloat(); R.ModRegenHp = M.Get("regenHp").ToFloat(); R.ModStatusRes = M.Get("statusRes").ToFloat();
		const Json Fl = X.Get("flags");
		if (Fl.Has("xpMul")) R.XpMul = Fl.Get("xpMul").ToFloat();
		if (Fl.Has("staRegen")) R.StaRegen = Fl.Get("staRegen").ToFloat();
		if (Fl.Has("masteryMul")) R.MasteryMul = Fl.Get("masteryMul").ToFloat();
		R.DarkBonus = Fl.Get("darkBonus").ToFloat(); R.KillMana = Fl.Get("killMana").ToFloat(); R.CritHeal = Fl.Get("critHeal").ToFloat();
		if (M.Has("critHeal")) R.CritHeal = M.Get("critHeal").ToFloat();
		V.push_back(R);
	}
	return static_cast<int>(V.size());
}

const RaceDef* FindRace(const std::string& Id) { for (const RaceDef& R : RacesMut()) if (R.Id == Id) return &R; return nullptr; }

RaceBonus BonusFor(const RaceDef& R)
{
	RaceBonus B;
	B.Hp = R.ModMaxHp * (600.0 / 90.0); B.Mp = R.ModMaxMp * 2.0;
	B.PhysPct = R.ModAtk; B.MagPct = R.ModMag; B.DefPct = R.ModDefP; B.SpeedPct = R.ModSpd / 92.0 * 100.0;
	B.CritAdd = R.ModCrit; B.RegenHp = R.ModRegenHp * 2.0; B.StatusRes = R.ModStatusRes;
	B.XpMul = R.XpMul; B.StaRegen = R.StaRegen; B.DarkBonus = R.DarkBonus; B.KillMana = R.KillMana; B.CritHeal = R.CritHeal;
	return B;
}

static double DurationOf(const std::string& Id)
{
	// durées du jeu 3D : Détermination 8 s, Pas sylvestre 6 s, Rage 8 s, Mue 5 s, Pacte 10 s
	if (Id == "humain") return 8; if (Id == "elfe") return 6; if (Id == "orc") return 8; if (Id == "lezard") return 5; if (Id == "demi_demon") return 10; return 8;
}

double RaceState::Duration() const { return DurationOf(Id); }

bool RaceState::Activate(double& HpCostPct)
{
	HpCostPct = 0; const RaceDef* R = FindRace(Id);
	if (CdT > 0 || ActiveT > 0 || !R) return false;
	ActiveT = Duration(); CdT = R->Cd;
	if (Id == "demi_demon") HpCostPct = 15;
	if (Id == "lezard") { HealT = ActiveT; CuresPoison = true; }
	return true;
}

double RaceState::Step(double Dt)
{
	double Heal = 0;
	if (HealT > 0) { const double T = std::min(Dt, HealT); Heal = 30.0 / 5.0 * T; HealT -= T; }   // 30 % des PV en 5 s
	ActiveT = std::max(0.0, ActiveT - Dt); CdT = std::max(0.0, CdT - Dt);
	return Heal;
}

double RaceState::AtkPct() const { if (!Active()) return 0; if (Id == "humain") return 0.20; if (Id == "orc") return 0.30; if (Id == "demi_demon") return 0.15; return 0; }
double RaceState::MagPct() const { if (!Active()) return 0; if (Id == "humain") return 0.20; if (Id == "demi_demon") return 0.35; return 0; }
double RaceState::SpeedPct() const { return Active() && Id == "elfe" ? 0.35 : 0; }
bool RaceState::InfiniteStamina() const { return Active() && Id == "humain"; }
bool RaceState::DodgeFree() const { return Active() && Id == "elfe"; }
bool RaceState::NoKnockback() const { return Active() && Id == "orc"; }

Json RaceState::ToJson() const { Json J = Json::MakeObject(); J.Set("race", Id); J.Set("cd", CdT); return J; }
void RaceState::FromJson(const Json& J)
{
	*this = RaceState(); const std::string R = J.Get("race").AsString();
	if (FindRace(R)) Id = R;
	CdT = std::max(0.0, J.Get("cd").ToFloat());
}

}   // namespace velorne
