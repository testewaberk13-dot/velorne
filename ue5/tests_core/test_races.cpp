// Races jouables : chargement de races.json, bonus convertis, capacités actives, sauvegarde.
#include "../Velorne/Source/Velorne/Core/VelorneRace.h"
#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s\n", m); } } while (0)
int main()
{
	std::ifstream F("../Velorne/Content/Data/fiches/races.json"); std::stringstream SS; SS << F.rdbuf();
	CHECK(LoadRaces(SS.str()) == 5, "5 races chargées");
	for (const char* Id : {"humain", "elfe", "orc", "lezard", "demi_demon"}) CHECK(FindRace(Id) != nullptr, Id);
	CHECK(!FindRace("slime") && FindRace(DefaultRaceId()), "le slime n'est pas jouable ; race par défaut présente");
	const RaceBonus O = BonusFor(*FindRace("orc"));
	CHECK(std::fabs(O.Hp - 24 * 600.0 / 90) < 1e-9 && O.Mp == -24 && O.PhysPct == 4 && O.DefPct == 2 && O.CritHeal == 0.02, "orc : +160 PV, −24 mana, +4 % dégâts, +2 % défense");
	const RaceBonus E = BonusFor(*FindRace("elfe")); CHECK(E.Hp < 0 && E.Mp == 40 && std::fabs(E.SpeedPct - 6 / 92.0 * 100) < 1e-9 && E.MagPct == 3, "elfe : fragile, mana +40, rapide");
	const RaceBonus H = BonusFor(*FindRace("humain")); CHECK(std::fabs(H.XpMul - 1.1) < 1e-9 && std::fabs(H.StaRegen - 1.1) < 1e-9, "humain : +10 % d'XP");
	const RaceBonus D = BonusFor(*FindRace("demi_demon")); CHECK(D.KillMana == 2 && std::fabs(D.DarkBonus - 0.1) < 1e-9 && FindRace("demi_demon")->Resist.at("lumiere") < 0, "demi-démon : mana par victoire, faible à la lumière");
	CHECK(BonusFor(*FindRace("lezard")).RegenHp > 0, "homme-lézard : régénération");
	// capacités
	RaceState S; S.Id = "demi_demon"; double Cost = 0;
	CHECK(S.Activate(Cost) && Cost == 15 && std::fabs(S.MagPct() - 0.35) < 1e-9 && std::fabs(S.AtkPct() - 0.15) < 1e-9, "Pacte infernal : −15 % PV, +35 % magie, +15 % dégâts");
	CHECK(!S.Activate(Cost), "déjà actif ou en recharge");
	S.Step(10.1); CHECK(!S.Active() && S.MagPct() == 0 && S.CdT > 49, "fin de l'effet, recharge de 60 s");
	S.Step(50); CHECK(S.Activate(Cost), "prête de nouveau après la recharge");
	RaceState L; L.Id = "lezard"; L.Activate(Cost); double Heal = 0; for (int i = 0; i < 60; ++i) Heal += L.Step(0.1);
	CHECK(std::fabs(Heal - 30) < 1e-6 && L.CuresPoison, "Mue : 30 % des PV en 5 s + purge du poison");
	RaceState Hm; Hm.Id = "humain"; Hm.Activate(Cost); CHECK(Hm.InfiniteStamina() && std::fabs(Hm.AtkPct() - 0.2) < 1e-9, "Détermination");
	RaceState El; El.Id = "elfe"; El.Activate(Cost); CHECK(El.DodgeFree() && std::fabs(El.SpeedPct() - 0.35) < 1e-9, "Pas sylvestre");
	RaceState Or; Or.Id = "orc"; Or.Activate(Cost); CHECK(Or.NoKnockback() && std::fabs(Or.AtkPct() - 0.3) < 1e-9, "Rage sanguinaire");
	RaceState Sv; Sv.Id = "orc"; Sv.Activate(Cost); Sv.Step(1); RaceState Ld; Ld.FromJson(Sv.ToJson()); CHECK(Ld.Id == "orc" && std::fabs(Ld.CdT - 59) < 1e-9 && !Ld.Active(), "sauvegarde : race et recharge");
	RaceState Bad; Json J = Json::MakeObject(); J.Set("race", "slime"); Bad.FromJson(J); CHECK(Bad.Id == "humain", "race inconnue : humain");
	std::printf("%d vérifications réussies, %d échecs\n", ok, ko); return ko == 0 ? 0 : 1;
}
