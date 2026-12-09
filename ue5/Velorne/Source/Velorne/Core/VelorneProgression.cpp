#include "VelorneProgression.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace velorne {

namespace {
std::string Pct(double V) { char B[32]; std::snprintf(B, sizeof B, "%.2f %%", V * 100.0); return B; }
std::string Num(double V) { char B[32]; std::snprintf(B, sizeof B, "%.0f", V); return B; }
}

long long Progression::XpToNext(int L)
{
	if (L < 1 || L >= MaxLevel) return 0;
	return std::llround(100.0 * std::pow(static_cast<double>(L), 1.25));
}

int Progression::AddXp(long long Xp)
{
	if (Xp <= 0) return 0;
	TotalXp += Xp;
	if (Level >= MaxLevel) { XpInLevel = 0; return 0; }
	XpInLevel += Xp;
	int Gained = 0;
	while (Level < MaxLevel && XpInLevel >= XpToNext(Level)) { XpInLevel -= XpToNext(Level); ++Level; ++AttrPoints; ++Gained; }
	if (Level >= MaxLevel) XpInLevel = 0;
	return Gained;
}

bool Progression::Invest(Attr A)
{
	int& P = Invested[static_cast<size_t>(A)];
	if (AttrPoints <= 0 || P >= MaxInvest) return false;
	++P; --AttrPoints;
	return true;
}

void Progression::ResetAttributes() { for (int& P : Invested) { AttrPoints += P; P = 0; } }

double Progression::Effective(int P)
{
	P = std::clamp(P, 0, MaxInvest);
	const double T1 = std::min(P, 50), T2 = std::clamp(P - 50, 0, 50), T3 = std::clamp(P - 100, 0, 50), T4 = std::max(P - 150, 0);
	return T1 + T2 * 0.65 + T3 * 0.40 + T4 * 0.20;
}

double Progression::DodgeCostReduction() const { return std::min(0.20, B(Attr::Agilite) * 0.0015); }
double Progression::ParryBonus() const { return std::min(0.05, B(Attr::Agilite) * 0.0003); }

double Progression::ForceAffinity(const std::string& S)
{
	if (S == "epee") return 0.85;
	if (S == "lance") return 0.75;
	if (S == "katana" || S == "faux") return 0.70;
	if (S == "arc") return 0.55;
	if (S == "dagues") return 0.45;
	if (S == "epee_lourde") return 1.00;   // dossiers d'armes (09/12) : Force principale — valeur proposée (CHOIX 177)
	if (S == "bouclier") return 0.50;      // dossiers d'armes : « Force et Vitalité » — valeur proposée (CHOIX 177)
	return 0.0;
}

const char* Progression::Name(Attr A)
{
	static const char* N[5] = {"Force", "Magie", "Intelligence", "Vitalité", "Agilité"};
	return N[static_cast<size_t>(A)];
}

std::string Progression::Preview(Attr A) const
{
	Progression After = *this; After.AttrPoints = std::max(1, After.AttrPoints);
	if (!After.Invest(A)) return std::string(Name(A)) + " : maximum atteint (199 points investis).";
	char Eff[96]; std::snprintf(Eff, sizeof Eff, " (valeur effective %.2f → %.2f)", B(A), After.B(A));
	std::string S = std::string(Name(A)) + " : " + std::to_string(Value(A)) + " → " + std::to_string(After.Value(A)) + Eff;
	switch (A)
	{
	case Attr::Force: S += "\nDégâts physiques : +" + Pct(PhysBonus()) + " → +" + Pct(After.PhysBonus()) + " (selon l'affinité de l'arme)"; break;
	case Attr::Magie: S += "\nPuissance magique : +" + Pct(MagBonus()) + " → +" + Pct(After.MagBonus()); break;
	case Attr::Intelligence: S += "\nMana max : " + Num(MaxMana()) + " → " + Num(After.MaxMana()) + "\nÉnergie de lévitation : " + Num(MaxLevitation()) + " → " + Num(After.MaxLevitation()); break;
	case Attr::Vitalite: S += "\nPV max : " + Num(MaxHp()) + " → " + Num(After.MaxHp()) + "\nEndurance max : " + Num(MaxStamina()) + " → " + Num(After.MaxStamina()); break;
	case Attr::Agilite: S += "\nVitesse : +" + Pct(SpeedBonus()) + " → +" + Pct(After.SpeedBonus()) + "\nCoût d'esquive : −" + Pct(DodgeCostReduction()) + " → −" + Pct(After.DodgeCostReduction()) +
		"\nFenêtre de parade : +" + Pct(ParryBonus()) + " → +" + Pct(After.ParryBonus()); break;
	}
	const int Pi = Invested[static_cast<size_t>(A)] + 1;
	S += "\nTranche de rendement : " + std::string(Pi <= 50 ? "100 %" : Pi <= 100 ? "65 %" : Pi <= 150 ? "40 %" : "20 %");
	return S;
}

Json Progression::ToJson() const
{
	Json J = Json::MakeObject(), I = Json::MakeArray();
	for (int P : Invested) I.Push(P);
	J.Set("version", Version); J.Set("niveau", Level); J.Set("xp_niveau", static_cast<double>(XpInLevel)); J.Set("xp_totale", static_cast<double>(TotalXp));
	J.Set("points_attribut", AttrPoints); J.Set("points_competence", SkillPoints); J.Set("investis", I);
	return J;
}

void Progression::FromJson(const Json& J)
{
	*this = Progression();
	Level = std::clamp(static_cast<int>(J.Get("niveau").ToInt()), 1, MaxLevel);
	XpInLevel = std::max<long long>(0, static_cast<long long>(J.Get("xp_niveau").ToFloat()));
	TotalXp = std::max<long long>(0, static_cast<long long>(J.Get("xp_totale").ToFloat()));
	SkillPoints = std::max(0, static_cast<int>(J.Get("points_competence").ToInt()));
	int Spent = 0, K = 0;
	for (const Json& P : J.Get("investis").Items()) { if (K < 5) { Invested[static_cast<size_t>(K)] = std::clamp(static_cast<int>(P.ToInt()), 0, MaxInvest); Spent += Invested[static_cast<size_t>(K)]; } ++K; }
	// intégrité : jamais plus de points que de niveaux gagnés
	const int Earned = Level - 1;
	if (Spent > Earned) { for (int& P : Invested) P = 0; Spent = 0; }
	AttrPoints = Earned - Spent;
	if (Level >= MaxLevel) XpInLevel = 0;
	else XpInLevel = std::min(XpInLevel, XpToNext(Level) - 1);
}

Progression Progression::FromLegacyXp(long long OldXp)
{
	Progression P;
	OldXp = std::max<long long>(0, OldXp);
	P.Level = static_cast<int>(std::min<long long>(MaxLevel, 1 + OldXp / 100));
	P.AttrPoints = P.Level - 1;
	P.TotalXp = OldXp;
	if (P.Level < MaxLevel) P.XpInLevel = std::llround(static_cast<double>(OldXp % 100) / 100.0 * static_cast<double>(XpToNext(P.Level)));
	return P;
}

} // namespace velorne
