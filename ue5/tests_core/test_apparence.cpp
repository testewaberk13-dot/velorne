// Test d'équivalence des réglages du corps (poids des formes MakeHuman) contre HumainReglable (reference_apparence.json).
#include "../Velorne/Source/Velorne/Core/VelorneAppearance.h"
#include "../Velorne/Source/Velorne/Core/VelorneJson.h"
#include <cmath>
#include <cstdio>
using namespace velorne;

int main() {
	Json ref; std::string err;
	if (!Json::ParseFile("reference_apparence.json", ref, &err)) { std::printf("référence illisible : %s\n", err.c_str()); return 1; }
	int verifs = 0, echecs = 0;
	for (const Json& c : ref.Items()) {
		AppearanceSettings s; const Json& r = c.Get("r");
		s.Genre = r.Get("genre").ToFloat(); s.Age = r.Get("age").ToFloat(); s.Muscle = r.Get("muscle").ToFloat(); s.Poids = r.Get("poids").ToFloat();
		s.Taille = r.Get("taille").ToFloat(); s.Africain = r.Get("africain").ToFloat(); s.Asiatique = r.Get("asiatique").ToFloat(); s.Europeen = r.Get("europeen").ToFloat();
		for (const auto& kv : c.Get("visage").Members()) s.Visage[kv.first] = kv.second.ToFloat();
		const auto w = MorphWeights(s);
		const Json& p = c.Get("poids");
		++verifs; if (w.size() != p.Size()) { ++echecs; std::printf("ÉCHEC : %zu formes au lieu de %zu\n", w.size(), p.Size()); }
		for (const auto& kv : p.Members()) {
			++verifs; auto it = w.find(kv.first);
			if (it == w.end() || std::fabs(it->second - kv.second.ToFloat()) > 1e-9) { if (++echecs < 10) std::printf("ÉCHEC : %s\n", kv.first.c_str()); }
		}
	}
	std::printf("%d vérifications, %d échecs\n", verifs, echecs);
	return echecs ? 1 : 0;
}
