// Objets, inventaire, équipement, monnaie et marchand, indépendants d'Unreal.
// Le catalogue est PROVISOIRE (noms, valeurs, bonus à valider par le créateur : voir CHOIX_A_VALIDER.md) ; le mécanisme, lui, est complet :
// piles, capacité, équiper / déséquiper, bonus d'équipement, achat / vente, sauvegarde.
#pragma once
#include <array>
#include <string>
#include <vector>
#include "VelorneJson.h"

namespace velorne {

enum class Slot { None = 0, Casque, Plastron, Gants, Jambieres, Bottes, Anneau, Amulette, Cape };
constexpr int SlotCount = 8;   // emplacements d'équipement (Casque à Cape)
const char* SlotName(Slot S);

struct ItemDef {
	std::string Id, Name;
	Slot Where = Slot::None;      // None = matériau ou objet non équipable
	int StackMax = 1;
	int Value = 0;                // valeur de base en or
	double Hp = 0, PhysPct = 0, MagPct = 0;   // bonus à l'équipement (PV, % dégâts physiques, % puissance magique)
};

const std::vector<ItemDef>& Catalogue();
const ItemDef* FindItem(const std::string& Id);

struct Bonus { double Hp = 0, PhysPct = 0, MagPct = 0; };

struct Inventory {
	static constexpr int Capacity = 36;
	struct Stack { std::string Id; int N = 0; };
	std::array<Stack, Capacity> Bag{};
	std::array<std::string, SlotCount> Worn{};   // identifiant porté, vide si rien

	/** Ajoute N objets (complète les piles, puis les cases libres). Renvoie le nombre réellement ajouté. */
	int Add(const std::string& Id, int N);
	/** Retire N objets ; faux (rien retiré) s'il n'y en a pas assez. */
	bool Remove(const std::string& Id, int N);
	int Count(const std::string& Id) const;
	int FreeSlots() const;
	/** Équipe l'objet de la case Index du sac ; l'ancien objet porté revient dans la case. Faux si non équipable. */
	bool Equip(int Index);
	/** Retire l'objet porté vers le sac. Faux si rien n'est porté ou si le sac est plein. */
	bool Unequip(Slot S);
	Bonus Total() const;
	Json ToJson() const;
	void FromJson(const Json& J);
};

/** Marchand : vend son stock au prix de base, rachète à SellPercent % de la valeur. Pourcentage provisoire (à valider). */
struct Merchant {
	std::vector<std::string> Stock;
	static constexpr int SellPercent = 40;
	static int BuyPrice(const ItemDef& D, int N) { return D.Value * N; }
	static int SellPrice(const ItemDef& D, int N) { return D.Value * SellPercent / 100 * N; }
	/** Achète N objets du stock : faux si absent du stock, or insuffisant ou place insuffisante (rien n'est changé alors). */
	bool Buy(Inventory& Inv, int& Gold, const std::string& Id, int N) const;
	/** Vend N objets du sac : faux s'il n'y en a pas assez. */
	static bool Sell(Inventory& Inv, int& Gold, const std::string& Id, int N);
};

}   // namespace velorne
