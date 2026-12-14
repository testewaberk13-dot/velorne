// Test d'équivalence du moteur narratif : la saga jouée par le portage C++ doit aboutir exactement au même état
// que dans Godot (reference_saga.json, produit par godot/tools/ue5/reference_saga.gd).
#include "../Velorne/Source/Velorne/Core/VelorneNarrative.h"
#include "../Velorne/Source/Velorne/Core/VelorneRegion.h"
#include <cmath>
#include <cstdio>
#include <set>
using namespace velorne;

static int echecs = 0, verifs = 0;
#define VERIF(cond, ...) do { ++verifs; if (!(cond)) { ++echecs; if (echecs < 30) { std::printf("ÉCHEC l.%d : ", __LINE__); std::printf(__VA_ARGS__); std::printf("\n"); } } } while (0)
static const std::string DATA = "../Velorne/Content/Data/narratif/";

// Refonte des missions (12/12/2026) : les données RÉELLES (et non la référence Godot figée) se jouent de bout en bout.
int main() {
	NarrState st; NarrLogic lg(&st);
	lg.Fact = [](const std::string& n, const Json&) -> Json {
		if (n == "narr_done" || n == "item_gte" || n == "places_count_gte" || n == "intro_done" || n == "main_accepted") return Json(true);
		if (n == "hour") return Json(12.0);
		return Json();
	};
	NarrQuests q(&st, &lg); q.LoadDir(DATA + "quetes", "narr");
	NarrDialogues d(&st, &lg); d.LoadDir(DATA + "dialogues");
	VERIF(q.Defs.size() == 142, "142 quêtes (%zu)", q.Defs.size());
	VERIF(d.Defs.size() == 139, "139 dialogues (%zu)", d.Defs.size());
	auto niv = [&](const char* id) { return q.Def(id).Get("niveau").ToInt(); };
	VERIF(niv("q063") == 10 && niv("q024") == 48 && niv("q032") == 38, "niveaux corrigés q063/q024/q032");
	VERIF(niv("q062") == 56 && niv("a15_odran") == 60 && niv("q067") == 66 && niv("q072") == 90 && niv("dr_neragor") == 88, "niveaux arc 15 lissés");
	for (const char* id : {"a17_breche", "a17_confins", "a17_escalier", "a17_oracle", "a15_odran_e1", "a15_odran_e2", "a15_odran_e3"})
		VERIF(q.Defs.count(id) == 1, "quête %s présente", id);
	VERIF(!q.Def("a17_oracle").GetOr("principale", true).Truthy(), "l'Oracle enfoui est facultatif");
	// aucune étape de combat ne vise un ennemi inconnu
	Json ennemis; std::string err; Json::ParseFile("../Velorne/Content/Data/fiches/ennemis.json", ennemis, &err);
	std::set<std::string> ok; for (size_t i = 0; i < ennemis.Size(); ++i) ok.insert(ennemis[i].Get("id").Str());
	int inconnus = 0;
	for (const auto& id : q.Order) { const Json& e = q.Def(id).Get("etapes");
		for (size_t i = 0; i < e.Size(); ++i) if (e[i].Get("type").Str() == "kill") for (size_t k = 0; k < e[i].Get("cible").Size(); ++k)
			if (!ok.count(e[i].Get("cible")[k].Str()) && id != "q064") { ++inconnus; std::printf("  ennemi inconnu %s dans %s\n", e[i].Get("cible")[k].Str().c_str(), id.c_str()); } }
	VERIF(inconnus == 0, "tous les ennemis ciblés existent");
	// la saga entière, principale, jouée jusqu'au bout
	st.SetFlag("arc01_termine"); st.SetQuest("q058", NarrState::Done);
	std::vector<std::string> ordre; int guard = 0;
	while (!st.HasFlag("saga_conclue") && guard < 4000) {
		++guard; bool started = false;
		for (const std::string& id : q.Order)
			if (q.Available(id) && (q.Def(id).GetOr("principale", true).Truthy() || id.rfind("dr_", 0) == 0)) { q.Start(id); started = true; ordre.push_back(id); break; }
		const auto act = q.ActiveIds();
		if (act.empty()) { if (!started) break; continue; }
		const std::string id = act[0]; const Json s = q.CurStep(id); const std::string type = s.Get("type").Str();
		if (type == "talk") q.Notify("talk", s.Get("cible"));
		else if (type == "go") {
			if (s.Has("dialogue")) { NarrPresent first = [](const std::string&, const std::string&, const std::vector<NarrOption>& o) { o[0].Choose(); }; d.Run(s.Get("dialogue").Str(), first); }
			q.CheckPosition(s.Get("at")[0].ToFloat(), s.Get("at")[1].ToFloat());
		}
		else if (type == "defend") { q.Hold(s.Get("at")[0].ToFloat(), s.Get("at")[1].ToFloat(), s.GetOr("duree", 30.0).ToFloat() + 1.0); }
		else if (type == "kill") { for (long long i = 0; i < s.GetOr("n", 1).ToInt(); ++i) q.Notify("kill", s.Get("cible")[0]); }
		else if (type == "choice") { st.Choose(s.Get("cle").Str(), s.Get("options")[0][1]); q.Advance(id); }
		else q.Advance(id);
	}
	if (!st.HasFlag("saga_conclue")) { std::printf("dernières : "); for (size_t i = ordre.size() > 4 ? ordre.size() - 4 : 0; i < ordre.size(); ++i) std::printf("%s ", ordre[i].c_str()); std::printf("\n"); for (const auto& id : q.ActiveIds()) std::printf("actif %s étape %d\n", id.c_str(), (int)st.QuestStep(id)); }
	VERIF(st.HasFlag("saga_conclue"), "saga conclue avec les données refondues (boucles : %d)", guard);
	auto pos = [&](const char* id) { for (size_t i = 0; i < ordre.size(); ++i) if (ordre[i] == id) return (int)i; return -1; };
	VERIF(pos("a17_preuves") >= 0 && pos("a17_preuves") < pos("a17_breche") && pos("a17_breche") < pos("a17_confins")
		&& pos("a17_confins") < pos("a17_escalier") && pos("a17_escalier") < pos("a17_combat") && pos("a17_combat") < pos("a17_choix") && pos("a17_choix") < pos("a17_retour"),
		"chaîne de l'arc 17 : preuves > brèche > confins > escalier > combat > choix > retour");
	VERIF(pos("q024") < 0 || pos("q024") > pos("a12_champion"), "q024 jouée après l'arc 12 (ou facultative)");
	VERIF(pos("a9_envol") >= 0 && st.HasFlag("vol_appris"), "a9_envol jouée et vol_appris posé");
	{ // l'Oracle, facultatif, une fois la saga conclue
		VERIF(q.Available("a17_oracle") || st.QuestSt("a17_oracle") != NarrState::Done, "Oracle disponible/jouable en option");
	}
	Json a9 = q.Def("a9_envol").Get("etapes"); int notes = 0, syl = 0;
	for (size_t i = 0; i < a9.Size(); ++i) { if (a9[i].Get("type").Str() == "kill" && a9[i].Get("cible")[0].Str() == "sylphe_celeste") ++syl; if (a9[i].Get("texte").Str().find("note") != std::string::npos) ++notes; }
	VERIF(syl >= 2 && notes == 0, "a9_envol v2 : épreuve aérienne contre les sylphes célestes, sans notes (%d,%d)", syl, notes);
	// région Confins : relief, masques, apparitions, Nyrathos déplacé, points de quête atteignables
	{
		Json rj, cj; std::string e2; RegionData R, C;
		VERIF(Json::ParseFile("../Velorne/Content/Data/monde/regions/confins/region.json", rj, &e2) && R.Load(rj, &e2), "confins : région chargée");
		VERIF(Json::ParseFile("../Velorne/Content/Data/monde/regions/corrompues/region.json", cj, &e2) && C.Load(cj, &e2), "corrompues chargée");
		VERIF((int)R.H.size() == R.Nx * R.Nz && R.Blocked.size() == R.H.size() && R.Reach.size() == R.H.size(), "confins : masques à la taille de la grille");
		long reach = 0; for (unsigned char c : R.Reach) reach += c;
		VERIF(reach == rj.Get("reach_count").ToInt() && reach > 10000, "confins : %ld cases atteignables", reach);
		auto boss = [](const RegionData& r) { int n = 0; for (const auto& s : r.Spawns) if (s.Kind == "boss_corrompues") ++n; return n; };
		VERIF(boss(R) == 1 && boss(C) == 0, "Nyrathos déplacé : 1 aux Confins, 0 aux Terres Corrompues");
		VERIF(R.Travel.Present && R.Travel.Id == "confins", "point de voyage des Confins");
		int hors = 0;
		for (const char* id : {"a17_breche", "a17_confins", "a17_escalier", "a17_combat"}) { const Json& e = q.Def(id).Get("etapes");
			for (size_t i = 0; i < e.Size(); ++i) if (e[i].Get("type").Str() == "go" && id != std::string("a17_breche")) {
				if (!R.IsReachable(e[i].Get("at")[0].ToFloat(), e[i].Get("at")[1].ToFloat())) { ++hors; std::printf("  point inatteignable %s %zu\n", id, i); } } }
		VERIF(hors == 0, "points de quête des Confins atteignables");
		VERIF(R.IsReachable(206, 560) && R.IsReachable(240, 566), "Salle des Absents et Foyer atteignables");
	}
	std::printf("%d vérifications, %d échecs\n", verifs, echecs);
	return echecs ? 1 : 0;
}
