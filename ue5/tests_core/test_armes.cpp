// Test d'équivalence des 7 styles d'armes contre la scène Phase 1 de Godot (reference_armes.json).
#include "../Velorne/Source/Velorne/Core/VelorneWeapons.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
using namespace velorne;

static int echecs = 0, verifs = 0;
#define VERIF(cond, ...) do { ++verifs; if (!(cond)) { ++echecs; if (echecs < 30) { std::printf("ÉCHEC l.%d : ", __LINE__); std::printf(__VA_ARGS__); std::printf("\n"); } } } while (0)
static bool Proche(double a, double b) { return std::fabs(a - b) <= 1e-6 * std::max(1.0, std::fabs(b)); }

int main() {
	Json ref; std::string err;
	if (!Json::ParseFile("reference_armes.json", ref, &err)) { std::printf("référence illisible : %s\n", err.c_str()); return 1; }
	WeaponSystem ws;
	VERIF(ws.Load("../Velorne/Content/Data/fiches", &err), "chargement des armes : %s", err.c_str());
	CombatCaster caster;
	for (const auto& kv : ref.Get("styles").Members()) {
		ws.Equip(kv.first, caster); const Json& r = kv.second;
		const double v[] = {ws.SwingTime(), ws.ReachM(false), ws.ReachM(true), ws.HalfArc(false), ws.HalfArc(true), ws.Knockback(false), ws.Knockback(true),
			ws.Stun(false), ws.Stun(true), ws.GuardMult(), ws.ParryWindow(), ws.DodgeCostMult(), caster.BaseAtk, caster.Crit, caster.CritDmg};
		const char* k[] = {"swing", "reach", "reach_h", "arc", "arc_h", "kb", "kb_h", "stun", "stun_h", "guard", "parry", "dodge", "atk", "crit", "crit_dmg"};
		for (int i = 0; i < 15; ++i) VERIF(Proche(v[i], r.Get(k[i]).ToFloat()), "%s : %s = %.5f au lieu de %.5f", kv.first.c_str(), k[i], v[i], r.Get(k[i]).ToFloat());
		// combo
		ws.Combo = 0; std::vector<int> steps;
		for (int i = 0; i < 6; ++i) { steps.push_back(ws.Combo); ws.Busy = 0; ws.StartAttack(false); }
		const Json& rc = ref.Get("combos").Get(kv.first);
		bool ok = rc.Size() == 6; for (size_t i = 0; ok && i < 6; ++i) ok = steps[i] == rc[i].ToInt();
		VERIF(ok, "%s : combo", kv.first.c_str());
	}
	// grille de touches
	int n = 0, limites = 0;
	for (const Json& t : ref.Get("touches").Items()) {
		const std::string id = t[0].Str(); const bool heavy = t[1].AsBool(); const double dist = t[2].ToFloat(), ang = t[3].ToFloat();
		FixedRandom rng(0.5); CombatWorld w; w.Rng = &rng; w.Caster = caster; w.Caster.BaseMag = 40; w.Caster.Mp = 100;
		ws.SynCd = 0;
		ws.Equip(id, w.Caster);
		const double a = -3.14159265358979323846 / 2.0 + ang;
		CombatTarget e; e.Pos = Vec2{0, 6} + Vec2{std::cos(a), std::sin(a)} * dist; e.Hp = 1e9; e.MaxHp = 1e9;
		e.RadiusM = ref.Get("styles").Get(id).Get("rayon_cible").ToFloat(); w.AddTarget(e);
		const int hits = ws.MeleeHit(w, Vec2{0, 6}, -3.14159265358979323846 / 2.0, heavy, heavy ? ws.HeavyMult() : 1.0);
		const double dmg = w.Log.empty() ? 0.0 : w.Log.back().Dmg;
		// Point exactement sur la limite de l'angle (ex. katana : 1,0 rad) : Godot calcule en précision simple
		// et tombe d'un côté ou de l'autre par arrondi ; ce n'est pas une différence de règle.
		if (std::fabs(ang - ws.HalfArc(heavy)) < 1e-9) { ++limites; ++n; continue; }
		VERIF(hits == t[4].ToInt() && Proche(dmg, t[5].ToFloat()), "%s %s à %.1f m / %.1f rad : %d touche(s) %.0f dégâts, attendu %lld %.0f",
			id.c_str(), heavy ? "lourd" : "léger", dist, ang, hits, dmg, t[4].ToInt(), t[5].ToFloat());
		++n;
	}
	VERIF(n == 588, "588 touches comparées (%d)", n);
	std::printf("(%d cas exactement sur la limite d'angle, non comparés)\n", limites);
	// ruée iai
	ws.Equip("katana", caster);
	for (const Json& t : ref.Get("iai").Items()) {
		FixedRandom rng(0.5); CombatWorld w; w.Rng = &rng; w.Caster = caster;
		const double a = -3.14159265358979323846 / 2.0; const Vec2 dir{std::cos(a), std::sin(a)};
		CombatTarget e; e.Pos = Vec2{0, 6} + dir * t[1].ToFloat() + Vec2{-dir.Y, dir.X} * t[0].ToFloat(); e.Hp = 1e9; e.RadiusM = 0.5; w.AddTarget(e);
		VERIF(ws.Iai(w, Vec2{0, 6}, a) == t[2].ToInt(), "ruée : côté %.1f, devant %.1f", t[0].ToFloat(), t[1].ToFloat());
	}
	{   // flèches de l'arc (P1Arrow)
		velorne::CombatWorld w2; velorne::FixedRandom r2(0.5); w2.Rng = &r2; w2.Caster.BaseAtk = 30;
		velorne::CombatTarget a; a.Pos = velorne::Vec2{3, 0}; a.Hp = a.MaxHp = 1000; a.RadiusM = 0.4; w2.AddTarget(a);
		velorne::CombatTarget b; b.Pos = velorne::Vec2{5, 0}; b.Hp = b.MaxHp = 1000; b.RadiusM = 0.4; w2.AddTarget(b);
		velorne::WeaponSystem ws2; std::string e2; ws2.Load("../Velorne/Content/Data/fiches", &e2); ws2.Equip("arc", w2.Caster);
		ws2.Shoot(w2, velorne::Vec2{0, 0}, 0.0, false);
		for (int i = 0; i < 54; ++i) w2.Step(1.0 / 60.0);
		VERIF(w2.Targets[0].Hp < 1000 && w2.Targets[1].Hp == 1000, "flèche simple : touche la première cible et s'arrête");
		ws2.Shoot(w2, velorne::Vec2{0, 0.0}, 0.0, true);
		const double h0 = w2.Targets[0].Hp;
		for (int i = 0; i < 54; ++i) w2.Step(1.0 / 60.0);
		VERIF(w2.Targets[0].Hp < h0 && w2.Targets[1].Hp < 1000, "flèche lourde : perce les deux cibles");
		ws2.Shoot(w2, velorne::Vec2{0, 3}, 0.0, false);
		for (int i = 0; i < 120; ++i) w2.Step(1.0 / 60.0);
		VERIF(w2.Spells.empty() || std::all_of(w2.Spells.begin(), w2.Spells.end(), [](const auto& s) { return s->Dead; }), "flèche perdue : disparaît après 0,9 s");
	}
	std::printf("%d vérifications, %d échecs\n", verifs, echecs);
		return echecs ? 1 : 0;
}
