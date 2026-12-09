// Test de stress de l'Arsenal : entrées aléatoires, JSON abîmé, sauvegardes anciennes. Vérifie des invariants, pas des valeurs.
#include "../Velorne/Source/Velorne/Core/VelorneArsenal.h"
#include "../Velorne/Source/Velorne/Core/VelorneHero.h"
#include <cmath>
#include <cstdio>
#include <random>
#include <string>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s (l.%d)\n", m, __LINE__); } } while (0)

int main() {
	Arsenal Base; std::string Err;
	CHECK(Base.Load("../Velorne/Content/Data/fiches/arsenal.json", &Err), "chargement");
	const char* Ids[] = {"katana", "epee", "epee_lourde", "dagues", "lance", "faux", "bouclier", "arc", "inconnu", ""};
	const char* Res[] = {"parade", "parade_normale", "deviation", "bloque", "touche", "esquive", "rien", ""};
	std::mt19937 Rng(12345);
	auto U = [&](int n) { return static_cast<int>(Rng() % static_cast<unsigned>(n)); };
	long Steps = 0;
	for (int Run = 0; Run < 400; ++Run) {
		Arsenal Ar = Base; HeroState H; CombatWorld W; FixedRandom R{0.5}; W.Rng = &R; W.Caster.BaseAtk = 30;
		H.ApplyProgression(true); ArsContext C; C.Pos = Vec2{0, 0};
		for (int t = 0; t < 4; ++t) { CombatTarget T; T.Pos = Vec2{0.5 + U(40) * 0.1, (U(9) - 4) * 0.3}; T.Hp = T.MaxHp = 1e5; T.RadiusM = 0.4; T.Harmless = U(3) == 0; T.Winding = U(2) == 0; W.AddTarget(T); }
		Progression P; P.Level = 1 + U(199);
		Ar.Equip(Ids[U(10)]);
		for (int i = 0; i < 1500; ++i) {
			switch (U(16)) {
			case 0: case 1: case 2: Ar.Light(H, C); break;
			case 3: Ar.HeavyDown(C); break;
			case 4: Ar.HeavyUp(H, C); break;
			case 5: Ar.Special(H, C); break;
			case 6: Ar.ToggleGrip(); break;
			case 7: Ar.ToggleDraw(); break;
			case 8: if (Ar.CanDodge()) Ar.OnDodge(); break;
			case 9: Ar.OnDefense(Res[U(8)]); break;
			case 10: Ar.Equip(Ids[U(10)]); break;
			case 11: { const ArsFamily* F = Ar.Family(); if (F && !F->Nodes.empty()) Ar.BuyNode(Ar.Current, F->Nodes[U(static_cast<int>(F->Nodes.size()))].Id, P); break; }
			case 12: { const ArsFamily* F = Ar.Family(); if (F && !F->Techniques.empty()) Ar.EquipTechnique(F->Techniques[U(static_cast<int>(F->Techniques.size()))].Id); break; }
			case 13: C.Aim = (U(628)) / 100.0; C.Airborne = U(4) == 0; C.Sprinting = U(3) == 0; C.Pos = Vec2{U(5) * 0.2, U(5) * 0.2}; break;
			case 14: if (U(20) == 0) { Json J = Ar.Save(); Arsenal B2 = Base; B2.LoadSave(J); Ar.LoadSave(B2.Save()); } break;
			default: break;
			}
			double Dt = (U(5) == 0) ? 0.0 : (U(10) == 0 ? 0.5 : 1.0 / 60.0);
			Ar.Step(Dt, W, H, C); W.Step(Dt); ++Steps;
			auto Ev = Ar.TakeEvents(); (void)Ev;
			bool Fin = std::isfinite(H.Stamina.Value) && std::isfinite(Ar.Momentum) && std::isfinite(H.Stability) ;
			if (!Fin) { CHECK(false, "valeur non finie"); break; }
			if (H.Stamina.Value < -1e-9 || H.Stamina.Value > H.Stamina.Max + 1e-9) { CHECK(false, "endurance hors bornes"); break; }
			if (Ar.Momentum < -1e-9 || Ar.Momentum > 1.0 + 1e-9) { CHECK(false, "élan hors bornes"); break; }
			if (Ar.Alternations < 0) { CHECK(false, "alternances négatives"); break; }
			(void)Ar.HudLine(); (void)Ar.PerfectWindow(); (void)Ar.NormalWindow(); (void)Ar.GuardMult(); (void)Ar.MoveMult();
		}
		++ok;
	}
	std::printf("(%ld pas simulés)\n", Steps);

	// JSON abîmé : ne doit jamais planter
	const char* Bad[] = {"", "{}", "[]", "null", "{\"familles\":[]}", "{\"familles\":{}}", "{\"familles\":[{}]}", "{\"familles\":[{\"id\":\"x\"}]}", "{\"familles\": 3}", "{\"familles\":[{\"id\":null,\"attaques\":[null,3,{}]}]}", "garbage{{"};
	for (const char* S : Bad) { Json J; Arsenal A; Json::Parse(S, J); std::string E; A.LoadJson(J, &E); A.Equip("katana"); HeroState H; CombatWorld W; ArsContext C; A.Light(H, C); A.Step(0.1, W, H, C); ++ok; }
	// sauvegardes anciennes ou fausses
	{ Arsenal A = Base; A.LoadSave(Json()); A.LoadSave(Json::MakeObject()); Json J = Json::MakeObject(); J.Set("maitrise", Json(5)); J.Set("current", Json(7)); A.LoadSave(J); CHECK(A.Rank("katana") >= 1, "sauvegarde vide : rang valide"); }
	// aller-retour
	{ Arsenal A = Base; A.Mastery["katana"].Xp = 1000; A.Mastery["katana"].Nodes.insert("inexistant"); A.SkillPointsSpent = 3; A.TwoHanded = false; A.ShieldCategory = "tour";
	  Json J = A.Save(); std::string Txt = J.Dump(); Json J2; CHECK(Json::Parse(Txt, J2), "sauvegarde : JSON valide");
	  Arsenal B = Base; B.LoadSave(J2); CHECK(B.Rank("katana") == 3, "aller-retour : rang conservé (1000 XP = rang 3)"); CHECK(!B.TwoHanded, "aller-retour : prise"); CHECK(B.SkillPointsSpent == 0, "aller-retour : points recalculés sur les nœuds valides seulement"); CHECK(B.ShieldCategory == "tour", "aller-retour : bouclier"); }
	std::printf("stress arsenal : %d ok, %d échec\n", ok, ko);
	return ko ? 1 : 0;
}
