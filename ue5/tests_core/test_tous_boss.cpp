// Tests de propriétés communs à TOUS les boss (Content/Data/boss/*.json), dossier PvE v1.2, IV.1.
// Pour chaque boss : chargement et règles d'équité, déterminisme, même combat à 30/60/120 images/s,
// jamais deux fois le même pattern, phases respectées, grâce après transition, budget de pression,
// aucune rotation pendant l'actif, leurres sans dégâts, et chaque pattern effectivement joué.
#include "../Velorne/Source/Velorne/Core/VelorneBoss.h"
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <map>
#include <set>
#include <string>

using namespace velorne;
using namespace velorne::boss;

static int g_ok = 0, g_ko = 0;
static std::string g_boss;
#define CHECK(c, msg) do { if (c) ++g_ok; else { ++g_ko; std::printf("ÉCHEC [%s] : %s\n", g_boss.c_str(), std::string(msg).c_str()); } } while (0)
static bool Commence(const std::string& s, const std::string& p) { return s.compare(0, p.size(), p) == 0; }

// Joueur scripté : alterne distances (collé, moyen, loin), côtés (face, flanc, dos) et vitesses.
static VueJoueur Joueur(double t) {
	t = std::floor(t * 2.0 + 1e-9) / 2.0;   // positions par demi-seconde : identiques à 30, 60 et 120 images/s
	static const double rayons[] = {1.6, 3.0, 7.5, 2.4, 5.0, 10.0, 2.0, 4.0};
	const int seg = static_cast<int>(t / 2.5);
	const double r = rayons[seg % 8];
	const double ang = (seg % 2 ? 1.0 : -1.0) * t * 0.45 + seg * 1.1;
	VueJoueur v;
	v.Pos = {r * std::cos(ang), r * std::sin(ang)};
	v.Vel = {-r * std::sin(ang) * 0.45, r * std::cos(ang) * 0.45};
	return v;
}

struct Resultat { std::vector<Evenement> J; std::set<std::string> Joues; int Touches = 0, TouchesLeurre = 0; bool Suivi = false; };

static Resultat Simuler(const BossDef& d, uint64_t graine, double dt, double duree, double dps) {
	XorShiftRandom r(graine);
	Cerveau c(d, r);
	c.PlacerArene({0, 0}, {{-4, 4}, {-4, -4}, {4, -4}}, {{8, 0}, {-8, 0}, {0, 8}, {0, -8}});
	c.PlacerObstacles({{6, 6}, {-6, 6}, {6, -6}, {-6, -6}}, 0.4);
	Resultat res;
	c.SurToucheJoueur = [&](const VolumeActif& v) { ++res.Touches; if (v.Def.Mensonge) ++res.TouchesLeurre; };
	const int n = static_cast<int>(std::lround(duree / dt));
	const int parDemi = static_cast<int>(std::lround(0.5 / dt));
	Vec2 dirActif; std::string cle;
	for (int i = 0; i < n; ++i) {
		const VueJoueur j = Joueur(i * dt);
		c.Avancer(dt, j);
		if ((i + 1) % parDemi == 0) c.InfligerAuBossDepuis(dps * 0.5, j.Pos);
		if (c.EtatCourant() == Etat::Actif && c.TempsCourant()) {
			const std::string k = c.PatternCourant()->Id + "/" + c.TempsCourant()->Nom + "/" + std::to_string(c.Journal.size() > 0 ? 0 : 0);
			if (k != cle) { cle = k; dirActif = c.Direction(); }
			else if (std::fabs(c.Direction().X - dirActif.X) > 1e-9 || std::fabs(c.Direction().Y - dirActif.Y) > 1e-9) {
				// une téléportation réoriente le boss au début de l'actif : on ne compte que la rotation en cours d'actif
				res.Suivi = true;
			}
		} else cle.clear();
	}
	res.J = c.Journal;
	for (const auto& e : c.Journal) if (e.Type == "choix") res.Joues.insert(e.Pattern);
	return res;
}

