// Races jouables (races.json) : modificateurs passifs, résistances et capacité active, indépendants d'Unreal.
// Les données viennent de races.json (règles du jeu 3D d'origine). La CONVERSION vers l'échelle de la progression V1.0
// (PV de base 600, mana 100) est PROPOSÉE : voir CHOIX_A_VALIDER.md.
#pragma once
#include <map>
#include <string>
#include <vector>
#include "VelorneJson.h"

namespace velorne {

struct RaceDef {
	std::string Id, Name, Origin, Short, ActiveId, ActiveName, ActiveDesc;
	std::vector<std::string> Traits, Weaknesses;
	std::map<std::string, double> Resist;   // feu, lumiere, ombre... (négatif = faiblesse)
	double Cd = 60;
	// modificateurs d'origine (échelle du jeu 3D)
	double ModAtk = 0, ModMag = 0, ModDefP = 0, ModMaxHp = 0, ModMaxMp = 0, ModSpd = 0, ModCrit = 0, ModAcc = 0, ModRegenHp = 0, ModStatusRes = 0;
	double XpMul = 1, StaRegen = 1, MasteryMul = 1, DarkBonus = 0, KillMana = 0, CritHeal = 0;
};

/** Bonus passifs convertis à l'échelle d'Unreal. */
struct RaceBonus {
	double Hp = 0, Mp = 0, PhysPct = 0, MagPct = 0, DefPct = 0, SpeedPct = 0, CritAdd = 0, RegenHp = 0, StatusRes = 0;
	double XpMul = 1, StaRegen = 1, DarkBonus = 0, KillMana = 0, CritHeal = 0;
};

int LoadRaces(const std::string& JsonText);
const std::vector<RaceDef>& Races();
const RaceDef* FindRace(const std::string& Id);
/** PV ×(600/90), mana ×2 ; atk/mag en % de dégâts ; défense en % de réduction ; vitesse en % (6 sur 92). PROPOSÉ. */
RaceBonus BonusFor(const RaceDef& R);
std::string DefaultRaceId();   // « humain »

/** Capacité active de race : durée courte, recharge longue. */
struct RaceState {
	std::string Id = "humain";
	double ActiveT = 0, CdT = 0, HealT = 0;
	bool Active() const { return ActiveT > 0; }
	double Duration() const;
	/** Lance la capacité si elle est prête ; HpCostPct reçoit le coût en PV (Pacte infernal). */
	bool Activate(double& HpCostPct);
	/** Avance le temps ; renvoie les PV (en % du maximum par seconde) à rendre pendant ce pas (Mue régénératrice). */
	double Step(double Dt);
	// effets actifs
	double AtkPct() const;
	double MagPct() const;
	double SpeedPct() const;
	bool InfiniteStamina() const;
	bool DodgeFree() const;
	bool NoKnockback() const;
	bool CuresPoison = false;   // vrai au lancement de la Mue (lu puis remis à faux par l'appelant)
	Json ToJson() const;
	void FromJson(const Json& J);
};

}   // namespace velorne
