// Système de magie et Pierres de Nyx V1.1 (dossier du 09/12/2026), indépendant d'Unreal.
// Une seule magie par personnage ; remplacement : supérieure = automatique, égale ou inférieure = confirmation,
// aucune magie = attribution. Spin Épique 10 Pierres, Spin Légendaire 50 Pierres (décisions du créateur).
// Sélection pondérée par la disponibilité mondiale (proposition) ; la magie possédée est exclue ; les chances
// affichées sont exactement celles du tirage. Les taux du Magic Spin d'Orvael (5/25/35/25/10) ne sont pas touchés.
#pragma once
#include "VelorneJson.h"
#include "VelorneRandom.h"
#include <map>
#include <set>
#include <string>
#include <vector>

namespace velorne {

struct NyxCandidate { std::string Family; int Tier = 0; std::string Availability; double Weight = 0, Chance = 0; };

struct NyxDraw {
	std::string Kind;        // "epique" ou "legendaire"
	std::string Family;
	int Tier = 0, Cost = 0;
	std::string Behavior;    // "attribution", "automatique" ou "confirmation"
	std::string Previous;    // magie possédée au moment du tirage
	int PreviousTier = 0;
};

class NyxSystem {
public:
	std::map<std::string, int> Costs{{"epique", 10}, {"legendaire", 50}};
	std::map<std::string, int> Guaranteed{{"epique", 4}, {"legendaire", 5}};
	std::map<std::string, double> AvailabilityWeight{{"abondante", 10}, {"peu_commune", 7}, {"rare", 4}, {"tres_rare", 2}, {"exceptionnelle", 1}};
	std::string DefaultAvailability = "abondante";
	std::map<std::string, std::string> Availability;   // famille -> disponibilité (absente : par défaut)
	std::set<std::string> Excluded;                    // familles non admissibles
	std::map<std::string, int> FamilyTier;             // fourni par le catalogue des magies

	int Stones = 0;
	bool HasPending = false;
	NyxDraw Pending;
	std::vector<std::string> History;                  // « type:magie:décision », 30 derniers

	bool LoadJson(const Json& J, std::string* Error = nullptr);
	static std::string KindName(const std::string& Kind);
	static std::string Behavior(bool HasCurrent, int CurrentTier, int NewTier);
	/** Magies admissibles, poids et chances (%), triées par nom ; la magie possédée est exclue. */
	std::vector<NyxCandidate> Candidates(const std::string& Kind, const std::string& Current) const;
	/** Raison d'un refus avant paiement ("" : tirage possible). Aucun prélèvement dans ce cas. */
	std::string CanDraw(const std::string& Kind, const std::string& Current) const;
	/** Prélève le coût une seule fois et tire. Attribution et remplacement automatique : à appliquer tout de suite ;
	 *  confirmation : le résultat reste en attente (sauvegardé) jusqu'à Accept ou Refuse. */
	bool Draw(const std::string& Kind, const std::string& Current, int CurrentTier, IRandom& Rng, NyxDraw& Out, std::string* Why = nullptr);
	/** Accepter : renvoie le tirage à appliquer. Refuser : la magie actuelle reste, les Pierres ne sont pas remboursées. */
	bool Accept(NyxDraw& Out);
	void Refuse();
	Json Save() const;
	void LoadSave(const Json& J);
private:
	void Log(const NyxDraw& D, const std::string& Decision);
};

} // namespace velorne
