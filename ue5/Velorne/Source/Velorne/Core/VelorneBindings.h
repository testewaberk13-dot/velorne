// Commandes : table des actions avec touches par défaut (clavier / manette) et modifications du joueur, indépendantes d'Unreal.
// Les touches par défaut reprennent celles de VelorneCharacter::BuildInput (Phase 1 validée) ; les actions de la ligne « Consommables »,
// « Compagnon » et la capacité de race sont NOUVELLES (touches proposées : voir CHOIX_A_VALIDER.md). Les noms sont ceux des FKey d'Unreal.
#pragma once
#include <map>
#include <string>
#include <vector>
#include "VelorneJson.h"

namespace velorne {

struct BindEntry {
	std::string Id, Label, Group;
	std::vector<std::string> Kb, Pad;   // touches par défaut
	int Context;                        // 0 partout, 1 au sol, 2 en vol : deux actions de contextes 1 et 2 peuvent partager une touche
	bool Polled;                        // lue directement par l'interface (écrans), sans action Enhanced Input
};

struct Bindings {
	static const std::vector<BindEntry>& Defaults();
	static const BindEntry* Find(const std::string& Id);
	std::map<std::string, std::vector<std::string>> Over[2];   // [0] clavier, [1] manette : remplacements du joueur

	const std::vector<std::string>& Keys(const std::string& Id, int Dev) const;
	std::string Primary(const std::string& Id, int Dev) const { const auto& K = Keys(Id, Dev); return K.empty() ? std::string() : K.front(); }
	/** Remplace les touches de l'action pour ce périphérique par Key. Si une autre action (contexte compatible) l'utilisait, elle la perd
	    et reçoit l'ancienne touche principale de celle-ci si elle n'en a plus. Renvoie le libellé de l'action touchée, ou vide. */
	std::string Rebind(const std::string& Id, int Dev, const std::string& Key);
	void Reset(const std::string& Id, int Dev) { Over[Dev].erase(Id); }
	void ResetAll() { Over[0].clear(); Over[1].clear(); }
	bool IsDefault() const { return Over[0].empty() && Over[1].empty(); }
	Json ToJson() const;
	void FromJson(const Json& J);
};

}   // namespace velorne
