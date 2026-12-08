// Tests d'automatisation Unreal : lancés par Outils/compiler_et_tester.bat (ou Outils > Session Frontend > Automation).
#include "Misc/AutomationTest.h"
#include "VelorneDataSubsystem.h"
#include "VelorneSpin.h"
#include "VelorneCombat.h"
#include "VelorneRandom.h"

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
	UVelorneDataSubsystem* Data = NewObject<UVelorneDataSubsystem>();
	const int32 Total = Data->LoadFromDirectory(UVelorneDataSubsystem::DefaultDirectory());
	TestEqual(TEXT("402 competences"), Data->CountRows(TEXT("competences")), 402);
	TestEqual(TEXT("39 familles de magie"), Data->CountRows(TEXT("familles")), 39);
	TestEqual(TEXT("125 ennemis"), Data->CountRows(TEXT("ennemis")), 125);
	TestEqual(TEXT("96 PNJ"), Data->CountRows(TEXT("pnj")), 96);
	TestEqual(TEXT("7 styles d'armes"), Data->CountRows(TEXT("styles")), 7);
	TestEqual(TEXT("978 fiches au total"), Total, 978);
	TestTrue(TEXT("Le loup brute existe"), Data->FindRow(TEXT("ennemis"), TEXT("wolf_brute")).IsValid());
	return true;
}

#endif
