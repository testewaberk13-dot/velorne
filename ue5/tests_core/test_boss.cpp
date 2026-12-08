// Tests du cadre des boss et de Vaelor (dossier PvE v1.2, IV.1 et E1).
// Pas de référence Godot : Vaelor n'a jamais existé sous Godot. Ce sont des tests de propriétés
// (règles d'équité, déterminisme, ombre à retard fixe, VAE-10), exécutés hors d'Unreal.
#include "../Velorne/Source/Velorne/Core/VelorneBoss.h"
#include <cmath>
#include <cstdio>
#include <set>
#include <string>

using namespace velorne;
using namespace velorne::boss;

static int g_ok = 0, g_ko = 0;
#define CHECK(c, msg) do { if (c) ++g_ok; else { ++g_ko; std::printf("ÉCHEC : %s (ligne %d)\n", msg, __LINE__); } } while (0)

static const char* kChemin = "../Velorne/Content/Data/boss/vaelor.json";

static BossDef Charger() {
	Json j; std::string err; BossDef d;
	if (!Json::ParseFile(kChemin, j, &err)) { std::printf("JSON illisible : %s\n", err.c_str()); return d; }
	if (!d.Load(j, &err)) std::printf("Chargement refusé : %s\n", err.c_str());
	return d;
}

static bool Commence(const std::string& s, const std::string& p) { return s.compare(0, p.size(), p) == 0; }

// Joueur scripté : change de position toutes les 2 s (positions alignées sur les images de toutes les fréquences testées)
static VueJoueur Joueur(double t) {
	static const Vec2 pts[] = {{3, 0}, {4, 2}, {2.5, -1}, {6, 0}, {3, 3}, {1.8, 0}, {5, -2}, {3.2, 0.5}};
	VueJoueur v; v.Pos = pts[static_cast<int>(t / 2.0) % 8]; return v;
}

static std::vector<Evenement> Simuler(const BossDef& d, uint64_t graine, double dtImage, double duree, double dps) {
	XorShiftRandom r(graine);
	Cerveau c(d, r);
	c.PlacerArene({0, 0}, {{-4, 4}, {-4, -4}}, {{8, 0}, {-8, 0}, {0, 8}, {0, -8}});
	const int n = static_cast<int>(std::lround(duree / dtImage));
	const int parDemi = static_cast<int>(std::lround(0.5 / dtImage));
	for (int i = 0; i < n; ++i) {
		const double t = i * dtImage;
		c.Avancer(dtImage, Joueur(t));
		if ((i + 1) % parDemi == 0) c.InfligerAuBoss(dps * 0.5);   // dégâts aux mêmes instants quelle que soit la fréquence
	}
	return c.Journal;
}

static void TestFormes() {
	VolumeActif v; v.Origine = {0, 0}; v.Direction = {1, 0};
	v.Def.Type = Forme::Arc; v.Def.Longueur = 3; v.Def.Angle = 90;
	CHECK(Contient(v, {2, 0}, 0), "arc : point devant");
	CHECK(!Contient(v, {-2, 0}, 0), "arc : point derrière");
	CHECK(!Contient(v, {1, 2}, 0), "arc : point hors de l'angle");
	v.Def.Type = Forme::Ligne; v.Def.Longueur = 4; v.Def.Largeur = 1;
	CHECK(Contient(v, {3.9, 0.4}, 0), "ligne : dedans");
	CHECK(!Contient(v, {3.9, 0.9}, 0), "ligne : hors largeur");
	CHECK(Contient(v, {3.9, 0.9}, 0.45), "ligne : rayon du joueur compté");
	v.Def.Type = Forme::Anneau; v.Def.Rayon = 3; v.Def.RayonInt = 2;
	CHECK(Contient(v, {2.5, 0}, 0) && !Contient(v, {1, 0}, 0), "anneau");
	v.Def.Type = Forme::Cercle; v.Def.Rayon = 1; v.Def.Decalage = 2;
	CHECK(Contient(v, {2.5, 0}, 0) && !Contient(v, {0, 0}, 0), "cercle décalé");
}

