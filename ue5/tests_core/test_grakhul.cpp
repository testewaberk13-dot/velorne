// Tests de Grakhul (dossier PvE v1.2, A1) : garde frontale persistante, contre du rempart, charge arrêtée
// par un obstacle, feinte à deux branches, interdits d'enchaînement. Tests de propriétés, hors d'Unreal.
#include "../Velorne/Source/Velorne/Core/VelorneBoss.h"
#include <cmath>
#include <cstdio>
#include <string>

using namespace velorne;
using namespace velorne::boss;

static int g_ok = 0, g_ko = 0;
#define CHECK(c, msg) do { if (c) ++g_ok; else { ++g_ko; std::printf("ÉCHEC : %s (ligne %d)\n", msg, __LINE__); } } while (0)

static BossDef Charger() {
	Json j; std::string err; BossDef d;
	if (!Json::ParseFile("../Velorne/Content/Data/boss/grakhul.json", j, &err)) { std::printf("JSON : %s\n", err.c_str()); return d; }
	if (!d.Load(j, &err)) std::printf("Chargement refusé : %s\n", err.c_str());
	return d;
}
static bool Commence(const std::string& s, const std::string& p) { return s.compare(0, p.size(), p) == 0; }

static void TestChargement() {
	BossDef d = Charger();
	CHECK(d.Patterns.size() == 9, "Grakhul : les 9 patterns validés sont programmés");
	CHECK(d.Garde.Active && d.Garde.PatternContre == "GRK-08", "garde frontale persistante, contre GRK-08");
	CHECK(d.Trouver("GRK-08") && d.Trouver("GRK-08")->Reactif, "GRK-08 n'est jamais tiré par le directeur");
}

static void TestDirecteur() {
	BossDef d = Charger();
	for (uint64_t g = 1; g <= 20; ++g) {
		XorShiftRandom r(g);
		Cerveau c(d, r);
		c.PlacerArene({0, 0}, {}, {});
		c.PlacerObstacles({{5, 5}, {-5, 5}, {5, -5}, {-5, -5}}, 0.4);
		for (int i = 0; i < 60 * 240; ++i) {
			const double t = i / 60.0;
			VueJoueur j;
			const int seg = static_cast<int>(t / 3.0) % 6;
			const Vec2 pts[] = {{2, 0}, {3, 2}, {0, 3}, {-2, 1}, {8, 0}, {1.5, -1}};
			j.Pos = pts[seg];
			c.Avancer(1.0 / 60, j);
			if (i % 30 == 0) c.InfligerAuBossDepuis(12, j.Pos);
		}
		std::string dernier; int phase = 1; bool rep = false, horsPhase = false, interdit = false, contrePhase1 = false, contreSansGarde = false, angleFaux = false;
		int bloques = 0;
		for (const auto& e : c.Journal) {
			if (Commence(e.Type, "phase:")) phase = std::stoi(e.Type.substr(6));
			if (e.Type == "bloque_garde") ++bloques;
			if (e.Type != "choix") continue;
			const PatternDef* p = d.Trouver(e.Pattern);
			if (e.Pattern == dernier && e.Pattern != "GRK-08") rep = true;
			if (!p || !p->Autorise(phase)) horsPhase = true;
			if (e.Pattern == "GRK-04" && (dernier == "GRK-03" || dernier == "GRK-06")) interdit = true;
			if (e.Pattern == "GRK-08") { if (phase == 1) contrePhase1 = true; if (bloques < 1) contreSansGarde = true; }
			dernier = e.Pattern;
		}
		(void)angleFaux;
		CHECK(!rep, "jamais deux fois de suite le même pattern");
		CHECK(!horsPhase, "aucun pattern hors de sa phase");
		CHECK(!interdit, "GRK-04 ne suit jamais GRK-03 ni GRK-06 (v0.3)");
		CHECK(!contrePhase1, "pas de contre du rempart en phase 1 (la garde se renforce seulement)");
		CHECK(!contreSansGarde, "le contre suit toujours des coups bloqués par la garde");
	}
}

static void TestGarde() {
	BossDef d = Charger();
	FixedRandom r(0.5);
	Cerveau c(d, r);
	c.PlacerArene({0, 0}, {}, {});
	VueJoueur j; j.Pos = {2, 0};
	c.Avancer(0.1, j);   // respiration de départ, garde fermée, face au joueur
	const double pv = c.Pv();
	CHECK(c.InfligerAuBossDepuis(50, {2, 0}), "coup de face pendant la garde : bloqué");
	CHECK(c.Pv() == pv, "coup bloqué : aucun dégât");
	CHECK(!c.InfligerAuBossDepuis(50, {-2, 0}), "coup de dos : non bloqué");
	CHECK(c.Pv() == pv - 50, "coup de dos : dégâts reçus");
	CHECK(c.CoupsDansGarde() >= 1, "le compteur de coups dans la garde monte");
	// pendant un temps actif, la garde est ouverte
	bool ouvert = false;
	for (int i = 0; i < 60 * 10 && !ouvert; ++i) {
		c.Avancer(1.0 / 60, j);
		if (c.EtatCourant() == Etat::Actif) ouvert = !c.InfligerAuBossDepuis(1, {2, 0});
	}
	CHECK(ouvert, "garde ouverte pendant un temps actif");
}

