// Test d'équivalence du moteur narratif : la saga jouée par le portage C++ doit aboutir exactement au même état
// que dans Godot (reference_saga.json, produit par godot/tools/ue5/reference_saga.gd).
#include "../Velorne/Source/Velorne/Core/VelorneNarrative.h"
#include <cmath>
#include <cstdio>
#include <set>
using namespace velorne;

static int echecs = 0, verifs = 0;
#define VERIF(cond, ...) do { ++verifs; if (!(cond)) { ++echecs; if (echecs < 30) { std::printf("ÉCHEC l.%d : ", __LINE__); std::printf(__VA_ARGS__); std::printf("\n"); } } } while (0)
static const std::string DATA = "reference_godot_narratif/"; // données figées (avant la refonte du 12/12/2026) : parité avec Godot

// Compare deux valeurs JSON : nombres par valeur (Godot écrit 1 pour 1.0), objets sans tenir compte de l'ordre.
static bool Egal(const Json& a, const Json& b) {
	if (a.IsNumber() && b.IsNumber()) return std::fabs(a.AsNumber() - b.AsNumber()) < 1e-9;
	if (a.GetType() != b.GetType()) return false;
	if (a.IsObject()) {
		if (a.Size() != b.Size()) return false;
		for (const auto& kv : a.Members()) if (!b.Has(kv.first) || !Egal(kv.second, b.Get(kv.first))) return false;
		return true;
	}
	if (a.IsArray()) {
		if (a.Size() != b.Size()) return false;
		for (size_t i = 0; i < a.Size(); ++i) if (!Egal(a[i], b[i])) return false;
		return true;
	}
	return a.SameTypeAndValue(b);
}

static void Ecarts(const std::string& nom, const Json& a, const Json& b) {
	for (const char* k : {"flags", "quests", "choices", "relations", "seen", "journal", "seq"}) {
		const bool ok = Egal(a.Get(k), b.Get(k));
		VERIF(ok, "%s : « %s » différent", nom.c_str(), k);
		if (!ok && a.Get(k).IsObject()) {
			int n = 0;
			for (const auto& kv : b.Get(k).Members())
				if (!a.Get(k).Has(kv.first) || !Egal(a.Get(k).Get(kv.first), kv.second)) { if (n++ < 5) std::printf("    %s : C++ %s / Godot %s\n", kv.first.c_str(), a.Get(k).Get(kv.first).Dump().c_str(), kv.second.Dump().c_str()); }
			for (const auto& kv : a.Get(k).Members()) if (!b.Get(k).Has(kv.first) && n++ < 8) std::printf("    %s en trop côté C++\n", kv.first.c_str());
		}
	}
}

