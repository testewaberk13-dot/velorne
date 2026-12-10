// Systèmes RPG du héros : race, consommables, métiers, camp, compagnons, remappage des touches.
#include "VelorneCharacter.h"
#include "VelorneCombatSubsystem.h"
#include "VelorneCompanion.h"
#include "VelorneNarrativeSubsystem.h"
#include "VelorneAppearance.h"
#include "VelorneJsonFiles.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "HAL/FileManager.h"

namespace
{
	FString RpgU(const std::string& S) { return FString(UTF8_TO_TCHAR(S.c_str())); }
	bool RpgReadText(const FString& File, std::string& Out)
	{
		FString T; if (!FFileHelper::LoadFileToString(T, *FPaths::Combine(VelorneFiles::DataDir(), TEXT("fiches"), File))) return false;
		Out = TCHAR_TO_UTF8(*T); return true;
	}
}

void AVelorneCharacter::LoadRpgData()
{
	std::string T;
	if (velorne::Catalogue().empty()) { if (RpgReadText(TEXT("objets.json"), T)) velorne::LoadCatalogue(T); else AddMessage(TEXT("objets.json introuvable : aucun objet"), 6.f); }
	if (velorne::Races().empty()) { if (RpgReadText(TEXT("races.json"), T)) velorne::LoadRaces(T); else AddMessage(TEXT("races.json introuvable : aucune race"), 6.f); }
	Shop = velorne::Merchant::General();
	LoadBindings();
}

// ------------------------------------------------------------------ statistiques

static velorne::RaceBonus RaceBonusOf(const velorne::RaceState& S) { const velorne::RaceDef* R = velorne::FindRace(S.Id); return R ? velorne::BonusFor(*R) : velorne::RaceBonus(); }

double AVelorneCharacter::RpgPhysPct() const
{
	double V = Pack.Total().PhysPct / 100.0 + RaceBonusOf(RaceSt).PhysPct / 100.0 + RaceSt.AtkPct() + (Buff.AtkMult() - 1.0);
	if (const velorne::Meal* M = Camp.ActiveMeal()) V += M->Atk - 1.0;
	return V;
}

double AVelorneCharacter::RpgMagPct() const
{
	double V = RaceBonusOf(RaceSt).MagPct / 100.0 + RaceSt.MagPct();
	if (const velorne::Meal* M = Camp.ActiveMeal()) V += M->Mag - 1.0;
	return V;
}

void AVelorneCharacter::ApplyRpgStats()
{
	const velorne::Bonus B = Pack.Total(); const velorne::RaceBonus RB = RaceBonusOf(RaceSt); const velorne::Meal* M = Camp.ActiveMeal();
	double Hp = Hero.Health.Max + B.Hp + RB.Hp; if (M) Hp *= M->MaxHp;
	Hero.Health.Max = FMath::Max(100.0, Hp); Hero.Health.Value = FMath::Min(Hero.Health.Value, Hero.Health.Max);
	const double BaseMp = Hero.Prog.MaxMana();
	MaxManaBonus = B.Mp + RB.Mp; if (M) MaxManaBonus += (BaseMp + MaxManaBonus) * (M->MaxMp - 1.0);
	Hero.Stamina.Regen = 18.0 * RB.StaRegen;
}

