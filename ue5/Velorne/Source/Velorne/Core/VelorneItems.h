// Objets, inventaire, équipement, amélioration (forge), fabrication (recettes), consommables et marchand, indépendants d'Unreal.
// Les OBJETS viennent de Content/Data/fiches/objets.json (157 objets) ; les RECETTES, les coûts d'amélioration, les niveaux de métier,
// les raretés, les effets des consommables et la boutique viennent des règles du jeu 3D d'origine (js/registry.js, js/systems.js, js/menus.js).
// Les valeurs de conversion vers les statistiques d'Unreal (dégâts d'arme en %, défense en réduction de dégâts) sont PROPOSÉES : voir CHOIX_A_VALIDER.md.
#pragma once
#include <array>
#include <map>
#include <string>
#include <utility>
#include <vector>
#include "VelorneJson.h"

namespace velorne {

enum class Slot { None = 0, Weapon, Head, Torso, Hands, Legs, Feet, Acc1, Acc2, Acc3, Acc4 };
constexpr int SlotCount = 10;   // arme, tête, torse, gants, jambes, bottes, 4 accessoires
const char* SlotName(Slot S);
const char* RarityName(int Rarity);   // 1 Commune à 6 Exceptionnelle

struct ItemDef {
	std::string Id, Name, Kind, Style, Desc, Origin;
	Slot Where = Slot::None;        // Acc1 = « un accessoire » (se place dans le premier emplacement libre)
	int Rarity = 1, Price = 0, Stack = 1;
	bool Unique = false, Bound = false;
	double BaseDamage = 0, Def = 0, Mdef = 0, Hp = 0, Mp = 0, RegenHp = 0, RegenMp = 0;
	bool Equipable() const { return Where != Slot::None; }
};

/** Charge le catalogue depuis le texte de objets.json (tableau). Renvoie le nombre d'objets lus. */
int LoadCatalogue(const std::string& JsonText);
const std::vector<ItemDef>& Catalogue();
const ItemDef* FindItem(const std::string& Id);
/** Prix de base : prix du fichier, sinon 40 × multiplicateur de rareté (1 ; 2,2 ; 4,5 ; 9 ; 18 ; 40). */
int BasePrice(const ItemDef& D);
int SellPrice(const ItemDef& D);   // moitié du prix de base (règle du jeu 3D)

struct Bonus { double Hp = 0, Mp = 0, Def = 0, Mdef = 0, PhysPct = 0, RegenHp = 0, RegenMp = 0; };

struct Inst { std::string Id; int N = 0, Lvl = 0; };   // Lvl : niveau d'amélioration +0 à +10

struct Inventory {
	static constexpr int Capacity = 60;   // 60 places de base (règle du jeu 3D)
	std::array<Inst, Capacity> Bag{};
	std::array<Inst, SlotCount> Worn{};

	int Add(const std::string& Id, int N, int Lvl = 0);
	bool Remove(const std::string& Id, int N);
	int Count(const std::string& Id) const;
	int FreeSlots() const;
	bool Equip(int Index);          // équipe la case du sac ; l'ancien objet revient dans le sac
	bool Unequip(Slot S);
	Bonus Total() const;            // équipement porté ; armes : % de dégâts proposé = dégâts de base × 0,25 × (1 + 0,1 × niveau)
	Json ToJson() const;
	void FromJson(const Json& J);
};

// ---- amélioration chez le forgeron (règles du jeu 3D) ----
int MaxUp(const ItemDef& D);   // 5, 6, 8, 9, 10, 10 selon la rareté
struct UpgradeCost { int Gold = 0; std::vector<std::pair<std::string, int>> Mats; };
UpgradeCost UpgradeCostFor(const ItemDef& D, int Lvl);
/** Vide si possible et effectué ; sinon la raison. Index : case du sac ; ou -1 - emplacement porté. DiscountPct : remise de métier. */
std::string Upgrade(Inventory& Inv, int& Gold, int Index, int DiscountPct = 0);

// ---- fabrication ----
struct Recipe {
	std::string Id, Name;
	int Station;                    // 0 forgeron, 1 artisan, 2 alchimiste
	std::string Result; int ResultN;
	std::vector<std::pair<std::string, int>> Mats;
	int Gold, Lvl; bool Known; std::string Discover;
};
const std::vector<Recipe>& Recipes();
const char* StationName(int Station);
inline int CraftXpForLevel(int L) { return 6 * L * L; }
struct CraftState {
	std::array<int, 3> Lvl{{1, 1, 1}}, Xp{{0, 0, 0}};
	std::vector<std::string> Learned;
	bool Knows(const Recipe& R) const;
	bool Learn(const std::string& RecipeId);
	Json ToJson() const;
	void FromJson(const Json& J);
};
/** Vide si fabriqué ; sinon la raison (recette inconnue, niveau, or, matériaux, sac plein). */
std::string Craft(Inventory& Inv, int& Gold, CraftState& St, const std::string& RecipeId);

// ---- consommables ----
struct UseEffect { double HealHpPct = 0, HealMpPct = 0, InfStaSec = 0, ProtPoisonSec = 0, AtkPct = 0, AtkSec = 0, DefPct = 0, DefSec = 0; bool CurePoison = false; };
bool ConsumableEffect(const std::string& Id, UseEffect& Out);
struct Buffs {
	double AtkPct = 0, AtkT = 0, DefPct = 0, DefT = 0, InfStaT = 0, ProtPoisonT = 0;
	void Apply(const UseEffect& E);
	void Step(double Dt);
	double AtkMult() const { return AtkT > 0 ? 1.0 + AtkPct : 1.0; }
	double DefMult() const { return DefT > 0 ? 1.0 + DefPct : 1.0; }
};
/** Consomme 1 exemplaire de l'objet du sac ; renvoie l'effet à appliquer (faux si absent ou non consommable). */
bool UseConsumable(Inventory& Inv, const std::string& Id, UseEffect& Out);

// ---- marchand (boutique du jeu 3D) ----
struct Merchant {
	std::vector<std::string> Stock;
	static Merchant General();   // consommables, matériaux, équipement de base (menus.js SHOP)
	bool Buy(Inventory& Inv, int& Gold, const std::string& Id, int N) const;
	static bool Sell(Inventory& Inv, int& Gold, int Index, int N);
};

}   // namespace velorne