static void TestChargementEtEquite() {
	BossDef d = Charger();
	CHECK(d.Patterns.size() == 10, "Vaelor : 10 patterns programmés (VAE-06 = module, VAE-11 à venir)");
	CHECK(d.Trouver("VAE-10") && d.Trouver("VAE-10")->Mode == "duel_volonte", "VAE-10 en mode duel de volonté");
	Json j; std::string err;
	Json::Parse(R"({"id":"x","min_lecture":0.35,"patterns":[{"id":"A","phases":[1],"temps":[{"nom":"t","anticipation":0.1,"actif":0.2,"volumes":[{"forme":"arc","longueur":2,"angle":90}]}]}]})", j);
	BossDef mauvais;
	CHECK(!mauvais.Load(j, &err), "anticipation trop courte refusée au chargement");
	Json::Parse(R"({"id":"x","retard_ombre":0.1,"patterns":[{"id":"A","phases":[1],"ombre":true,"temps":[{"nom":"t","anticipation":0.5,"actif":0.3,"volumes":[{"forme":"arc","longueur":2,"angle":90}]}]}]})", j);
	BossDef mauvais2;
	CHECK(!mauvais2.Load(j, &err), "ombre plus rapide que le coup refusée (original et écho simultanés)");
}

static void TestDeterminismeEtImages() {
	BossDef d = Charger();
	auto a = Simuler(d, 42, 1.0 / 60, 150, 18);
	auto b = Simuler(d, 42, 1.0 / 60, 150, 18);
	auto c30 = Simuler(d, 42, 1.0 / 30, 150, 18);
	auto c120 = Simuler(d, 42, 1.0 / 120, 150, 18);
	auto egal = [](const std::vector<Evenement>& x, const std::vector<Evenement>& y) {
		if (x.size() != y.size()) return false;
		for (size_t i = 0; i < x.size(); ++i)
			if (x[i].Type != y[i].Type || x[i].Pattern != y[i].Pattern || std::fabs(x[i].T - y[i].T) > 1e-6) return false;
		return true;
	};
	CHECK(egal(a, b), "même graine : même combat");
	CHECK(egal(a, c30), "30 images/s : même combat qu'à 60");
	CHECK(egal(a, c120), "120 images/s : même combat qu'à 60");
	auto autre = Simuler(d, 7, 1.0 / 60, 150, 18);
	CHECK(!egal(a, autre), "autre graine : combat différent");
}

static void TestDirecteur() {
	BossDef d = Charger();
	for (uint64_t g = 1; g <= 20; ++g) {
		auto jr = Simuler(d, g, 1.0 / 60, 200, 15);
		std::string dernier; int phase = 1; double pressionDepuisResp = 0; bool repetition = false, horsPhase = false, echoPhase1 = false, pressionDepassee = false;
		double finGrace = 0; bool attaqueEnGrace = false; int choix = 0, respirations = 0;
		for (const auto& e : jr) {
			if (Commence(e.Type, "phase:")) { phase = std::stoi(e.Type.substr(6)); finGrace = e.T + d.DureeTransition + d.Grace - 1e-6; }
			if (e.Type == "respiration") { pressionDepuisResp = 0; ++respirations; }
			if (e.Type == "choix") {
				++choix;
				if (e.Pattern == dernier) repetition = true;
				dernier = e.Pattern;
				const PatternDef* p = d.Trouver(e.Pattern);
				if (!p || !p->Autorise(phase)) horsPhase = true;
				pressionDepuisResp += p ? p->Pression : 0;
				if (pressionDepuisResp > d.BudgetPression + 2.0 + 1e-9) pressionDepassee = true;
			}
			if (e.Type == "echo" && phase < d.PhaseOmbre) echoPhase1 = true;
			if (Commence(e.Type, "actif:") && e.T < finGrace) attaqueEnGrace = true;
		}
		CHECK(!repetition, "jamais deux fois de suite le même pattern");
		CHECK(!horsPhase, "aucun pattern hors de sa phase");
		CHECK(!echoPhase1, "pas d'écho de l'ombre avant la phase 2");
		CHECK(!pressionDepassee, "budget de pression respecté : respiration obligatoire");
		CHECK(!attaqueEnGrace, "aucune attaque pendant une transition et son délai de grâce");
		CHECK(choix > 20 && respirations > 3, "le combat avance et respire");
	}
}

