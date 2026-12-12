// Tests d'automatisation Unreal : lancés par Outils/compiler_et_tester.bat (ou Outils > Session Frontend > Automation).
#include "Misc/AutomationTest.h"
#include "Engine/GameInstance.h"
#include "VelorneDataSubsystem.h"
#include "VelorneSpin.h"
#include "VelorneCombat.h"
#include "VelorneRandom.h"
#include "VelorneBoss.h"
#include "VelorneJsonFiles.h"
#include "VelorneLoadBudget.h"
#include "VelorneProgression.h"
#include "VelorneArsenal.h"
#include "VelorneAerial.h"
#include "VelorneNyx.h"
#include "VelorneTrajectory.h"
#include "VelorneAirEnemy.h"
#include "VelorneAirBoss.h"
#include "VelorneHero.h"
#include "Misc/Paths.h"

#if WITH_DEV_AUTOMATION_TESTS

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVelorneSpinCanonTest, "Velorne.Regles.MagicSpinCanon",
	EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::EngineFilter)
bool FVelorneSpinCanonTest::RunTest(const FString& Parameters)
{
	velorne::SpinRules Rules;
	TestTrue(TEXT("Taux canon 5/25/35/25/10, garantie au 5e, double 0,5 %"), Rules.IsCanon());
	velorne::XorShiftRandom Rng(7);
	int32 Count[6] = {0, 0, 0, 0, 0, 0};
	for (int32 i = 0; i < 200000; ++i) Count[Rules.RollTier(Rng)]++;
	const int32 Canon[6] = {0, 5, 25, 35, 25, 10};
	for (int32 k = 1; k <= 5; ++k)
		TestTrue(FString::Printf(TEXT("Rarete %d proche de %d %%"), k, Canon[k]), FMath::Abs(Count[k] / 2000.0 - Canon[k]) < 0.6);
	// garantie : 4 tirages sans Epique, le 5e est force
	velorne::FixedRandom Bas(0.0);
	int32 Since = 0; velorne::SpinResult R;
	for (int32 i = 0; i < 5; ++i) { R = Rules.Spin(Bas, Since); Since = R.Since; }
	TestTrue(TEXT("Garantie Epique au 5e tirage"), R.Forced && R.Tier >= 4);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVelorneCombatTest, "Velorne.Regles.Combat",
	EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::EngineFilter)
bool FVelorneCombatTest::RunTest(const FString& Parameters)
{
	velorne::FixedRandom Rng(0.5);   // hasard 1,0 ; pas de critique (0,5 > 0,05)
	velorne::CombatWorld W; W.Rng = &Rng;
	W.Caster.BaseAtk = 30; W.Caster.BaseMag = 40; W.Caster.Crit = 0.05; W.Caster.CritDmg = 1.6;
	velorne::CombatTarget T; T.Pos = velorne::Vec2{2, 0}; T.Hp = 100; T.MaxHp = 100; T.Resistances["feu"] = 0.25;
	const int32 I = W.AddTarget(T);
	TestEqual(TEXT("Coup physique : 30 x 1,0"), W.Strike(W.Targets[I], 1.0, false, "physique"), 30.0);
	TestEqual(TEXT("Sort de feu avec 25 % de resistance : 40 x 0,75"), W.Strike(W.Targets[I], 1.0, true, "feu"), 30.0);
	W.ApplyStatus(W.Targets[I], "burn");
	W.Step(0.25);
	TestTrue(TEXT("La brulure inflige des degats"), W.Targets[I].Hp < 40.0);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVelorneDataTest, "Velorne.Donnees.Chargement",
	EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::EngineFilter)
bool FVelorneDataTest::RunTest(const FString& Parameters)
{
	// Un sous-système de jeu doit appartenir à une instance de jeu (sinon Unreal plante) : on en crée une temporaire.
	UGameInstance* Instance = NewObject<UGameInstance>(GetTransientPackage());
	UVelorneDataSubsystem* Data = NewObject<UVelorneDataSubsystem>(Instance);
	const int32 Total = Data->LoadFromDirectory(UVelorneDataSubsystem::DefaultDirectory());
	TestEqual(TEXT("402 competences"), Data->CountRows(TEXT("competences")), 402);
	TestEqual(TEXT("39 familles de magie"), Data->CountRows(TEXT("familles")), 39);
	TestEqual(TEXT("125 ennemis"), Data->CountRows(TEXT("ennemis")), 125);
	TestEqual(TEXT("96 PNJ"), Data->CountRows(TEXT("pnj")), 96);
	TestEqual(TEXT("8 styles d'armes (epee lourde ajoutee)"), Data->CountRows(TEXT("styles")), 8);
	TestEqual(TEXT("101 patterns de creatures (hors boss)"), Data->CountRows(TEXT("patterns_creatures")), 101);
	TestEqual(TEXT("1090 lignes au total (981 fiches + 8 armes de depart + 101 patterns de creatures)"), Total, 1090);
	TestEqual(TEXT("arsenal.json n'est pas une table"), Data->CountRows(TEXT("arsenal")), 0);
	TestTrue(TEXT("Le loup brute existe"), Data->FindRow(TEXT("ennemis"), TEXT("wolf_brute")).IsValid());
	return true;
}