void AVelorneCharacter::TickRpg(float Dt)
{
	const bool bMealBefore = Camp.ActiveMeal() != nullptr;
	Buff.Step(Dt); Camp.Step(Dt);
	const velorne::RaceBonus RB = RaceBonusOf(RaceSt);
	const double HealPct = RaceSt.Step(Dt);
	if (Camp.ActiveMeal() == nullptr && bMealBefore) { RefreshEquipment(); AddMessage(TEXT("L'effet du repas se dissipe."), 3.f); }
	SpeedExtra = static_cast<float>(RB.SpeedPct / 100.0 + RaceSt.SpeedPct());
	// défense : armure (réduction 100 / (100 + (DEF + DEF magique) / 2)), race, élixir de garde
	const velorne::Bonus B = Pack.Total();
	Hero.DamageTakenMult = (100.0 / (100.0 + (B.Def + B.Mdef) * 0.5)) / (1.0 + RB.DefPct / 100.0) / Buff.DefMult();
	if (Hero.Dead()) return;
	if (HealPct > 0.0) Hero.Health.Heal(Hero.Health.Max * HealPct / 100.0);
	if (RaceSt.CuresPoison) { RaceSt.CuresPoison = false; Hero.Status.Effects.erase("burn"); Hero.Status.Effects.erase("slow"); Hero.Status.Effects.erase("root"); }
	if (RaceSt.InfiniteStamina() || Buff.InfStaT > 0.0) { Hero.Stamina.Value = Hero.Stamina.Max; Hero.Stamina.Exhausted = false; }
	double RegenHp = B.RegenHp + RB.RegenHp, RegenMp = B.RegenMp;
	if (const velorne::Meal* M = Camp.ActiveMeal()) { RegenHp += M->RegenHp; RegenMp += M->RegenMp; }
	if (RegenHp > 0.0) Hero.Health.Heal(RegenHp * Dt);
	if (RegenMp > 0.0) if (UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>()) C->SetMana(FMath::Min(C->GetMaxMana(), C->GetMana() + static_cast<float>(RegenMp * Dt)));
	static float SyncT = 0.f; SyncT += Dt; if (SyncT > 0.5f) { SyncT = 0.f; SyncCompanion(); }
}

void AVelorneCharacter::OnEnemyDefeated()
{
	Camp.OnKill();
	const velorne::RaceBonus RB = RaceBonusOf(RaceSt);
	if (RB.KillMana > 0.0) if (UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>()) C->SetMana(FMath::Min(C->GetMaxMana(), C->GetMana() + static_cast<float>(RB.KillMana)));   // Demi-démon
}

// ------------------------------------------------------------------ consommables

bool AVelorneCharacter::UseItem(const FString& Id)
{
	if (Hero.Dead()) return false;
	const std::string S = TCHAR_TO_UTF8(*Id);
	velorne::UseEffect Peek;
	if (Pack.Count(S) <= 0 || !velorne::ConsumableEffect(S, Peek)) return false;
	UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (Peek.HealHpPct > 0 && Hero.Health.Value >= Hero.Health.Max - 0.5) { AddMessage(TEXT("PV déjà au maximum"), 2.f); return false; }
	if (Peek.HealMpPct > 0 && C && C->GetMana() >= C->GetMaxMana() - 0.5f) { AddMessage(TEXT("Mana déjà au maximum"), 2.f); return false; }
	velorne::UseEffect E;
	if (!velorne::UseConsumable(Pack, S, E)) return false;
	if (E.HealHpPct > 0) Hero.Health.Heal(Hero.Health.Max * E.HealHpPct / 100.0);
	if (E.HealMpPct > 0 && C) C->SetMana(FMath::Min(C->GetMaxMana(), C->GetMana() + C->GetMaxMana() * static_cast<float>(E.HealMpPct / 100.0)));
	if (E.CurePoison) { Hero.Status.Effects.erase("burn"); Hero.Status.Effects.erase("slow"); Hero.Status.Effects.erase("root"); }
	Buff.Apply(E);
	const velorne::ItemDef* D = velorne::FindItem(S);
	AddMessage(FString::Printf(TEXT("%s utilisé"), D ? *RpgU(D->Name) : *Id), 2.f);
	return true;
}

