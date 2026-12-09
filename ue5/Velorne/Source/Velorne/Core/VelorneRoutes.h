// Systèmes de la route, indépendants d'Unreal : factions et réputation (factions.gd), factions criminelles et leurs
// embuscades (criminal_factions.gd), dangers de voyage (travel_hazard_manager.gd : voyageur, caravane attaquée,
// embuscade), traques Q-CRIM (bounty_hunt_system.gd : prime, indices, repaire, chef, récompense).
#pragma once
#include <functional>
#include <map>
#include <string>
#include <vector>
#include "VelorneCombat.h"
#include "VelorneJson.h"
#include "VelorneRandom.h"

namespace velorne {

class Factions {
public:
	static const std::vector<std::string>& RankNames();
	static const std::vector<int>& RankAt();
	struct Def { std::string Id, Name, Desc; };
	static const std::vector<Def>& List();
	std::map<std::string, int> Rep;
	int Rank(const std::string& f) const;
	/** Gagne de la réputation ; renvoie le message (découverte, nouveau rang) ou vide. */
	std::string Gain(const std::string& f, int n);
};

struct CriminalFaction { std::string Id, Name, Route; std::vector<std::string> Regions; std::string Ruse, Enemy; int Gang; bool NightOnly; std::string Lure, Spring; };
const std::vector<CriminalFaction>& CriminalList();
std::vector<std::string> CriminalsAt(const std::string& region, const std::vector<std::string>& routes, bool night);

struct Bounty { std::string Id, Faction, Chief, Relic, Lair, Region, Poster; int Lvl, Gold; Vec2 At; };
const std::vector<Bounty>& BountyList();

/** Prochain événement de route (P4) : rythme, tirage du type. Le moteur place et joue l'événement. */
struct RoadEvent { enum class K { None, Traveler, Caravan, Ambush } Kind = K::None; std::string Faction; };
class RoadEvents {
public:
	double First = 120, MinGap = 150, MaxGap = 270, Chance = 0.7, AmbushShare = 0.4, TravelerShare = 0.55;
	double Timer = -1;
	bool Busy = false;          // un événement est en cours (le calme n'est pas revenu)
	/** Avance ; renvoie un événement quand il se déclenche. safe : village / zone sûre ; calm : aucun ennemi en alerte près du héros. */
	RoadEvent Step(double dt, IRandom& rng, bool safe, bool calm, const std::vector<std::string>& criminalsHere);
	void Done(IRandom& rng) { Busy = false; Timer = MinGap + (MaxGap - MinGap) * rng.Next01(); }
};

class Bounties {
public:
	static constexpr int CluesNeeded = 2;
	static constexpr double ChiefHpMult = 6.0, LairRadius = 40.0;
	struct St { std::string State = "affiche"; int Clues = 0; bool ChiefOut = false; };
	std::map<std::string, St> S;
	int BlackCoins = 0;
	Bounties() { for (const auto& b : BountyList()) S[b.Id] = St{}; }
	static const Bounty* Find(const std::string& id);
	std::string ForFaction(const std::string& faction) const;
	bool Accept(const std::string& id);
	/** Embuscade repoussée : indice ; renvoie le message (indice n/2 ou repaire révélé). */
	std::string AmbushCleared(const std::string& faction, Vec2 hero);
	/** Repaire à portée : renvoie l'identifiant de la prime dont le chef doit apparaître. */
	std::string LairNear(Vec2 hero);
	/** Repaire au fond d'une mine (Q-CRIM-03, choix 79) : le chef n'apparaît pas en surface mais dans la salle d'alpha. */
	static bool LairInMine(const std::string& id) { return id == "Q-CRIM-03"; }
	/** Vrai (une seule fois) si la prime est en phase « repaire » et son chef pas encore sorti. */
	bool ChiefDue(const std::string& id);
	/** Le chef a disparu sans être vaincu (le héros a quitté la mine) : il pourra réapparaître. */
	void ChiefLeft(const std::string& id);
	void ChiefDown(const std::string& id);
	/** Prime réclamée au tableau : or, relique, Écu Noir. Vrai si payée. */
	bool Claim(const std::string& id, int& gold, std::string& relic);
	Json ToJson() const;
	void FromJson(const Json& j);
};

std::string DirectionWord(Vec2 d);   // est, sud-est, sud… (TravelHazardManager.dir_word ; z vers le sud)

} // namespace velorne