static void TestContre() {
	BossDef d = Charger();
	FixedRandom r(0.5);
	Cerveau c(d, r);
	c.PlacerArene({0, 0}, {}, {});
	c.InfligerAuBoss(d.PvMax * 0.45);   // phase 2
	VueJoueur j; j.Pos = {2, 0};
	for (int i = 0; i < 60 * 4; ++i) c.Avancer(1.0 / 60, j);   // transition et grâce
	// attendre une respiration, puis marteler la garde
	int frappes = 0;
	for (int i = 0; i < 60 * 20 && frappes < 6; ++i) {
		c.Avancer(1.0 / 60, j);
		if (c.EtatCourant() == Etat::Respiration && i % 4 == 0 && c.InfligerAuBossDepuis(5, j.Pos)) ++frappes;
	}
	bool contre = false;
	for (int i = 0; i < 60 * 6 && !contre; ++i) {
		c.Avancer(1.0 / 60, j);
		if (c.PatternCourant() && c.PatternCourant()->Id == "GRK-08") contre = true;
	}
	CHECK(frappes >= 4, "la garde a bloqué une série de coups");
	CHECK(contre, "phase 2 : après le seuil, Grakhul joue le Contre du rempart");
}

static void TestCharge(bool avecObstacle, bool& heurte, double& xFinal) {
	BossDef d = Charger();
	std::vector<PatternDef> g; for (const auto& p : d.Patterns) if (p.Id == "GRK-06" || p.Id == "GRK-02") g.push_back(p);
	d.Patterns = g;
	for (auto& p : d.Patterns) if (p.Id == "GRK-02") p.Poids = 0.0001;
	FixedRandom r(0.99);
	Cerveau c(d, r);
	c.PlacerArene({0, 0}, {}, {});
	if (avecObstacle) c.PlacerObstacles({{3.5, 0}}, 0.4);
	heurte = false; xFinal = 0;
	for (int i = 0; i < 60 * 8; ++i) {
		VueJoueur j; j.Pos = {9, 0};
		c.Avancer(1.0 / 60, j);
		for (const auto& e : c.Journal) if (e.Type == "obstacle") heurte = true;
		if (c.EtatCourant() == Etat::Actif && c.PatternCourant() && c.PatternCourant()->Id == "GRK-06") xFinal = c.Position().X;
		if (heurte) break;
	}
	xFinal = c.Position().X;
}

static void TestChargeObstacle() {
	bool h; double x;
	TestCharge(true, h, x);
	CHECK(h, "GRK-06 : la charge s'arrête sur le piquet");
	CHECK(x < 3.5 - 0.4, "GRK-06 : Grakhul ne traverse pas le piquet");
	TestCharge(false, h, x);
	CHECK(!h, "GRK-06 : sans obstacle, pas d'arrêt");
}

static void TestFeinte() {
	BossDef d = Charger();
	int brancheA = 0, brancheB = 0; bool deuxBranches = false, indiceTardif = false;
	for (uint64_t g = 1; g <= 40; ++g) {
		std::vector<PatternDef> keep; for (const auto& p : d.Patterns) if (p.Id == "GRK-07" || p.Id == "GRK-02") keep.push_back(p);
		BossDef dd = d; dd.Patterns = keep; dd.Seuils = {0.99}; dd.Garde.Active = false;
		XorShiftRandom r(g);
		Cerveau c(dd, r);
		c.PlacerArene({0, 0}, {}, {});
		c.InfligerAuBoss(dd.PvMax * 0.05);
		for (int i = 0; i < 60 * 25; ++i) { VueJoueur j; j.Pos = {2.5, 0}; c.Avancer(1.0 / 60, j); }
		bool dansFeinte = false; std::string vue; double tBranche = -1;
		for (const auto& e : c.Journal) {
			if (e.Type == "choix") { dansFeinte = e.Pattern == "GRK-07"; vue.clear(); }
			if (!dansFeinte) continue;
			if (Commence(e.Type, "branche:")) { tBranche = e.T; }
			if (e.Type == "actif:taille_continue") { ++brancheA; if (!vue.empty()) deuxBranches = true; vue = "A"; }
			if (e.Type == "actif:frappe_de_garde") { ++brancheB; if (!vue.empty()) deuxBranches = true; vue = "B"; }
			if ((e.Type == "actif:taille_continue" || e.Type == "actif:frappe_de_garde") && (tBranche < 0 || e.T - tBranche < dd.MinLecture - 1e-6)) indiceTardif = true;
		}
	}
	CHECK(brancheA > 0 && brancheB > 0, "GRK-07 : les deux branches existent");
	CHECK(!deuxBranches, "GRK-07 : une seule branche jouée par feinte");
	CHECK(!indiceTardif, "GRK-07 : l'indice précède la branche d'au moins le minimum de lecture");
}

int main() {
	TestChargement();
	TestDirecteur();
	TestGarde();
	TestContre();
	TestChargeObstacle();
	TestFeinte();
	std::printf("test_grakhul : %d vérifications réussies, %d échecs\n", g_ok, g_ko);
	return g_ko ? 1 : 0;
}