void AVelorneCharacter::QuickPotion() { if (!UseItem(TEXT("potion")) && Pack.Count("potion") <= 0) AddMessage(TEXT("Aucune potion de soin (alchimiste : Eldrin)"), 2.f); }
void AVelorneCharacter::QuickEther() { if (!UseItem(TEXT("ether")) && Pack.Count("ether") <= 0) AddMessage(TEXT("Aucun éther"), 2.f); }
void AVelorneCharacter::QuickOther()
{
	static const char* Ids[] = {"tonique", "antidote", "elixir_force", "elixir_garde"};
	for (const char* Id : Ids)
	{
		if (Pack.Count(Id) <= 0) continue;
		if (!strcmp(Id, "elixir_force") && Buff.AtkT > 0.0) continue;
		if (!strcmp(Id, "elixir_garde") && Buff.DefT > 0.0) continue;
		if (!strcmp(Id, "tonique") && Buff.InfStaT > 0.0) continue;
		if (UseItem(RpgU(Id))) return;
	}
	AddMessage(TEXT("Aucun tonique, antidote ou élixir utilisable"), 2.f);
}

void AVelorneCharacter::PotionKey(const FInputActionValue&) { if (!bUiOpen) QuickPotion(); }
void AVelorneCharacter::EtherKey(const FInputActionValue&) { if (!bUiOpen) QuickEther(); }
void AVelorneCharacter::OtherConsoKey(const FInputActionValue&) { if (!bUiOpen) QuickOther(); }
void AVelorneCharacter::RaceKey(const FInputActionValue&) { if (!bUiOpen) ActivateRace(); }
void AVelorneCharacter::CompanionKey(const FInputActionValue&) { if (!bUiOpen) CycleCompanionOrder(); }

// ------------------------------------------------------------------ race

void AVelorneCharacter::ActivateRace()
{
	if (Hero.Dead() || DialogOpen()) return;
	const velorne::RaceDef* R = velorne::FindRace(RaceSt.Id);
	double Cost = 0;
	if (RaceSt.Activate(Cost))
	{
		if (Cost > 0) Hero.Health.Value = FMath::Max(1.0, Hero.Health.Value - Hero.Health.Max * Cost / 100.0);
		AddMessage(FString::Printf(TEXT("%s !"), R ? *RpgU(R->ActiveName) : TEXT("Capacité")), 3.f);
	}
	else AddMessage(RaceSt.Active() ? FString(TEXT("Capacité déjà active")) : FString::Printf(TEXT("%s : prête dans %.0f s"), R ? *RpgU(R->ActiveName) : TEXT("Capacité"), RaceSt.CdT), 2.f);
}

void AVelorneCharacter::ChooseRace(const FString& Id)
{
	const std::string S = TCHAR_TO_UTF8(*Id);
	if (!velorne::FindRace(S)) return;
	RaceSt = velorne::RaceState(); RaceSt.Id = S;
	Hero.ApplyProgression(false); RefreshEquipment();
	Hero.Health.Value = Hero.Health.Max;
	if (UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>()) C->SetMana(C->GetMaxMana());
}

void AVelorneCharacter::FinishCreation()
{
	bCreated = true; ApplyAppearance(); RefreshEquipment();
	Hero.Health.Value = Hero.Health.Max;
	SaveGame();
	AddMessage(FString::Printf(TEXT("Bienvenue, %s."), *HeroName), 4.f);
}

// ------------------------------------------------------------------ camp, repas, compagnons

bool AVelorneCharacter::DangerNear(float Radius) const
{
	UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>(); if (!C) return false;
	for (int32 i = 0; i < C->TargetCount(); ++i) if (!C->IsDead(i) && FVector::Dist2D(C->TargetLocation(i), GetActorLocation()) < Radius) return true;
	return false;
}

bool AVelorneCharacter::RestAtCamp()
{
	const std::string Why = Camp.CanRest(DangerNear());
	if (!Why.empty()) { AddMessage(RpgU(Why), 3.f); return false; }
	Hero.Health.Value = Hero.Health.Max;
	if (UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>()) C->SetMana(C->GetMaxMana());
	Camp.StartRest();
	AddMessage(TEXT("Tu te reposes au coin du feu : PV et mana restaurés."), 3.f);
	return true;
}

