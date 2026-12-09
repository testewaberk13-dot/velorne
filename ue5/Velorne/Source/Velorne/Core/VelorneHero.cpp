#include "VelorneHero.h"
#include <algorithm>
#include <cmath>

namespace velorne {

bool HeroStamina::Spend(double c) {
	if (Exhausted || Value < c) return false;
	Value -= c; SinceUse = 0; if (Value <= 0.0) Exhausted = true;
	return true;
}
bool HeroStamina::Drain(double perS, double dt) {
	if (Exhausted || Value <= 0.0) return false;
	Value = std::max(0.0, Value - perS * dt); SinceUse = 0; Draining = true;
	if (Value <= 0.0) Exhausted = true;
	return !Exhausted;
}
void HeroStamina::Step(double dt) {
	if (!Draining) SinceUse += dt;
	Draining = false;
	if (SinceUse >= RegenDelay && Value < Max) Value = std::min(Max, Value + Regen * dt);
	if (Exhausted && Value >= Max * RecoverRatio) Exhausted = false;
}

double HeroHealth::Damage(double d) {
	if (Value <= 0.0) return 0.0;
	const double before = Value;
	Value = std::max(0.0, Value - d); SinceHit = 0;
	return before - Value;
}
void HeroHealth::Heal(double h) { if (Value > 0.0) Value = std::min(Max, Value + h); }
void HeroHealth::Step(double dt) {
	SinceHit += dt;
	if (Value > 0.0 && Value < Max && SinceHit >= RegenDelay) Value = std::min(Max, Value + Regen * dt);
}

void HeroStatus::Apply(const std::string& name, double duration) {
	double& e = Effects[name]; e = std::max(e, duration);
}
bool HeroStatus::Has(const std::string& name) const {
	auto it = Effects.find(name); return it != Effects.end() && it->second > 0.0;
}
double HeroStatus::SpeedMult() const {
	if (Has("stun") || Has("root")) return 0.0;
	return (Has("slow") ? 0.5 : 1.0) * (Has("eau") ? 0.6 : 1.0);
}
void HeroStatus::Step(double dt, HeroHealth& health) {
	for (auto it = Effects.begin(); it != Effects.end();) {
		it->second -= dt;
		if (it->first == "burn" && it->second > 0.0) health.Damage(BurnDps * dt);
		if (it->second <= 0.0) it = Effects.erase(it); else ++it;
	}
}

const char* HeroLevitation::Name(State s) {
	switch (s) { case State::Ground: return "au sol"; case State::Takeoff: return "décollage"; case State::Hover: return "lévitation"; default: return "descente planée"; }
}
void HeroLevitation::Set(State s) { if (s != St) { St = s; Message = std::string("Vol : ") + Name(s); } }
bool HeroLevitation::TryTakeoff(bool onFloor, double z, HeroStamina& sta) {
	if (St != State::Ground) return false;
	if (!onFloor) { Message = "Lévitation : il faut partir du sol"; return false; }
	if (Forbidden) { Message = "Lévitation impossible ici"; return false; }
	if (sta.Exhausted || sta.Value < sta.Max * MinStaminaRatio) { Message = "Pas assez " + ResourceName + " pour léviter"; return false; }
	TakeoffZ = z; T = 0; Set(State::Takeoff);
	return true;
}
void HeroLevitation::Toggle(bool onFloor, double z, HeroStamina& sta) {
	if (St == State::Ground) TryTakeoff(onFloor, z, sta);
	else if (St == State::Hover || St == State::Takeoff) Set(State::Glide);
}
double HeroLevitation::VerticalVelocity(double dt, double z, double altitude, bool onFloor, bool up, bool down, HeroStamina& sta) {
	Clock += dt;
	switch (St) {
	case State::Takeoff:
		T += dt;
		if (!sta.Drain(DrainPerS, dt) || Forbidden) { Set(State::Glide); return -GlideFall; }
		if (T >= TakeoffTime || z >= TakeoffZ + TakeoffHeight) { Set(State::Hover); return 0.0; }
		return TakeoffHeight / TakeoffTime;
	case State::Hover: {
		if (Forbidden) { Set(State::Glide); Message = "Zone interdite au vol : descente"; return -GlideFall; }
		if (!sta.Drain(DrainPerS, dt)) { Set(State::Glide); return -GlideFall; }
		if (onFloor && down) { Set(State::Ground); return 0.0; }
		double v = 0.0;
		if (up && altitude < Ceiling) v = ClimbSpeed; else if (down) v = -ClimbSpeed;
		if (altitude >= Ceiling && v > 0.0) v = 0.0;
		return v + std::sin(Clock * 1000.0 / 300.0) * 0.15;
	}
	case State::Glide:
		if (onFloor) { Set(State::Ground); return 0.0; }
		return -GlideFall;
	default: return 0.0;
	}
}

bool HeroState::Dodge(double costMult) {
	if (!CanAct() || DodgeCd > 0.0) return false;
	if (!Stamina.Spend(HeroStamina::CostDodge * costMult * (1.0 - Prog.DodgeCostReduction()))) return false;   // Agilité : jusqu'à −20 %
	DodgeT = DodgeTime; Iframes = DodgeIframes; DodgeCd = DodgeCooldown;
	return true;
}
void HeroState::SetGuard(bool on) {
	if (on && !Guarding) {
		if (ParryLockT > 0.0) return;      // récupération après une parade ratée
		GuardT = 0; GuardHit = false;
	}
	if (!on && Guarding && !GuardHit && ParryRecovery > 0.0 && GuardT < std::max(ParryWindow, ParryNormalWindow))
		ParryLockT = ParryRecovery;         // parade dans le vide : parade ratée, pas de nouvelle garde tout de suite
	Guarding = on && CanAct();
}
bool HeroState::Jump() { return CanAct() && Stamina.Spend(HeroStamina::CostJump); }

HeroHitResult HeroState::ReceiveHit(double dmg, const std::string& color) {
	HeroDefense d;
	d.Dead = Dead(); d.Iframes = Iframes; d.Guarding = Guarding; d.InParryWindow = Guarding && GuardT <= ParryWindow * (1.0 + Prog.ParryBonus());   // Agilité : fenêtre +5 % au plus
	d.GuardMult = GuardMult; d.Stamina = Stamina.Value; d.Exhausted = Stamina.Exhausted; d.DamageTakenMult = DamageTakenMult;
	const double Window = ParryWindow * (1.0 + Prog.ParryBonus());
	d.InNormalParryWindow = Guarding && ParryNormalWindow > 0.0 && GuardT > Window && GuardT <= ParryNormalWindow * (1.0 + Prog.ParryBonus());
	d.ParryCostPerfect = ParryCostPerfect; d.ParryCostNormal = ParryCostNormal;
	d.ShieldMode = ShieldMode; d.Stability = Stability;
	// la garde du bouclier dépense la stabilité, pas l'endurance ; les autres armes : coût de garde selon les nœuds
	if (Guarding && !ShieldMode && GuardCostMult != 1.0) d.Stamina = Stamina.Value / std::max(0.1, GuardCostMult);
	HeroHitResult r = ResolveHeroHit(d, dmg, color);
	if (d.Dead) return r;
	if (Guarding) GuardHit = true;
	if (r.Result == "garde" || r.Result == "garde_brisee" || r.Result == "parade" || r.Result == "parade_normale" || r.Result == "deviation") {
		if (!ShieldMode || r.Result != "garde") {
			const double spent = d.Stamina - r.StaminaAfter;
			double after = Stamina.Value - spent;                                   // parades : coût fixe
			if (r.Result == "garde") after = Stamina.Value - spent * GuardCostMult;   // garde : 0,8 × dégâts, selon les nœuds
			if (r.Result == "garde_brisee") after = ShieldMode ? Stamina.Value : 0.0;
			Stamina.Value = std::max(0.0, after); Stamina.Exhausted = r.ExhaustedAfter || Stamina.Value <= 0.0; Stamina.SinceUse = 0;
		}
	}
	if (ShieldMode && (r.Result == "garde" || r.Result == "garde_brisee" || r.Result == "deviation")) { Stability = std::max(0.0, r.StabilityAfter); SinceBlock = 0; }
	if (r.Result != "touche" && r.Result != "esquive") LastParry = r.Result;
	if (r.StunApplied > 0.0) { Status.Apply("stun", r.StunApplied); Guarding = false; }
	if (r.Dmg > 0.0) {
		Health.Damage(r.Dmg);
		if (Dead()) { RespawnT = RespawnDelay; ++Deaths; Guarding = false; }
	}
	return r;
}

bool HeroState::Step(double dt) {
	if (Dead()) {
		if (RespawnT > 0.0) { RespawnT -= dt; if (RespawnT <= 0.0) { Respawn(); return true; } }
		return false;
	}
	DodgeT = std::max(0.0, DodgeT - dt); DodgeCd = std::max(0.0, DodgeCd - dt); Iframes = std::max(0.0, Iframes - dt);
	if (Guarding) GuardT += dt;
	ParryLockT = std::max(0.0, ParryLockT - dt);
	SinceBlock += dt;
	if (ShieldMode && SinceBlock >= StabilityDelay) Stability = std::min(StabilityMax, Stability + StabilityRegen * dt);
	Health.Step(dt); Stamina.Step(dt); Lev.Step(dt); Status.Step(dt, Health);
	if (Dead() && RespawnT < 0.0) { RespawnT = RespawnDelay; ++Deaths; }   // mort par brûlure
	return false;
}

void HeroState::Respawn() {
	Health.Value = Health.Max; Health.SinceHit = 99;
	Stamina.Value = Stamina.Max; Stamina.Exhausted = false;
	Status.Effects.clear(); RespawnT = -1; DodgeT = DodgeCd = Iframes = 0; Guarding = false;
}

void HeroState::Reward(int xp, int gold) { GainXp(xp); Gold += gold; ++Kills; }

int HeroState::GainXp(long long xp) { const int N = Prog.AddXp(xp); return N; }

void HeroState::ApplyProgression(bool Refill) {
	Health.Max = Prog.MaxHp(); Stamina.Max = Prog.MaxStamina(); Lev.Max = Prog.MaxLevitation();
	if (Refill) { Health.Value = Health.Max; Stamina.Value = Stamina.Max; Lev.Value = Lev.Max; }
	Health.Value = std::min(Health.Value, Health.Max); Stamina.Value = std::min(Stamina.Value, Stamina.Max); Lev.Value = std::min(Lev.Value, Lev.Max);
}

Json SaveHero(const HeroState& h, const HeroSave& s) {
	Json j = Json::MakeObject();
	j.Set("key", SaveKey); j.Set("v", 1); j.Set("moteur", "UE5");
	j.Set("x", s.X * 32.0); j.Set("y", s.Y * 32.0);
	j.Set("lvl", h.Level()); j.Set("xp", static_cast<double>(h.TotalXp())); j.Set("progression", h.Prog.ToJson()); j.Set("lev", h.Lev.Value); j.Set("gold", h.Gold); j.Set("kills", h.Kills);
	j.Set("hp", h.Health.Value); j.Set("mp", s.Mp); j.Set("sta", h.Stamina.Value); j.Set("ult", s.Ult);
	j.Set("style", s.Style); j.Set("magic", s.Magic);
	Json p = Json::MakeArray(); p.Push(s.X); p.Push(s.Z); p.Push(s.Y); j.Set("pos3", p);   // ordre Godot : x, hauteur, z
	Json c = Json::MakeArray(); c.Push(s.CamYaw); c.Push(s.CamPitch); j.Set("cam", c);
	j.Set("selected_spell", s.SelectedSpell); j.Set("deaths", h.Deaths); j.Set("date", s.Date);
	for (const auto& kv : s.Extra.Members()) j.Set(kv.first, kv.second);
	return j;
}

bool LoadHero(const Json& j, HeroState& h, HeroSave& s) {
	if (!j.IsObject() || j.Get("key").Str() != SaveKey) return false;
	const Json& p = j.Get("pos3");
	if (p.IsArray() && p.Size() == 3) { s.X = p[0].ToFloat(); s.Z = p[1].ToFloat(); s.Y = p[2].ToFloat(); }
	else { s.X = j.Get("x").ToFloat() / 32.0; s.Y = j.Get("y").ToFloat() / 32.0; s.Z = 0.1; }
	h.Respawn();
	// progression V1.0 ; ancienne sauvegarde (niveau = 1 + XP / 100) : niveau gardé, XP convertie, points accordés (décision du 09/12)
	const bool Legacy = !j.Has("progression");
	if (Legacy) h.Prog = Progression::FromLegacyXp(static_cast<long long>(j.Get("xp").ToFloat())); else h.Prog.FromJson(j.Get("progression"));
	h.ApplyProgression(true);
	const double Hp = j.GetOr("hp", h.Health.Max).ToFloat();
	h.Health.Value = std::clamp(Legacy ? Hp / 100.0 * h.Health.Max : Hp, 1.0, h.Health.Max);   // ancienne jauge sur 100 : même proportion
	h.Lev.Value = std::clamp(j.GetOr("lev", h.Lev.Max).ToFloat(), 0.0, h.Lev.Max);
	h.Stamina.Value = std::clamp(j.GetOr("sta", h.Stamina.Max).ToFloat(), 0.0, h.Stamina.Max);
	h.Gold = static_cast<int>(j.Get("gold").ToInt());
	h.Kills = static_cast<int>(j.Get("kills").ToInt()); h.Deaths = static_cast<int>(j.Get("deaths").ToInt());
	s.Mp = j.GetOr("mp", 100.0).ToFloat(); s.Ult = j.GetOr("ult", 0.0).ToFloat();
	if (j.Has("style")) s.Style = j.Get("style").Str();
	if (j.Has("magic")) s.Magic = j.Get("magic").Str();
	s.SelectedSpell = static_cast<int>(j.GetOr("selected_spell", 1).ToInt());
	const Json& c = j.Get("cam");
	if (c.IsArray() && c.Size() == 2) { s.CamYaw = c[0].ToFloat(); s.CamPitch = c[1].ToFloat(); }
	s.Date = j.Get("date").Str();
	static const char* Known[] = {"key", "v", "moteur", "x", "y", "lvl", "xp", "gold", "kills", "hp", "mp", "sta", "ult", "style", "magic", "pos3", "cam", "selected_spell", "deaths", "date", "progression", "lev"};
	s.Extra = Json::MakeObject();
	for (const auto& kv : j.Members())
		if (std::find_if(std::begin(Known), std::end(Known), [&](const char* k) { return kv.first == k; }) == std::end(Known)) s.Extra.Set(kv.first, kv.second);
	return true;
}

} // namespace velorne
