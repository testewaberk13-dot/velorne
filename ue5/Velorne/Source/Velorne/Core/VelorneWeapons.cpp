#include "VelorneWeapons.h"
#include <algorithm>
#include <cmath>

namespace velorne {

static constexpr double WpPi = 3.14159265358979323846;
namespace {
struct Arrow : SpellInstance {
	Vec2 Vel; bool Pierce = false; double Mult = 1.0; std::vector<int> Hit;
	void Update(CombatWorld& w, double dt) override {
		Pos = Pos + Vel * dt; T += dt;
		if (T >= Life || w.Solid(Pos)) { Dead = true; return; }
		for (auto& e : w.Targets) {
			if (e.Dead || std::find(Hit.begin(), Hit.end(), e.Id) != Hit.end() || !w.InCircle(e, Pos, 6.0 / 32.0)) continue;
			Hit.push_back(e.Id);
			w.Strike(e, Mult, false, "physique", Pierce ? 260.0 : 110.0, Pierce ? 0.35 : 0.0);
			if (!Pierce) { Dead = true; return; }
		}
	}
};
}

SpellInstance* WeaponSystem::Shoot(CombatWorld& w, Vec2 from, double aim, bool heavy) {
	auto a = std::make_unique<Arrow>();
	const Vec2 d{std::cos(aim), std::sin(aim)};
	a->SkillId = "fleche"; a->Life = 0.9; a->Pierce = heavy; a->Mult = heavy ? 1.6 + Style().Tune.Charge * 1.2 : 1.0;
	a->Pos = from + d * (12.0 / 32.0); a->Vel = d * ((heavy ? 420.0 : 330.0) / 32.0);
	return w.AddSpell(std::move(a));
}

const char* const WeaponSystem::Order[8] = {"katana", "epee", "epee_lourde", "arc", "faux", "bouclier", "dagues", "lance"};

// Paramètres de test par style (repris tels quels de WeaponStyleSystem.TUNE ; pas d'équilibrage définitif).
static const std::map<std::string, StyleTuning>& Tunings() {
	static const std::map<std::string, StyleTuning> T = {
		{"epee", {0.42, 70.0, 1.0, 0.3, 0.2, 0.5}}, {"katana", {0.36, 70.0, 0.9, 0.35, 0.25, 0.5}}, {"arc", {0.45, 0.0, 1.0, 0.5, 0.0, 0.8}},
		{"faux", {0.55, 70.0, 1.1, 0.35, 0.15, 0.6}}, {"bouclier", {0.45, 70.0, 1.2, 0.15, 0.3, 0.5}}, {"dagues", {0.3, 90.0, 0.5, 0.4, 0.2, 0.4}},
		{"lance", {0.5, 70.0, 1.0, 0.3, 0.2, 0.6}},
		{"epee_lourde", {0.6, 70.0, 1.15, 0.3, 0.1, 0.7}}};   // 8e famille (dossier Épée lourde V1.0) : réglages de prototypage
	return T;
}

bool WeaponSystem::Load(const std::string& dir, std::string* error) {
	Json styles, objets, depart, syn;
	if (!Json::ParseFile(dir + "/styles.json", styles, error) || !Json::ParseFile(dir + "/objets.json", objets, error) ||
		!Json::ParseFile(dir + "/armes_depart.json", depart, error) || !Json::ParseFile(dir + "/synergies.json", syn, error)) return false;
	return LoadJson(styles, objets, depart, syn);
}

bool WeaponSystem::LoadJson(const Json& styles, const Json& objets, const Json& depart, const Json& syn) {
	for (const Json& r : styles.Items()) {
		WeaponStyleDef s; s.Id = r.Get("id").Str(); s.DisplayName = r.Get("display_name").Str();
		for (const Json& c : r.Get("combos").Items()) s.Combos.push_back(c.Str());
		s.Arc = r.Get("arc").ToFloat(); s.Ranged = r.Get("ranged").Truthy();
		auto t = Tunings().find(s.Id); if (t != Tunings().end()) s.Tune = t->second;
		Styles[s.Id] = s;
	}
	std::map<std::string, const Json*> items;
	for (const Json& r : objets.Items()) items[r.Get("id").Str()] = &r;
	for (const Json& r : depart.Items()) {
		auto it = items.find(r.Get("weapon").Str()); if (it == items.end()) continue;
		const Json& o = *it->second; WeaponDef w;
		w.Id = o.Get("id").Str(); w.DisplayName = o.Get("display_name").Str(); w.BaseDamage = o.Get("base_damage").ToFloat();
		w.AttackSpeed = o.Get("attack_speed").ToFloat(); w.AttackRange = o.Get("attack_range").ToFloat();
		w.Crit = o.Get("critical_chance").ToFloat(); w.CritDmg = o.Get("critical_damage").ToFloat();
		StartWeapons[r.Get("style").Str()] = w;
	}
	for (const Json& r : syn.Items()) {
		SynergyDef s; s.Id = r.Get("id").Str(); s.Trigger = r.Get("trigger").Str(); s.DisplayName = r.Get("display_name").Str();
		s.ManaCost = static_cast<int>(r.Get("mana_cost").ToInt()); s.InternalCooldownS = r.Get("internal_cooldown_s").ToFloat();
		Synergies[s.Id] = s;
	}
	return Styles.size() >= 7 && StartWeapons.size() >= 7;
}

void WeaponSystem::Equip(const std::string& id, CombatCaster& caster) {
	Current = id; Combo = 0; Busy = 0.0;
	const WeaponDef& w = Weapon();
	caster.BaseAtk = AtkBase + w.BaseDamage;
	caster.Crit = w.Crit; caster.CritDmg = w.CritDmg;
}

void WeaponSystem::NextStyle(CombatCaster& caster) {
	int i = 0; for (; i < 8; ++i) if (Current == Order[i]) break;
	for (int k = 1; k <= 8; ++k) { const char* Next = Order[(i + k) % 8]; if (Styles.count(Next) && StartWeapons.count(Next)) { Equip(Next, caster); return; } }
}

double WeaponSystem::SwingTime() const { return Style().Tune.Dur / std::max(0.3, Weapon().AttackSpeed); }
double WeaponSystem::ReachM(bool heavy) const { return (Weapon().AttackRange * (heavy ? 1.4 : 1.0) + 8.0) / PxPerM; }
double WeaponSystem::HalfArc(bool heavy) const { if (heavy) return Current == "lance" ? 0.6 : WpPi; return Style().Arc; }
double WeaponSystem::Knockback(bool heavy) const { if (heavy) return 260.0; return Current == "bouclier" ? 220.0 : (Current == "faux" ? 150.0 : 110.0); }
double WeaponSystem::Stun(bool heavy) const { return (Current == "bouclier" || heavy) ? 0.35 : 0.0; }

void WeaponSystem::Physics(double dt) {
	Busy = std::max(0.0, Busy - dt); ComboT = std::max(0.0, ComboT - dt); SynCd = std::max(0.0, SynCd - dt);
	if (ComboT <= 0.0 && Busy <= 0.0) Combo = 0;
	if (Queued && Busy <= 0.0) { Queued = false; StartAttack(false); }
}

int WeaponSystem::StartAttack(bool heavy) {
	if (Busy > 0.0) {
		if (!heavy && Busy < SwingTime() * 0.5) Queued = true;   // mémoire tampon pour enchaîner
		return -1;
	}
	const int n = std::max(1, static_cast<int>(Style().Combos.size()));
	const int step = heavy ? 0 : Combo % n;
	if (!heavy) Combo = (Combo + 1) % n;
	Busy = SwingTime() * (heavy ? 1.6 : 1.0); ComboT = Busy + ComboWindow;
	return step;
}

static double Wrapf(double v, double mn, double mx) {
	const double r = mx - mn;
	return r == 0.0 ? mn : mn + std::fmod(std::fmod(v - mn, r) + r, r);
}

int WeaponSystem::MeleeHit(CombatWorld& w, Vec2 from, double a, bool heavy, double mult) {
	w.Caster.Pos = from;
	int hits = 0;
	for (auto& e : w.Targets) {
		if (e.Dead) continue;
		const Vec2 d = e.Pos - from;
		const double dist = d.Length();
		if (dist > ReachM(heavy) + e.RadiusM * 0.6) continue;
		const double da = std::fabs(Wrapf(std::atan2(d.Y, d.X) - a, -WpPi, WpPi));
		if (da > HalfArc(heavy) && dist > 14.0 / PxPerM) continue;
		w.Strike(e, mult, false, "physique", Knockback(heavy), Stun(heavy));
		++hits;
		if (heavy) SynergyHeavy(w, e);
	}
	return hits;
}

void WeaponSystem::SynergyHeavy(CombatWorld& w, CombatTarget& e) {
	auto it = Synergies.find(Current + ":feu");
	if (it == Synergies.end()) return;
	const SynergyDef& sy = it->second;
	if (sy.Trigger != "heavy" || SynCd > 0.0 || w.Caster.Mp < sy.ManaCost) return;
	w.Caster.Mp -= sy.ManaCost; SynCd = sy.InternalCooldownS;
	w.ApplyStatus(e, "burn");
	Messages.push_back("Synergie : " + sy.DisplayName);
}

int WeaponSystem::Iai(CombatWorld& w, Vec2 from, double a) {
	w.Caster.Pos = from;
	const Vec2 dir{std::cos(a), std::sin(a)}; const double L = 4.0;
	int hits = 0;
	for (auto& e : w.Targets) {
		if (e.Dead) continue;
		const Vec2 rel = e.Pos - from;
		const double along = rel.Dot(dir), side = std::fabs(rel.Cross(dir));
		if (along >= 0.0 && along <= L + 0.5 && side <= 0.9) { w.Strike(e, HeavyMult(), false, "physique", 260.0, 0.35); ++hits; }
	}
	return hits;
}

} // namespace velorne