bool AVelorneCharacter::CookMeal(const FString& MealId)
{
	if (DangerNear()) { AddMessage(TEXT("Impossible de cuisiner : des ennemis sont trop proches."), 3.f); return false; }
	const std::string Why = Camp.Cook(Pack, TCHAR_TO_UTF8(*MealId));
	if (!Why.empty()) { AddMessage(RpgU(Why), 3.f); return false; }
	RefreshEquipment();
	AddMessage(TEXT("Repas préparé."), 3.f);
	return true;
}

bool AVelorneCharacter::CraftRecipe(const FString& RecipeId, FString& Msg)
{
	const std::string Id = TCHAR_TO_UTF8(*RecipeId);
	const velorne::Recipe* R = nullptr; for (const velorne::Recipe& E : velorne::Recipes()) if (E.Id == Id) R = &E;
	if (!R) { Msg = TEXT("Recette inconnue"); return false; }
	const int32 LevelBefore = Craft.Lvl[static_cast<size_t>(R->Station)];
	int& Gold = Hero.Gold;
	const std::string Why = velorne::Craft(Pack, Gold, Craft, Id);
	if (!Why.empty()) { Msg = RpgU(Why); return false; }
	Msg = FString::Printf(TEXT("Fabriqué : %s"), UTF8_TO_TCHAR(R->Name.c_str()));
	if (R->Station == 2 && FMath::FRand() < 0.05f * LevelBefore && Pack.Add(R->Result, 1)) Msg += TEXT(" (une de plus !)");
	if (Craft.Lvl[static_cast<size_t>(R->Station)] > LevelBefore) Msg += FString::Printf(TEXT(" — %s : niveau %d"), UTF8_TO_TCHAR(velorne::StationName(R->Station)), Craft.Lvl[static_cast<size_t>(R->Station)]);
	return true;
}

bool AVelorneCharacter::UpgradeItem(int32 Index, FString& Msg)
{
	const std::string Why = velorne::Upgrade(Pack, Hero.Gold, Index, 3 * (Craft.Lvl[0] - 1));
	if (!Why.empty()) { Msg = RpgU(Why); return false; }
	Msg = TEXT("Objet amélioré."); RefreshEquipment(); return true;
}

bool AVelorneCharacter::CompanionUnlocked(const FString& Id) const
{
	const velorne::CompanionDef* D = velorne::FindCompanion(TCHAR_TO_UTF8(*Id)); if (!D) return false;
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	return N && N->IsQuestDone(RpgU(D->QuestId));
}

void AVelorneCharacter::CycleCompanionOrder()
{
	if (Camp.Comp.empty()) { AddMessage(TEXT("Aucun compagnon avec toi (menu : Social, Compagnons)"), 2.5f); return; }
	Camp.Ord = static_cast<velorne::Order>((static_cast<int>(Camp.Ord) + 1) % 3);
	AddMessage(FString::Printf(TEXT("Ordre : %s"), UTF8_TO_TCHAR(velorne::OrderName(Camp.Ord))), 2.f);
}

void AVelorneCharacter::SyncCompanion()
{
	const velorne::CompanionDef* D = Camp.Comp.empty() ? nullptr : velorne::FindCompanion(Camp.Comp);
	if (D && !CompanionUnlocked(RpgU(D->Id))) D = nullptr;
	if (CompanionActor && (!D || CompanionActor->CompanionId != RpgU(D->Id))) { CompanionActor->Destroy(); CompanionActor = nullptr; }
	if (D && !CompanionActor && !Hero.Dead())
	{
		CompanionActor = GetWorld()->SpawnActor<AVelorneCompanion>(AVelorneCompanion::StaticClass(), FTransform(GetActorLocation() - GetActorForwardVector() * 150.f));
		if (CompanionActor) CompanionActor->Setup(*D);
	}
	if (CompanionActor && D) { CompanionActor->Ord = Camp.Ord; CompanionActor->Bond = Camp.Bond(D->Id); CompanionActor->HeroLevel = Hero.Level(); }
}

