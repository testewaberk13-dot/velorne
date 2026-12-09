// Quêtes de région du marais : offre, étapes collect / visit / flag / talk, récompense, sauvegarde ; marais : île, pontons, planche.
#include "../Velorne/Source/Velorne/Core/VelorneRegionQuests.h"
#include <cstdio>
#include <set>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s\n", m); } } while (0)
int main() {
	RegionQuests Q; std::vector<std::string> m;
	CHECK(RegionQuestList().size() == 4 && Q.GiverQuests("Brin l'alchimiste").size() == 2, "4 quêtes, Brin en donne 2");
	auto t = Q.TalkTo("Mère Odile, guérisseuse"); CHECK(t.Any && t.Offer == "m_remedes", "Mère Odile propose les remèdes");
	Q.Accept("m_remedes"); t = Q.TalkTo("Mère Odile, guérisseuse"); CHECK(t.Offer.empty() && t.Done.empty() && !t.Text.empty(), "rappel de l'étape");
	for (int i = 0; i < 3; ++i) Q.Collect("racine_vase", m);
	t = Q.TalkTo("Mère Odile, guérisseuse"); CHECK(t.Done == "m_remedes" && t.Gold == 150, "racines rapportées : récompense");
	CHECK(!Q.TalkTo("Mère Odile, guérisseuse").Any, "plus rien à dire");
	Q.Accept("m_follets"); Q.Visit("wisp", m); Q.Visit("wisp", m); CHECK(Q.Current("m_follets") && Q.Current("m_follets")->Type == "talk", "deux feux-follets observés");
	Q.Accept("m_grisebrume"); std::set<std::string> flags; Q.CheckFlags([&](const std::string& f) { return flags.count(f) > 0; }, m);
	CHECK(Q.Current("m_grisebrume")->Type == "flag", "alpha pas encore vaincu"); flags.insert("alpha_mere_grisebrume");
	Q.CheckFlags([&](const std::string& f) { return flags.count(f) > 0; }, m); CHECK(Q.Current("m_grisebrume")->Type == "talk", "alpha vaincu : retour à Gobo");
	Json j = Q.ToJson(); RegionQuests P; P.FromJson(j); CHECK(P.State.size() == Q.State.size() && P.State["m_remedes"].Done && P.Current("m_follets")->Type == "talk", "sauvegarde");
	std::printf("quêtes de région : %d ok, %d échec\n", ok, ko); return ko ? 1 : 0; }
