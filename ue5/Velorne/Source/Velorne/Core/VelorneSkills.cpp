#include "VelorneSkills.h"
#include "VelorneTrajectory.h"
#include <algorithm>
#include <cmath>

namespace velorne {

static constexpr double SkPi = 3.14159265358979323846;
static double SkPx(double v) { return v / 32.0; }

// ------------------------------------------------------------------ données
Json SkillDef::Prm(const std::string& role, const std::string& key, const Json& def) const {
	for (const Json& e : Effects.Items()) {
		if (e.Get("extra").Get("role").Str() != role) continue;   // Effects est un membre : pas de temporaire ici
		if (key != "extra" && e.Has(key)) return e.Get(key);
		return e.Get("extra").GetOr(key, def);
	}
	return def;
}

bool SkillLibrary::Load(const std::string& dir, std::string* error) {
	Json comp, fam;
	if (!Json::ParseFile(dir + "/competences.json", comp, error) || !Json::ParseFile(dir + "/familles.json", fam, error)) return false;
	LoadJson(comp, fam);
	return true;
}

void SkillLibrary::LoadJson(const Json& comp, const Json& fam) {
	for (const Json& r : comp.Items()) {
		SkillDef s;
		s.Id = r.Get("id").Str(); s.Family = r.Get("family").Str(); s.Role = r.Get("role").Str();
		s.Description = r.Get("description").Str(); s.Mechanic = r.Get("catalog_mechanic").Str();
		s.ManaCost = static_cast<int>(r.Get("mana_cost").ToInt()); s.CooldownS = r.Get("cooldown_s").ToFloat();
		s.IsUltimate = r.Get("is_ultimate").Truthy(); s.Effects = r.Get("effects");
		Skills[s.Id] = s;
	}
	for (const Json& r : fam.Items()) {
		FamilyDef f; f.Id = r.Get("id").Str(); f.Element = r.Get("element").Str(); f.Tier = static_cast<int>(r.GetOr("tier", 1).ToInt());
		f.DisplayName = r.GetOr("display_name", Json(f.Id)).Str(); f.Description = r.Get("description").Str();
		for (const Json& k : r.Get("skills").Items()) f.Skills.push_back(k.Str());
		Families[f.Id] = f;
	}
}

const SkillDef* SkillLibrary::Find(const std::string& id) const { auto it = Skills.find(id); return it == Skills.end() ? nullptr : &it->second; }
std::string SkillLibrary::ElementOf(const std::string& family) const {
	auto it = Families.find(family);
	return (it != Families.end() && !it->second.Element.empty()) ? it->second.Element : family;
}
int SkillLibrary::TierOf(const std::string& family) const { auto it = Families.find(family); return it == Families.end() ? 1 : it->second.Tier; }
std::vector<const SkillDef*> SkillLibrary::Loadout(const std::string& family) const {
	std::vector<const SkillDef*> out; const SkillDef* ult = nullptr;
	auto it = Families.find(family); if (it == Families.end()) return out;
	for (const std::string& id : it->second.Skills) {
		const SkillDef* s = Find(id); if (!s) continue;
		if (s->IsUltimate) ult = s; else if (out.size() < 9) out.push_back(s);
	}
	if (ult) out.push_back(ult);
	return out;
}

std::string LowerUtf8(const std::string& s) {
	static const std::pair<const char*, const char*> Map[] = {
		{"\xC3\x80", "\xC3\xA0"}, {"\xC3\x82", "\xC3\xA2"}, {"\xC3\x84", "\xC3\xA4"}, {"\xC3\x87", "\xC3\xA7"}, {"\xC3\x88", "\xC3\xA8"},
		{"\xC3\x89", "\xC3\xA9"}, {"\xC3\x8A", "\xC3\xAA"}, {"\xC3\x8B", "\xC3\xAB"}, {"\xC3\x8E", "\xC3\xAE"}, {"\xC3\x8F", "\xC3\xAF"},
		{"\xC3\x94", "\xC3\xB4"}, {"\xC3\x96", "\xC3\xB6"}, {"\xC3\x99", "\xC3\xB9"}, {"\xC3\x9B", "\xC3\xBB"}, {"\xC3\x9C", "\xC3\xBC"},
		{"\xC5\x92", "\xC5\x93"}};
	std::string o; o.reserve(s.size());
	for (size_t i = 0; i < s.size();) {
		const unsigned char c = static_cast<unsigned char>(s[i]);
		if (c < 0x80) { o += static_cast<char>(std::tolower(c)); ++i; continue; }
		bool done = false;
		for (const auto& m : Map) if (s.compare(i, 2, m.first) == 0) { o += m.second; i += 2; done = true; break; }
		if (!done) { o += s[i]; ++i; }
	}
	return o;
}

// ------------------------------------------------------------------ Feu
namespace FireSkills {

double Base(CombatWorld& w, double pw, double k) { return (14.0 + pw * k) / std::max(1.0, w.Caster.Mag(w.Time)); }

void FireHit(CombatWorld& w, CombatTarget& e, double mult, double kb, double stun, bool noBurn, bool noProc) {
	w.InnateHit(e, mult, noBurn ? "" : "burn", Tier, "feu", kb, stun, noProc);
}

int FireArea(CombatWorld& w, Vec2 p, double r, double mult, double kb, double stun, bool noProc) {
	int n = 0;
	for (size_t i = 0; i < w.Targets.size(); ++i)
		if (w.InCircle(w.Targets[i], p, r)) { FireHit(w, w.Targets[i], mult, kb, stun, false, noProc); ++n; }
	return n;
}

bool LineClear(CombatWorld& w, Vec2 a, Vec2 b) {
	const int n = static_cast<int>(std::ceil(a.DistanceTo(b) / SkPx(8))) + 1;
	for (int i = 0; i <= n; ++i) if (w.Solid(a.Lerp(b, static_cast<double>(i) / std::max(1, n)))) return false;
	return true;
}

namespace {
struct FireSpell : SpellInstance { const SkillDef* Sk = nullptr; double Pw = 0; double P(const char* role, const char* key) const { return Sk->P(role, key); } };

struct Marker : SpellInstance {};

struct Brasier : FireSpell {
	double Ang = 0, Spd = 0, Seed = 0; int Tgt = -1;
	void Update(CombatWorld& w, double dt) override {
		Spd = std::min(P("boule", "max_speed_mps"), Spd + P("boule", "accel_mps2") * dt);
		double want = Ang;
		if (Tgt >= 0 && !w.Targets[Tgt].Dead) want = std::atan2(w.Targets[Tgt].Pos.Y + P("boule", "aim_dy_m") - Pos.Y, w.Targets[Tgt].Pos.X - Pos.X);
		const double d = std::fmod(want - Ang + SkPi * 3.0, SkPi * 2.0) - SkPi;
		const double turn = P("boule", "turn_rad_s");
		Ang += std::clamp(d, -turn * dt, turn * dt) + std::sin(T * P("boule", "wobble_freq") + Seed) * P("boule", "wobble") * dt;
		Pos = Pos + Vec2{std::cos(Ang), std::sin(Ang)} * (Spd * dt);
		bool hit = false;
		for (const auto& e : w.Targets) if (w.InCircle(e, Pos, P("boule", "hit_radius_m"))) { hit = true; break; }
		if (hit || w.Solid(Pos) || T > P("boule", "life_s")) {
			Dead = true;
			FireArea(w, Pos, P("explosion", "radius_m"), Base(w, Pw, P("explosion", "damage_mult")), P("explosion", "kb"));
		}
	}
};

struct Danse : FireSpell {
	std::vector<double> Hits; size_t Hi = 0;
	void Update(CombatWorld& w, double) override {
		Pos = w.Caster.Pos;
		if (Hi < Hits.size() && T >= Hits[Hi]) {
			++Hi;
			for (auto& e : w.Targets)
				if (w.InCircle(e, Pos, P("danse", "radius_m"))) {
					FireHit(w, e, Base(w, Pw, P("danse", "damage_mult")), P("danse", "kb"));
					e.Kb = e.Kb + (Pos - e.Pos).Normalized() * SkPx(P("danse", "pull"));
				}
		}
	}
};

struct Lance : FireSpell {
	double A = 0, D = 0; bool Fired = false; Vec2 Start; std::map<int, bool> Hit;
	void Update(CombatWorld& w, double dt) override {
		if (T < P("lance", "charge_s")) {
			const Vec2 c = w.Caster.Pos;
			Start = c + Vec2{std::cos(A) * P("lance", "spawn_fwd_x_m"), P("lance", "spawn_dy_m") + std::sin(A) * P("lance", "spawn_fwd_y_m")};
			return;
		}
		if (!Fired) { Fired = true; Pos = Start; }
		const double v = P("lance", "speed_mps") * dt;
		Pos = Pos + Vec2{std::cos(A), std::sin(A)} * v; D += v;
		const Vec2 hp = Pos + Vec2{0, P("lance", "hit_dy_m")};
		for (auto& e : w.Targets)
			if (!Hit.count(e.Id) && w.InCircle(e, hp, P("lance", "hit_radius_m"))) { Hit[e.Id] = true; FireHit(w, e, Base(w, Pw, P("lance", "damage_mult")), P("lance", "kb")); }
		if (D > P("lance", "range_m") || w.Solid(hp)) Dead = true;
	}
};

struct Fournaise : FireSpell {
	double R = 0, Tick = 0;
	void Update(CombatWorld& w, double dt) override {
		const double k = T / Life;
		R = P("fournaise", "radius_m") + P("fournaise", "radius_grow_m") * std::min(1.0, T / P("fournaise", "grow_s"));
		if (T < P("fournaise", "start_s")) return;
		Tick -= dt;
		if (Tick <= 0.0 && k < P("fournaise", "stop_k")) {
			Tick = P("fournaise", "tick_s");
			for (auto& e : w.Targets)
				if (w.InCircle(e, Pos, R)) {
					FireHit(w, e, Base(w, Pw, P("fournaise", "damage_mult")), P("fournaise", "kb"));
					e.SlowT = std::max(e.SlowT, P("ralentissement", "duration_s"));
				}
		}
	}
};

struct Debris : FireSpell {
	Vec2 Vel; double Z = 0, Vz = 0; bool Landed = false;
	void Update(CombatWorld& w, double dt) override {
		Vz -= P("debris", "gravity") * dt; Z += Vz * dt; Pos = Pos + Vel * dt;
		if (Z <= 0.0) {
			Z = 0.0;
			if (!Landed) {
				Landed = true; Vel = Vec2{}; Vz = 0.0;
				FireArea(w, Pos, P("debris", "radius_m"), Base(w, Pw, P("debris", "damage_mult")), P("debris", "kb"));
			}
		}
	}
};

struct Meteore : FireSpell {
	bool Impacted = false;
	void Update(CombatWorld& w, double) override {
		if (T < P("impact", "delay_s") || Impacted) return;
		Impacted = true;
		FireArea(w, Pos, P("impact", "radius_m"), Base(w, Pw, P("impact", "damage_mult")), P("impact", "kb"), P("impact", "stun_s"));
		const int n = static_cast<int>(Sk->Prm("debris", "count", 0).ToInt());
		for (int i = 0; i < n; ++i) {
			const double a = static_cast<double>(i) / n * 6.28 + w.Rnd(-P("debris", "angle_jitter"), P("debris", "angle_jitter"));
			const double s = w.Rnd(P("debris", "speed_mps"), P("debris", "speed_max_mps"));
			auto d = std::make_unique<Debris>();
			d->Sk = Sk; d->Pw = Pw; d->Pos = Pos; d->SkillId = Sk->Id; d->Life = P("debris", "life_s");
			d->Z = P("debris", "z0_m");
			d->Vel = Vec2{std::cos(a) * s, std::sin(a) * s * P("debris", "depth_squash")};
			d->Vz = w.Rnd(P("debris", "vz_min"), P("debris", "vz_max"));
			w.AddSpell(std::move(d));
		}
	}
};

struct Chaines : FireSpell {
	std::vector<int> Tg; double Tick = 0; bool Burst = false;
	void Update(CombatWorld& w, double dt) override {
		Tick -= dt;
		std::vector<int> alive; for (int i : Tg) if (!w.Targets[i].Dead) alive.push_back(i);
		if (T > P("chaines", "root_start_s"))
			for (int i : alive) {
				auto& e = w.Targets[i];
				if (e.IsBoss && T > P("chaines", "boss_release_s")) continue;
				e.RootT = std::max(e.RootT, P("chaines", "root_refresh_s"));
			}
		if (T > P("chaines", "tick_start_s") && Tick <= 0.0) {
			Tick = P("chaines", "tick_s");
			for (int i : alive) FireHit(w, w.Targets[i], Base(w, Pw, P("chaines", "tick_mult")), 0.0);
		}
		if (!Burst && T >= P("rupture", "delay_s")) {
			Burst = true;
			for (int i : alive) FireArea(w, w.Targets[i].Pos, P("rupture", "radius_m"), Base(w, Pw, P("rupture", "damage_mult")), P("rupture", "kb"));
		}
	}
};

struct Phenix : FireSpell {
	Vec2 From, To; std::map<int, bool> Hit; bool Boomed = false; double Before = 0, Fly = 0;
	void Update(CombatWorld& w, double) override {
		const double u = std::clamp((T - Before) / Fly, 0.0, 1.0);
		const double e = u < 0.5 ? 2.0 * u * u : 1.0 - std::pow(-2.0 * u + 2.0, 2.0) / 2.0;
		Pos = From.Lerp(To, T < Before ? 0.0 : e);
		if (T >= Before && T < Before + Fly)
			for (auto& en : w.Targets)
				if (!Hit.count(en.Id) && w.InCircle(en, Pos, P("phenix", "hit_radius_m"))) { Hit[en.Id] = true; FireHit(w, en, Base(w, Pw, P("phenix", "damage_mult")), P("phenix", "kb")); }
		if (!Boomed && T >= Before + Fly) {
			Boomed = true;
			FireArea(w, To, P("explosion", "radius_m"), Base(w, Pw, P("explosion", "damage_mult")), P("explosion", "kb"));
		}
	}
};

struct Flamme : FireSpell {
	double Tick = 0;
	void Update(CombatWorld& w, double dt) override {
		Tick -= dt;
		if (Tick <= 0.0) {
			Tick = P("flammes_esquive", "tick_s");
			FireArea(w, Pos, P("flammes_esquive", "radius_m"), P("flammes_esquive", "damage_mult"), P("flammes_esquive", "kb"));
		}
	}
};

struct Soleil : FireSpell {
	double Tk = 0, Charge = 0, Pull = 0; bool Boomed = false;
	void Update(CombatWorld& w, double dt) override {
		if (T > Charge && T < Charge + Pull) {
			for (auto& e : w.Targets)
				if (!e.Dead && Pos.DistanceTo(e.Pos) < P("soleil", "pull_radius_m"))
					e.Kb = e.Kb + (Pos - e.Pos).Normalized() * (SkPx(P("soleil", "pull_accel")) * dt);
			Tk -= dt;
			if (Tk <= 0.0) {
				Tk = P("soleil", "tick_s");
				for (auto& e : w.Targets)
					if (w.InCircle(e, Pos, P("soleil", "tick_radius_m"))) FireHit(w, e, Base(w, Pw, P("soleil", "tick_mult")), 0.0);
			}
		}
		if (!Boomed && T >= Charge + Pull) {
			Boomed = true;
			FireArea(w, Pos, P("soleil", "radius_m"), Base(w, Pw, P("soleil", "damage_mult")), P("soleil", "kb"), P("soleil", "stun_s"));
		}
	}
};

const SkillDef* G_F8 = nullptr;   // paramètres des effets « au coup » (FireSkills._f8 / _f9)
const SkillDef* G_F9 = nullptr;
} // namespace

SpellInstance* Cast(CombatWorld& w, const SkillDef& sk, const CastContext& ctx) {
	const double pw = w.Caster.Mag(w.Time);
	const Vec2 c = w.Caster.Pos;
	std::unique_ptr<SpellInstance> out;
	auto init = [&](FireSpell* f) { f->Sk = &sk; f->Pw = pw; };
	const std::string& id = sk.Id;
	if (id == "F1") {
		auto s = std::make_unique<Brasier>(); init(s.get()); s->Ang = ctx.A;
		s->Pos = c + Vec2{std::cos(s->Ang) * sk.P("boule", "spawn_fwd_x_m"), sk.P("boule", "spawn_dy_m") + std::sin(s->Ang) * sk.P("boule", "spawn_fwd_y_m")};
		s->Spd = sk.P("boule", "speed_mps"); s->Life = 1.5; s->Seed = w.Rnd(0, 9); s->Tgt = ctx.Target;
		out = std::move(s);
	} else if (id == "F2") {
		auto s = std::make_unique<Danse>(); init(s.get()); s->Life = sk.P("danse", "duration_s");
		const Json hits = sk.Prm("danse", "hits_at");   // garder la valeur : ne pas parcourir un temporaire
		for (const Json& h : hits.Items()) s->Hits.push_back(h.ToFloat());
		s->Pos = c; out = std::move(s);
	} else if (id == "F3") {
		auto s = std::make_unique<Lance>(); init(s.get()); s->A = ctx.A; s->Life = sk.P("lance", "life_s"); out = std::move(s);
	} else if (id == "F4") {
		auto s = std::make_unique<Fournaise>(); init(s.get()); s->Pos = ctx.Tx; s->Life = sk.P("fournaise", "duration_s"); out = std::move(s);
	} else if (id == "F5") {
		auto s = std::make_unique<Meteore>(); init(s.get()); s->Pos = ctx.Tx; s->Life = sk.P("impact", "life_s"); out = std::move(s);
	} else if (id == "F6") {
		auto s = std::make_unique<Chaines>(); init(s.get()); s->Pos = ctx.Tx; s->Life = sk.P("chaines", "duration_s");
		std::vector<int> near;
		for (const auto& e : w.Targets) if (!e.Dead && s->Pos.DistanceTo(e.Pos) < sk.P("chaines", "search_radius_m")) near.push_back(e.Id);
		const Vec2 p = s->Pos;
		std::stable_sort(near.begin(), near.end(), [&](int a, int b) { return p.DistanceTo(w.Targets[a].Pos) < p.DistanceTo(w.Targets[b].Pos); });
		const size_t mx = static_cast<size_t>(sk.Prm("chaines", "max_targets", 0).ToInt());
		for (size_t i = 0; i < std::min(near.size(), mx); ++i) s->Tg.push_back(near[i]);
		out = std::move(s);
	} else if (id == "F7") {
		auto s = std::make_unique<Phenix>(); init(s.get());
		const double a = ctx.A; double dist = sk.P("phenix", "distance_m");
		s->From = c;
		while (dist > sk.P("phenix", "min_distance_m") && !LineClear(w, s->From, s->From + Vec2{std::cos(a), std::sin(a)} * dist)) dist -= sk.P("phenix", "step_m");
		s->To = s->From + Vec2{std::cos(a), std::sin(a)} * dist;
		s->Before = sk.P("phenix", "before_s"); s->Fly = sk.P("phenix", "fly_s");
		s->Life = s->Before + s->Fly + 0.8; s->Pos = s->From;
		out = std::move(s);
	} else if (id == "F8" || id == "F9") {
		const char* role = id == "F8" ? "fourreau" : "volcan";
		w.Caster.Buffs[role] = w.Time + sk.P(role, "duration_s");
		auto m = std::make_unique<Marker>(); m->Life = sk.P(role, "duration_s"); out = std::move(m);
	} else if (id == "F10") {
		auto s = std::make_unique<Soleil>(); init(s.get()); s->Pos = ctx.Tx; s->Life = sk.P("soleil", "duration_s");
		s->Charge = sk.P("soleil", "charge_s"); s->Pull = sk.P("soleil", "pull_s"); out = std::move(s);
	} else {
		return nullptr;
	}
	out->SkillId = sk.Id;
	return w.AddSpell(std::move(out));
}

void Install(CombatWorld& w, const SkillDef* f8, const SkillDef* f9) {
	G_F8 = f8; G_F9 = f9;
	w.OnWeaponHitFire = [](CombatWorld& world, CombatTarget& e) {
		if (e.Dead) return;
		CombatCaster& c = world.Caster;
		if (c.HasBuff("fourreau", world.Time) && G_F8)
			world.InnateHit(e, G_F8->P("fourreau", "on_hit_mult_raw"), "burn", Tier, "feu", G_F8->P("fourreau", "on_hit_kb"), 0.0, true);
		if (c.HasBuff("volcan", world.Time) && G_F9 && c.VolcanIcdUntil < world.Time && world.Rand01() < G_F9->P("eruption_au_coup", "chance")) {
			c.VolcanIcdUntil = world.Time + G_F9->P("eruption_au_coup", "icd_s");
			FireArea(world, e.Pos, G_F9->P("eruption_au_coup", "radius_m"), G_F9->P("eruption_au_coup", "damage_mult"), G_F9->P("eruption_au_coup", "kb"), 0.0, true);
		}
	};
}

void OnDodge(CombatWorld& w) {
	if (!G_F9 || !w.Caster.HasBuff("volcan", w.Time)) return;
	const int n = static_cast<int>(G_F9->Prm("flammes_esquive", "count", 0).ToInt());
	for (int i = 0; i < n; ++i)
		w.Later(i * G_F9->P("flammes_esquive", "spacing_s"), [&w]() {
			const Vec2 p = w.Caster.Pos - w.Caster.DodgeVel * G_F9->P("flammes_esquive", "back_k");
			auto f = std::make_unique<Flamme>(); f->Sk = G_F9; f->SkillId = G_F9->Id; f->Pos = p; f->Life = G_F9->P("flammes_esquive", "duration_s");
			w.AddSpell(std::move(f));
		});
}

} // namespace FireSkills

// ------------------------------------------------------------------ autres familles (archétypes)
namespace FamilySpells {

static const std::vector<std::pair<std::vector<std::string>, std::string>>& Keywords() {
	static const std::vector<std::pair<std::vector<std::string>, std::string>> K = {
		{{"pluie", "météore", "meteore", "averse", "chute"}, "rain"},
		{{"tornade", "tourbillon", "vortex", "cyclone", "trou noir", "attire"}, "vortex"},
		{{"rayon", "faisceau", "laser", "lance de lumière"}, "beam"},
		{{"chaîne", "chaine", "rebond", "arc électrique", "ricoch"}, "chain"},
		{{"élan", "elan", "bond", "charge", "ruée", "ruee", "dash", "téléport", "teleport", "saut", "plongeon"}, "dash"},
		{{"bouclier", "barrière", "barriere", "protection", "armure", "soin", "régén", "regen", "renfort", "aura de", "accélér", "hâte", "hate", "posture", "buff"}, "buff"},
		{{"zone", "champ", "sol", "terrain", "nappe", "brume", "piège", "piege", "invocation", "familier", "totem", "mur"}, "zone"},
		{{"explosion", "nova", "onde", "déflagration", "deflagration", "souffle", "cri", "impact", "frappe", "éruption", "eruption"}, "nova"},
		{{"projectile", "trait", "flèche", "fleche", "éclat", "eclat", "boule", "lame", "dard", "orbe", "tir"}, "proj"}};
	return K;
}

static bool Contains(const std::string& t, const std::vector<std::string>& words) {
	for (const std::string& w : words) if (t.find(w) != std::string::npos) return true;
	return false;
}

std::string Archetype(const SkillDef& sk) {
	if (sk.IsUltimate) return "ultime";
	const std::string t = LowerUtf8(sk.Role + " " + sk.Mechanic);
	for (const auto& kw : Keywords()) if (Contains(t, kw.first)) return kw.second;
	return "proj";
}

std::string StatusOf(const SkillDef& sk, const std::string& element) {
	static const std::vector<std::pair<std::vector<std::string>, std::string>> SW = {
		{{"gel", "givr", "fige", "cristallis"}, "freeze"}, {{"ralent", "engourd"}, "slow"}, {{"brûl", "brul", "embras"}, "burn"},
		{{"poison", "toxique", "venin"}, "poison"}, {{"malédiction", "malediction", "maudit"}, "curse"},
		{{"étourd", "etourd", "assomm", "paralys"}, "stun"}, {{"immobil", "enracin", "entrave", "lien"}, "root"}};
	static const std::map<std::string, std::string> ES = {
		{"glace", "slow"}, {"feu", "burn"}, {"poison", "poison"}, {"foudre", "stun"}, {"ombre", "curse"}, {"malediction", "curse"},
		{"necromancie", "curse"}, {"terre", "root"}, {"nature", "root"}, {"eau", "slow"}, {"vent", ""}, {"lumiere", ""}, {"temps", "slow"},
		{"gravite", "root"}, {"sang", ""}, {"son", "stun"}};
	const std::string t = LowerUtf8(sk.Role + " " + sk.Description + " " + sk.Mechanic);
	for (const auto& sw : SW) if (Contains(t, sw.first)) return sw.second;
	auto it = ES.find(element); return it == ES.end() ? "" : it->second;
}

double Power(const SkillDef& sk) {
	if (sk.IsUltimate) return 4.0;
	return std::clamp(0.6 + sk.ManaCost / 18.0 + sk.CooldownS / 12.0, 0.6, 3.2);
}

namespace {
double LerpAngle(double from, double to, double weight) {
	const double tau = 2.0 * SkPi;
	const double diff = std::fmod(to - from, tau);
	const double dist = std::fmod(2.0 * diff, tau) - diff;
	return from + dist * weight;
}
Vec2 ClosestOnSegment(Vec2 p, Vec2 a, Vec2 b) {
	const Vec2 ab = b - a; const double l2 = ab.Dot(ab);
	if (l2 == 0.0) return a;
	const double t = std::clamp((p - a).Dot(ab) / l2, 0.0, 1.0);
	return a + ab * t;
}

struct FamilySpell : SpellInstance {
	const SkillDef* Sk = nullptr; std::string Kind, El, St; int Tier = 1; double Pw = 1, Ang = 0;
	int Tgt = -1; Vec2 Tx; double Radius = 1.2; std::map<int, bool> Hit;
	// combat aérien : un effet posé au sol n'atteint pas une cible volant haut ; un effet centré sur un lanceur en vol
	// (nova, ruée, ultime sans cible) touche autour de lui en hauteur. Au sol contre des cibles au sol : rien ne change.
	bool AtCaster = false; double CenterZ = 0; bool Aloft = false;
	virtual void Init(CombatWorld&) {}
	void HitTarget(CombatWorld& w, CombatTarget& e, double mult, double kb = 90.0) { w.InnateHit(e, mult * Pw, St, Tier, El, kb); }
	bool Reaches(const CombatTarget& e, double r) const {
		if (Aloft && AtCaster) return std::fabs(e.Z - CenterZ) <= r + 1.0;
		return e.Alt <= CombatWorld::GroundReach;
	}
	int Area(CombatWorld& w, Vec2 p, double r, double mult, double kb = 90.0, bool once = true) {
		int n = 0;
		for (auto& e : w.Targets) {
			if (e.Dead || (once && Hit.count(e.Id))) continue;
			if (!Reaches(e, r)) continue;
			if (w.InCircle(e, p, r)) { HitTarget(w, e, mult, kb); ++n; if (once) Hit[e.Id] = true; }
		}
		return n;
	}
};

struct Proj : FamilySpell {
	double Spd = 9.0;
	void Init(CombatWorld&) override { Life = 1.4; Radius = 0.45; }
	void Update(CombatWorld& w, double dt) override {
		if (Tgt >= 0 && !w.Targets[Tgt].Dead) Ang = LerpAngle(Ang, std::atan2(w.Targets[Tgt].Pos.Y - Pos.Y, w.Targets[Tgt].Pos.X - Pos.X), std::min(1.0, dt * 4.0));
		Pos = Pos + Vec2{std::cos(Ang), std::sin(Ang)} * (Spd * dt);
		if (Area(w, Pos, Radius, 1.0) > 0 || w.Solid(Pos) || T >= Life) Dead = true;
	}
};
struct Nova : FamilySpell {
	void Init(CombatWorld& w) override { Life = 0.35; Radius = 2.4 + Pw * 0.3; Pos = Tgt >= 0 ? Tx : w.Caster.Pos; }
	void Update(CombatWorld& w, double) override { Area(w, Pos, Radius * std::min(1.0, T / 0.2 + 0.3), 0.9, 140.0); if (T >= Life) Dead = true; }
};
struct Zone : FamilySpell {
	double Tick = 0;
	void Init(CombatWorld&) override { Life = 3.0; Radius = 2.2; Pos = Tx; }
	void Update(CombatWorld& w, double dt) override {
		Tick -= dt;
		if (Tick <= 0.0) { Tick = 0.5; Hit.clear(); Area(w, Pos, Radius, 0.3, 20.0); }
		if (T >= Life) Dead = true;
	}
};
struct Beam : FamilySpell {
	void Init(CombatWorld&) override { Life = 0.25; Radius = 7.0; }
	void Update(CombatWorld& w, double) override {
		const Vec2 a = w.Caster.Pos; const Vec2 b = a + Vec2{std::cos(Ang), std::sin(Ang)} * Radius; Pos = b;
		for (auto& e : w.Targets) {
			if (e.Dead || Hit.count(e.Id)) continue;
			if (Aloft ? std::fabs(e.Z - CenterZ) > 2.5 : e.Alt > CombatWorld::GroundReach) continue;   // rayon tiré à la hauteur du lanceur
			if (e.Pos.DistanceTo(ClosestOnSegment(e.Pos, a, b)) < 0.6 + e.RadiusM * 0.5) { Hit[e.Id] = true; HitTarget(w, e, 1.1, 60.0); }
		}
		if (T >= Life) Dead = true;
	}
};
struct Chain : FamilySpell {
	int Jumps = 4;
	void Init(CombatWorld&) override { Life = 0.6; }
	void Update(CombatWorld& w, double) override {
		if (T > 0.0 && Jumps == 4) {
			int cur = Tgt;
			if (cur < 0) {
				double best = 4.0;
				for (const auto& e : w.Targets) if (!e.Dead && e.Pos.DistanceTo(w.Caster.Pos) < best) { best = e.Pos.DistanceTo(w.Caster.Pos); cur = e.Id; }
			}
			while (cur >= 0 && Jumps > 0) {
				Hit[cur] = true; HitTarget(w, w.Targets[cur], 0.8 * std::pow(0.85, 4 - Jumps), 40.0); --Jumps; Pos = w.Targets[cur].Pos;
				int nxt = -1; double bd = 3.5;
				for (const auto& e : w.Targets)
					if (!e.Dead && !Hit.count(e.Id) && e.Pos.DistanceTo(w.Targets[cur].Pos) < bd) { bd = e.Pos.DistanceTo(w.Targets[cur].Pos); nxt = e.Id; }
				cur = nxt;
			}
			Jumps = 0;
		}
		if (T >= Life) Dead = true;
	}
};
struct Rain : FamilySpell {
	int Drops = 6; double Next = 0;
	void Init(CombatWorld&) override { Life = 1.8; Pos = Tx; Radius = 1.0; }
	void Update(CombatWorld& w, double dt) override {
		Next -= dt;
		if (Next <= 0.0 && Drops > 0) {
			Next = 0.25; --Drops;
			const double rx = w.Rnd(-1.8, 1.8); const double ry = w.Rnd(-1.8, 1.8);
			const Vec2 p = Tx + Vec2{rx, ry}; Hit.clear(); Area(w, p, Radius, 0.55, 80.0);
		}
		if (T >= Life) Dead = true;
	}
};
struct Vortex : FamilySpell {
	double Tick = 0;
	void Init(CombatWorld&) override { Life = 2.0; Pos = Tx; Radius = 3.0; }
	void Update(CombatWorld& w, double dt) override {
		for (auto& e : w.Targets)
			if (!e.Dead && e.Pos.DistanceTo(Pos) < Radius && !e.IsBoss) e.Kb = e.Kb + (Pos - e.Pos).Normalized() * (CombatWorld::Px(60.0) * dt * 10.0);
		Tick -= dt;
		if (Tick <= 0.0) { Tick = 0.4; Hit.clear(); Area(w, Pos, Radius * 0.6, 0.35, 0.0); }
		if (T >= Life) Dead = true;
	}
};
struct Dash : FamilySpell {
	void Init(CombatWorld& w) override { Life = 0.25; w.Caster.DodgeVel = Vec2{std::cos(Ang), std::sin(Ang)} * 14.0; Radius = 1.1; }
	void Update(CombatWorld& w, double) override {
		Pos = w.Caster.Pos; Area(w, Pos, Radius, 0.8, 150.0);
		if (T >= Life) { Dead = true; w.Caster.DodgeVel = Vec2{}; }
	}
};
struct Buff : FamilySpell {
	void Init(CombatWorld& w) override {
		Life = 6.0;
		const std::string r = LowerUtf8(Sk->Role + " " + Sk->Description);
		if (r.find("soin") != std::string::npos || r.find("régén") != std::string::npos || r.find("regen") != std::string::npos) w.Caster.Buffs["regen"] = w.Time + Life;
		else if (r.find("hâte") != std::string::npos || r.find("accél") != std::string::npos || r.find("vitesse") != std::string::npos) w.Caster.Buffs["haste"] = w.Time + Life;
		else w.Caster.Buffs["shield"] = w.Time + Life;
		w.Caster.Buffs["cdr"] = w.Time + 2.0;
	}
	void Update(CombatWorld& w, double) override { Pos = w.Caster.Pos; if (T >= Life) Dead = true; }
};
struct Ultime : FamilySpell {
	int Waves = 3; double Next = 0;
	void Init(CombatWorld& w) override { Life = 2.0; Pos = Tgt >= 0 ? Tx : w.Caster.Pos; Radius = 4.5; }
	void Update(CombatWorld& w, double dt) override {
		Next -= dt;
		if (Next <= 0.0 && Waves > 0) { Next = 0.5; --Waves; Hit.clear(); Area(w, Pos, Radius, 0.7, 160.0); }
		if (T >= Life) Dead = true;
	}
};
} // namespace

SpellInstance* CastAerial(CombatWorld& w, const SkillLibrary& lib, const SkillDef& sk, const CastContext& ctx) {
	const std::string k = Archetype(sk);
	// combat aérien V1.0 § 7 : en vol, ou contre une cible en hauteur, les sorts lancés gagnent une trajectoire d'énergie
	const bool HighTarget = ctx.Target >= 0 && ctx.Target < static_cast<int>(w.Targets.size()) && w.Targets[ctx.Target].Alt > CombatWorld::GroundReach;
	if (!w.Trajectories || !(w.Caster.Airborne || HighTarget)) return nullptr;
	const TrajSpec* Tr = w.Trajectories->For(k, LowerUtf8(sk.Role + " " + sk.Mechanic));
	if (!Tr) return nullptr;
	const std::string El = lib.ElementOf(sk.Family), Stt = StatusOf(sk, El);
	const int Tr0 = std::max(1, lib.TierOf(sk.Family)); const double Pw0 = Power(sk);
	const Vec3 From{w.Caster.Pos.X, w.Caster.Pos.Y, w.Caster.Z};
	Vec3 Dir{std::cos(ctx.A), std::sin(ctx.A), 0.0};
	if (!HighTarget && ctx.HasTx && w.Caster.Airborne) {   // en vol sans cible : vers le point visé au sol
		const Vec3 To{ctx.Tx.X, ctx.Tx.Y, w.Caster.FloorZ + 0.8};
		if (To.DistanceTo(From) > 1.0) Dir = (To - From).Normalized();
	}
	const int Tg = (ctx.Target >= 0 && ctx.Target < static_cast<int>(w.Targets.size())) ? ctx.Target : -1;
	return CastTrajectory(w, *Tr, sk.Id, From, Dir, Tg, w.Caster.FloorZ,
		[El, Stt, Tr0, Pw0](CombatWorld& W, CombatTarget& E, double M) { W.InnateHit(E, M * Pw0, Stt, Tr0, El, 70.0); });
}

SpellInstance* Cast(CombatWorld& w, const SkillLibrary& lib, const SkillDef& sk, const CastContext& ctx) {
	const std::string k = Archetype(sk);
	if (SpellInstance* Air = CastAerial(w, lib, sk, ctx)) return Air;
	const bool HighTarget = ctx.Target >= 0 && ctx.Target < static_cast<int>(w.Targets.size()) && w.Targets[ctx.Target].Alt > CombatWorld::GroundReach;
	std::unique_ptr<FamilySpell> s;
	if (k == "proj") s = std::make_unique<Proj>();
	else if (k == "nova") s = std::make_unique<Nova>();
	else if (k == "zone") s = std::make_unique<Zone>();
	else if (k == "beam") s = std::make_unique<Beam>();
	else if (k == "chain") s = std::make_unique<Chain>();
	else if (k == "rain") s = std::make_unique<Rain>();
	else if (k == "vortex") s = std::make_unique<Vortex>();
	else if (k == "dash") s = std::make_unique<Dash>();
	else if (k == "buff") s = std::make_unique<Buff>();
	else s = std::make_unique<Ultime>();
	s->Sk = &sk; s->Kind = k; s->El = lib.ElementOf(sk.Family); s->St = StatusOf(sk, s->El); s->Tier = lib.TierOf(sk.Family);
	s->Pw = Power(sk); s->Ang = ctx.A; s->Tgt = ctx.Target; s->Pos = w.Caster.Pos; s->Tx = ctx.HasTx ? ctx.Tx : s->Pos;
	s->Aloft = w.Caster.Airborne; s->CenterZ = w.Caster.Z;
	s->AtCaster = k == "dash" || ((k == "nova" || k == "ultime") && ctx.Target < 0);
	if ((k == "nova" || k == "ultime") && HighTarget) { s->Aloft = true; s->AtCaster = true; s->CenterZ = w.Targets[ctx.Target].Z; }   // éclate autour de la cible en hauteur
	s->Init(w);
	s->SkillId = sk.Id;
	return w.AddSpell(std::move(s));
}

} // namespace FamilySpells

// ------------------------------------------------------------------ lancement
std::string TryCast(CombatWorld& w, const SkillLibrary& lib, const SkillDef& skill, const CastContext& ctx, const std::string& slotKey) {
	CombatCaster& c = w.Caster;
	if (skill.Family != "feu" && !lib.Families.count(skill.Family)) return "famille inconnue : " + skill.Family;
	if (skill.IsUltimate) {
		if (c.Ult < 100.0) return "ultime pas encore chargé";
		c.Ult = 0.0;
	} else {
		const std::string key = slotKey.empty() ? skill.Id : slotKey;
		auto it = c.Cooldowns.find(key);
		if (it != c.Cooldowns.end() && it->second > 0.0) return "en recharge";
		const double cost = std::round(skill.ManaCost * (c.ManaThrift ? 0.85 : 1.0));
		if (c.Mp < cost) return "pas assez de mana";
		c.Mp -= cost;
		c.Cooldowns[key] = skill.CooldownS * (c.HasBuff("cdr", w.Time) ? 0.5 : 1.0);
	}
	if (skill.Family == "feu") { if (!FamilySpells::CastAerial(w, lib, skill, ctx)) FireSkills::Cast(w, skill, ctx); }   // en vol : trajectoire aérienne
	else FamilySpells::Cast(w, lib, skill, ctx);
	return "";
}

} // namespace velorne