static void TestSuiviFigeEtOmbre() {
	BossDef d = Charger();
	XorShiftRandom r(3);
	Cerveau c(d, r);
	c.PlacerArene({0, 0}, {{-4, 4}}, {{8, 0}, {-8, 0}});
	bool suiviPendantActif = false, simultane = false, retardFaux = false;
	Vec2 dirActif; std::string cleActif;
	for (int i = 0; i < 60 * 240; ++i) {
		const double t = i / 60.0;
		VueJoueur j; j.Pos = {3.0 * std::cos(t * 0.7), 3.0 * std::sin(t * 0.7)};   // le joueur tourne autour du boss
		c.Avancer(1.0 / 60, j);
		if (i == 60 * 20) c.InfligerAuBoss(d.PvMax * 0.3);   // passer en phase 2
		if (c.EtatCourant() == Etat::Actif && c.PatternCourant()) {
			const std::string cle = c.PatternCourant()->Id + std::to_string(static_cast<int>(c.Journal.size()));
			if (cle != cleActif) { cleActif = cle; dirActif = c.Direction(); }
			else if (std::fabs(c.Direction().X - dirActif.X) > 1e-9 || std::fabs(c.Direction().Y - dirActif.Y) > 1e-9) suiviPendantActif = true;
		} else cleActif.clear();
		// original et écho jamais actifs en même temps pour un même pattern
		for (const auto& a : c.Volumes()) for (const auto& b : c.Volumes())
			if (a.Source == "boss" && b.Source == "ombre" && a.Pattern == b.Pattern
				&& c.Temps() >= a.Debut && c.Temps() <= a.Fin && c.Temps() >= b.Debut && c.Temps() <= b.Fin
				&& std::fabs(b.Debut - a.Debut - d.RetardOmbre) < 1e-6) simultane = true;
		for (const auto& v : c.Volumes())
			if (v.Source == "ombre") {
				bool trouve = false;
				for (const auto& e : c.Journal) if (e.Type == "echo" && e.Pattern == v.Pattern) trouve = true;
				if (!trouve) retardFaux = true;
			}
	}
	CHECK(!suiviPendantActif, "aucune rotation pendant le temps actif");
	CHECK(!simultane, "original et écho jamais actifs ensemble");
	CHECK(!retardFaux, "les volumes de l'ombre viennent bien des échos programmés");
	int echos = 0; for (const auto& e : c.Journal) if (e.Type == "echo") ++echos;
	CHECK(echos > 0, "l'ombre rejoue en phase 2 et 3");
	// Retard constant : chaque écho suit l'ouverture de son coup d'exactement retard_ombre
	bool constant = true;
	for (size_t i = 0; i < c.Journal.size(); ++i) {
		if (c.Journal[i].Type != "echo") continue;
		bool ok = false;
		for (size_t k = 0; k < i; ++k)
			if (Commence(c.Journal[k].Type, "actif:") && c.Journal[k].Pattern == c.Journal[i].Pattern
				&& std::fabs(c.Journal[i].T - c.Journal[k].T - d.RetardOmbre) < Cerveau::Pas + 1e-6) ok = true;
		if (!ok) constant = false;
	}
	CHECK(constant, "retard de l'ombre constant");
}

