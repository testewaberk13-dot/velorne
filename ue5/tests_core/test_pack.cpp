// Alphas de meute : attaques, ordres, signal, renforts, aura.
#include "../Velorne/Source/Velorne/Core/VelornePack.h"
#include <cstdio>
#include <set>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s\n", m); } } while (0)
int main() {
	CHECK(AlphaDefs().size() == 5 && FindAlpha("gorrak") && !FindAlpha("x"), "5 alphas");
	for (const AlphaDef& A : AlphaDefs()) CHECK(A.Attacks.size() == 5, "5 attaques par alpha");
	{ PackState P(FindAlpha("gorrak")); XorShiftRandom R(7); std::string a, b; bool trois = false; std::set<std::string> vu;
	  for (int i = 0; i < 2000; ++i) { std::string x = P.NextAttack(R); vu.insert(x); if (x == a && x == b) trois = true; b = a; a = x; if (i == 300) P.Phase = 2; }
	  CHECK(!trois, "jamais 3 fois la même attaque"); CHECK(vu.size() == 5, "phase 2 : les 5 attaques"); }
	{ PackState P(FindAlpha("gorrak")); XorShiftRandom R(9); std::set<std::string> vu; for (int i = 0; i < 500; ++i) vu.insert(P.NextAttack(R));
	  CHECK(vu.size() == 4 && !vu.count("charge"), "phase 1 : 4 attaques seulement"); }
	{ PackState P(FindAlpha("gorrak")); CHECK(P.AuraBonus(0) > 0.29 && P.AuraBonus(5) < P.AuraBonus(1) && P.AuraBonus(10) == 0.0, "aura décroissante");
	  CHECK(P.Step(0.1, 20, true, 5, 0, false).Order == "RETRAITE", "retraite en zone sûre");
	  CHECK(P.Step(0.1, 8, false, 5, 0, false).Order == "ENCERCLER", "encercler");
	  CHECK(P.Step(0.1, 4, false, 2, 0, false).Order == "CHARGER", "charger");
	  P.StartSignal(); CHECK(P.InterruptSignal() && !P.InterruptSignal(), "signal interruptible");
	  P.StartSignal(); auto o = P.Step(2.5, 8, false, 3, 2, false); CHECK(o.Order == "RENFORTS" && o.Spawn == 2 && P.Reinforcements == 1, "renforts après le signal");
	  CHECK(P.Step(0.1, 8, false, 3, 0, true).Phase2 && P.Phase == 2, "phase 2 sous 50 % PV");
	  P.Die(); CHECK(P.AuraBonus(0) == 0.0 && P.Disorganized && P.Step(1, 1, false, 5, 0, false).Order.empty(), "mort : meute désorganisée"); }
	std::printf("pack : %d ok, %d échec\n", ok, ko); return ko ? 1 : 0; }
