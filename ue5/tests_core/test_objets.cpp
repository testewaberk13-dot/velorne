// Objets, inventaire, équipement, marchand : piles, capacité, équipement et bonus, achat / vente, sauvegarde.
#include "../Velorne/Source/Velorne/Core/VelorneItems.h"
#include <cmath>
#include <cstdio>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s\n", m); } } while (0)

int main()
{
	Inventory I;
	CHECK(I.Add("minerai_fer", 70) == 70 && I.Count("minerai_fer") == 70 && I.FreeSlots() == Inventory::Capacity - 2, "70 minerais : piles de 50 + 20");
	CHECK(I.Add("inconnu", 1) == 0 && I.Add("minerai_fer", 0) == 0, "objet inconnu ou quantité nulle : rien");
	CHECK(!I.Remove("minerai_fer", 71) && I.Count("minerai_fer") == 70, "retrait trop grand : rien ne change");
	CHECK(I.Remove("minerai_fer", 25) && I.Count("minerai_fer") == 45 && I.FreeSlots() == Inventory::Capacity - 1, "retrait de 25 : une pile libérée");
	// capacité
	{ Inventory F; int added = 0; for (int i = 0; i < 40; ++i) added += F.Add("casque_cuir", 1); CHECK(added == Inventory::Capacity && F.FreeSlots() == 0, "sac plein : 36 objets non empilables"); }
	// équipement
	{ Inventory E; E.Add("casque_cuir", 1); E.Add("plastron_cuir", 1); E.Add("minerai_fer", 3);
	  CHECK(!E.Equip(2) && !E.Equip(-1) && !E.Equip(99), "un matériau ne s'équipe pas");
	  CHECK(E.Equip(0) && E.Worn[0] == "casque_cuir" && E.Count("casque_cuir") == 0, "casque équipé, sorti du sac");
	  CHECK(E.Equip(1) && E.Worn[1] == "plastron_cuir" && std::fabs(E.Total().Hp - 70) < 1e-9, "plastron équipé : bonus 20 + 50 PV");
	  E.Add("casque_cuir", 1); int idx = -1; for (int i = 0; i < Inventory::Capacity; ++i) if (E.Bag[static_cast<size_t>(i)].Id == "casque_cuir" && E.Bag[static_cast<size_t>(i)].N > 0) idx = i;
	  CHECK(idx >= 0 && E.Equip(idx) && E.Worn[0] == "casque_cuir" && E.Count("casque_cuir") == 1, "remplacement : l'ancien casque revient dans le sac");
	  CHECK(E.Unequip(Slot::Plastron) && E.Worn[1].empty() && E.Count("plastron_cuir") == 1 && !E.Unequip(Slot::Plastron), "déséquiper puis rien à déséquiper"); }
	{ Inventory P; for (int i = 0; i < Inventory::Capacity; ++i) P.Add("casque_cuir", 1); P.Bag[0].N = 0; P.Bag[0].Id.clear(); P.Worn[1] = "plastron_cuir"; P.Add("casque_cuir", 1);
	  CHECK(P.FreeSlots() == 0 && !P.Unequip(Slot::Plastron) && P.Worn[1] == "plastron_cuir", "sac plein : déséquiper refusé, objet gardé"); }
	// marchand
	{ Merchant M; M.Stock = {"casque_cuir", "minerai_fer"}; Inventory B; int Gold = 100;
	  CHECK(M.Buy(B, Gold, "casque_cuir", 2) && Gold == 20 && B.Count("casque_cuir") == 2, "achat de 2 casques à 40");
	  CHECK(!M.Buy(B, Gold, "casque_cuir", 1) && Gold == 20, "or insuffisant : rien ne change");
	  CHECK(!M.Buy(B, Gold, "anneau_force", 1), "hors stock : refusé");
	  CHECK(Merchant::Sell(B, Gold, "casque_cuir", 1) && Gold == 36 && B.Count("casque_cuir") == 1, "vente à 40 % : 16 or");
	  CHECK(!Merchant::Sell(B, Gold, "casque_cuir", 5) && Gold == 36, "vente de trop : refusée");
	  Inventory Full; for (int i = 0; i < Inventory::Capacity; ++i) Full.Add("casque_cuir", 1); int G2 = 1000;
	  CHECK(!M.Buy(Full, G2, "casque_cuir", 1) && G2 == 1000, "sac plein : achat refusé, or intact"); }
	// sauvegarde
	{ Inventory S; S.Add("minerai_fer", 60); S.Add("casque_cuir", 1); S.Add("anneau_force", 1); S.Equip(3);
	  Inventory R; R.FromJson(S.ToJson());
	  CHECK(R.Count("minerai_fer") == 60 && R.Count("casque_cuir") == 1 && R.Worn[5] == "anneau_force" && R.FreeSlots() == S.FreeSlots(), "sauvegarde : aller-retour identique");
	  Json Bad = S.ToJson(); Inventory X; X.FromJson(Json::MakeObject()); CHECK(X.FreeSlots() == Inventory::Capacity, "sauvegarde vide : inventaire vide"); }
	std::printf("%d vérifications réussies, %d échec(s)\n", ok, ko);
	return ko ? 1 : 0;
}