#endif

#if WITH_DEV_AUTOMATION_TESTS
#include "VelorneNarrative.h"
#include "VelorneSkills.h"
#include "VelorneWeapons.h"
#include "VelorneJsonFiles.h"
#include "Misc/Paths.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVelorneSagaTest, "Velorne.Saga.Chargement",
	EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::EngineFilter)
bool FVelorneSagaTest::RunTest(const FString& Parameters)
{
	velorne::NarrState S; velorne::NarrLogic L(&S); velorne::NarrQuests Q(&S, &L); velorne::NarrDialogues D(&S, &L);
	const FString Dir = FPaths::Combine(VelorneFiles::DataDir(), TEXT("narratif"));
	for (const FString& F : VelorneFiles::List(FPaths::Combine(Dir, TEXT("quetes")))) { velorne::Json J; if (VelorneFiles::Read(F, J)) Q.LoadJson(J, "narr"); }
	for (const FString& F : VelorneFiles::List(FPaths::Combine(Dir, TEXT("dialogues")))) { velorne::Json J; if (VelorneFiles::Read(F, J)) D.LoadJson(J); }
	TestEqual(TEXT("142 quetes jouees par le moteur narratif"), static_cast<int32>(Q.Defs.size()), 142);
	TestEqual(TEXT("130 dialogues"), static_cast<int32>(D.Defs.size()), 130);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVelorneArmesMagiesTest, "Velorne.Regles.ArmesEtMagies",
	EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::EngineFilter)
bool FVelorneArmesMagiesTest::RunTest(const FString& Parameters)
{
	const FString Dir = FPaths::Combine(VelorneFiles::DataDir(), TEXT("fiches"));
	velorne::Json Comp, Fam, Styles, Objets, Depart, Syn;
	TestTrue(TEXT("Fiches lisibles"), VelorneFiles::Read(FPaths::Combine(Dir, TEXT("competences.json")), Comp) && VelorneFiles::Read(FPaths::Combine(Dir, TEXT("familles.json")), Fam)
		&& VelorneFiles::Read(FPaths::Combine(Dir, TEXT("styles.json")), Styles) && VelorneFiles::Read(FPaths::Combine(Dir, TEXT("objets.json")), Objets)
		&& VelorneFiles::Read(FPaths::Combine(Dir, TEXT("armes_depart.json")), Depart) && VelorneFiles::Read(FPaths::Combine(Dir, TEXT("synergies.json")), Syn));
	velorne::SkillLibrary Lib; Lib.LoadJson(Comp, Fam);
	velorne::WeaponSystem W;
	TestTrue(TEXT("7 styles d'armes et leurs armes de depart"), W.LoadJson(Styles, Objets, Depart, Syn));
	TestEqual(TEXT("402 competences"), static_cast<int32>(Lib.Skills.size()), 402);
	// un sort de Feu (Boule, F1) lance dans un monde de combat touche la cible
	velorne::FixedRandom Rng(0.42); velorne::CombatWorld Cw; Cw.Rng = &Rng; Cw.Caster.BaseMag = 40;
	velorne::CombatTarget T; T.Pos = velorne::Vec2{3, 0}; T.Hp = 500; T.MaxHp = 500; T.RadiusM = 0.5; Cw.AddTarget(T);
	velorne::CastContext Ctx; Ctx.Target = 0; Ctx.HasTx = true; Ctx.Tx = velorne::Vec2{3, 0}; Ctx.A = 0;
	TestEqual(TEXT("F1 lance"), FString(UTF8_TO_TCHAR(velorne::TryCast(Cw, Lib, *Lib.Find("F1"), Ctx).c_str())), FString());
	for (int32 i = 0; i < 120; ++i) Cw.Step(1.0 / 60.0);
	TestTrue(TEXT("La boule de feu a touche"), Cw.Targets[0].Hp < 500.0);
	return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVelorneBossVaelorTest, "Velorne.Boss.Vaelor",
	EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::EngineFilter)
