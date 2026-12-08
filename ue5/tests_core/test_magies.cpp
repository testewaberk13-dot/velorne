// Test d'équivalence des magies : 10 sorts de Feu, effets au coup, 392 compétences des autres familles et règles
// de lancement, comparés aux résultats de Godot (reference_magies.json, godot/tools/ue5/reference_magies.gd).
#include "../Velorne/Source/Velorne/Core/VelorneSkills.h"
#include <cmath>
#include <cstdio>
using namespace velorne;

static int echecs = 0, verifs = 0;
#define VERIF(cond, ...) do { ++verifs; if (!(cond)) { ++echecs; if (echecs < 30) { std::printf("ÉCHEC l.%d : ", __LINE__); std::printf(__VA_ARGS__); std::printf("\n"); } } } while (0)
static bool Proche(double a, double b, double eps = 1e-6) { return std::fabs(a - b) <= eps * std::max(1.0, std::fabs(b)); }

struct Monde { FixedRandom Rng; CombatWorld W; explicit Monde(double f) : Rng(f) { W.Rng = &Rng; } };

static void Construire(Monde& m, bool murs) {
	CombatWorld& w = m.W;
	w.Caster.BaseMag = 40; w.Caster.BaseAtk = 30; w.Caster.Crit = 0.05; w.Caster.CritDmg = 1.6; w.Caster.Mp = 1000; w.Caster.MaxMp = 1000;
	if (murs) w.IsSolid = [](const Vec2& p) { return p.X > 5.0; };
	struct S { Vec2 P; double Hp; std::map<std::string, double> R; bool Boss, Heavy; };
	const S spec[] = {{{2.5, 0.8}, 400, {}, false, false}, {{3.2, 0.4}, 900, {{"feu", 0.3}}, false, true}, {{1.0, -1.5}, 300, {{"glace", -0.2}}, false, false},
		{{4.0, 2.0}, 5000, {{"feu", 0.5}, {"ombre", 0.2}}, true, false}, {{-2.0, 1.0}, 250, {}, false, false}};
	for (const S& s : spec) { CombatTarget t; t.Pos = s.P; t.Hp = s.Hp; t.MaxHp = s.Hp; t.Resistances = s.R; t.IsBoss = s.Boss; t.IsHeavy = s.Heavy; t.RadiusM = 0.5; w.AddTarget(t); }
}
static CastContext Ctx() { CastContext c; c.Target = 1; c.HasTx = true; c.Tx = {3.0, 0.5}; c.A = 0.3; return c; }

static void Comparer(const std::string& nom, const CombatWorld& w, const Json& ref) {
	const Json& cib = ref.Get("cibles");
	for (size_t i = 0; i < cib.Size() && i < w.Targets.size(); ++i) {
		const auto& e = w.Targets[i]; const Json& r = cib[i];
		const double v[] = {e.Hp, e.Dead ? 1.0 : 0.0, e.Burn, e.SlowT, e.RootT, e.Stun, e.Kb.X, e.Kb.Y, e.Poison, e.CurseUntil};
		for (int k = 0; k < 10; ++k) {
			const double rv = r[k].IsBool() ? (r[k].AsBool() ? 1.0 : 0.0) : r[k].ToFloat();
			// reculs (6, 7) : Godot les cumule en précision simple (Vector2 32 bits) → tolérance relative de 1e-5
			if (!Proche(v[k], rv, (k == 6 || k == 7) ? 1e-5 : 1e-6)) { VERIF(false, "%s cible %zu champ %d : %.6f au lieu de %.6f", nom.c_str(), i, k, v[k], rv); break; }
		}
	}
	const Json& log = ref.Get("log");
	VERIF(log.Size() == w.Log.size(), "%s : %zu entrées de journal au lieu de %zu", nom.c_str(), w.Log.size(), log.Size());
	for (size_t i = 0; i < std::min(log.Size(), w.Log.size()); ++i) {
		const auto& L = w.Log[i]; const Json& r = log[i];
		const bool ok = Proche(L.T, r[0].ToFloat()) && L.Target == r[1].ToInt() && Proche(L.Dmg, r[2].ToFloat()) && L.El == r[3].Str() && L.Reaction == r[4].Str() && L.Crit == r[5].AsBool() && L.Src == r[6].Str();
		if (!ok) { VERIF(false, "%s journal %zu : t=%.4f cible %d dégâts %.0f %s/%s, attendu t=%.4f cible %lld dégâts %.0f %s/%s", nom.c_str(), i, L.T, L.Target, L.Dmg, L.El.c_str(), L.Reaction.c_str(),
			r[0].ToFloat(), r[1].ToInt(), r[2].ToFloat(), r[3].Str().c_str(), r[4].Str().c_str()); break; }
	}
	for (const auto& kv : ref.Get("buffs").Members()) {
		auto it = w.Caster.Buffs.find(kv.first);
		VERIF(it != w.Caster.Buffs.end() && Proche(it->second, kv.second.ToFloat()), "%s : renfort %s", nom.c_str(), kv.first.c_str());
	}
	VERIF(w.Caster.Buffs.size() == ref.Get("buffs").Size(), "%s : nombre de renforts", nom.c_str());
	VERIF(Proche(w.Caster.DodgeVel.X, ref.Get("dodge")[0].ToFloat()) && Proche(w.Caster.DodgeVel.Y, ref.Get("dodge")[1].ToFloat()), "%s : élan", nom.c_str());
	VERIF((long long)w.Spells.size() == ref.Get("sorts").ToInt(), "%s : %zu sorts actifs au lieu de %lld", nom.c_str(), w.Spells.size(), ref.Get("sorts").ToInt());
}

