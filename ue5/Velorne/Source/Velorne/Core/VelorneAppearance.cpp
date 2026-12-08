#include "VelorneAppearance.h"
#include <algorithm>

namespace velorne {

const std::vector<std::string>& FaceTraits() {
	static const std::vector<std::string> V = {"nez_largeur", "nez_longueur", "nez_bosse", "nez_pointe", "menton_largeur", "menton_avance", "machoire",
		"sourcils_hauteur", "sourcils_angle", "tete_ronde", "tete_age", "bouche_largeur", "levres_volume", "joues_os"};
	return V;
}

static std::vector<std::pair<std::string, double>> Trois(double v, const char* lo, const char* mi, const char* hi) {
	if (v < 0.5) return {{lo, 1.0 - v / 0.5}, {mi, v / 0.5}, {hi, 0.0}};
	return {{lo, 0.0}, {mi, 1.0 - (v - 0.5) / 0.5}, {hi, (v - 0.5) / 0.5}};
}

std::map<std::string, double> MorphWeights(const AppearanceSettings& s) {
	std::map<std::string, double> w;
	const std::pair<std::string, double> gs[] = {{"female", 1.0 - s.Genre}, {"male", s.Genre}};
	const double a = std::clamp((s.Age - 0.5) / 0.5, 0.0, 1.0);
	const std::pair<std::string, double> ags[] = {{"young", 1.0 - a}, {"old", a}};
	const auto ms = Trois(s.Muscle, "minmuscle", "averagemuscle", "maxmuscle");
	const auto ws = Trois(s.Poids, "minweight", "averageweight", "maxweight");
	const double h = 0.25 + (0.75 - 0.25) * s.Taille;   // plage de taille limitée à des adultes plausibles
	const double tot = std::max(0.001, s.Africain + s.Asiatique + s.Europeen);
	const std::pair<std::string, double> eth[] = {{"african", s.Africain}, {"asian", s.Asiatique}, {"caucasian", s.Europeen}};
	for (const auto& g : gs)
		for (const auto& ag : ags) {
			for (const auto& m : ms)
				for (const auto& p : ws) w["macro_" + g.first + "_" + ag.first + "_" + m.first + "_" + p.first] = g.second * ag.second * m.second * p.second;
			w["taille_" + g.first + "_" + ag.first + "_minheight"] = g.second * ag.second * std::max(0.0, (0.5 - h) / 0.5);
			w["taille_" + g.first + "_" + ag.first + "_maxheight"] = g.second * ag.second * std::max(0.0, (h - 0.5) / 0.5);
			for (const auto& e : eth) w["origine_" + e.first + "_" + g.first + "_" + ag.first] = g.second * ag.second * (e.second / tot);
		}
	for (const std::string& k : FaceTraits()) {
		auto it = s.Visage.find(k); const double v = it == s.Visage.end() ? 0.0 : it->second;
		w[k + "_moins"] = std::max(0.0, -v); w[k + "_plus"] = std::max(0.0, v);
	}
	return w;
}

} // namespace velorne