// VAE-10 : l'écho depuis la borne derrière le joueur ; s'il passe derrière Vaelor, l'écho frappe Vaelor.
static int DuelVolonte(bool joueurPasseDerriere, bool &toucheJoueurParEcho) {
	BossDef d = Charger();
	std::vector<PatternDef> garde;
	for (const auto& p : d.Patterns) if (p.Id == "VAE-10" || p.Id == "VAE-01") garde.push_back(p);
	d.Patterns = garde;
	for (auto& p : d.Patterns) if (p.Id == "VAE-01") p.Poids = 0.0001;   // VAE-10 choisi dès qu'il est permis
	d.Seuils = {0.99, 0.0};
	FixedRandom r(0.99);
	Cerveau c(d, r);
	c.PlacerArene({0, 0}, {{-4, 4}}, {{8, 0}, {-8, 0}, {0, 8}, {0, -8}});
	c.InfligerAuBoss(d.PvMax * 0.05);   // phase 2
	int touchesBoss = 0; toucheJoueurParEcho = false;
	c.SurToucheBoss = [&](const VolumeActif&) { ++touchesBoss; };
	c.SurToucheJoueur = [&](const VolumeActif& v) { if (v.Source == "ombre") toucheJoueurParEcho = true; };
	Vec2 pos{4, 0};
	bool fait = false;
	for (int i = 0; i < 60 * 30 && !fait; ++i) {
		VueJoueur j; j.Pos = pos;
		c.Avancer(1.0 / 60, j);
		if (c.PatternCourant() && c.PatternCourant()->Id == "VAE-10" && c.EtatCourant() == Etat::Actif && c.TempsCourant()->Nom == "estoc_de_face") {
			// esquive au moment de l'estoc
			const Vec2 boss = c.Position(), dir = c.Direction();
			pos = joueurPasseDerriere ? boss - dir * 2.0 : boss + dir * 3.0 + Vec2{-dir.Y, dir.X} * 2.5;
		}
		for (const auto& e : c.Journal) if (e.Type == "fin" && e.Pattern == "VAE-10") fait = true;
		if (touchesBoss) fait = true;
	}
	return touchesBoss;
}

static void TestDuelVolonte() {
	bool echoJoueur = false;
	CHECK(DuelVolonte(true, echoJoueur) == 1, "VAE-10 : le joueur passe derrière Vaelor, l'écho frappe son maître");
	CHECK(!echoJoueur, "VAE-10 : l'écho ne touche pas le joueur passé derrière");
	CHECK(DuelVolonte(false, echoJoueur) == 0, "VAE-10 : joueur sorti de l'axe, l'écho ne frappe pas Vaelor");
	CHECK(echoJoueur, "VAE-10 : joueur sorti de l'axe et immobile, l'écho le vise et le touche (il faut esquiver deux fois)");
}

static void TestGardeRiposte(bool frapper, bool& riposte, bool& ignoree) {
	BossDef d = Charger();
	std::vector<PatternDef> g; for (const auto& p : d.Patterns) if (p.Id == "VAE-03" || p.Id == "VAE-01") g.push_back(p);
	d.Patterns = g;
	for (auto& p : d.Patterns) if (p.Id == "VAE-01") p.Poids = 0.0001;
	FixedRandom r(0.99);
	Cerveau c(d, r);
	c.PlacerArene({0, 0}, {}, {});
	riposte = ignoree = false;
	const double pvAvant = c.Pv();
	for (int i = 0; i < 60 * 8; ++i) {
		VueJoueur j; j.Pos = {2, 0};
		c.Avancer(1.0 / 60, j);
		if (frapper && c.EtatCourant() == Etat::Actif && c.TempsCourant() && c.TempsCourant()->Garde) c.InfligerAuBoss(5);
	}
	for (const auto& e : c.Journal) {
		if (e.Type == "anticipation:riposte") riposte = true;
		if (e.Type == "riposte_ignoree") ignoree = true;
	}
	CHECK(c.Pv() == pvAvant, "la garde bloque les coups reçus");
}

