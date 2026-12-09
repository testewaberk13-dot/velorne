// Tests d'acceptation du dossier « Système de magie et Pierres de Nyx » V1.1 (section 9) + chances affichées = chances tirées.
#include "../Velorne/Source/Velorne/Core/VelorneNyx.h"
#include <cmath>
#include <cstdio>
#include <map>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s (l.%d)\n", m, __LINE__); } } while (0)
struct SeqRandom final : IRandom { double V; explicit SeqRandom(double v) : V(v) {} double Next01() override { return V; } };
struct Lcg final : IRandom { unsigned long long S = 88172645463325252ull; double Next01() override { S ^= S << 13; S ^= S >> 7; S ^= S << 17; return (S >> 11) * (1.0 / 9007199254740992.0); } };

static NyxSystem Make() {
	NyxSystem N; Json J; std::string E;
	if (!Json::ParseFile("../Velorne/Content/Data/fiches/magie_nyx.json", J, &E) || !N.LoadJson(J, &E)) std::printf("chargement : %s\n", E.c_str());
	Json F; Json::ParseFile("../Velorne/Content/Data/fiches/familles.json", F);
	for (const Json& R : F.Items()) N.FamilyTier[R.Get("id").Str()] = static_cast<int>(R.Get("tier").ToInt());
	return N;
}

int main() {
	NyxSystem Base = Make();
	CHECK(Base.FamilyTier.size() == 39, "39 familles du catalogue");
	CHECK(Base.Costs["epique"] == 10 && Base.Costs["legendaire"] == 50, "coûts 10 et 50 Pierres");
	SeqRandom R0(0.0);
	{ NyxSystem N = Base; N.Stones = 10; NyxDraw D; CHECK(N.Draw("epique", "", 0, R0, D), "première magie : tirage");
	  CHECK(D.Behavior == "attribution" && D.Tier == 4 && N.Stones == 0 && !N.HasPending, "première acquisition : attribution directe, Épique garanti, 10 Pierres"); }
	{ NyxSystem N = Base; N.Stones = 10; NyxDraw D; N.Draw("epique", "dragon", 5, R0, D);
	  CHECK(D.Behavior == "confirmation" && N.HasPending, "résultat inférieur : confirmation");
	  N.Refuse(); CHECK(!N.HasPending && N.Stones == 0, "refus d'un résultat inférieur : magie conservée, Pierres consommées"); }
	{ NyxSystem N = Base; N.Stones = 10; NyxDraw D; N.Draw("epique", "dragon", 5, R0, D); NyxDraw A;
	  CHECK(N.Accept(A) && A.Family == D.Family, "acceptation d'un résultat inférieur : remplacement"); }
	{ NyxSystem N = Base; N.Stones = 10; NyxDraw D; N.Draw("epique", "ames", 4, R0, D);
	  CHECK(D.Behavior == "confirmation" && D.Family != "ames", "même rareté : confirmation, magie actuelle exclue");
	  NyxDraw A; CHECK(N.Accept(A), "acceptation même rareté : remplacement"); }
	{ NyxSystem N = Base; N.Stones = 10; NyxDraw D; N.Draw("epique", "ames", 4, R0, D); N.Refuse(); CHECK(N.Stones == 0 && !N.HasPending, "refus même rareté : magie conservée"); }
	{ NyxSystem N = Base; N.Stones = 50; NyxDraw D; N.Draw("legendaire", "ames", 4, R0, D);
	  CHECK(D.Behavior == "automatique" && D.Tier == 5 && !N.HasPending && N.Stones == 0, "résultat supérieur : remplacement automatique, Légendaire garanti à 50"); }
	{ NyxSystem N = Base; N.Stones = 9; NyxDraw D; std::string W;
	  CHECK(!N.Draw("epique", "feu", 1, R0, D, &W) && N.Stones == 9, "pas assez de Pierres : aucun prélèvement"); }
	{ NyxSystem N = Base; N.Stones = 20; NyxDraw D; N.Draw("epique", "dragon", 5, R0, D); std::string W;
	  CHECK(!N.Draw("epique", "dragon", 5, R0, D, &W) && N.Stones == 10, "résultat en attente : pas de second tirage ni de double prélèvement"); }
	// magie actuelle jamais tirée, sur tout l'intervalle
	{ bool Ever = false; for (int i = 0; i < 200; ++i) { NyxSystem N = Base; N.Stones = 10; SeqRandom R(i / 200.0); NyxDraw D; N.Draw("epique", "kitsune", 4, R, D); if (D.Family == "kitsune") Ever = true; }
	  CHECK(!Ever, "magie actuelle exclue des résultats"); }
	// chances affichées = chances tirées (pondération)
	{ NyxSystem N = Base; N.Availability["dragon"] = "exceptionnelle"; N.Availability["temps"] = "rare";
	  auto C = N.Candidates("legendaire", ""); double Sum = 0; std::map<std::string, double> Shown; for (auto& X : C) { Sum += X.Chance; Shown[X.Family] = X.Chance; CHECK(X.Chance > 0, "aucune magie admissible à chance nulle"); }
	  CHECK(std::fabs(Sum - 100.0) < 1e-9 && C.size() == 6, "6 légendaires, total 100 %");
	  CHECK(std::fabs(Shown["dragon"] - 100.0 * 1 / 45) < 1e-9, "poids 1 sur 45 : 2,22 %");
	  Lcg R; std::map<std::string, int> Got; const int Nb = 200000;
	  for (int i = 0; i < Nb; ++i) { NyxSystem M = N; M.Stones = 50; NyxDraw D; M.Draw("legendaire", "", 0, R, D); Got[D.Family]++; }
	  double Worst = 0; for (auto& KV : Shown) Worst = std::max(Worst, std::fabs(Got[KV.first] * 100.0 / Nb - KV.second));
	  CHECK(Worst < 0.5, "fréquences observées = chances affichées (écart < 0,5 point)");
	  std::printf("(écart max fréquence/affichage : %.3f point sur %d tirages)\n", Worst, Nb); }
	// sauvegarde : résultat en attente conservé (aucune perte avant décision), une seule magie
	{ NyxSystem N = Base; N.Stones = 30; NyxDraw D; N.Draw("epique", "dragon", 5, R0, D);
	  Json S; Json::Parse(N.Save().Dump(), S); NyxSystem M = Base; M.LoadSave(S);
	  CHECK(M.Stones == 20 && M.HasPending && M.Pending.Family == D.Family && M.Pending.Previous == "dragon", "sauvegarde et rechargement : solde et résultat en attente restaurés");
	  M.LoadSave(Json()); CHECK(M.Stones == 0 && !M.HasPending, "ancienne sauvegarde sans Pierres : 0, rien en attente"); }
	{ NyxSystem N = Base; N.Availability["feu"] = "inconnue"; auto C = N.Candidates("epique", ""); CHECK(C.size() == 16, "16 magies Épiques admissibles"); }
	std::printf("nyx : %d ok, %d échec\n", ok, ko);
	return ko ? 1 : 0;
}
