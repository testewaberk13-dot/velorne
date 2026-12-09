#include "VelorneDummy.h"
#include "VelorneCombatSubsystem.h"
#include "VelorneDataSubsystem.h"
#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/GameInstance.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"
#include "VelorneCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "VelorneNarrativeSubsystem.h"

void AVelorneDummy::NotifyKill()
{
	// saga : étapes « kill », et un boss vaincu le reste (drapeau tue_<boss>)
	if (UVelorneNarrativeSubsystem* N = GetGameInstance() ? GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>() : nullptr)
	{
		if (EnemyId.StartsWith(TEXT("boss_"))) N->SetFlag(TEXT("tue_") + EnemyId);
		N->Notify(TEXT("kill"), EnemyId);
	}
}

AVelorneDummy::AVelorneDummy()
{
	PrimaryActorTick.bCanEverTick = true;
	Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	RootComponent = Body;
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (Cylinder.Succeeded()) Body->SetStaticMesh(Cylinder.Object);
	Body->SetWorldScale3D(FVector(0.6, 0.6, 1.8));
	Body->SetCollisionProfileName(TEXT("BlockAllDynamic"));
}

void AVelorneDummy::BeginPlay()
{
	Super::BeginPlay();
	double Hp = 300.0; bool bBoss = false; bool bHeavy = false;
	TMap<FString, double> Res;
	DisplayName = EnemyId;
	if (UVelorneDataSubsystem* Data = GetGameInstance() ? GetGameInstance()->GetSubsystem<UVelorneDataSubsystem>() : nullptr)
	{
		if (TSharedPtr<FJsonObject> Row = Data->FindRow(TEXT("ennemis"), EnemyId))
		{
			Hp = Row->GetNumberField(TEXT("hp"));
			bBoss = Row->GetBoolField(TEXT("is_boss"));
			Row->TryGetStringField(TEXT("display_name"), DisplayName);
			Row->TryGetNumberField(TEXT("damage"), BaseDamage);
			double V = 0; if (Row->TryGetNumberField(TEXT("xp"), V)) XpReward = static_cast<int32>(V);
			if (Row->TryGetNumberField(TEXT("gold_min"), V)) GoldMin = static_cast<int32>(V);
			if (Row->TryGetNumberField(TEXT("gold_max"), V)) GoldMax = static_cast<int32>(V);
			const TSharedPtr<FJsonObject>* R = nullptr;
			if (Row->TryGetObjectField(TEXT("resistances"), R) && R)
				for (const TPair<FString, TSharedPtr<FJsonValue>>& KV : (*R)->Values) Res.Add(KV.Key, KV.Value->AsNumber());
			const TSharedPtr<FJsonObject>* Extra = nullptr;
			if (Row->TryGetObjectField(TEXT("extra"), Extra) && Extra) { double H = 0; if ((*Extra)->TryGetNumberField(TEXT("heavy"), H)) bHeavy = H != 0; }
		}
	}
	if (UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>())
	{
		CombatIndex = Combat->AddTarget(GetActorLocation(), Hp, Res, bBoss, bHeavy);
		Combat->SetTargetHarmless(CombatIndex, IsTrainingTarget());
	}
}

void AVelorneDummy::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (!Combat || CombatIndex == INDEX_NONE) return;
	for (double D : Combat->TakeNewDamage(CombatIndex)) { Numbers.Add(TPair<double, float>(D, 1.2f)); OnTookDamage(D); }
	const FVector Top = GetActorLocation() + FVector(0, 0, 210 + LabelOffset);
	const FString Label = Combat->IsDead(CombatIndex)
		? FString::Printf(TEXT("%s — vaincu"), *DisplayName)
		: FString::Printf(TEXT("%s  %.0f / %.0f PV"), *DisplayName, Combat->GetHp(CombatIndex), Combat->GetMaxHp(CombatIndex));
	DrawDebugString(GetWorld(), Top, Label, nullptr, FColor::White, 0.f, true);
	for (int32 i = Numbers.Num() - 1; i >= 0; --i)
	{
		Numbers[i].Value -= DeltaSeconds;
		if (Numbers[i].Value <= 0.f) { Numbers.RemoveAt(i); continue; }
		DrawDebugString(GetWorld(), Top + FVector(0, 0, 30 + (1.2f - Numbers[i].Value) * 80.f), FString::Printf(TEXT("-%.0f"), Numbers[i].Key), nullptr, FColor::Orange, 0.f, true);
	}
	if (Combat->IsDead(CombatIndex))
	{
		if (DeadTime < 0.f)
		{
			DeadTime = 0.f;
			Body->SetVisibility(false);
			Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			if (!bRewarded)
			{
				bRewarded = true;
				if (AVelorneCharacter* Hero = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0)))
					Hero->Reward(XpReward, FMath::RandRange(GoldMin, FMath::Max(GoldMin, GoldMax)));
				NotifyKill();
			}
			OnDied();
		}
		DeadTime += DeltaSeconds;
		if (RespawnSeconds >= 0.f && DeadTime >= RespawnSeconds)
		{
			DeadTime = -1.f; bRewarded = false;
			Combat->SetTargetHp(CombatIndex, Combat->GetMaxHp(CombatIndex), Combat->GetMaxHp(CombatIndex));
			Body->SetVisibility(true);
			Body->SetCollisionProfileName(TEXT("BlockAllDynamic"));
			OnRespawned();
		}
	}
}
