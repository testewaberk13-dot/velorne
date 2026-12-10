#include "VelorneCamp.h"
#include <algorithm>
#include <cmath>

namespace velorne {

const std::vector<CompanionDef>& Companions()
{
	static const std::vector<CompanionDef> C = {
		{"kael", "Kaël, chasseur", "Archer", "Archer : tire de loin sur les ennemis que tu combats.", "q064", "Mission « Kaël le chasseur » (Destinées personnelles).", 670, 1.2, 0.45, true, 480},
		{"panthere", "Panthère d'ombre", "Mêlée", "Mêlée : bondit sur les ennemis proches et les fait reculer.", "q040", "Mission « Le lien » (Créatures et liens).", 115, 0.9, 0.55, false, 540},
	};
	return C;
}
const CompanionDef* FindCompanion(const std::string& Id) { for (const CompanionDef& D : Companions()) if (D.Id == Id) return &D; return nullptr; }

double CompanionDamage(const CompanionDef& D, int HeroLevel, int Bond) { return (8.0 + 4.0 * HeroLevel) * D.K * (1.0 + 0.08 * std::max(0, std::min(6, Bond) - 1)); }

const char* OrderName(Order O) { return O == Order::Attack ? "Attaquer" : O == Order::Stay ? "Rester ici" : "Suivre"; }

const std::vector<Meal>& Meals()
{
	static const std::vector<Meal> M = [] {
		std::vector<Meal> V;
		Meal A; A.Id = "ragout"; A.Name = "Ragoût du chasseur"; A.Desc = "+15 % d'attaque pendant 5 min."; A.Need = {{"croc", 2}, {"herbe", 1}}; A.Atk = 1.15; V.push_back(A);
		Meal B; B.Id = "infusion"; B.Name = "Infusion des marais"; B.Desc = "+3 PV par seconde pendant 5 min."; B.Need = {{"herbe", 2}, {"gelee", 1}}; B.RegenHp = 3; V.push_back(B);
		Meal C; C.Id = "bouillon"; C.Name = "Bouillon d'écailles"; C.Desc = "+15 % de magie pendant 5 min."; C.Need = {{"ecaille_drake", 1}, {"herbe", 2}}; C.Mag = 1.15; V.push_back(C);
		Meal D; D.Id = "soupe"; D.Name = "Soupe de cristal"; D.Desc = "+20 % de mana max. et +2 mana/s pendant 5 min."; D.Need = {{"cristal_magique", 1}, {"herbe", 1}}; D.MaxMp = 1.2; D.RegenMp = 2; V.push_back(D);
		Meal E; E.Id = "festin"; E.Name = "Festin des braves"; E.Desc = "+10 % d'attaque et de PV max. pendant 8 min."; E.Need = {{"cuir", 2}, {"croc", 2}, {"herbe", 2}}; E.Atk = 1.1; E.MaxHp = 1.1; E.Duration = 480; V.push_back(E);
		return V;
	}();
	return M;
}

int CampState::Bond(const std::string& Id) const
{
	const auto It = BondXp.find(Id); const int X = It == BondXp.end() ? 0 : It->second; int L = 1;
	for (int K = 1; K < 6; ++K) if (X >= BondThreshold[static_cast<size_t>(K)]) L = K + 1;
	return L;
}
const char* CampState::BondName(int L) { static const char* N[] = {"—", "Méfiance", "Indifférence", "Connaissance", "Confiance", "Amitié", "Lien profond"}; return N[std::max(0, std::min(6, L))]; }
void CampState::OnKill() { if (!Comp.empty()) ++BondXp[Comp]; }
int CampState::CookLevel() const { return 1 + static_cast<int>(std::floor(std::sqrt(static_cast<double>(Cooked)))); }

std::string CampState::Cook(Inventory& Inv, const std::string& Id)
{
	const Meal* M = nullptr; for (const Meal& E : Meals()) if (E.Id == Id) M = &E;
	if (!M) return "Repas inconnu";
	for (const auto& N : M->Need) if (Inv.Count(N.first) < N.second) return "Ingrédients manquants";
	for (const auto& N : M->Need) Inv.Remove(N.first, N.second);
	++Cooked; MealId = Id; MealLeft = M->Duration * (1.0 + 0.1 * (CookLevel() - 1));   // le niveau de cuisinier allonge la durée de 10 % par niveau
	return "";
}

const Meal* CampState::ActiveMeal() const { if (MealLeft <= 0) return nullptr; for (const Meal& E : Meals()) if (E.Id == MealId) return &E; return nullptr; }

std::string CampState::CanRest(bool Danger) const
{
	if (Danger) return "Impossible de camper : des ennemis sont trop proches.";
	if (RestLeft > 0) return "Repos disponible dans " + std::to_string(static_cast<int>(std::ceil(RestLeft))) + " s";
	return "";
}

void CampState::Step(double Dt) { RestLeft = std::max(0.0, RestLeft - Dt); MealLeft = std::max(0.0, MealLeft - Dt); }

Json CampState::ToJson() const
{
	Json J = Json::MakeObject(), B = Json::MakeObject();
	J.Set("comp", Comp); J.Set("ordre", static_cast<int>(Ord)); J.Set("repas", Cooked); J.Set("plat", MealId); J.Set("plat_restant", MealLeft); J.Set("repos", RestLeft);
	for (const auto& KV : BondXp) B.Set(KV.first, KV.second);
	J.Set("lien", B); return J;
}
void CampState::FromJson(const Json& J)
{
	*this = CampState();
	Comp = J.Get("comp").AsString(); if (!Comp.empty() && !FindCompanion(Comp)) Comp.clear();
	Ord = static_cast<Order>(std::max(0, std::min(2, static_cast<int>(J.Get("ordre").ToInt()))));
	Cooked = std::max(0, static_cast<int>(J.Get("repas").ToInt())); MealId = J.Get("plat").AsString(); MealLeft = std::max(0.0, J.Get("plat_restant").ToFloat()); RestLeft = std::max(0.0, J.Get("repos").ToFloat());
	for (const auto& KV : J.Get("lien").Members()) if (FindCompanion(KV.first)) BondXp[KV.first] = std::max(0, static_cast<int>(KV.second.ToInt()));
}

}   // namespace velorne
