// Mines : plan, liaisons, gabarits, filons, paroi, étais, huile, obscurité, éboulement, leviers (équivalences de test_p10_mines.gd).
#include "../Velorne/Source/Velorne/Core/VelorneMine.h"
#include <cstdio>
#include <set>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s\n", m); } } while (0)
int main() {
	for (const MineDef& D : MineDefs()) {
		MineLevel m; m.Build(D.Id, 50, 60);
		CHECK((int)m.Rooms.size() == 36, "3 niveaux de 12 salles"); CHECK(m.ReachableFromEntry() == 36, "aucune zone sans sortie");
		CHECK(m.PathsEntryToBottom() >= 2, "au moins 2 chemins vers le fond");
		CHECK(m.At(0, 0, 0).Tpl == "refuge" && m.At(3, 2, 2).Tpl == "alpha", "refuge à l'entrée, alpha au fond");
		bool rac = false; for (auto& l : m.Links) rac |= l.Kind == "raccourci"; CHECK(rac, "raccourci du fond vers l'entrée");
		std::set<std::string> used; for (auto& r : m.Rooms) used.insert(r.Tpl); CHECK(used.size() >= 5, "au moins 5 gabarits");
		bool dup = false; for (auto& a : m.Rooms) for (int b : a.Links) { const std::string& t = a.Tpl; if (t != "refuge" && t != "alpha" && t != "secrete" && t != "puits" && m.Rooms[b].Tpl == t) dup = true; }
		CHECK(!dup, "jamais deux salles identiques à la suite");
		CHECK(!m.Lamps.empty() && !m.Props.empty() && !m.Nodes.empty() && m.Cracked.size() == 1, "lampes, étais, filons, paroi");
	}
	{ MineLevel m; m.Build("mines", 0, 0);
	  auto r1 = m.BreakWall("paroi_secrete", "epee"); CHECK(!r1.Ok && !r1.Messages.empty(), "il faut une masse ou un explosif");
	  auto r2 = m.BreakWall("paroi_secrete", "masse"); CHECK(r2.Ok && r2.OpenAccess == "hid_pioche_eclat", "paroi brisée : accès à la Pioche-Éclat");
	  Json j = m.ToJson(); MineLevel n; n.Build("mines", 0, 0); n.FromJson(j); CHECK(n.Cracked[0].Broken, "paroi brisée après chargement");
	  MiningNode& f = m.Nodes[0]; CHECK(!f.Hit(0, 1) && !f.Depleted, "outil trop faible");
	  for (int i = 0; i < 2; ++i) { f.Hit(f.ToolLevel, 1); }
	  bool end = f.Hit(f.ToolLevel, 1) || f.Depleted; CHECK(end && f.Depleted, "filon épuisé après 3 coups");
	  f.OnDay(2); CHECK(f.Depleted, "pas de retour au jour 2"); f.OnDay(4); CHECK(!f.Depleted, "réapparu après 3 jours de jeu"); }
	{ MineLevel m; m.Build("monts", 0, 0); std::string id = m.Props[0].Id; m.Props[0].Broken = true; CHECK(m.RepairProp(id) && m.Props[0].Repaired, "étai réparé");
	  Json j = m.ToJson(); MineLevel n; n.Build("monts", 0, 0); n.FromJson(j); CHECK(n.Props[0].Repaired, "étai réparé reste réparé");
	  m.Oil = 100; m.Step(10, true, 99); CHECK(m.Oil < 100, "l'huile baisse dans la mine"); m.RefillOil(); CHECK(m.Oil == 100, "huile pleine");
	  m.Oil = 0; m.Torch = 0; const int dark = MineLevel::Index(1, 2, 1); CHECK(m.DarknessAt(dark) > 1, "salle secrète sombre"); m.AssistVision = true; CHECK(m.DarknessAt(dark) <= 1, "vision de mine"); }
	{ MineLevel m; m.Build("lave", 0, 0); auto r = m.StartRockfall({0, 0, 0}); CHECK(!r.Messages.empty() && m.Fall.T > 2.0, "éboulement signalé 2 à 3 s avant");
	  CHECK(m.Step(1, true, 0.5) == 0.0 && m.Step(2, true, 0.5) == 25.0, "chute : 25 dégâts si le héros est dessous");
	  m.Lever(0); m.Lever(1); auto bad = m.Lever(2); CHECK(bad.OpenAccess.empty(), "mauvais ordre");
	  m.Lever(2); m.Lever(0); auto good = m.Lever(1); CHECK(good.OpenAccess == "hid_dague_sceaux", "bon ordre : salle secrète des Cavernes de Lave"); }
	{ MineLevel m; m.Build("mines", 0, 0); double lo = 1e9, hi = -1e9; for (int i = 0; i < 2000; ++i) { m.Step(0.05, true, 99); lo = std::min(lo, m.ElevY); hi = std::max(hi, m.ElevY); }
	  CHECK(hi - lo > 9.0 && hi <= m.At(3, 0, 0).Center.Y - 0.2 + 1e-9, "ascenseur : va-et-vient entre les deux niveaux"); }
	std::printf("mines : %d ok, %d échec\n", ok, ko); return ko ? 1 : 0; }
