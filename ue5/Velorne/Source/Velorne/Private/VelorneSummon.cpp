#include "VelorneSummon.h"
#include "VelorneCombatSubsystem.h"
#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

namespace { constexpr float SumPx = 100.f / 32.f; }   // px du prototype → cm

AVelorneSummon::AVelorneSummon()
{
	PrimaryActorTick.bCanEverTick = true;
	Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Corps"));
	RootComponent = Body;
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cone(TEXT("/Engine/BasicShapes/Cone.Cone"));
	if (Cone.Succeeded()) Body->SetStaticMesh(Cone.Object);
	Body->SetWorldScale3D(FVector(0.5, 0.5, 0.8));
	Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AVelorneSummon::Setup(const velorne::SummonType& Type, int32 InSlot)
{
	T = Type; Slot = InSlot; TypeId = UTF8_TO_TCHAR(Type.Id.c_str());
	Hp = MaxHp = Type.Hp;
	if (UMaterialInterface* M = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")))
	{
		UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(M, this);
		D->SetVectorParameterValue(TEXT("Color"), Type.Id == "Chasseur" ? FLinearColor(0.45f, 0.75f, 1.f) : (Type.Id == "Bouclier" ? FLinearColor(0.55f, 0.9f, 0.6f) : FLinearColor(0.85f, 0.6f, 1.f)));
		Body->SetMaterial(0, D);
	}
}

void AVelorneSummon::TakeHit(double Damage)
{
	if (Shield > 0.0) { const double A = FMath::Min(Shield, Damage); Shield -= A; Damage -= A; }
	Hp = FMath::Max(0.0, Hp - Damage);
}

int32 AVelorneSummon::NearestTarget(float MaxRange) const
{
	UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (!C) return INDEX_NONE;
	int32 Best = INDEX_NONE; float BestD = MaxRange;
	for (int32 i = 0; i < C->TargetCount(); ++i)
	{
		if (C->IsDead(i)) continue;
		const float D = FVector::Dist2D(C->TargetLocation(i), GetActorLocation());
		if (D < BestD) { BestD = D; Best = i; }
	}
	return Best;
}

bool AVelorneSummon::UseAbility()
{
	UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (!C || AbilityCd > 0.f || IsDead()) return false;
	if (T.Id == "Bouclier") { TauntT = 5.f; Shield = 30.0; AbilityCd = T.AbilityCooldown; return true; }   // provocation + bouclier
	const int32 Tg = NearestTarget(T.Id == "Mage" ? 320.f * SumPx : 450.f * SumPx);
	if (Tg == INDEX_NONE) return false;
	const FVector At = C->TargetLocation(Tg);
	if (T.Id == "Chasseur")
	{
		// tir perforant : tous les ennemis dans le couloir de 450 × 22 px
		const FVector Dir = (At - GetActorLocation()).GetSafeNormal2D();
		for (int32 i = 0; i < C->TargetCount(); ++i)
		{
			if (C->IsDead(i)) continue;
			const FVector R = C->TargetLocation(i) - GetActorLocation();
			const float Along = FVector::DotProduct(FVector(R.X, R.Y, 0.f), Dir);
			const float Side = FMath::Abs(FVector::CrossProduct(Dir, FVector(R.X, R.Y, 0.f)).Z);
			if (Along > 0.f && Along < 450.f * SumPx && Side < 22.f * SumPx) C->DamageFromAlly(i, 25.0);
		}
		DrawDebugLine(GetWorld(), GetActorLocation(), GetActorLocation() + Dir * 450.f * SumPx, FColor(120, 190, 255), false, 0.4f, 0, 6.f);
	}
	else
	{
		for (int32 i = 0; i < C->TargetCount(); ++i)
			if (!C->IsDead(i) && FVector::Dist2D(C->TargetLocation(i), At) < 110.f * SumPx) C->DamageFromAlly(i, 40.0);   // explosion
		DrawDebugSphere(GetWorld(), FVector(At.X, At.Y, GetActorLocation().Z), 110.f * SumPx, 16, FColor(220, 150, 255), false, 0.5f);
	}
	AbilityCd = T.AbilityCooldown;
	return true;
}

void AVelorneSummon::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	AbilityCd = FMath::Max(0.f, AbilityCd - DeltaSeconds); TauntT = FMath::Max(0.f, TauntT - DeltaSeconds);
	if (TauntT <= 0.f) Shield = 0.0;
	AttackT = FMath::Max(0.f, AttackT - DeltaSeconds);
	if (IsDead()) return;
	UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	APawn* Hero = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!C || !Hero) return;
	FVector P = GetActorLocation();
	const int32 Tg = NearestTarget(1200.f);
	FVector Goal;
	if (Tg != INDEX_NONE)
	{
		const FVector At = C->TargetLocation(Tg);
		const float D = FVector::Dist2D(At, P), Range = static_cast<float>(T.AttackRange) * SumPx;
		if (D <= Range + 40.f)
		{
			Goal = P;
			if (T.Ranged && D < 70.f * SumPx) Goal = P + (P - At).GetSafeNormal2D() * 100.f;   // garde ses distances
			if (AttackT <= 0.f)
			{
				AttackT = static_cast<float>(T.AttackInterval);
				if (T.AoeRadius > 0.0) { for (int32 i = 0; i < C->TargetCount(); ++i) if (!C->IsDead(i) && FVector::Dist2D(C->TargetLocation(i), At) < T.AoeRadius * SumPx) C->DamageFromAlly(i, T.Damage); }
				else C->DamageFromAlly(Tg, T.Damage, static_cast<float>(T.SlowOnHit));
				if (T.Ranged) DrawDebugLine(GetWorld(), P, FVector(At.X, At.Y, P.Z), FColor(255, 230, 150), false, 0.15f, 0, 3.f);
			}
		}
		else Goal = At;
	}
	else Goal = Hero->GetActorLocation() + Hero->GetActorRightVector() * (Slot == 0 ? -150.f : 150.f) - Hero->GetActorForwardVector() * 120.f;
	const FVector To = FVector(Goal.X - P.X, Goal.Y - P.Y, 0.f);
	if (To.Size() > 20.f) { P += To.GetSafeNormal() * FMath::Min(To.Size(), static_cast<float>(T.MoveSpeed) * SumPx * DeltaSeconds); SetActorRotation(To.Rotation()); }
	P.Z = Hero->GetActorLocation().Z - 40.f;
	SetActorLocation(P);
	if (TauntT > 0.f)   // provocation : chevrons au-dessus de l'invocation (aucun anneau autour d'elle, dossier du combat aérien)
	{
		const FVector Top = GetActorLocation() + FVector(0, 0, 170.f);
		DrawDebugLine(GetWorld(), Top + FVector(-30, 0, 20), Top, FColor(150, 230, 255), false, -1.f, 0, 3.f);
		DrawDebugLine(GetWorld(), Top, Top + FVector(30, 0, 20), FColor(150, 230, 255), false, -1.f, 0, 3.f);
	}
}
