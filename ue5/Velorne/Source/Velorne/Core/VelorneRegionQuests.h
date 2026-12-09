// Quêtes de région (RegionQuests de Godot, P6 / P11-M), indépendantes d'Unreal : petites quêtes à étapes données par les
// PNJ des régions. Textes et récompenses : PROPOSITION (CHOIX_A_VALIDER.md). Étapes : collect (objet à ramasser),
// visit (lieu, avec condition), flag (drapeau posé par un autre système), talk (retour au PNJ).
#pragma once
#include <functional>
#include <map>
#include <string>
#include <vector>
#include "VelorneJson.h"

namespace velorne {

struct RqStep { std::string Type, Item, What, Flag, Hint; int N = 1; };
struct RqDef { std::string Id, Region, Giver, Title, Intro, Done; std::vector<RqStep> Steps; int Gold = 0, Xp = 0; };
const std::vector<RqDef>& RegionQuestList();

class RegionQuests {
public:
	struct St { int Step = 0, N = 0; bool Done = false; };
	std::map<std::string, St> State;
	/** Résultat d'une conversation : texte, et ce qu'il faut proposer. */
	struct Talk { bool Any = false; std::string Text, Offer, Done; int Gold = 0, Xp = 0; };
	/** Quêtes du PNJ (son nom commence par le donneur). */
	std::vector<const RqDef*> GiverQuests(const std::string& Npc) const;
	/** Parler au PNJ : propose la quête, rappelle l'étape, ou la termine (récompense dans Gold/Xp, quête marquée faite). */
	Talk TalkTo(const std::string& Npc);
	void Accept(const std::string& Id) { State[Id] = St{}; }
	/** Ramassage d'un objet : vrai si une étape a avancé. Messages ajoutés. */
	bool Collect(const std::string& Item, std::vector<std::string>& Messages);
	/** Lieu observé (« wisp ») : vrai si une étape a avancé. */
	bool Visit(const std::string& What, std::vector<std::string>& Messages);
	/** Drapeaux posés ailleurs : Has(flag). Fait avancer les étapes « flag ». */
	void CheckFlags(const std::function<bool(const std::string&)>& Has, std::vector<std::string>& Messages);
	bool Active(const std::string& Id) const { auto It = State.find(Id); return It != State.end() && !It->second.Done; }
	const RqStep* Current(const std::string& Id) const;
	Json ToJson() const;
	void FromJson(const Json& J);
private:
	void Advance(const std::string& Id, std::vector<std::string>& Messages);
};

} // namespace velorne
