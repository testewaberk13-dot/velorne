// Réglages du corps du personnage (création de personnage) → poids des formes MakeHuman (morph targets).
// Équivalent de HumainReglable.poids_formes() (godot/scripts/vitrine/humain_reglable.gd).
#pragma once
#include <map>
#include <string>
#include <vector>

namespace velorne {

struct AppearanceSettings {
	double Genre = 1.0, Age = 0.55, Muscle = 0.6, Poids = 0.5, Taille = 0.55;   // 0..1 ; âge 0,5 = 25 ans, 1 = 90 ans
	double Africain = 0.0, Asiatique = 0.0, Europeen = 1.0;
	std::map<std::string, double> Visage;   // trait → -1..1
};

const std::vector<std::string>& FaceTraits();   // les 14 traits du visage réglables
std::map<std::string, double> MorphWeights(const AppearanceSettings& s);

} // namespace velorne
