// Objets réels (objets.json), inventaire, équipement, forge, fabrication, consommables, marchand, sauvegarde.
#include "../Velorne/Source/Velorne/Core/VelorneItems.h"
#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s\n", m); } } while (0)
static int FindBag(const Inventory& I, const char* Id) { for (int i = 0; i < Inventory::Capacity; ++i) if (I.Bag[static_cast<size_t>(i)].N > 0 && I.Bag[static_cast<size_t>(i)].Id == Id) return i; return -1; }
int main()
{
	std::ifstream F("../Velorne/Content/Data/fiches/objets.json"); std::stringstream SS; SS << F.rdbuf();
	CHECK(LoadCatalogue(SS.str()) == 157, "157 objets chargés depuis objets.json");
	CHECK(FindItem("potion") && FindItem("potion")->Stack == 20 && FindItem("ar_cotte")->Def == 9 && FindItem("ar_cotte")->Where == Slot::Torso, "valeurs réelles : potion pile de 20, cotte DEF 9");
	CHECK(FindItem("ac_collier_vie")->Hp == 30 && FindItem("ac_collier_vie")->Where == Slot::Acc1 && FindItem("arc_long")->Where == Slot::Weapon, "collier +30 PV, arc long = arme");
	for (const Recipe& R : Recipes()) { bool good = FindItem(R.Result) != nullptr; for (const auto& M : R.Mats) good = good && FindItem(M.first); CHECK(good, R.Id.c_str()); }
	CHECK(Recipes().size() == 30, "30 recettes");
	// piles
	Inventory I;
	CHECK(I.Add("fer", 150) == 150 && I.Count("fer") == 150 && I.FreeSlots() == Inventory::Capacity - 2, "150 minerais : piles de 99 + 51");
	CHECK(I.Add("inconnu", 1) == 0 && !I.Remove("fer", 151) && I.Remove("fer", 100) && I.Count("fer") == 50, "inconnu, retrait trop grand, retrait de 100");
	{ Inventory Fl; int a = 0; for (int i = 0; i < 70; ++i) a += Fl.Add("ar_cotte", 1); CHECK(a == Inventory::Capacity && Fl.FreeSlots() == 0, "sac plein : 60 armures non empilables"); }
	// équipement
	{ Inventory E; E.Add("ar_cotte", 1); E.Add("ac_collier_vie", 1); E.Add("ac_anneau_saphir", 1); E.Add("arc_long", 1); E.Add("fer", 3);
	  CHECK(!E.Equip(FindBag(E, "fer")) && !E.Equip(-1) && !E.Equip(99), "un matériau ne s'équipe pas");
	  CHECK(E.Equip(FindBag(E, "ar_cotte")) && E.Worn[static_cast<int>(Slot::Torso) - 1].Id == "ar_cotte" && E.Count("ar_cotte") == 0, "cotte équipée");
	  CHECK(E.Equip(FindBag(E, "ac_collier_vie")) && E.Equip(FindBag(E, "ac_anneau_saphir")) && E.Worn[6].Id == "ac_collier_vie" && E.Worn[7].Id == "ac_anneau_saphir", "accessoires : 1er puis 2e emplacement");
	  CHECK(E.Equip(FindBag(E, "arc_long")) && std::fabs(E.Total().PhysPct - 15 * 0.25) < 1e-9, "arc long : +3,75 % de dégâts");
	  const Bonus B = E.Total(); CHECK(std::fabs(B.Def - 9) < 1e-9 && std::fabs(B.Hp - 30) < 1e-9 && std::fabs(B.Mp - 15) < 1e-9, "bonus : DEF 9, +30 PV, +15 mana");
	  E.Add("ar_cotte", 1); CHECK(E.Equip(FindBag(E, "ar_cotte")) && E.Count("ar_cotte") == 1 && E.Worn[static_cast<int>(Slot::Torso) - 1].Id == "ar_cotte", "même objet : l'ancien revient dans le sac");
	  CHECK(E.Unequip(Slot::Torso) && E.Count("ar_cotte") == 2 && !E.Unequip(Slot::Torso), "déséquiper"); }
	{ Inventory P; for (int i = 0; i < Inventory::Capacity; ++i) P.Add("ar_cotte", 1); P.Worn[static_cast<int>(Slot::Head) - 1].Id = "ar_barbute"; P.Worn[static_cast<int>(Slot::Head) - 1].N = 1;
	  CHECK(!P.Unequip(Slot::Head) && P.Worn[static_cast<int>(Slot::Head) - 1].N == 1, "sac plein : déséquiper refusé"); }
	// forge
	{ Inventory U; int Gold = 1000; U.Add("ar_cotte", 1); U.Add("fer", 20); U.Add("acier", 10); U.Add("mithril", 5); U.Add("cristal_magique", 3);
	  const int Ix = FindBag(U, "ar_cotte");
	  CHECK(UpgradeCostFor(*FindItem("ar_cotte"), 0).Gold == 56 && UpgradeCostFor(*FindItem("ar_cotte"), 4).Mats[0].first == "acier", "coût +0 : 56 or (40×1×1,4) ; +4 : acier");
	  CHECK(Upgrade(U, Gold, Ix) == "" && U.Bag[static_cast<size_t>(Ix)].Lvl == 1 && Gold == 944 && U.Count("fer") == 19, "amélioration +1 : 56 or, 1 fer");
	  CHECK(Upgrade(U, Gold, Ix, 9) == "" && U.Bag[static_cast<size_t>(Ix)].Lvl == 2, "remise de métier");
	  for (int i = 0; i < 4; ++i) Upgrade(U, Gold, Ix); CHECK(U.Bag[static_cast<size_t>(Ix)].Lvl >= 3, "niveaux suivants");
	  Inventory V; int G2 = 5; V.Add("ar_cotte", 1);
	  CHECK(Upgrade(V, G2, FindBag(V, "ar_cotte")) == "Pas assez d'or", "or insuffisant"); G2 = 999; CHECK(Upgrade(V, G2, FindBag(V, "ar_cotte")) == "Matériaux manquants", "matériaux manquants");
	  Inventory W; int G3 = 100000; W.Add("ar_cotte", 1); W.Add("fer", 99); W.Add("acier", 99); W.Add("mithril", 50); W.Add("cristal_magique", 50); int n = 0; while (Upgrade(W, G3, FindBag(W, "ar_cotte")) == "") ++n;
	  CHECK(n == MaxUp(*FindItem("ar_cotte")) && n == 6, "niveau maximal d'une rareté 2 : +6");
	  Inventory Q; int G4 = 999; Q.Add("ar_cotte", 1); Q.Add("fer", 9); Q.Equip(0); CHECK(Upgrade(Q, G4, -1 - (static_cast<int>(Slot::Torso) - 1)) == "" && Q.Worn[static_cast<int>(Slot::Torso) - 1].Lvl == 1 && std::fabs(Q.Total().Def - 9.9) < 1e-9, "amélioration d'une pièce portée : DEF ×1,1"); }
	// fabrication
	{ Inventory C; int Gold = 100; CraftState S; C.Add("fer", 3);
	  CHECK(Craft(C, Gold, S, "r_acier") == "" && C.Count("acier") == 1 && C.Count("fer") == 0 && Gold == 90 && S.Xp[0] == 5, "lingot d'acier : 3 fer + 10 or, XP forge 5");
	  CHECK(Craft(C, Gold, S, "r_nodachi").find("Recette inconnue") == 0, "recette non découverte refusée");
	  S.Learn("r_nodachi"); CHECK(!S.Learn("r_nodachi") && Craft(C, Gold, S, "r_nodachi") == "Niveau de Forgeron 3 requis", "recette apprise, niveau requis");
	  Inventory A; int G = 1000; CraftState P; A.Add("herbe", 40); A.Add("gelee", 20); for (int i = 0; i < 20; ++i) Craft(A, G, P, "r_potion");
	  CHECK(A.Count("potion") == 20 && P.Lvl[2] >= 2, "20 potions : l'alchimiste monte de niveau");
	  Inventory Fu; int G5 = 100; CraftState P2; Fu.Add("herbe", 1); Fu.Add("gelee", 1); for (int i = 0; i < Inventory::Capacity - 2; ++i) Fu.Add("ar_cotte", 1);
	  CHECK(Craft(Fu, G5, P2, "r_potion") == "Matériaux manquants", "matériaux : 2 herbes requises");
	  Fu.Add("herbe", 1); CHECK(Craft(Fu, G5, P2, "r_potion") == "" , "les matériaux consommés libèrent la place du résultat");
	  Json J = S.ToJson(); CraftState R; R.FromJson(J); CHECK(R.Lvl == S.Lvl && R.Xp == S.Xp && R.Learned == S.Learned, "sauvegarde des métiers"); }
	// consommables
	{ Inventory Cn; Cn.Add("potion", 2); UseEffect E; Buffs B;
	  CHECK(UseConsumable(Cn, "potion", E) && E.HealHpPct == 45 && Cn.Count("potion") == 1 && !UseConsumable(Cn, "fer", E) && !UseConsumable(Cn, "ether", E), "potion : 45 % PV, objet consommé");
	  Cn.Add("elixir_force", 1); UseConsumable(Cn, "elixir_force", E); B.Apply(E); CHECK(std::fabs(B.AtkMult() - 1.25) < 1e-9, "élixir de force ×1,25");
	  B.Step(61); CHECK(B.AtkMult() == 1.0, "l'effet s'arrête après 60 s");
	  Cn.Add("elixir_garde", 1); UseConsumable(Cn, "elixir_garde", E); B.Apply(E); CHECK(std::fabs(B.DefMult() - 1.3) < 1e-9, "élixir de garde ×1,3");
	  Cn.Add("antidote", 1); UseConsumable(Cn, "antidote", E); CHECK(E.CurePoison && E.ProtPoisonSec == 30, "antidote"); }
	// marchand
	{ Merchant M = Merchant::General(); Inventory B; int Gold = 100;
	  CHECK(M.Buy(B, Gold, "potion", 2) && B.Count("potion") == 2 && Gold == 40, "2 potions à 30");
	  CHECK(!M.Buy(B, Gold, "potion", 5) && !M.Buy(B, Gold, "ar_dragon_torse", 1), "or insuffisant / hors boutique");
	  const int Ix = FindBag(B, "potion"); CHECK(Merchant::Sell(B, Gold, Ix, 1) && Gold == 55 && B.Count("potion") == 1, "vente à la moitié du prix (15)");
	  B.Add("oeuf_dragon", 1); CHECK(!Merchant::Sell(B, Gold, FindBag(B, "oeuf_dragon"), 1), "un objet de quête ne se vend pas"); }
	// sauvegarde
	{ Inventory S; S.Add("ar_cotte", 1); S.Add("potion", 7); S.Equip(0); S.Worn[static_cast<int>(Slot::Torso) - 1].Lvl = 3; Inventory L; L.FromJson(S.ToJson());
	  CHECK(L.Count("potion") == 7 && L.Worn[static_cast<int>(Slot::Torso) - 1].Id == "ar_cotte" && L.Worn[static_cast<int>(Slot::Torso) - 1].Lvl == 3, "aller-retour de sauvegarde (niveau +3)"); }
	std::printf("%d vérifications réussies, %d échecs\n", ok, ko); return ko == 0 ? 0 : 1;
}
