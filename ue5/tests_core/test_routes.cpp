// Systèmes de la route : factions, embuscades, dangers de voyage, traques.
#include "../Velorne/Source/Velorne/Core/VelorneRoutes.h"
#include <cstdio>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s\n", m); } } while (0)
int main() {
	{ Factions F; CHECK(F.Gain("garde", 25).find("découverte") != std::string::npos, "faction découverte");
	  CHECK(F.Gain("garde", 50).empty(), "pas de nouveau rang sous 100"); CHECK(F.Gain("garde", 30).find("Connu") != std::string::npos, "rang Connu à 100");
	  CHECK(F.Rank("garde") == 1 && F.List().size() == 9, "9 factions, rang 1"); }
	{ CHECK(CriminalsAt("desert", {}, false).size() == 1, "désert : Crochet Rouge");
	  CHECK(CriminalsAt("cote", {}, false).empty() && CriminalsAt("cote", {}, true).size() == 1, "Écume : seulement la nuit");
	  CHECK(CriminalsAt("plaines", {"grande_route_royale"}, false).size() == 1, "Chêne Rouge sur la Grande Route"); }
	{ RoadEvents E; XorShiftRandom R(3); int n = 0, amb = 0; double t = 0;
	  for (int i = 0; i < 60 * 3600; ++i) { RoadEvent e = E.Step(1.0, R, false, true, {"crochet_rouge"}); t += 1;
	    if (e.Kind != RoadEvent::K::None) { ++n; amb += e.Kind == RoadEvent::K::Ambush; if (n == 1) CHECK(t >= 120, "premier événement après 120 s"); E.Done(R); } }
	  CHECK(n > 400 && n < 1000, "rythme 150 à 270 s, 70 % de chances"); CHECK(amb > n / 5 && amb < n * 3 / 5, "40 % d'embuscades là où une faction est active");
	  RoadEvents S2; int s2 = 0; for (int i = 0; i < 3600; ++i) s2 += S2.Step(1.0, R, true, true, {}).Kind != RoadEvent::K::None; CHECK(s2 == 0, "jamais dans le village"); }
	{ Bounties B; CHECK(BountyList().size() == 5, "5 primes"); CHECK(B.AmbushCleared("crochet_rouge", {0, 0}).empty(), "indice seulement après acceptation");
	  CHECK(B.Accept("Q-CRIM-02") && !B.Accept("Q-CRIM-02"), "prime acceptée une fois");
	  CHECK(B.AmbushCleared("crochet_rouge", {0, 0}).find("1/2") != std::string::npos, "premier indice");
	  CHECK(B.AmbushCleared("crochet_rouge", {100, 46}).find("est") != std::string::npos, "repaire révélé avec la direction");
	  CHECK(B.LairNear({0, 0}).empty() && B.LairNear({130, 50}) == "Q-CRIM-02" && B.LairNear({130, 50}).empty(), "le chef apparaît une fois près du repaire");
	  int g = 0; std::string rel; CHECK(!B.Claim("Q-CRIM-02", g, rel), "pas payée avant la mort du chef");
	  B.ChiefDown("Q-CRIM-02"); CHECK(B.Claim("Q-CRIM-02", g, rel) && g == 1200 && rel == "rel_cimeterre_crochet" && B.BlackCoins == 1, "prime payée : or, relique, Écu Noir");
	  Bounties C; C.FromJson(B.ToJson()); CHECK(C.S["Q-CRIM-02"].State == "terminee" && C.BlackCoins == 1, "sauvegarde des primes"); }
	{ Bounties G; G.Accept("Q-CRIM-03"); G.AmbushCleared("scorie_noir", {0, 0}); G.AmbushCleared("scorie_noir", {200, 262});
	  CHECK(G.S["Q-CRIM-03"].State == "repaire", "Garrik : repaire révélé");
	  CHECK(G.LairNear({240, 262}).empty(), "Garrik : pas de chef en surface (repaire au fond de la mine)");
	  CHECK(Bounties::LairInMine("Q-CRIM-03") && !Bounties::LairInMine("Q-CRIM-02"), "seul Q-CRIM-03 est dans une mine");
	  CHECK(G.ChiefDue("Q-CRIM-03") && !G.ChiefDue("Q-CRIM-03"), "le chef du fond sort une seule fois");
	  G.ChiefLeft("Q-CRIM-03"); CHECK(G.ChiefDue("Q-CRIM-03"), "il réapparaît si le héros quitte la mine sans le vaincre");
	  G.ChiefDown("Q-CRIM-03"); CHECK(!G.ChiefDue("Q-CRIM-03"), "plus de chef une fois vaincu"); }
	CHECK(DirectionWord({0, 1}) == "sud" && DirectionWord({-1, 0}) == "ouest", "directions (z vers le sud)");
	std::printf("test_routes : %d vérifications réussies, %d échecs\n", ok, ko);
	return ko ? 1 : 0;
}
