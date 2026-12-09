// Vie de Brumeval (P2BruLife de Godot, js3d/brumevalLife.js de jeu3d), indépendante d'Unreal : objets à examiner,
// 7 secrets, énigme de la bibliothèque d'Édran, statue de grenouille à l'aube, maison abandonnée des Vey, évolution
// (réparation, fête). Textes : Content/Data/monde/brumeval_vie.json (repris mot pour mot).
#pragma once
#include <map>
#include <set>
#include <string>
#include <vector>
#include "VelorneJson.h"

namespace velorne {

class BruLife {
public:
	Json Data;                                   // brumeval_vie.json
	std::map<std::string, double> Found;          // secrets découverts → jour de jeu
	std::set<std::string> Items, Flags, Story;
	int Repair = 0; double RepairAt = 0; bool Fete = false; bool Bookcase = false;
	static constexpr int BookOrder[3] = {1, 0, 2};
	static const std::vector<std::string>& Books();

	struct Say { std::vector<std::string> Lines; std::vector<std::string> Choices; std::string Discover, Then; bool Book = false; int BookStep = -1; };
	/** Objet examinable le plus proche (coordonnées locales du village, m) : identifiant et libellé, ou vide. */
	std::string Nearest(double Lx, double Lz, std::string* Label = nullptr) const;
	/** Action sur un objet : répliques à montrer, secret à découvrir à la fin, énigme de livres. Hour : heure de jeu. */
	Say Act(const std::string& Id, double Hour);
	/** Réponse à l'énigme de la bibliothèque : étape (0 à 2) et livre choisi. */
	Say Book(int Step, int Choice);
	/** Découverte d'un secret : message, ou vide si déjà connu. */
	std::string Discover(const std::string& Id, double Day);
	/** Évolution du village (réparation de la maison des Vey en un jour de jeu, fête après 4 secrets) : messages. */
	std::vector<std::string> CheckEvolution(double Now);
	/** Vrai si le point (m, repère du village) est dans l'emprise d'un bâtiment (+ marge). */
	bool InBuilding(double X, double Z, double Margin = 0.3) const;
	/** Heure de fermeture des portes (day.lock_from à day.lock_to : 22 h 30 à 6 h). */
	bool LockHour(double Hour) const;
	/** Porte factice ou verrouillée la nuit (sauf auberge, chapelle et le bâtiment où l'on se trouve) à moins de 1,3 m du point « out » : texte, sinon vide. */
	std::vector<std::string> ClosedDoor(double Lx, double Lz, double Hour, const std::string& InsideId = std::string()) const;
	/** Journal de Brumeval (bruJournal) : secrets par niveau (✔ trouvé, … indice, ??? inconnu), objets, maison abandonnée, village. */
	std::vector<std::string> Journal() const;
	Json ToJson() const;
	void FromJson(const Json& J);
private:
	std::vector<std::string> T(const std::string& K) const;
};

} // namespace velorne