int main() {
	Json ref; std::string err;
	if (!Json::ParseFile("reference_saga.json", ref, &err)) { std::printf("référence illisible : %s\n", err.c_str()); return 1; }

	NarrState st;
	NarrLogic lg(&st);
	lg.Fact = [](const std::string& n, const Json&) -> Json {
		if (n == "narr_done" || n == "item_gte" || n == "places_count_gte" || n == "intro_done" || n == "main_accepted") return Json(true);
		if (n == "hour") return Json(12.0);
		return Json();
	};
	NarrQuests q(&st, &lg); q.LoadDir(DATA + "quetes", "narr");
	NarrDialogues d(&st, &lg); d.LoadDir(DATA + "dialogues");
	// ajout du créateur (12/12/2026) hors référence Godot : mission du vol « Le premier envol » (arc 9) et son dialogue
	VERIF(q.Defs.count("a9_envol") == 1 && d.Defs.count("a9_envol") == 1, "mission du vol a9_envol présente");
	VERIF(q.Defs["a9_envol"].Get("fin_effets").Dump().find("vol_appris") != std::string::npos, "a9_envol : donne le drapeau vol_appris");
	{   // la mission du vol, jouée seule : disponible après la galerie, déroulée étape par étape, donne vol_appris
		NarrState s2; NarrLogic l2(&s2); l2.Fact = lg.Fact; NarrQuests q2(&s2, &l2); q2.LoadDir(DATA + "quetes", "narr");
		s2.SetFlag("arc08_termine");
		VERIF(!q2.Available("a9_envol"), "a9_envol indisponible avant la galerie des images");
		s2.SetQuest("a9_galerie", NarrState::Done);
		VERIF(q2.Available("a9_envol"), "a9_envol disponible après la galerie des images");
		q2.Start("a9_envol"); int steps = 0, g2 = 0;
		while (s2.QuestSt("a9_envol") != NarrState::Done && g2++ < 50) {
			const Json s = q2.CurStep("a9_envol"); const std::string ty = s.Get("type").Str(); ++steps;
			if (ty == "talk") q2.Notify("talk", s.Get("cible"));
			else if (ty == "go") q2.CheckPosition(s.Get("at")[0].ToFloat(), s.Get("at")[1].ToFloat());
			else if (ty == "kill") { for (long long i = 0; i < s.GetOr("n", 1).ToInt(); ++i) q2.Notify("kill", s.Get("cible")[0]); }
			else if (ty == "choice") { s2.Choose(s.Get("cle").Str(), s.Get("options")[0][1]); q2.Advance("a9_envol"); }
			else q2.Advance("a9_envol");
		}
		VERIF(s2.IsDone("a9_envol") && s2.HasFlag("vol_appris"), "a9_envol terminée : le drapeau vol_appris est posé");
		VERIF(steps >= 7, "a9_envol : mission en plusieurs étapes (4 notes, épreuve, choix, retour)");
	}
	q.Defs.erase("a9_envol"); d.Defs.erase("a9_envol");
	VERIF((int)q.Defs.size() == ref.Get("nb_quetes").ToInt(), "%zu quêtes chargées (Godot %lld)", q.Defs.size(), ref.Get("nb_quetes").ToInt());
	VERIF((int)d.Defs.size() == ref.Get("nb_dialogues").ToInt(), "%zu dialogues chargés", d.Defs.size());

	std::vector<std::string> trace;
	st.SetFlag("arc01_termine");
	st.SetQuest("q058", NarrState::Done);
	int guard = 0;
	while (!st.HasFlag("saga_conclue") && guard < 2000) {
		++guard;
		bool started = false;
		for (const std::string& id : q.Order) {
			if (q.Available(id) && (q.Def(id).GetOr("principale", true).Truthy() || id.rfind("dr_", 0) == 0)) { q.Start(id); started = true; trace.push_back("start " + id); break; }
		}
		const auto act = q.ActiveIds();
		if (act.empty()) { if (!started) break; continue; }
		const std::string id = act[0]; const Json s = q.CurStep(id);
		const std::string type = s.Get("type").Str();
		trace.push_back(id + " " + std::to_string(st.QuestStep(id)) + " " + type);
		if (type == "talk") q.Notify("talk", s.Get("cible"));
		else if (type == "go") {
			if (s.Has("dialogue")) {
				NarrPresent first = [](const std::string&, const std::string&, const std::vector<NarrOption>& o) { o[0].Choose(); };
				d.Run(s.Get("dialogue").Str(), first);
			}
			q.CheckPosition(s.Get("at")[0].ToFloat(), s.Get("at")[1].ToFloat());
		}
		else if (type == "kill") { for (long long i = 0; i < s.GetOr("n", 1).ToInt(); ++i) q.Notify("kill", s.Get("cible")[0]); }
		else if (type == "choice") { st.Choose(s.Get("cle").Str(), s.Get("options")[0][1]); q.Advance(id); }
		else q.Advance(id);
	}
	VERIF(st.HasFlag("saga_conclue"), "saga conclue");
	VERIF(guard == ref.Get("boucles").ToInt(), "%d boucles (Godot %lld)", guard, ref.Get("boucles").ToInt());
	const Json& rt = ref.Get("trace");
	VERIF(trace.size() == rt.Size(), "%zu actions (Godot %zu)", trace.size(), rt.Size());
	for (size_t i = 0; i < std::min(trace.size(), rt.Size()); ++i)
		if (trace[i] != rt[i].Str()) { VERIF(false, "action %zu : « %s » au lieu de « %s »", i, trace[i].c_str(), rt[i].Str().c_str()); break; }
	Ecarts("saga", st.ToJson(), ref.Get("etat"));

	// chaque scène de dialogue, jouée seule sur un état neuf
	int n = 0;
	for (const auto& kv : ref.Get("dialogues").Members()) {
		NarrState s2; NarrLogic l2(&s2); NarrDialogues d2(&s2, &l2); d2.Defs = d.Defs; d2.Order = d.Order; d2.Names = d.Names;
		std::vector<std::string> lignes;
		NarrPresent pres = [&lignes](const std::string& w, const std::string& t, const std::vector<NarrOption>& o) {
			lignes.push_back(w + "|" + t); if (lignes.size() < 50) o[0].Choose();
		};
		d2.Run(kv.first, pres);
		const Json& rl = kv.second.Get("lignes");
		bool ok = lignes.size() == rl.Size();
		for (size_t i = 0; ok && i < lignes.size(); ++i) ok = lignes[i] == rl[i].Str();
		VERIF(ok, "dialogue %s : répliques différentes", kv.first.c_str());
		Ecarts("dialogue " + kv.first, s2.ToJson(), kv.second.Get("etat"));
		++n;
	}
	VERIF(n == 110, "110 scènes rejouées (%d)", n);
	// sauvegarde : aller-retour
	NarrState s3; s3.FromJson(st.ToJson());
	VERIF(Egal(s3.ToJson(), st.ToJson()), "sauvegarde puis chargement identiques");
	std::printf("%d vérifications, %d échecs (avertissements du moteur : %zu)\n", verifs, echecs, lg.Warnings.size());
	return echecs ? 1 : 0;
}