int main() {
	Json ref; std::string err;
	if (!Json::ParseFile("reference_magies.json", ref, &err)) { std::printf("référence illisible : %s\n", err.c_str()); return 1; }
	SkillLibrary lib;
	if (!lib.Load("../Velorne/Content/Data/fiches", &err)) { std::printf("données illisibles : %s\n", err.c_str()); return 1; }
	const double dt = 1.0 / 60.0;
	// Feu
	for (const Json& sc : ref.Get("feu").Items()) {
		const std::string nom = sc.Get("nom").Str(); const std::string id = nom.substr(0, nom.find('@'));
		Monde m(std::stod(nom.substr(nom.find('@') + 1)));
		Construire(m, id == "F7");
		FireSkills::Install(m.W, lib.Find("F8"), lib.Find("F9"));
		FireSkills::Cast(m.W, *lib.Find(id), Ctx());
		for (int i = 0; i < 300; ++i) m.W.Step(dt);
		Comparer(nom, m.W, sc);
	}
	for (const Json& sc : ref.Get("au_coup").Items()) {
		const std::string nom = sc.Get("nom").Str();
		Monde m(std::stod(nom.substr(nom.find('@') + 1))); Construire(m, false);
		FireSkills::Install(m.W, lib.Find("F8"), lib.Find("F9"));
		FireSkills::Cast(m.W, *lib.Find("F8"), Ctx()); FireSkills::Cast(m.W, *lib.Find("F9"), Ctx());
		for (int i = 0; i < 6; ++i) { m.W.Strike(m.W.Targets[i % 3], 1.0, false, "physique"); m.W.Step(0.1); }
		m.W.Caster.DodgeVel = {3, -1}; FireSkills::OnDodge(m.W);
		for (int i = 0; i < 180; ++i) m.W.Step(dt);
		Comparer(nom, m.W, sc);
	}
	// autres familles
	int n = 0;
	for (const Json& sc : ref.Get("familles").Items()) {
		const std::string id = sc.Get("nom").Str(); const SkillDef* sk = lib.Find(id);
		if (!sk) { VERIF(false, "compétence %s absente", id.c_str()); continue; }
		VERIF(FamilySpells::Archetype(*sk) == sc.Get("archetype").Str(), "%s : archétype %s au lieu de %s", id.c_str(), FamilySpells::Archetype(*sk).c_str(), sc.Get("archetype").Str().c_str());
		VERIF(FamilySpells::StatusOf(*sk, lib.ElementOf(sk->Family)) == sc.Get("etat").Str(), "%s : état", id.c_str());
		VERIF(Proche(FamilySpells::Power(*sk), sc.Get("puissance").ToFloat()), "%s : puissance", id.c_str());
		Monde m(0.42); Construire(m, false);
		FamilySpells::Cast(m.W, lib, *sk, Ctx());
		for (int i = 0; i < 240; ++i) m.W.Step(dt);
		Comparer(id, m.W, sc); ++n;
	}
	VERIF(n == 392, "392 compétences testées (%d)", n);
	// lancement
	{
		Monde m(0.42); Construire(m, false);
		CombatCaster& c = m.W.Caster; c.Mp = 40; c.MaxMp = 100;
		const Json& es = ref.Get("lancement");
		const char* spec[][2] = {{"F1", ""}, {"F1", ""}, {"F3", ""}, {"F10", ""}, {"F2", "s2"}, {"F2", "s3"}};
		for (int i = 0; i < 6; ++i) {
			const std::string r = TryCast(m.W, lib, *lib.Find(spec[i][0]), Ctx(), spec[i][1]);
			VERIF(r == es[i][1].Str() && Proche(c.Mp, es[i][2].ToFloat()), "lancement %d (%s) : « %s » mana %.0f, attendu « %s » %.0f", i, spec[i][0], r.c_str(), c.Mp, es[i][1].Str().c_str(), es[i][2].ToFloat());
			m.W.Step(0.5);
		}
		c.Ult = 100; std::string r = TryCast(m.W, lib, *lib.Find("F10"), Ctx());
		VERIF(r == es[6][1].Str() && Proche(c.Ult, es[6][3].ToFloat()), "ultime");
		c.ManaThrift = true; c.Mp = 100; c.Cooldowns.clear(); r = TryCast(m.W, lib, *lib.Find("F5"), Ctx());
		VERIF(r == es[7][1].Str() && Proche(c.Mp, es[7][2].ToFloat()), "économie de mana : %.1f au lieu de %.1f", c.Mp, es[7][2].ToFloat());
	}
	std::printf("%d vérifications, %d échecs\n", verifs, echecs);
	return echecs ? 1 : 0;
}
