#include "VelorneCombat.h"
#include <algorithm>
#include <cmath>

namespace velorne {

double Vec2::Length() const { return std::sqrt(X * X + Y * Y); }
Vec2 Vec2::Normalized() const { const double l = Length(); return l > 0 ? Vec2{X / l, Y / l} : Vec2{}; }
double Vec3::Length() const { return std::sqrt(X * X + Y * Y + Z * Z); }
Vec3 Vec3::Normalized() const { const double l = Length(); return l > 0 ? Vec3{X / l, Y / l, Z / l} : Vec3{}; }

bool CombatCaster::HasBuff(const std::string& name, double now) const {
	auto it = Buffs.find(name); return it != Buffs.end() && it->second > now;
}
void CombatCaster::TickCooldowns(double dt) { for (auto& kv : Cooldowns) kv.second = std::max(0.0, kv.second - dt); }

int CombatWorld::AddTarget(const CombatTarget& t) {
	Targets.push_back(t); Targets.back().Id = static_cast<int>(Targets.size()) - 1; return Targets.back().Id;
}

bool CombatWorld::InCircle(const CombatTarget& t, const Vec2& p, double r) const {
	return !t.Dead && p.DistanceTo(t.Pos + Vec2{0, -LegacyHurtOffsetM}) < r + t.RadiusM * 0.5;
}

void CombatWorld::Later(double delayS, std::function<void()> fn) { LaterQueue.push_back({delayS, std::move(fn)}); }

void CombatWorld::Step(double dt) {
	Time += dt;
	Caster.TickCooldowns(dt);
	for (auto& l : LaterQueue) l.T -= dt;
	std::vector<Delayed> due, keep;
	for (auto& l : LaterQueue) (l.T <= 0.0 ? due : keep).push_back(l);
	LaterQueue = keep;
	for (auto& l : due) l.Fn();
	Source = "brulure";
	for (auto& e : Targets) {
		if (e.Dead) continue;
		if (e.Burn > 0.0) {
			e.Burn -= dt; e.BurnTick -= dt;
			if (e.BurnTick <= 0.0) { e.BurnTick = BurnTickS; Damage(e, BurnFlat + Caster.Mag(Time) * BurnMag, false, Vec2{}, 0.0, 0.0, "physique"); }
		}
		if (e.SlowT > 0.0) e.SlowT -= dt;
		if (e.RootT > 0.0) e.RootT -= dt;
		if (e.Stun > 0.0) e.Stun = std::max(0.0, e.Stun - dt);
	}
	Source = "sort";
	// sorts actifs : boucle par indice, un sort créé pendant le pas (débris du Météore…) avance dans ce même pas
	for (size_t i = 0; i < Spells.size(); ++i) {
		SpellInstance* s = Spells[i].get();
		s->T += dt;
		s->Update(*this, dt);
	}
	Spells.erase(std::remove_if(Spells.begin(), Spells.end(), [](const std::unique_ptr<SpellInstance>& s) { return s->Dead || s->T >= s->Life; }), Spells.end());
}

double CombatWorld::Reaction(CombatTarget& e, double dmg, const std::string& el) {
	if (e.ReactUntil >= Time) return dmg;
	std::string r;
	if (el == "glace" && e.Burn > 0.0) { dmg *= 1.6; e.Burn = 0.0; r = "choc_thermique"; }
	else if (el == "feu" && e.Poison > 0.0) { dmg *= 1.5; e.Poison = 0.0; r = "explosion_toxique"; }
	else if (el == "foudre" && e.SlowT > 0.0) { dmg *= 1.4; r = "conduction"; }
	else if (el == "feu" && e.SlowT > 0.0) { dmg *= 1.3; e.SlowT = 0.0; r = "fonte"; }
	else if (el == "lumiere" && e.CurseUntil > Time) { dmg *= 1.5; e.CurseUntil = -1.0; r = "purification"; }
	if (!r.empty()) {
		e.ReactUntil = Time + 1.5;
		CombatLogEntry l; l.T = Time; l.Target = e.Id; l.Reaction = r; Log.push_back(l);
	}
	return dmg;
}

double CombatWorld::Damage(CombatTarget& e, double dmg, bool crit, Vec2 dir, double kb, double stun, const std::string& el) {
	if (e.Dead) return 0.0;
	dmg = Reaction(e, dmg, el);
	auto it = e.Resistances.find(el);
	dmg *= 1.0 - (it != e.Resistances.end() ? it->second : 0.0);
	if (e.CurseUntil > Time) dmg *= 1.25;
	const double d = std::max(1.0, std::round(dmg));
	e.Hp -= d;
	const double k = e.IsBoss ? 0.25 : (e.IsHeavy ? 0.55 : 1.0);
	e.Kb = e.Kb + dir * (Px(kb) * k);
	if (stun > 0.0 && !e.IsBoss) e.Stun = std::max(e.Stun, stun);
	CombatLogEntry l; l.T = Time; l.Target = e.Id; l.Dmg = d; l.El = el; l.Kb = kb; l.Stun = stun; l.Crit = crit; l.Src = Source; Log.push_back(l);
	if (e.Hp <= 0.0) e.Dead = true;
	return d;
}

double CombatWorld::Strike(CombatTarget& e, double mult, bool magic, const std::string& el, double kb, double stun, bool noProc) {
	if (e.Dead) return 0.0;
	double dmg = (magic ? Caster.Mag(Time) : Caster.Atk(Time)) * mult * Rnd(0.9, 1.1);
	const bool crit = Rand01() < Caster.Crit;
	if (crit) dmg *= Caster.CritDmg;
	const Vec2 dir = (e.Pos - Caster.Pos).Normalized();
	const double d = Damage(e, dmg, crit, dir, kb, stun, el);
	if (!noProc && !magic && (Caster.HasBuff("fourreau", Time) || Caster.HasBuff("volcan", Time)) && OnWeaponHitFire) OnWeaponHitFire(*this, e);
	return d;
}

void CombatWorld::InnateHit(CombatTarget& e, double mult, const std::string& status, int familyTier, const std::string& el, double kb, double stun, bool noProc) {
	Strike(e, mult * (1.0 + 0.07 * (familyTier - 1)), true, el, kb, stun, noProc);
	ApplyStatus(e, status);
}

void CombatWorld::ApplyStatus(CombatTarget& e, const std::string& st) {
	if (st.empty() || e.Dead) return;
	const double r = 1.0 - std::min(0.6, e.IsBoss ? 0.5 : 0.0);
	if (st == "burn") e.Burn = BurnDuration;
	else if (st == "slow") e.SlowT = std::max(e.SlowT, 3.0);
	else if (st == "root") e.RootT = std::max(e.RootT, 1.6 * r);
	else if (st == "stun") e.Stun = std::max(e.Stun, 0.8);
}

} // namespace velorne
