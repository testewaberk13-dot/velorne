// Progression V1.0 : courbe XP, niveaux, points d'attribut, rendements décroissants, statistiques dérivées, sauvegarde, migration.
#include "../Velorne/Source/Velorne/Core/VelorneProgression.h"
#include <cmath>
#include <cstdio>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s\n", m); } } while (0)
static bool Near(double a, double b, double e = 1e-6) { return std::fabs(a - b) < e; }

int main()
{
	// courbe validée : 100 × L^1,25 arrondi
	CHECK(Progression::XpToNext(1) == 100 && Progression::XpToNext(2) == 238 && Progression::XpToNext(3) == 395 && Progression::XpToNext(10) == 1778, "courbe : premiers niveaux");
	CHECK(Progression::XpToNext(100) == 31623 && Progression::XpToNext(199) == 74742 && Progression::XpToNext(200) == 0, "courbe : niveaux 100, 199, 200");
	{ Progression P; CHECK(P.Level == 1 && P.AttrPoints == 0 && P.Value(Attr::Force) == 10 && P.MaxHp() == 600 && P.MaxStamina() == 100 && P.MaxMana() == 100 && P.MaxLevitation() == 100, "niveau 1 : base 10, 600/100/100/100");
	  CHECK(P.AddXp(99) == 0 && P.Level == 1 && P.XpInLevel == 99, "99 XP : toujours niveau 1");
	  CHECK(P.AddXp(1) == 1 && P.Level == 2 && P.AttrPoints == 1 && P.XpInLevel == 0, "100 XP : niveau 2, un point");
	  CHECK(P.AddXp(238 + 395 + 50) == 2 && P.Level == 4 && P.AttrPoints == 3 && P.XpInLevel == 50, "plusieurs niveaux d'un coup, surplus conservé"); }
	{ Progression P; long long T = 0; for (int L = 1; L < 200; ++L) T += Progression::XpToNext(L);
	  P.AddXp(T + 999999); CHECK(P.Level == 200 && P.AttrPoints == 199 && P.XpInLevel == 0, "plafond 200 : 199 points, pas plus");
	  CHECK(P.AddXp(1000000) == 0 && P.Level == 200 && P.AttrPoints == 199, "au niveau 200, aucun niveau ni point supplémentaire"); }
	// rendements décroissants
	CHECK(Progression::Effective(0) == 0 && Progression::Effective(50) == 50 && Near(Progression::Effective(75), 66.25) && Near(Progression::Effective(100), 82.5), "B : 0, 50, 75, 100");
	CHECK(Near(Progression::Effective(125), 92.5) && Near(Progression::Effective(150), 102.5) && Near(Progression::Effective(175), 107.5) && Near(Progression::Effective(199), 112.3), "B : 125 à 199");
	CHECK(Near(Progression::Effective(51), 50.65) && Near(Progression::Effective(500), 112.3), "B : 51 et plafond");
	{ Progression P; P.AttrPoints = 199;
	  for (int i = 0; i < 199; ++i) P.Invest(Attr::Force);
	  CHECK(!P.Invest(Attr::Force) && P.AttrPoints == 0 && Near(P.PhysBonus(), 0.39305), "199 Force : +39,31 %, rien au-delà");
	  P.ResetAttributes(); CHECK(P.AttrPoints == 199 && P.Invested[0] == 0 && P.Level == 1, "réinitialisation : rend les points, n'en crée pas");
	  for (int i = 0; i < 199; ++i) P.Invest(Attr::Vitalite);
	  CHECK(Near(P.MaxHp(), 1498.4) && Near(P.MaxStamina(), 268.45), "Gardien : 1 498,4 PV, 268,45 endurance");
	  P.ResetAttributes(); for (int i = 0; i < 199; ++i) P.Invest(Attr::Intelligence);
	  CHECK(Near(P.MaxMana(), 268.45) && Near(P.MaxLevitation(), 212.3) && Near(P.MagBonus(), 0.0), "Arcanique : 268,45 mana, 212,3 lévitation, pas de puissance");
	  P.ResetAttributes(); for (int i = 0; i < 199; ++i) P.Invest(Attr::Agilite);
	  CHECK(Near(P.SpeedBonus(), 0.08984) && Near(P.DodgeCostReduction(), 0.16845) && Near(P.ParryBonus(), 0.03369), "Mobile : +8,98 % vitesse, esquive −16,8 %, parade +3,37 %"); }
	{ Progression P; P.AttrPoints = 199; for (int a = 0; a < 5; ++a) for (int i = 0; i < (a == 4 ? 39 : 40); ++i) P.Invest(static_cast<Attr>(a));
	  CHECK(Near(P.MaxHp(), 920) && Near(P.MaxStamina(), 160) && Near(P.MaxMana(), 160) && Near(P.MaxLevitation(), 140), "Polyvalent : 920 / 160 / 160 / 140 (tableau du document)"); }
	{ Progression P; P.AttrPoints = 99; for (int i = 0; i < 35; ++i) P.Invest(Attr::Force); for (int i = 0; i < 39; ++i) P.Invest(Attr::Vitalite); for (int i = 0; i < 25; ++i) P.Invest(Attr::Agilite);
	  CHECK(Near(P.PhysBonus(), 0.1225) && Near(P.MaxHp() - 600, 312) && Near(P.MaxStamina() - 100, 58.5) && Near(P.SpeedBonus(), 0.02), "exemple du niveau 100 (section 61)"); }
	{ Progression P; P.AttrPoints = 51; for (int i = 0; i < 50; ++i) P.Invest(Attr::Force);
	  const std::string S = P.Preview(Attr::Force); CHECK(S.find("50.00 → 50.65") != std::string::npos && S.find("17.50 % → +17.73 %") != std::string::npos && S.find("65 %") != std::string::npos, "aperçu : exemple de la section 49");
	  CHECK(P.Invested[0] == 50 && P.AttrPoints == 1, "l'aperçu ne dépense rien"); }
	CHECK(Near(Progression::ForceAffinity("epee"), 0.85) && Near(Progression::ForceAffinity("dagues"), 0.45) && Near(Progression::ForceAffinity("bouclier"), 0.50) && Near(Progression::ForceAffinity("epee_lourde"), 1.0), "affinités Force des styles (bouclier et épée lourde proposés)");
	{ Progression P; P.AddXp(5000); P.Invest(Attr::Magie); P.Invest(Attr::Agilite);
	  Progression Q; Q.FromJson(P.ToJson()); CHECK(Q.Level == P.Level && Q.XpInLevel == P.XpInLevel && Q.AttrPoints == P.AttrPoints && Q.Invested == P.Invested && Q.TotalXp == 5000, "sauvegarde et chargement");
	  Json J = P.ToJson(); Json I = Json::MakeArray(); for (int k = 0; k < 5; ++k) I.Push(50); J.Set("investis", I);
	  Progression R; R.FromJson(J); CHECK(R.AttrPoints == R.Level - 1 && R.Invested[0] == 0, "sauvegarde trafiquée : points remis à plat, jamais créés"); }
	{ Progression L = Progression::FromLegacyXp(1050); CHECK(L.Level == 11 && L.AttrPoints == 10 && L.XpInLevel == std::llround(0.5 * Progression::XpToNext(11)), "ancienne sauvegarde : niveau 11 gardé, 10 points, XP au prorata");
	  Progression Z = Progression::FromLegacyXp(0); CHECK(Z.Level == 1 && Z.AttrPoints == 0, "ancienne sauvegarde vide"); }
	std::printf("progression : %d ok, %d échec\n", ok, ko);
	return ko ? 1 : 0;
}
