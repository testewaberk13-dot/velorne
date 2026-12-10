// Camp, compagnons et cuisine, indépendants d'Unreal. Reprend la proposition du jeu 3D (js/compagnons.js) : deux compagnons
// (Kaël l'archer, débloqué par la quête q064 ; la panthère d'ombre en mêlée, par q040), UN seul compagnon actif à la fois, repos au camp,
// cinq repas aux bonus temporaires, niveau de cuisinier. NOUVEAU (proposé, à valider) : lien de confiance par compagnon (6 niveaux comme
// les relations des PNJ) qui augmente ses dégâts, et ordres (suivre / attaquer / rester). La progression solo ne dépend jamais d'un compagnon.
#pragma once
#include <array>
#include <map>
#include <string>
#include <vector>
#include "VelorneItems.h"
#include "VelorneJson.h"

namespace velorne {

struct CompanionDef {
	std::string Id, Name, Role, Desc, QuestId, How;
	double Range;       // portée d'attaque en cm (210 px du jeu 3D = archer ; 36 px = mêlée)
	double Cooldown;    // secondes entre deux attaques
	double K;           // coefficient de dégâts
	bool Ranged;
	double MoveSpeed;   // cm/s
};
const std::vector<CompanionDef>& Companions();
const CompanionDef* FindCompanion(const std::string& Id);
/** Dégâts d'une attaque : (8 + 4 × niveau du héros) × K × (1 + 8 % par niveau de lien au-dessus du 1er). Jet de ±15 % fait par l'appelant. */
double CompanionDamage(const CompanionDef& D, int HeroLevel, int Bond);

enum class Order { Follow = 0, Attack, Stay };
const char* OrderName(Order O);

struct Meal { std::string Id, Name, Desc; std::vector<std::pair<std::string, int>> Need; double Atk = 1, Mag = 1, MaxHp = 1, MaxMp = 1, RegenHp = 0, RegenMp = 0, Duration = 300; };
const std::vector<Meal>& Meals();

struct CampState {
	static constexpr double RestCooldown = 120;
	std::string Comp;                   // compagnon emmené (vide : aucun)
	Order Ord = Order::Follow;
	std::map<std::string, int> BondXp;  // victoires avec chaque compagnon
	int Cooked = 0;                     // repas préparés
	std::string MealId; double MealLeft = 0;
	double RestLeft = 0;

	static constexpr std::array<int, 6> BondThreshold{{0, 8, 25, 60, 120, 250}};
	int Bond(const std::string& Id) const;                 // 1 (Méfiance) à 6 (Lien profond)
	static const char* BondName(int Level);
	void OnKill();                                         // +1 au lien du compagnon emmené
	int CookLevel() const;                                 // 1 + ⌊√repas⌋
	/** Prépare un repas (un seul actif à la fois). Vide si fait ; sinon la raison. */
	std::string Cook(Inventory& Inv, const std::string& MealIdIn);
	const Meal* ActiveMeal() const;
	/** Repos au coin du feu : refusé si danger ou en attente. Vide si possible. */
	std::string CanRest(bool Danger) const;
	void StartRest() { RestLeft = RestCooldown; }
	void Step(double Dt);
	Json ToJson() const;
	void FromJson(const Json& J);
};

}   // namespace velorne
