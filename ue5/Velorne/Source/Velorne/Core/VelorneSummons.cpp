#include "VelorneSummons.h"

namespace velorne {

const std::vector<SummonType>& SummonType::All() {
	static const std::vector<SummonType> T = {
		{"Chasseur", "rapide", "Tir perforant", "traverse tous les ennemis alignés (25 dégâts)", 35, 8, 0.7, 160, 150, 0, 0, 25, 20, 8, true},
		{"Bouclier", "lent", "Provocation", "attire les ennemis + bouclier de 30 PV pendant 5 s", 80, 5, 1.0, 90, 36, 0, 1.5, 35, 25, 12, false},
		{"Mage", "moyen", "Explosion", "zone de 110 px autour de l'ennemi le plus proche (40 dégâts)", 28, 18, 2.0, 110, 120, 60, 0, 40, 30, 10, true}};
	return T;
}
const SummonType* SummonType::Find(const std::string& id) { for (const auto& t : All()) if (t.Id == id) return &t; return nullptr; }

int SummonSlots::Summon(const std::string& id, std::string* why) {
	const SummonType* t = SummonType::Find(id);
	if (!t) { if (why) *why = "type inconnu"; return -1; }
	const int s = FirstAvailable();
	if (s < 0) { if (why) *why = "aucun emplacement libre"; return -1; }
	if (Energy < t->Cost) { if (why) *why = "énergie insuffisante"; return -1; }
	Energy -= t->Cost; Ids[s] = id;
	return s;
}
bool SummonSlots::Kill(int s) {
	if (!Active(s)) return false;
	Ids[s].clear(); Cooldowns[s] = RespawnDelay;
	return true;
}
void SummonSlots::Step(double dt) {
	if (dt <= 0.0) return;
	Energy = Energy + EnergyRegen * dt > EnergyMax ? EnergyMax : Energy + EnergyRegen * dt;
	for (double& c : Cooldowns) if (c > 0.0) { c -= dt; if (c <= 0.000001) c = 0.0; }
}

} // namespace velorne
