// Quête d'introduction de Brumeval : Théobald → Orvael (rituel) → Kaelen (3 mannequins à l'épée) → récompense ; sauvegarde.
#include "../Velorne/Source/Velorne/Core/VelorneIntro.h"
#include <cstdio>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s\n", m); } } while (0)
int main() {
	IntroQuest Q; CHECK(Q.Objective() == "Parler à l'Ancien Théobald", "objectif de départ");
	Q.Accept(); CHECK(Q.Step == 1, "Théobald : quête acceptée"); Q.NearCircle(); CHECK(Q.Step == 2, "arrivée au Cercle des Arcanes");
	Q.RitualDone(); CHECK(Q.Step == 3 && !Q.HasStyle(), "rituel : magie éveillée");
	Q.StartTrial(); CHECK(Q.Step == 4 && Q.TrialActive && Q.TrialLeft == 3, "initiation commencée");
	CHECK(!Q.DummyDestroyed(false) && Q.TrialLeft == 3, "un mannequin détruit sans l'épée ne compte pas");
	Q.DummyDestroyed(true); CHECK(Q.Objective() == "Détruire 3 mannequins avec le style Épée (1/3)", "compteur");
	CHECK(!Q.FinishTrial(), "pas de fin avant 3 mannequins"); Q.DummyDestroyed(true); Q.DummyDestroyed(true);
	CHECK(Q.Step == 5, "retourner voir Kaelen"); CHECK(Q.FinishTrial() && Q.HasStyle() && Q.Objective() == "Quête terminée", "quête terminée, style Épée appris");
	IntroQuest P; P.FromJson(Q.ToJson()); CHECK(P.HasStyle() && P.Accepted, "sauvegarde");
	IntroQuest A; A.Accept(); A.RitualDone(); A.StartTrial(); A.AbandonTrial(); CHECK(A.Step == 3 && !A.TrialActive, "abandon de l'initiation");
	std::printf("intro : %d ok, %d échec\n", ok, ko); return ko ? 1 : 0; }
