// Camp, compagnons, cuisine : déblocage, lien de confiance, dégâts, repas, repos, sauvegarde.
#include "../Velorne/Source/Velorne/Core/VelorneCamp.h"
#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s\n", m); } } while (0)
int main()
{
	std::ifstream F("../Velorne/Content/Data/fiches/objets.json"); std::stringstream SS; SS << F.rdbuf(); LoadCatalogue(SS.str());
	CHECK(Companions().size() == 2 && FindCompanion("kael")->Ranged && !FindCompanion("panthere")->Ranged && FindCompanion("kael")->QuestId == "q064", "deux compagnons : Kaël (q064) et la panthère (q040)");
	for (const Meal& M : Meals()) { bool good = true; for (const auto& N : M.Need) good = good && FindItem(N.first); CHECK(good, M.Id.c_str()); }
	const CompanionDef& K = *FindCompanion("kael");
	CHECK(std::fabs(CompanionDamage(K, 10, 1) - 48 * 0.45) < 1e-9 && std::fabs(CompanionDamage(K, 10, 6) - 48 * 0.45 * 1.4) < 1e-9, "dégâts : (8+4×niv)×K, +8 % par niveau de lien");
	CampState C; CHECK(C.Bond("kael") == 1 && std::string(CampState::BondName(1)) == "Méfiance", "lien de départ : Méfiance");
	C.OnKill(); CHECK(C.BondXp.empty(), "sans compagnon emmené : aucun lien");
	C.Comp = "kael"; for (int i = 0; i < 8; ++i) C.OnKill(); CHECK(C.Bond("kael") == 2 && C.Bond("panthere") == 1, "8 victoires : Indifférence");
	for (int i = 0; i < 300; ++i) C.OnKill(); CHECK(C.Bond("kael") == 6, "lien profond plafonné à 6");
	Inventory I; CHECK(C.Cook(I, "ragout") == "Ingrédients manquants" && C.Cook(I, "x") == "Repas inconnu", "repas : ingrédients, inconnu");
	I.Add("croc", 2); I.Add("herbe", 1); CHECK(C.Cook(I, "ragout") == "" && C.Cooked == 1 && std::fabs(C.MealLeft - 300 * 1.1) < 1e-9 && C.CookLevel() == 2 && I.Count("croc") == 0, "ragoût : 5 min +10 % (cuisinier niveau 2 après le 1er repas)");
	CHECK(C.ActiveMeal() && C.ActiveMeal()->Atk == 1.15, "repas actif : +15 % d'attaque");
	C.Step(400); CHECK(!C.ActiveMeal(), "le repas se termine");
	CHECK(C.CanRest(true).find("ennemis") != std::string::npos && C.CanRest(false) == "", "repos refusé en danger, permis sinon");
	C.StartRest(); CHECK(C.CanRest(false).find("120") != std::string::npos, "repos en attente 120 s"); C.Step(121); CHECK(C.CanRest(false) == "", "repos de nouveau disponible");
	C.Ord = Order::Stay; C.MealId = "festin"; C.MealLeft = 77; CampState L; L.FromJson(C.ToJson());
	CHECK(L.Comp == "kael" && L.Ord == Order::Stay && L.Bond("kael") == 6 && L.Cooked == 1 && std::fabs(L.MealLeft - 77) < 1e-9, "sauvegarde : aller-retour");
	CampState Bd; Json J = Json::MakeObject(); J.Set("comp", "fantome"); Bd.FromJson(J); CHECK(Bd.Comp.empty(), "compagnon fantôme ignoré");
	std::printf("%d vérifications réussies, %d échecs\n", ok, ko); return ko == 0 ? 0 : 1;
}
