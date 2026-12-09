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
	std::printf("vie de Brumeval : %d ok, %d échec\n", ok, ko); return ko ? 1 : 0; }