bool FVelorneBossVaelorTest::RunTest(const FString& Parameters)
{
	velorne::Json J; std::string Err;
	const FString Path = FPaths::Combine(VelorneFiles::DataDir(), TEXT("boss"), TEXT("vaelor.json"));
	TestTrue(TEXT("vaelor.json lisible"), VelorneFiles::Read(Path, J));
	velorne::boss::BossDef Def;
	TestTrue(TEXT("Vaelor chargé, règles d'équité respectées"), Def.Load(J, &Err));
	TestEqual(TEXT("10 patterns programmés"), static_cast<int32>(Def.Patterns.size()), 10);
	velorne::XorShiftRandom R(42);
	velorne::boss::Cerveau C(Def, R);
	C.PlacerArene({0, 0}, {{-4, 4}, {-4, -4}}, {{8, 0}, {-8, 0}});
	velorne::boss::VueJoueur V; V.Pos = {3, 0};
	for (int32 i = 0; i < 60 * 30; ++i) C.Avancer(1.0 / 60.0, V);
	int32 Choix = 0; for (const auto& E : C.Journal) if (E.Type == "choix") ++Choix;
	TestTrue(TEXT("Vaelor attaque dans Unreal comme dans les tests hors moteur"), Choix > 5);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVelorneBossGrakhulTest, "Velorne.Boss.Grakhul",
	EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::EngineFilter)
bool FVelorneBossGrakhulTest::RunTest(const FString& Parameters)
{
	velorne::Json J; std::string Err;
	const FString Path = FPaths::Combine(VelorneFiles::DataDir(), TEXT("boss"), TEXT("grakhul.json"));
	TestTrue(TEXT("grakhul.json lisible"), VelorneFiles::Read(Path, J));
	velorne::boss::BossDef Def;
	TestTrue(TEXT("Grakhul chargé, règles d'équité respectées"), Def.Load(J, &Err));
	TestEqual(TEXT("9 patterns validés"), static_cast<int32>(Def.Patterns.size()), 9);
	TestTrue(TEXT("garde frontale persistante"), Def.Garde.Active);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVelorneChargementProgressifTest, "Velorne.Monde.ChargementProgressif",
	EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::EngineFilter)
bool FVelorneChargementProgressifTest::RunTest(const FString& Parameters)
{
	using velorne::LoadBudget;
	TestEqual(TEXT("23 660 touffes d'herbe : une sur 16"), LoadBudget::Stride(23660), 16);
	TestEqual(TEXT("moins de 1 500 instances : tout est gardé"), LoadBudget::Stride(1500), 1);
	TestEqual(TEXT("petits objets : disparition à 18 m"), LoadBudget::CullFor(20.f, 6000.f), 1800.f);
	const LoadBudget::Pace Debut = LoadBudget::PaceAt(0.f), Fin = LoadBudget::PaceAt(40.f);
	TestEqual(TEXT("début : un groupe à la fois"), Debut.Groups, 1);
	TestTrue(TEXT("début : au moins 0,39 s entre deux groupes"), Debut.Wait > 0.39f);
	TestEqual(TEXT("après 40 s : quatre groupes par image"), Fin.Groups, 4);
	TestTrue(TEXT("après 40 s : sans attente"), Fin.Wait == 0.f);
	return true;
}


IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVelorneArsenalTest, "Velorne.Arsenal.SeptFamilles",
	EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::EngineFilter)
bool FVelorneArsenalTest::RunTest(const FString& Parameters)
{
	velorne::Json J;
	if (!TestTrue(TEXT("arsenal.json lisible"), VelorneFiles::Read(FPaths::Combine(VelorneFiles::DataDir(), TEXT("fiches"), TEXT("arsenal.json")), J))) return false;
	velorne::Arsenal A; std::string Err;
	TestTrue(TEXT("7 familles chargées"), A.LoadJson(J, &Err) && A.Families.size() == 7);
	A.Equip("epee");
	velorne::HeroState H; H.ApplyProgression(true);
	velorne::CombatWorld W; velorne::FixedRandom R(0.5); W.Rng = &R; W.Caster.BaseAtk = 30;
	velorne::CombatTarget T; T.Pos = velorne::Vec2{1.0, 0.0}; T.Hp = T.MaxHp = 1e6; W.AddTarget(T);
	velorne::ArsContext C;
	A.Light(H, C);
	for (int32 i = 0; i < 60; ++i) A.Step(1.0 / 60.0, W, H, C);
	TestTrue(TEXT("épée : la légère touche après sa préparation"), W.Targets[0].Hp < 1e6);
	TestTrue(TEXT("épée : 6 d'endurance"), FMath::IsNearlyEqual(H.Stamina.Value, 94.0, 1e-6));
	return true;
}


IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVelorneMagieAerienTest, "Velorne.Magie.NyxEtVol",
	EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::EngineFilter)
