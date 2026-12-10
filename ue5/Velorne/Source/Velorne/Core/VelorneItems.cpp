#include "VelorneItems.h"
#include <algorithm>
#include <cmath>

namespace velorne {

const char* SlotName(Slot S)
{
	switch (S) {
	case Slot::Weapon: return "Arme"; case Slot::Head: return "Tête"; case Slot::Torso: return "Torse"; case Slot::Hands: return "Gants"; case Slot::Legs: return "Jambes";
	case Slot::Feet: return "Bottes"; case Slot::Acc1: return "Accessoire 1"; case Slot::Acc2: return "Accessoire 2"; case Slot::Acc3: return "Accessoire 3"; case Slot::Acc4: return "Accessoire 4"; default: return "—"; }
}

const char* RarityName(int R)
{
	static const char* N[] = {"—", "Commune", "Peu commune", "Rare", "Épique", "Légendaire", "Exceptionnelle"};
	return N[std::max(0, std::min(6, R))];
}

static std::vector<ItemDef>& ItemsMut() { static std::vector<ItemDef> C; return C; }
const std::vector<ItemDef>& Catalogue() { return ItemsMut(); }

static Slot SlotFromText(const std::string& S)
{
	if (S == "weapon") return Slot::Weapon; if (S == "head") return Slot::Head; if (S == "torso") return Slot::Torso; if (S == "hands") return Slot::Hands;
	if (S == "legs") return Slot::Legs; if (S == "feet") return Slot::Feet; if (S == "acc") return Slot::Acc1; return Slot::None;
}

int LoadCatalogue(const std::string& Text)
{
	Json J; if (!Json::Parse(Text, J) || !J.IsArray()) return 0;
	std::vector<ItemDef>& C = ItemsMut(); C.clear();
	for (const Json& E : J.Items()) {
		ItemDef D; D.Id = E.Get("id").AsString(); if (D.Id.empty()) continue;
		D.Name = E.Get("display_name").AsString(); D.Kind = E.Get("kind").AsString(); D.Style = E.Get("style").AsString(); D.Desc = E.Get("description").AsString();
		D.Where = SlotFromText(E.Get("slot").AsString());
		D.Rarity = std::max(1, std::min(6, static_cast<int>(E.Get("rarity").ToInt()))); D.Price = static_cast<int>(E.Get("price").ToInt());
		D.Unique = E.Get("unique").AsBool(); D.BaseDamage = E.Get("base_damage").ToFloat();
		const Json X = E.Get("extra");
		D.Origin = X.Get("origin").AsString();
		D.Bound = X.Has("tradeRules") && X.Get("tradeRules").AsString() != "tradable";
		D.Stack = E.Get("stackable").AsBool() ? std::max(1, static_cast<int>(X.Get("stack").ToInt() ? X.Get("stack").ToInt() : 99)) : 1;
		D.Def = X.Get("def").ToFloat(); D.Mdef = X.Get("mdef").ToFloat(); D.Hp = X.Get("hp").ToFloat(); D.Mp = X.Get("mp").ToFloat();
		D.RegenHp = X.Get("regenHp").ToFloat(); D.RegenMp = X.Get("regenMp").ToFloat();
		C.push_back(D);
	}
	return static_cast<int>(C.size());
}

const ItemDef* FindItem(const std::string& Id)
{
	for (const ItemDef& D : ItemsMut()) if (D.Id == Id) return &D;
	return nullptr;
}

int BasePrice(const ItemDef& D)
{
	if (D.Price > 0) return D.Price;
	static const double M[] = {0, 1, 2.2, 4.5, 9, 18, 40};
	const double B = D.Kind == "weapon" ? 60 : D.Kind == "armor" ? 50 : 70;
	return static_cast<int>(std::lround(B * M[std::max(1, std::min(6, D.Rarity))]));
}
int SellPrice(const ItemDef& D) { return BasePrice(D) / 2; }

// ---------------- inventaire ----------------
static int AddRoom(const Inventory& I, const ItemDef& D, int Lvl)
{
	int Room = 0;
	for (const Inst& S : I.Bag) { if (S.N == 0) Room += D.Stack; else if (S.Id == D.Id && S.Lvl == Lvl && D.Stack > 1) Room += D.Stack - S.N; }
	return Room;
}

int Inventory::Add(const std::string& Id, int N, int Lvl)
{
	const ItemDef* D = FindItem(Id); if (!D || N <= 0) return 0;
	int Left = N;
	if (D->Stack > 1) for (Inst& S : Bag) { if (Left == 0) break; if (S.N > 0 && S.Id == Id && S.Lvl == Lvl && S.N < D->Stack) { const int T = std::min(Left, D->Stack - S.N); S.N += T; Left -= T; } }
	for (Inst& S : Bag) { if (Left == 0) break; if (S.N == 0) { const int T = std::min(Left, D->Stack); S.Id = Id; S.N = T; S.Lvl = Lvl; Left -= T; } }
	return N - Left;
}

int Inventory::Count(const std::string& Id) const { int T = 0; for (const Inst& S : Bag) if (S.N > 0 && S.Id == Id) T += S.N; return T; }
int Inventory::FreeSlots() const { int T = 0; for (const Inst& S : Bag) if (S.N == 0) ++T; return T; }

bool Inventory::Remove(const std::string& Id, int N)
{
	if (N <= 0 || Count(Id) < N) return false;
	int Left = N;
	for (auto It = Bag.rbegin(); It != Bag.rend() && Left > 0; ++It) if (It->N > 0 && It->Id == Id) { const int T = std::min(Left, It->N); It->N -= T; Left -= T; if (It->N == 0) *It = Inst(); }
	return true;
}

bool Inventory::Equip(int Index)
{
	if (Index < 0 || Index >= Capacity || Bag[static_cast<size_t>(Index)].N == 0) return false;
	Inst Item = Bag[static_cast<size_t>(Index)]; const ItemDef* D = FindItem(Item.Id);
	if (!D || !D->Equipable()) return false;
	int Target = static_cast<int>(D->Where) - 1;
	if (D->Where == Slot::Acc1) {   // premier emplacement d'accessoire libre ; sinon le premier est remplacé
		Target = static_cast<int>(Slot::Acc1) - 1;
		for (int K = static_cast<int>(Slot::Acc1) - 1; K < SlotCount; ++K) if (Worn[static_cast<size_t>(K)].N == 0) { Target = K; break; }
	}
	Inst Old = Worn[static_cast<size_t>(Target)];
	Bag[static_cast<size_t>(Index)] = Inst();
	Item.N = 1; Worn[static_cast<size_t>(Target)] = Item;
	if (Old.N > 0) Bag[static_cast<size_t>(Index)] = Old;   // la case vient d'être libérée
	return true;
}

bool Inventory::Unequip(Slot S)
{
	const int K = static_cast<int>(S) - 1; if (K < 0 || K >= SlotCount || Worn[static_cast<size_t>(K)].N == 0) return false;
	for (Inst& B : Bag) if (B.N == 0) { B = Worn[static_cast<size_t>(K)]; Worn[static_cast<size_t>(K)] = Inst(); return true; }
	return false;
}

Bonus Inventory::Total() const
{
	Bonus B;
	for (const Inst& W : Worn) {
		if (W.N == 0) continue; const ItemDef* D = FindItem(W.Id); if (!D) continue;
		const double M = 1.0 + 0.1 * W.Lvl;   // PROPOSÉ : +10 % des valeurs de l'objet par niveau d'amélioration
		B.Hp += D->Hp * M; B.Mp += D->Mp * M; B.Def += D->Def * M; B.Mdef += D->Mdef * M; B.RegenHp += D->RegenHp; B.RegenMp += D->RegenMp;
		if (D->Where == Slot::Weapon) B.PhysPct += D->BaseDamage * 0.25 * M;   // PROPOSÉ : arme de 15 de dégâts = +3,75 % de dégâts physiques
	}
	return B;
}

Json Inventory::ToJson() const
{
	Json J = Json::MakeObject(), A = Json::MakeArray(), W = Json::MakeArray();
	for (const Inst& S : Bag) if (S.N > 0) { Json E = Json::MakeObject(); E.Set("id", S.Id); E.Set("n", S.N); E.Set("lvl", S.Lvl); A.Push(E); }
	for (const Inst& S : Worn) { Json E = Json::MakeObject(); E.Set("id", S.N > 0 ? S.Id : std::string()); E.Set("lvl", S.Lvl); W.Push(E); }
	J.Set("sac", A); J.Set("porte", W);
	return J;
}

void Inventory::FromJson(const Json& J)
{
	*this = Inventory();
	for (const Json& E : J.Get("sac").Items()) Add(E.Get("id").AsString(), static_cast<int>(E.Get("n").ToInt()), static_cast<int>(E.Get("lvl").ToInt()));
	int K = 0;
	for (const Json& E : J.Get("porte").Items()) {
		const std::string Id = E.IsString() ? E.AsString() : E.Get("id").AsString();   // ancien format : simple texte
		const ItemDef* D = Id.empty() ? nullptr : FindItem(Id);
		if (K < SlotCount && D && D->Equipable()) { Worn[static_cast<size_t>(K)].Id = Id; Worn[static_cast<size_t>(K)].N = 1; Worn[static_cast<size_t>(K)].Lvl = E.IsString() ? 0 : static_cast<int>(E.Get("lvl").ToInt()); }
		++K;
	}
}

// ---------------- amélioration ----------------
int MaxUp(const ItemDef& D) { static const int M[] = {0, 5, 6, 8, 9, 10, 10}; return M[std::max(1, std::min(6, D.Rarity))]; }

UpgradeCost UpgradeCostFor(const ItemDef& D, int L)
{
	static const double Rm[] = {0, 1, 1.4, 2, 3, 4.5, 6};
	UpgradeCost C; C.Gold = static_cast<int>(std::lround(40.0 * (L + 1) * Rm[std::max(1, std::min(6, D.Rarity))]));
	if (L < 3) C.Mats.push_back({"fer", L + 1}); else if (L < 6) C.Mats.push_back({"acier", L - 1}); else { C.Mats.push_back({"mithril", L - 5}); C.Mats.push_back({"cristal_magique", 1}); }
	return C;
}

std::string Upgrade(Inventory& Inv, int& Gold, int Index, int DiscountPct)
{
	Inst* T = nullptr;
	if (Index >= 0 && Index < Inventory::Capacity) T = &Inv.Bag[static_cast<size_t>(Index)];
	else if (Index < 0 && -1 - Index < SlotCount) T = &Inv.Worn[static_cast<size_t>(-1 - Index)];
	if (!T || T->N == 0) return "Rien à améliorer";
	const ItemDef* D = FindItem(T->Id); if (!D || !D->Equipable()) return "Seuls les armes, armures et accessoires s'améliorent";
	if (T->Lvl >= MaxUp(*D)) return "Niveau maximal atteint";
	UpgradeCost C = UpgradeCostFor(*D, T->Lvl); C.Gold = static_cast<int>(std::lround(C.Gold * (1.0 - DiscountPct / 100.0)));
	if (Gold < C.Gold) return "Pas assez d'or";
	for (const auto& M : C.Mats) if (Inv.Count(M.first) < M.second) return "Matériaux manquants";
	Gold -= C.Gold; for (const auto& M : C.Mats) Inv.Remove(M.first, M.second);
	++T->Lvl; return "";
}

// ---------------- fabrication ----------------
const char* StationName(int S) { static const char* N[] = {"Forgeron", "Artisan", "Alchimiste"}; return N[std::max(0, std::min(2, S))]; }

const std::vector<Recipe>& Recipes()
{
	static const std::vector<Recipe> R = {
	{"r_acier", "Lingot d'acier", 0, "acier", 1, {{"fer", 3}}, 10, 1, true, ""},
	{"r_batarde", "Épée bâtarde", 0, "ep_batarde", 1, {{"fer", 4}, {"bois_ancien", 1}}, 60, 1, true, ""},
	{"r_nodachi", "Nodachi", 0, "ka_nodachi", 1, {{"acier", 4}, {"cuir", 2}}, 220, 3, false, "Coffre du camp gobelin."},
	{"r_arc_long", "Arc long", 0, "arc_long", 1, {{"bois_ancien", 5}, {"cuir", 2}}, 90, 1, true, ""},
	{"r_pavois", "Pavois", 0, "bo_pavois", 1, {{"acier", 3}, {"bois_ancien", 3}}, 120, 2, true, ""},
	{"r_rondache", "Rondache d'acier", 0, "bo_rondache", 1, {{"acier", 3}}, 90, 1, true, ""},
	{"r_trident", "Trident", 0, "la_trident", 1, {{"acier", 2}, {"bois_ancien", 2}}, 90, 2, true, ""},
	{"r_runique", "Lame runique", 0, "ep_runique", 1, {{"mithril", 3}, {"fragment_runique", 3}, {"acier", 2}}, 600, 4, false, "Butin du Nécromancien."},
	{"r_cotte", "Cotte de mailles", 0, "ar_cotte", 1, {{"acier", 4}}, 140, 2, true, ""},
	{"r_plaques", "Armure de plaques", 0, "ar_plaques", 1, {{"acier", 6}}, 260, 3, true, ""},
	{"r_dragon_casque", "Heaume du dragon ancien", 0, "ar_dragon_casque", 1, {{"ecaille_drake", 4}, {"acier", 2}}, 300, 4, false, "Vaincre Grakhul."},
	{"r_dragon_torse", "Cuirasse du dragon ancien", 0, "ar_dragon_torse", 1, {{"ecaille_drake", 6}, {"acier", 4}, {"mithril", 1}}, 500, 4, false, "Vaincre Grakhul."},
	{"r_dragon_jambes", "Jambières du dragon ancien", 0, "ar_dragon_jambes", 1, {{"ecaille_drake", 4}, {"acier", 3}}, 350, 4, false, "Vaincre Grakhul."},
	{"r_dragon_bottes", "Solerets du dragon ancien", 0, "ar_dragon_bottes", 1, {{"ecaille_drake", 3}, {"acier", 2}}, 260, 4, false, "Vaincre Grakhul."},
	{"r_ombre_cuir", "Cuir de l'ombre", 1, "ar_ombre_cuir", 1, {{"cuir", 5}, {"essence_spectrale", 2}}, 200, 2, true, ""},
	{"r_ombre_capuche", "Capuche de l'ombre", 1, "ar_ombre_capuche", 1, {{"cuir", 2}, {"essence_spectrale", 1}}, 120, 2, true, ""},
	{"r_ombre_bottes", "Bottes de l'ombre", 1, "ar_ombre_bottes", 1, {{"cuir", 3}}, 110, 2, true, ""},
	{"r_ombre_gants", "Gants de l'ombre", 1, "ar_ombre_gants", 1, {{"cuir", 2}, {"croc", 1}}, 110, 2, true, ""},
	{"r_anneau_saphir", "Anneau de saphir", 1, "ac_anneau_saphir", 1, {{"cristal_magique", 1}, {"fer", 2}}, 120, 1, true, ""},
	{"r_collier_vie", "Collier de vitalité", 1, "ac_collier_vie", 1, {{"herbe", 4}, {"gelee", 2}}, 100, 1, true, ""},
	{"r_bracelet", "Bracelet d'endurance", 1, "ac_bracelet", 1, {{"cuir", 3}, {"croc", 1}}, 90, 1, true, ""},
	{"r_talisman", "Talisman de garde", 1, "ac_talisman", 1, {{"essence_spectrale", 2}, {"herbe", 2}}, 130, 2, true, ""},
	{"r_pierre", "Pierre de protection", 1, "ac_pierre", 1, {{"fragment_runique", 1}, {"mithril", 1}}, 260, 3, false, "Livre du cimetière (coffre)."},
	{"r_robe", "Robe d'arcaniste", 1, "ar_robe", 1, {{"cristal_magique", 2}, {"cuir", 1}}, 180, 2, true, ""},
	{"r_potion", "Potion de soin", 2, "potion", 1, {{"herbe", 2}, {"gelee", 1}}, 5, 1, true, ""},
	{"r_ether", "Éther", 2, "ether", 1, {{"herbe", 2}, {"cristal_magique", 1}}, 10, 1, true, ""},
	{"r_antidote", "Antidote", 2, "antidote", 1, {{"herbe", 1}, {"croc", 1}}, 5, 1, true, ""},
	{"r_tonique", "Tonique d'endurance", 2, "tonique", 1, {{"herbe", 2}, {"gelee", 2}}, 8, 1, true, ""},
	{"r_elixir_force", "Élixir de force", 2, "elixir_force", 1, {{"croc", 2}, {"cendres", 1}, {"herbe", 2}}, 30, 2, true, ""},
	{"r_elixir_garde", "Élixir de garde", 2, "elixir_garde", 1, {{"ecaille_drake", 1}, {"herbe", 2}}, 30, 2, false, "Vendue par la marchande."}
	};
	return R;
}

bool CraftState::Knows(const Recipe& R) const { return R.Known || std::find(Learned.begin(), Learned.end(), R.Id) != Learned.end(); }
bool CraftState::Learn(const std::string& Id)
{
	for (const Recipe& R : Recipes()) if (R.Id == Id) { if (Knows(R)) return false; Learned.push_back(Id); return true; }
	return false;
}
Json CraftState::ToJson() const
{
	Json J = Json::MakeObject(), L = Json::MakeArray(), X = Json::MakeArray(), A = Json::MakeArray();
	for (int K = 0; K < 3; ++K) { L.Push(Lvl[static_cast<size_t>(K)]); X.Push(Xp[static_cast<size_t>(K)]); }
	for (const std::string& S : Learned) A.Push(S);
	J.Set("niv", L); J.Set("xp", X); J.Set("apprises", A); return J;
}
void CraftState::FromJson(const Json& J)
{
	*this = CraftState();
	const auto& L = J.Get("niv").Items(); const auto& X = J.Get("xp").Items();
	for (size_t K = 0; K < 3; ++K) { if (K < L.size()) Lvl[K] = std::max(1, std::min(10, static_cast<int>(L[K].ToInt()))); if (K < X.size()) Xp[K] = static_cast<int>(X[K].ToInt()); }
	for (const Json& E : J.Get("apprises").Items()) Learned.push_back(E.AsString());
}

std::string Craft(Inventory& Inv, int& Gold, CraftState& St, const std::string& Id)
{
	const Recipe* R = nullptr; for (const Recipe& E : Recipes()) if (E.Id == Id) R = &E;
	if (!R) return "Recette inconnue";
	if (!St.Knows(*R)) return "Recette inconnue (" + R->Discover + ")";
	if (St.Lvl[static_cast<size_t>(R->Station)] < R->Lvl) return std::string("Niveau de ") + StationName(R->Station) + " " + std::to_string(R->Lvl) + " requis";
	if (Gold < R->Gold) return "Pas assez d'or";
	for (const auto& M : R->Mats) if (Inv.Count(M.first) < M.second) return "Matériaux manquants";
	const ItemDef* D = FindItem(R->Result); if (!D) return "Objet inconnu";
	// place pour le résultat une fois les matériaux retirés
	Inventory Test = Inv; for (const auto& M : R->Mats) Test.Remove(M.first, M.second);
	if (AddRoom(Test, *D, 0) < R->ResultN) return "Inventaire plein";
	Gold -= R->Gold; for (const auto& M : R->Mats) Inv.Remove(M.first, M.second);
	Inv.Add(R->Result, R->ResultN);
	int& L = St.Lvl[static_cast<size_t>(R->Station)]; int& X = St.Xp[static_cast<size_t>(R->Station)];
	X += 3 + R->Lvl * 2; while (L < 10 && X >= CraftXpForLevel(L)) { X -= CraftXpForLevel(L); ++L; }
	return "";
}

// ---------------- consommables ----------------
bool ConsumableEffect(const std::string& Id, UseEffect& O)
{
	O = UseEffect();
	if (Id == "potion") O.HealHpPct = 45;
	else if (Id == "ether") O.HealMpPct = 60;
	else if (Id == "tonique") O.InfStaSec = 10;
	else if (Id == "antidote") { O.CurePoison = true; O.ProtPoisonSec = 30; }
	else if (Id == "elixir_force") { O.AtkPct = 0.25; O.AtkSec = 60; }
	else if (Id == "elixir_garde") { O.DefPct = 0.30; O.DefSec = 60; }
	else return false;
	return true;
}

void Buffs::Apply(const UseEffect& E)
{
	if (E.AtkSec > 0) { AtkPct = E.AtkPct; AtkT = E.AtkSec; }
	if (E.DefSec > 0) { DefPct = E.DefPct; DefT = E.DefSec; }
	if (E.InfStaSec > 0) InfStaT = E.InfStaSec;
	if (E.ProtPoisonSec > 0) ProtPoisonT = E.ProtPoisonSec;
}
void Buffs::Step(double Dt) { AtkT = std::max(0.0, AtkT - Dt); DefT = std::max(0.0, DefT - Dt); InfStaT = std::max(0.0, InfStaT - Dt); ProtPoisonT = std::max(0.0, ProtPoisonT - Dt); }

bool UseConsumable(Inventory& Inv, const std::string& Id, UseEffect& Out)
{
	if (Inv.Count(Id) <= 0 || !ConsumableEffect(Id, Out)) return false;
	Inv.Remove(Id, 1); return true;
}

// ---------------- marchand ----------------
Merchant Merchant::General()
{
	Merchant M;
	M.Stock = {"potion", "ether", "tonique", "antidote", "elixir_force", "fer", "bois_ancien", "herbe", "cuir", "ka_oriental", "la_trident", "da_courbes", "ar_cuir", "ar_capuche", "ar_barbute", "ac_anneau_or", "ac_bracelet"};
	return M;
}

bool Merchant::Buy(Inventory& Inv, int& Gold, const std::string& Id, int N) const
{
	const ItemDef* D = FindItem(Id);
	if (!D || N <= 0 || std::find(Stock.begin(), Stock.end(), Id) == Stock.end()) return false;
	const int Price = BasePrice(*D) * N; if (Gold < Price || AddRoom(Inv, *D, 0) < N) return false;
	Inv.Add(Id, N); Gold -= Price; return true;
}

bool Merchant::Sell(Inventory& Inv, int& Gold, int Index, int N)
{
	if (Index < 0 || Index >= Inventory::Capacity || N <= 0) return false;
	Inst& S = Inv.Bag[static_cast<size_t>(Index)]; if (S.N < N) return false;
	const ItemDef* D = FindItem(S.Id); if (!D || D->Bound || D->Kind == "quest") return false;
	Gold += SellPrice(*D) * N; S.N -= N; if (S.N == 0) S = Inst(); return true;
}

}   // namespace velorne