static bool Egal(const std::vector<Evenement>& x, const std::vector<Evenement>& y) {
	if (x.size() != y.size()) return false;
	for (size_t i = 0; i < x.size(); ++i)
		if (x[i].Type != y[i].Type || x[i].Pattern != y[i].Pattern || std::fabs(x[i].T - y[i].T) > 1e-6) return false;
	return true;
}

static void TesterBoss(const std::string& chemin) {
	Json j; std::string err; BossDef d;
	g_boss = std::filesystem::path(chemin).filename().string();
	CHECK(Json::ParseFile(chemin, j, &err), "JSON lisible " + err);
	const bool charge = d.Load(j, &err);
	CHECK(charge, "chargement et règles d'équité : " + err);
	if (!charge) return;
	const double dps = d.PvMax / 200.0;   // ~200 s de combat : toutes les phases sont atteintes

	auto a = Simuler(d, 11, 1.0 / 60, 240, dps);
	CHECK(Egal(a.J, Simuler(d, 11, 1.0 / 60, 240, dps).J), "même graine, même combat");
	CHECK(Egal(a.J, Simuler(d, 11, 1.0 / 30, 240, dps).J), "même combat à 30 images/s");
	CHECK(Egal(a.J, Simuler(d, 11, 1.0 / 120, 240, dps).J), "même combat à 120 images/s");

	std::set<std::string> joues;
	std::set<int> phasesVues;
	for (uint64_t g = 1; g <= 16; ++g) {
		auto r = Simuler(d, g, 1.0 / 60, 240, dps);
		joues.insert(r.Joues.begin(), r.Joues.end());
		CHECK(r.TouchesLeurre == 0, "un leurre ne touche jamais");
		CHECK(!r.Suivi, "aucune rotation pendant un temps actif");
		std::string dernier; int phase = 1; double pression = 0, finGrace = 0;
		bool rep = false, horsPhase = false, grace = false, budget = false;
		double maxPression = 0; for (const auto& p : d.Patterns) maxPression = std::max(maxPression, p.Pression);
		phasesVues.insert(1);
		for (const auto& e : r.J) {
			if (Commence(e.Type, "phase:")) { phase = std::stoi(e.Type.substr(6)); phasesVues.insert(phase); finGrace = e.T + d.DureeTransition + d.Grace - 1e-6; }
			if (e.Type == "respiration") pression = 0;
			if (Commence(e.Type, "actif:") && e.T < finGrace) grace = true;
			if (e.Type != "choix") continue;
			const PatternDef* p = d.Trouver(e.Pattern);
			if (!p || !p->Autorise(phase)) horsPhase = true;
			if (p && !p->Reactif && e.Pattern == dernier) rep = true;
			pression += p ? p->Pression : 0;
			if (pression > d.BudgetPression + maxPression + 1e-9) budget = true;
			dernier = e.Pattern;
		}
		CHECK(!rep, "jamais deux fois de suite le même pattern");
		CHECK(!horsPhase, "aucun pattern hors de sa phase");
		CHECK(!grace, "aucune attaque pendant une transition et son délai de grâce");
		CHECK(!budget, "budget de pression respecté (respirations)");
	}
	CHECK(phasesVues.size() == d.Seuils.size() + 1, "toutes les phases sont atteintes");
	for (const auto& p : d.Patterns)
		if (!p.Reactif) CHECK(joues.count(p.Id), p.Id + " (" + p.Nom + ") est bien joué au moins une fois");
	std::printf("  %-18s %2zu patterns, %zu phases\n", g_boss.c_str(), d.Patterns.size(), d.Seuils.size() + 1);
}

int main() {
	std::vector<std::string> fichiers;
	for (const auto& e : std::filesystem::directory_iterator("../Velorne/Content/Data/boss"))
		if (e.path().extension() == ".json") fichiers.push_back(e.path().string());
	std::sort(fichiers.begin(), fichiers.end());
	for (const auto& f : fichiers) TesterBoss(f);
	std::printf("test_tous_boss : %zu boss, %d vérifications réussies, %d échecs\n", fichiers.size(), g_ok, g_ko);
	return g_ko ? 1 : 0;
}