bool FVelorneMagieAerienTest::RunTest(const FString& Parameters)
{
	const FString Dir = FPaths::Combine(VelorneFiles::DataDir(), TEXT("fiches"));
	velorne::Json Nj, Aj, Fj; std::string Err;
	velorne::NyxSystem N; velorne::AerialRules A;
	TestTrue(TEXT("magie_nyx.json lisible"), VelorneFiles::Read(FPaths::Combine(Dir, TEXT("magie_nyx.json")), Nj) && N.LoadJson(Nj, &Err));
	TestTrue(TEXT("aerien.json lisible"), VelorneFiles::Read(FPaths::Combine(Dir, TEXT("aerien.json")), Aj) && A.LoadJson(Aj, &Err));
	if (VelorneFiles::Read(FPaths::Combine(Dir, TEXT("familles.json")), Fj))
		for (const velorne::Json& R : Fj.Items()) N.FamilyTier[R.Get("id").Str()] = static_cast<int>(R.Get("tier").ToInt());
	TestEqual(TEXT("16 magies Épiques admissibles"), static_cast<int32>(N.Candidates("epique", "").size()), 16);
	N.Stones = 50; velorne::FixedRandom R(0.0); velorne::NyxDraw D;
	TestTrue(TEXT("Spin Légendaire depuis une magie Épique : remplacement automatique"), N.Draw("legendaire", "ames", 4, R, D) && D.Behavior == "automatique" && N.Stones == 0);
	TestTrue(TEXT("Vent : vol propre"), A.ProfileFor("vent", 1).Flight);
	return true;
}


IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVelorneCombatAerienTest, "Velorne.Magie.TrajectoiresVolantsBoss",
	EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::EngineFilter)
bool FVelorneCombatAerienTest::RunTest(const FString& Parameters)
{
	const FString Dir = FPaths::Combine(VelorneFiles::DataDir(), TEXT("fiches"));
	velorne::Json Tj, Ej, Bj; std::string Err;
	velorne::TrajectoryRules T; velorne::AirEnemyRules E; velorne::AirBossRules B;
	TestTrue(TEXT("trajectoires.json lisible"), VelorneFiles::Read(FPaths::Combine(Dir, TEXT("trajectoires.json")), Tj) && T.LoadJson(Tj, &Err));
	TestTrue(TEXT("aerien_ennemis.json lisible"), VelorneFiles::Read(FPaths::Combine(Dir, TEXT("aerien_ennemis.json")), Ej) && E.LoadJson(Ej, &Err));
	TestTrue(TEXT("boss_aerien.json lisible"), VelorneFiles::Read(FPaths::Combine(Dir, TEXT("boss_aerien.json")), Bj) && B.LoadJson(Bj, &Err));
	TestEqual(TEXT("cinq trajectoires"), static_cast<int32>(T.Specs.size()), 5);
	TestEqual(TEXT("six familles de volants"), static_cast<int32>(E.Roles.size()), 6);
	TestTrue(TEXT("harpie : volante"), E.IsFlyer("harpie", "swooper"));
	TestTrue(TEXT("Varkharys : phase 2 en vol"), B.Find("varkharys.json") && B.Find("varkharys.json")->AirPhase(2));
	// une poursuite perd sa cible derrière elle
	const velorne::TrajSpec& P = T.Specs.at("poursuite");
	std::vector<velorne::TrajShot> Sh = velorne::TrajectoryMotion::Launch(P, {0, 0, 5}, {1, 0, 0}, -1, nullptr);
	Sh[0].Target = 0; Sh[0].Locked = true; const velorne::Vec3 Behind{-5, 0, 5};
	for (int32 i = 0; i < 5; ++i) velorne::TrajectoryMotion::Advance(Sh[0], P, 1.0 / 60.0, &Behind);
	TestFalse(TEXT("poursuite limitée : cible perdue"), Sh[0].Locked);
	return true;
}

#endif

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FVelorneProgressionTest, "Velorne.Progression.Niveaux",
	EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::EngineFilter)
bool FVelorneProgressionTest::RunTest(const FString& Parameters)
{
	using velorne::Progression; using velorne::Attr;
	TestEqual(TEXT("niveau 1 → 2 : 100 XP"), static_cast<int32>(Progression::XpToNext(1)), 100);
	TestEqual(TEXT("niveau 199 → 200 : 74 742 XP"), static_cast<int32>(Progression::XpToNext(199)), 74742);
	Progression P; P.AddXp(100 + 238 + 10);
	TestEqual(TEXT("348 XP : niveau 3"), P.Level, 3);
	TestEqual(TEXT("deux points d'attribut"), P.AttrPoints, 2);
	TestTrue(TEXT("Vitalité : +8 PV"), P.Invest(Attr::Vitalite) && FMath::IsNearlyEqual(P.MaxHp(), 608.0));
	TestTrue(TEXT("B(199) = 112,3"), FMath::IsNearlyEqual(Progression::Effective(199), 112.3, 1e-6));
	return true;
}