static void TestGarde() {
	bool rip, ign;
	TestGardeRiposte(true, rip, ign);
	CHECK(rip && !ign, "VAE-03 : garde frappée, riposte jouée");
	TestGardeRiposte(false, rip, ign);
	CHECK(!rip && ign, "VAE-03 : garde non frappée, pas de riposte (v1.0)");
}


// VAE-11 : l'Œil du Vide n'agit que pendant une récupération de Vaelor, jamais en phase 1, et une borne coupe sa ligne.
static void TestOeilDuVide() {
	BossDef d = Charger();
	CHECK(d.Auxiliaires.size() == 1 && d.Auxiliaires[0].Id == "VAE-11", "VAE-11 chargé comme danger auxiliaire");
	bool horsRecup = false, phase1 = false; int lances = 0;
	for (uint64_t g = 1; g <= 10; ++g) {
		XorShiftRandom r(g);
		Cerveau c(d, r);
		c.PlacerArene({0, 0}, {{-4, 4}, {-4, -4}}, {{8, 0}, {-8, 0}, {0, 8}, {0, -8}});
		for (int i = 0; i < 60 * 180; ++i) {
			VueJoueur j; j.Pos = {3.0 * std::cos(i / 200.0), 3.0 * std::sin(i / 200.0)};
			c.Avancer(1.0 / 60, j);
			if (i % 30 == 0) c.InfligerAuBoss(4);
			for (const auto& v : c.Volumes())
				if (v.Source == "auxiliaire" && c.Temps() >= v.Debut && c.Temps() <= v.Fin) {
					if (c.EtatCourant() != Etat::Recuperation) horsRecup = true;
					if (c.Phase() == 1) phase1 = true;
				}
		}
		for (const auto& e : c.Journal) if (e.Type == "aux_actif") ++lances;
	}
	CHECK(lances > 0, "l'Œil du Vide s'ouvre en phase 2 et 3");
	CHECK(!horsRecup, "l'Œil du Vide n'agit que pendant une récupération de Vaelor (jamais pendant un enchaînement)");
	CHECK(!phase1, "pas d'Œil du Vide en phase 1");

	// Ligne de vue : œil en (10, 0), borne en (8, 0). Joueur derrière la borne → protégé ; joueur à découvert → touché.
	auto essai = [&](Vec2 joueur) {
		BossDef dd = Charger();
		dd.Auxiliaires[0].Points = {{10, 0}};
		std::vector<PatternDef> g; for (const auto& p : dd.Patterns) if (p.Id == "VAE-01") g.push_back(p);
		dd.Patterns = g; dd.Seuils = {0.99, 0.0};
		FixedRandom r(0.5);
		Cerveau c(dd, r);
		c.PlacerArene({0, 0}, {{-4, 4}}, {{8, 0}});
		c.InfligerAuBoss(dd.PvMax * 0.05);
		bool touche = false;
		c.SurToucheJoueur = [&](const VolumeActif& v) { if (v.Source == "auxiliaire") touche = true; };
		for (int i = 0; i < 60 * 12; ++i) { VueJoueur j; j.Pos = joueur; c.Avancer(1.0 / 60, j); }
		return touche;
	};
	CHECK(!essai({5, 0}), "VAE-11 : joueur caché derrière une borne, la ligne est coupée");
	CHECK(essai({5, 3}), "VAE-11 : joueur à découvert, la ligne le touche");
}

int main() {
	TestFormes();
	TestChargementEtEquite();
	TestDeterminismeEtImages();
	TestDirecteur();
	TestSuiviFigeEtOmbre();
	TestDuelVolonte();
	TestGarde();
	TestOeilDuVide();
	std::printf("test_boss : %d vérifications réussies, %d échecs\n", g_ok, g_ko);
	return g_ko ? 1 : 0;
}
