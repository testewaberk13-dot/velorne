#include "VelorneItems.h"
#include <algorithm>

namespace velorne {

const char* SlotName(Slot S)
{
	switch (S) {
	case Slot::Casque: return "Casque"; case Slot::Plastron: return "Plastron"; case Slot::Gants: return "Gants"; case Slot::Jambieres: return "Jambières";
	case Slot::Bottes: return "Bottes"; case Slot::Anneau: return "Anneau"; case Slot::Amulette: return "Amulette"; case Slot::Cape: return "Cape"; default: return "—"; }
}

const std::vector<ItemDef>& Catalogue()
{
	// PROVISOIRE : tous les noms, valeurs et bonus sont des propositions à valider (CHOIX_A_VALIDER.md)
	static const std::vector<ItemDef> C = {
		{"minerai_fer", "Minerai de fer", Slot::None, 50, 6, 0, 0, 0},
		{"peau_bete", "Peau de bête", Slot::None, 50, 4, 0, 0, 0},
		{"casque_cuir", "Casque de cuir", Slot::Casque, 1, 40, 20, 0, 0},
		{"plastron_cuir", "Plastron de cuir", Slot::Plastron, 1, 80, 50, 0, 0},
		{"gants_cuir", "Gants de cuir", Slot::Gants, 1, 30, 10, 0.5, 0},
		{"jambieres_cuir", "Jambières de cuir", Slot::Jambieres, 1, 60, 30, 0, 0},
		{"bottes_cuir", "Bottes de cuir", Slot::Bottes, 1, 35, 15, 0, 0},
		{"anneau_force", "Anneau de force", Slot::Anneau, 1, 150, 0, 2.0, 0},
		{"amulette_arcane", "Amulette arcanique", Slot::Amulette, 1, 150, 0, 0, 2.0},
		{"cape_voyageur", "Cape de voyageur", Slot::Cape, 1, 70, 25, 0, 0}};
	return C;
}

const ItemDef* FindItem(const std::string& Id)
{
	for (const ItemDef& D : Catalogue()) if (D.Id == Id) return &D;
	return nullptr;
}

int Inventory::Add(const std::string& Id, int N)
{
	const ItemDef* D = FindItem(Id);
	if (!D || N <= 0) return 0;
	int Left = N;
	for (Stack& S : Bag) if (Left > 0 && S.Id == Id && S.N < D->StackMax) { const int T = std::min(Left, D->StackMax - S.N); S.N += T; Left -= T; }
	for (Stack& S : Bag) if (Left > 0 && S.N == 0) { const int T = std::min(Left, D->StackMax); S.Id = Id; S.N = T; Left -= T; }
	return N - Left;
}

int Inventory::Count(const std::string& Id) const
{
	int T = 0;
	for (const Stack& S : Bag) if (S.N > 0 && S.Id == Id) T += S.N;
	return T;
}

bool Inventory::Remove(const std::string& Id, int N)
{
	if (N <= 0 || Count(Id) < N) return false;
	int Left = N;
	for (int i = Capacity - 1; i >= 0 && Left > 0; --i)
		if (Bag[static_cast<size_t>(i)].N > 0 && Bag[static_cast<size_t>(i)].Id == Id) { Stack& S = Bag[static_cast<size_t>(i)]; const int T = std::min(Left, S.N); S.N -= T; Left -= T; if (S.N == 0) S.Id.clear(); }
	return true;
}

int Inventory::FreeSlots() const
{
	int F = 0;
	for (const Stack& S : Bag) if (S.N == 0) ++F;
	return F;
}

bool Inventory::Equip(int Index)
{
	if (Index < 0 || Index >= Capacity) return false;
	Stack& S = Bag[static_cast<size_t>(Index)];
	const ItemDef* D = S.N > 0 ? FindItem(S.Id) : nullptr;
	if (!D || D->Where == Slot::None) return false;
	std::string& W = Worn[static_cast<size_t>(D->Where) - 1];
	const std::string Old = W;
	W = S.Id;
	if (--S.N == 0) S.Id.clear();
	if (!Old.empty()) Add(Old, 1);   // la case vient de se libérer : l'ancien objet y revient
	return true;
}

bool Inventory::Unequip(Slot Sl)
{
	if (Sl == Slot::None) return false;
	std::string& W = Worn[static_cast<size_t>(Sl) - 1];
	if (W.empty() || FreeSlots() == 0) return false;
	Add(W, 1);
	W.clear();
	return true;
}

Bonus Inventory::Total() const
{
	Bonus B;
	for (const std::string& Id : Worn) if (const ItemDef* D = Id.empty() ? nullptr : FindItem(Id)) { B.Hp += D->Hp; B.PhysPct += D->PhysPct; B.MagPct += D->MagPct; }
	return B;
}

Json Inventory::ToJson() const
{
	Json J = Json::MakeObject(), A = Json::MakeArray(), W = Json::MakeArray();
	for (const Stack& S : Bag) if (S.N > 0) { Json E = Json::MakeObject(); E.Set("id", S.Id); E.Set("n", S.N); A.Push(E); }
	for (const std::string& Id : Worn) W.Push(Id);
	J.Set("sac", A); J.Set("porte", W);
	return J;
}

void Inventory::FromJson(const Json& J)
{
	*this = Inventory();
	for (const Json& E : J.Get("sac").Items()) Add(E.Get("id").AsString(), static_cast<int>(E.Get("n").ToInt()));
	int K = 0;
	for (const Json& E : J.Get("porte").Items()) { const std::string Id = E.AsString(); if (K < SlotCount && FindItem(Id) && FindItem(Id)->Where == static_cast<Slot>(K + 1)) Worn[static_cast<size_t>(K)] = Id; ++K; }
}

bool Merchant::Buy(Inventory& Inv, int& Gold, const std::string& Id, int N) const
{
	const ItemDef* D = FindItem(Id);
	if (!D || N <= 0 || std::find(Stock.begin(), Stock.end(), Id) == Stock.end()) return false;
	const int Price = BuyPrice(*D, N);
	if (Gold < Price) return false;
	Inventory Test = Inv;
	if (Test.Add(Id, N) != N) return false;   // pas assez de place : rien ne change
	Inv = Test; Gold -= Price;
	return true;
}

bool Merchant::Sell(Inventory& Inv, int& Gold, const std::string& Id, int N)
{
	const ItemDef* D = FindItem(Id);
	if (!D || !Inv.Remove(Id, N)) return false;
	Gold += SellPrice(*D, N);
	return true;
}

}   // namespace velorne
