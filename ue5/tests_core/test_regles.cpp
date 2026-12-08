// Tests d'équivalence : le portage C++ (dossier ue5/Velorne/Source/Velorne/Core) doit reproduire exactement
// les résultats du code Godot (references_*.txt, produits par godot/tools/ue5/references_regles.gd).
#include "../Velorne/Source/Velorne/Core/VelorneSpin.h"
#include "../Velorne/Source/Velorne/Core/VelorneCombat.h"
#include "../Velorne/Source/Velorne/Core/VelorneHeroHit.h"
#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
using namespace velorne;

static int echecs = 0, verifs = 0;
#define VERIF(cond, ...) do { ++verifs; if (!(cond)) { ++echecs; if (echecs < 25) { std::printf("ÉCHEC %s:%d : ", __FILE__, __LINE__); std::printf(__VA_ARGS__); std::printf("\n"); } } } while (0)
static bool proche(double a, double b, double eps = 1e-6) { return std::fabs(a - b) <= eps * std::max(1.0, std::fabs(b)); }

static void test_spin() {
	SpinRules rules; VERIF(rules.IsCanon(), "taux canon");
	std::ifstream f("references_spin.txt"); std::string ligne; int n = 0;
	while (std::getline(f, ligne)) {
		std::istringstream is(ligne); int since; std::vector<double> seq(8);
		is >> since; for (auto& v : seq) is >> v;
		int tier, forced, dbl, tier2, after; is >> tier >> forced >> dbl >> tier2 >> after;
		SequenceRandom rng(seq); SpinResult r = rules.Spin(rng, since);
		VERIF(r.Tier == tier && r.Forced == (forced != 0) && r.Double == (dbl != 0) && r.Tier2 == tier2 && r.Since == after,
			"tirage %d : obtenu %d/%d/%d/%d/%d, attendu %d/%d/%d/%d/%d", n, r.Tier, r.Forced, r.Double, r.Tier2, r.Since, tier, forced, dbl, tier2, after);
		++n;
	}
	VERIF(n == 6000, "6000 tirages lus (%d)", n);
	// distribution sur un million de tirages sans garantie : proche de 5/25/35/25/10
	XorShiftRandom g(42); int cpt[6] = {0};
	for (int i = 0; i < 1000000; ++i) cpt[rules.RollTier(g)]++;
	const int canon[6] = {0, 5, 25, 35, 25, 10};
	for (int k = 1; k <= 5; ++k) VERIF(std::fabs(cpt[k] / 10000.0 - canon[k]) < 0.3, "rareté %d : %.2f %% au lieu de %d %%", k, cpt[k] / 10000.0, canon[k]);
}

static CombatWorld monde(double, FixedRandom& rng) {
	CombatWorld w; w.Rng = &rng;
	w.Caster.BaseMag = 37; w.Caster.BaseAtk = 23; w.Caster.Crit = 0.25; w.Caster.CritDmg = 1.8;
	return w;
}
static int cible(CombatWorld& w, Vec2 p, double hp, std::map<std::string, double> res, bool boss = false, bool heavy = false) {
	CombatTarget t; t.Pos = p; t.Hp = hp; t.MaxHp = hp; t.Resistances = res; t.IsBoss = boss; t.IsHeavy = heavy; t.RadiusM = 0.5; return w.AddTarget(t);
}

