// Vie de Brumeval : objets, secrets, bibliothèque (ordre des livres), grenouille à l'aube, maison des Vey, évolution, sauvegarde.
#include "../Velorne/Source/Velorne/Core/VelorneBruLife.h"
#include <cstdio>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s\n", m); } } while (0)
int main() {
	BruLife L; std::string e; if (!Json::ParseFile("../Velorne/Content/Data/monde/brumeval_vie.json", L.Data, &e)) { std::printf("données absentes : %s\n", e.c_str()); return 1; }
	std::string lab; CHECK(L.Nearest(5.5, -11.8, &lab) == "initiales" && !lab.empty(), "le vieux chêne est examinable");
	CHECK(L.Nearest(-10.0, 13.4).empty() || L.Nearest(-10.0, 13.4) != "coffre_edran", "coffre d'Édran caché derrière la bibliothèque");
	auto s = L.Act("initiales", 12); CHECK(!s.Lines.empty() && s.Discover == "initiales", "initiales : secret");
	CHECK(!L.Discover("initiales", 0).empty() && L.Discover("initiales", 0).empty(), "secret découvert une fois");
	auto b = L.Act("livres", 12); CHECK(b.Book && b.BookStep == 0, "énigme des livres");
	auto k1 = L.Book(0, 0); CHECK(!k1.Book && !L.Bookcase, "mauvais livre : échec");
	auto a1 = L.Book(0, 1); auto a2 = L.Book(1, 0); auto a3 = L.Book(2, 2); CHECK(a1.Book && a2.Book && a3.Discover == "bibliotheque" && L.Bookcase, "bon ordre : la bibliothèque s'écarte");
	CHECK(L.Nearest(-10.0, 13.4) == "coffre_edran" || L.Nearest(-10.0, 13.4) == "livres", "coffre accessible");
	CHECK(L.Act("coffre_edran", 12).Lines.size() > 0 && L.Items.count("registre"), "registre trouvé");
	CHECK(L.Act("grenouille", 12).Discover.empty() && L.Act("grenouille", 6).Discover == "grenouille" && L.Items.count("cle_aube"), "grenouille : clé de l'aube à l'aube seulement");
	CHECK(L.Act("ab_plancher", 12).Discover.empty(), "plancher : trop tôt");
	for (const char* k : {"ab_lettre", "ab_berceau", "ab_portrait"}) L.Act(k, 12);
	CHECK(L.Act("ab_journal", 12).Then == "ab_trace_toutes", "les quatre traces de la maison");
	CHECK(L.Act("ab_plancher", 12).Discover == "maison" && L.Items.count("lettre_torven"), "lettre de Torven sous le plancher");
	auto m = L.CheckEvolution(1.0); CHECK(L.Repair == 1 && !m.empty(), "Torven commence la réparation");
	L.CheckEvolution(2.1); CHECK(L.Repair == 2, "maison réparée après un jour");
	L.Discover("bibliotheque", 1); L.Discover("grenouille", 1); L.Discover("maison", 1); L.CheckEvolution(2.2); CHECK(L.Fete, "fête après 4 secrets");
	BruLife P; P.FromJson(L.ToJson()); CHECK(P.Found.size() == L.Found.size() && P.Bookcase && P.Repair == 2 && P.Items.count("cle_aube"), "sauvegarde");
	{ BruLife Q; Json Dd; Json::ParseFile("../Velorne/Content/Data/monde/brumeval_vie.json", Dd); Q.Data = Dd;
	  CHECK(Q.LockHour(23) && Q.LockHour(3) && !Q.LockHour(12) && !Q.LockHour(6.0) && Q.LockHour(22.5) && !Q.LockHour(22.4), "portes fermées de 22 h 30 à 6 h");
	  CHECK(Q.ClosedDoor(-7.71, -4.906, 23).empty(), "auberge ouverte la nuit");
	  CHECK(!Q.ClosedDoor(7.921, 5.28, 23).empty() && Q.ClosedDoor(7.921, 5.28, 23)[0].find("verrouillée") != std::string::npos, "échoppe verrouillée la nuit");
	  CHECK(Q.ClosedDoor(7.921, 5.28, 12).empty(), "échoppe ouverte de jour");
	  CHECK(Q.ClosedDoor(7.921, 5.28, 23, "echoppe").empty(), "pas verrouillé de l'intérieur");
	  CHECK(Q.ClosedDoor(13.273, -13.702, 12)[0].find("fermée à clé") != std::string::npos, "fausse porte : toujours fermée à clé");
	  CHECK(Q.ClosedDoor(0, 0, 23).empty(), "pas de porte à moins de 1,3 m au centre de la place");
	  auto J = Q.Journal(); CHECK(J.size() >= 9 && J[0] == "Journal de Brumeval" && J[1] == "Secrets : 0 / 7" && J[2].find("???") != std::string::npos, "journal : secrets inconnus");
	  Q.Flags.insert("hint_chat"); Q.Discover("initiales", 1); Q.Items.insert("cle_aube"); Q.Story.insert("ab_lettre");
	  std::string All; for (const std::string& Ln : Q.Journal()) All += Ln + "\n";
	  CHECK(All.find("✔ Les initiales") != std::string::npos && All.find("… Gwenna") != std::string::npos && All.find("Secrets : 1 / 7") != std::string::npos && All.find("Clé de l'aube") != std::string::npos && All.find("1/4 indices") != std::string::npos, "journal : trouvé, indice, objet, maison"); }
	std::printf("vie de Brumeval : %d ok, %d échec\n", ok, ko); return ko ? 1 : 0; }