// ------------------------------------------------------------------ sauvegarde

void AVelorneCharacter::SaveRpg(velorne::Json& Extra) const
{
	velorne::Json J = velorne::Json::MakeObject(), A = velorne::Json::MakeObject();
	J.Set("race", RaceSt.ToJson()); J.Set("nom", std::string(TCHAR_TO_UTF8(*HeroName))); J.Set("cree", bCreated);
	J.Set("metiers", Craft.ToJson()); J.Set("camp", Camp.ToJson());
	A.Set("genre", static_cast<double>(Genre)); A.Set("age", static_cast<double>(Age)); A.Set("muscle", static_cast<double>(Muscle)); A.Set("poids", static_cast<double>(Poids)); A.Set("taille", static_cast<double>(Taille)); J.Set("apparence", A);
	Extra.Set("rpg", J);
}

void AVelorneCharacter::LoadRpg(const velorne::Json& Extra)
{
	ResetRpg();
	const velorne::Json J = Extra.Get("rpg");
	if (!J.IsObject()) { bCreated = true; return; }   // ancienne sauvegarde : personnage déjà en jeu (Humain)
	RaceSt.FromJson(J.Get("race")); HeroName = RpgU(J.Get("nom").AsString()); if (HeroName.IsEmpty()) HeroName = TEXT("Voyageur");
	bCreated = J.Has("cree") ? J.Get("cree").AsBool() : true;
	Craft.FromJson(J.Get("metiers")); Camp.FromJson(J.Get("camp"));
	const velorne::Json A = J.Get("apparence");
	if (A.IsObject()) { Genre = static_cast<float>(A.Get("genre").ToFloat()); Age = static_cast<float>(A.Get("age").ToFloat()); Muscle = static_cast<float>(A.Get("muscle").ToFloat()); Poids = static_cast<float>(A.Get("poids").ToFloat()); Taille = static_cast<float>(A.Get("taille").ToFloat()); ApplyAppearance(); }
	if (CompanionActor) { CompanionActor->Destroy(); CompanionActor = nullptr; }
}

void AVelorneCharacter::ResetRpg()
{
	RaceSt = velorne::RaceState(); HeroName = TEXT("Voyageur"); bCreated = false;
	Buff = velorne::Buffs(); Craft = velorne::CraftState(); Camp = velorne::CampState();
	if (CompanionActor) { CompanionActor->Destroy(); CompanionActor = nullptr; }
}

// ------------------------------------------------------------------ commandes

static FString BindPath() { return FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("Velorne_touches.json")); }

void AVelorneCharacter::LoadBindings()
{
	velorne::Json J;
	if (IFileManager::Get().FileExists(*BindPath()) && VelorneFiles::Read(BindPath(), J)) Binds.FromJson(J); else Binds.ResetAll();
}

void AVelorneCharacter::SaveBindings() const
{
	FFileHelper::SaveStringToFile(RpgU(Binds.ToJson().Dump()), *BindPath(), FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM);
}