static void test_combat() {
	std::ifstream f("references_combat.txt"); std::string ligne; int scen = 0;
	const double hasards[6] = {0.0, 0.1, 0.24, 0.5, 0.77, 0.99};
	while (std::getline(f, ligne)) {
		std::istringstream is(ligne); std::string tag, nom; int nc, nl; is >> tag >> nom >> nc >> nl;
		FixedRandom rng(hasards[scen]); CombatWorld w = monde(hasards[scen], rng);
		int a = cible(w, {3, 1}, 500, {{"feu", 0.2}, {"glace", -0.3}});
		int b = cible(w, {-2, 4}, 2000, {{"foudre", 0.5}}, true);
		int c = cible(w, {0, -6}, 300, {}, false, true);
		auto& T = w.Targets;
		w.Strike(T[a], 1.4, false, "physique");
		w.Strike(T[b], 2.0, true, "foudre", 200.0, 1.0);
		w.InnateHit(T[a], 1.1, "burn", 3, "feu", 90.0);
		for (int i = 0; i < 9; ++i) w.Step(0.25);
		w.Strike(T[a], 1.0, true, "glace");
		w.ApplyStatus(T[c], "slow"); w.Strike(T[c], 1.2, true, "foudre", 60.0, 0.5);
		w.Step(1.6);
		w.ApplyStatus(T[c], "slow"); w.Strike(T[c], 0.8, true, "feu");
		T[c].Poison = 2.0; w.Step(1.6); w.Strike(T[c], 0.5, true, "feu");
		T[b].CurseUntil = w.Time + 5.0; w.Strike(T[b], 1.0, true, "lumiere");
		w.InnateHit(T[b], 3.0, "root", 5, "ombre", 150.0, 2.0);
		w.InnateHit(T[c], 50.0, "stun", 2, "terre", 300.0);
		w.Caster.Buffs["volcan"] = w.Time + 10.0; w.Strike(T[a], 1.0, true, "arcane", 120.0, 0.0, true); w.Strike(T[a], 1.0, false, "physique", 120.0, 0.0, true);
		VERIF((int)w.Targets.size() == nc, "%s : nombre de cibles", nom.c_str());
		for (int i = 0; i < nc; ++i) {
			std::getline(f, ligne); std::istringstream ic(ligne); std::string t; double hp, burn, slow, root, stun, kbx, kby; int dead;
			ic >> t >> hp >> dead >> burn >> slow >> root >> stun >> kbx >> kby; const auto& e = w.Targets[i];
			VERIF(proche(e.Hp, hp) && e.Dead == (dead != 0), "%s cible %d : PV %.4f mort %d, attendu %.4f %d", nom.c_str(), i, e.Hp, e.Dead, hp, dead);
			VERIF(proche(e.Burn, burn) && proche(e.SlowT, slow) && proche(e.RootT, root) && proche(e.Stun, stun), "%s cible %d : états", nom.c_str(), i);
			VERIF(proche(e.Kb.X, kbx) && proche(e.Kb.Y, kby), "%s cible %d : recul (%.6f, %.6f) attendu (%.6f, %.6f)", nom.c_str(), i, e.Kb.X, e.Kb.Y, kbx, kby);
		}
		VERIF((int)w.Log.size() == nl, "%s : %zu entrées de journal, attendu %d", nom.c_str(), w.Log.size(), nl);
		for (int i = 0; i < nl; ++i) {
			std::getline(f, ligne); std::istringstream il(ligne); std::string t, el, re, src; double tm, dmg; int e, crit;
			il >> t >> tm >> e >> dmg >> el >> re >> crit >> src;
			if (i >= (int)w.Log.size()) continue;
			const auto& L = w.Log[i];
			VERIF(proche(L.T, tm) && L.Target == e && proche(L.Dmg, dmg) && (L.El.empty() ? "-" : L.El) == el && (L.Reaction.empty() ? "-" : L.Reaction) == re && L.Crit == (crit != 0) && (L.Src.empty() ? "-" : L.Src) == src,
				"%s journal %d : %.2f/%d/%.1f/%s/%s, attendu %.2f/%d/%.1f/%s/%s", nom.c_str(), i, L.T, L.Target, L.Dmg, L.El.c_str(), L.Reaction.c_str(), tm, e, dmg, el.c_str(), re.c_str());
		}
		++scen;
	}
	VERIF(scen == 6, "6 scénarios lus (%d)", scen);
}

static void test_coups_recus() {
	HeroDefense h;
	auto r = ResolveHeroHit(h, 40, "jaune"); VERIF(r.Result == "touche" && proche(r.Dmg, 40), "touche simple");
	h.Iframes = 0.2; r = ResolveHeroHit(h, 40, "rouge"); VERIF(r.Result == "esquive" && r.Dmg == 0, "esquive pendant l'invulnérabilité");
	h.Iframes = 0; h.Guarding = true; h.InParryWindow = true; r = ResolveHeroHit(h, 40, "jaune"); VERIF(r.Result == "parade" && r.Dmg == 0 && proche(r.AttackerStagger, 1.2), "parade");
	r = ResolveHeroHit(h, 40, "rouge"); VERIF(r.Result == "touche" && proche(r.Dmg, 40), "le rouge ne se garde pas");
	h.InParryWindow = false; r = ResolveHeroHit(h, 40, "jaune"); VERIF(r.Result == "garde" && proche(r.Dmg, 12) && proche(r.StaminaAfter, 68), "garde jaune");
	r = ResolveHeroHit(h, 40, "bleu"); VERIF(r.Result == "garde" && proche(r.Dmg, 24), "le bleu se garde mal (0,6)");
	h.Stamina = 10; r = ResolveHeroHit(h, 40, "jaune"); VERIF(r.Result == "garde_brisee" && proche(r.Dmg, 32) && r.ExhaustedAfter && proche(r.StunApplied, 0.8), "garde brisée");
	h.Stamina = 100; h.DamageTakenMult = 0.7; r = ResolveHeroHit(h, 40, "jaune"); VERIF(proche(r.Dmg, 12 * 0.7), "bouclier de renforcement");
	h.Dead = true; r = ResolveHeroHit(h, 40, "jaune"); VERIF(r.Dmg == 0, "héros mort");
}

int main() {
	test_spin(); test_combat(); test_coups_recus();
	std::printf("%d vérifications, %d échecs\n", verifs, echecs);
	return echecs ? 1 : 0;
}