void AVelorneCharacter::ApplyBindings()
{
	if (!Mapping) return;
	Mapping->UnmapAll();
	auto K = [](const std::string& N) { return FKey(FName(UTF8_TO_TCHAR(N.c_str()))); };
	auto MapDir = [this, &K](const char* Id, bool bSwizzle, bool bNegate) {
		for (const std::string& N : Binds.Keys(Id, 0))
		{
			const FKey Key = K(N); if (!Key.IsValid()) continue;
			FEnhancedActionKeyMapping& M = Mapping->MapKey(MoveAction, Key);
			if (bSwizzle) { UInputModifierSwizzleAxis* S = NewObject<UInputModifierSwizzleAxis>(this); S->Order = EInputAxisSwizzle::YXZ; M.Modifiers.Add(S); }
			if (bNegate) M.Modifiers.Add(NewObject<UInputModifierNegate>(this));
		}
	};
	MapDir("avancer", true, false); MapDir("reculer", true, true); MapDir("droite", false, false); MapDir("gauche", false, true);
	Mapping->MapKey(MoveAction, EKeys::Gamepad_Left2D);
	{
		Mapping->MapKey(LookAction, EKeys::Mouse2D);
		FEnhancedActionKeyMapping& Pad = Mapping->MapKey(LookAction, EKeys::Gamepad_Right2D);
		UInputModifierScalar* Speed = NewObject<UInputModifierScalar>(this); Speed->Scalar = FVector(2.6, 2.6, 1.0); Pad.Modifiers.Add(Speed);
		UInputModifierNegate* InvY = NewObject<UInputModifierNegate>(this); InvY->bX = false; InvY->bY = true; InvY->bZ = false; Pad.Modifiers.Add(InvY);
	}
	const TPair<const char*, UInputAction*> Table[] = {
		{"saut", JumpAction}, {"course", SprintAction}, {"esquive", DodgeAction}, {"voler", LevitateAction}, {"monter", AscendAction}, {"descendre", DescendAction},
		{"attaque", AttackAction}, {"lourd", HeavyAction}, {"sort", SpellAction}, {"garde", GuardAction}, {"viser", AimAction}, {"arme", WeaponAction}, {"verrou", LockAction},
		{"technique", TechniqueAction}, {"arsenal", ArsenalAction}, {"prise", GripAction}, {"degainage", DrawAction}, {"grappin", GrappleAction}, {"invoquer", SummonAction},
		{"capacite", AbilityAction}, {"spin", SpinAction}, {"race", RaceAction}, {"potion", PotionAction}, {"ether", EtherAction}, {"autre_conso", OtherConsoAction},
		{"compagnon", CompanionAction}, {"interagir", InteractAction}, {"voyage", TravelAction}, {"carte", MapAction}, {"journal", JournalAction}, {"attributs", AttributesAction},
		{"sauver", SaveAction}, {"charger", LoadAction}, {"nouvelle", NewGameAction}};
	for (const auto& T : Table)
		for (int32 Dev = 0; Dev < 2; ++Dev)
			for (const std::string& N : Binds.Keys(T.Key, Dev)) { const FKey Key = K(N); if (Key.IsValid() && T.Value) Mapping->MapKey(T.Value, Key); }
	// touches 1 à 0 : la valeur de l'action donne le numéro du sort (1..10)
	const FKey Numbers[10] = {EKeys::One, EKeys::Two, EKeys::Three, EKeys::Four, EKeys::Five, EKeys::Six, EKeys::Seven, EKeys::Eight, EKeys::Nine, EKeys::Zero};
	for (int32 i = 0; i < 10; ++i)
	{
		FEnhancedActionKeyMapping& M = Mapping->MapKey(SlotKeyAction, Numbers[i]);
		UInputModifierScalar* Sc = NewObject<UInputModifierScalar>(this); Sc->Scalar = FVector(i + 1, 1.0, 1.0); M.Modifiers.Add(Sc);
	}
	// sort suivant / précédent : molette, croix droite / gauche
	Mapping->MapKey(SlotSelectAction, EKeys::MouseScrollDown);
	Mapping->MapKey(SlotSelectAction, EKeys::Gamepad_DPad_Right);
	for (const FKey& Kk : {EKeys::MouseScrollUp, EKeys::Gamepad_DPad_Left})
	{
		FEnhancedActionKeyMapping& Prev = Mapping->MapKey(SlotSelectAction, Kk);
		Prev.Modifiers.Add(NewObject<UInputModifierNegate>(this));
	}
	// contexte déjà actif : le retirer puis le remettre pour que les nouvelles touches soient prises en compte
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
		if (UEnhancedInputLocalPlayerSubsystem* Sub = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{ Sub->RemoveMappingContext(Mapping); Sub->AddMappingContext(Mapping, 0); }
}
