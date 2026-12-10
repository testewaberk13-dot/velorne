#include "VelorneCompanion.h"
#include "VelorneCombatSubsystem.h"
#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

AVelorneCompanion::AVelorneCompanion()
{
	PrimaryActorTick.bCanEverTick = true;
	Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Corps"));
	RootComponent = Body;
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cone(TEXT("/Engine/BasicShapes/Cone.Cone"));
	if (Cone.Succeeded()) Body->SetStaticMesh(Cone.Object);
	Body->SetWorldScale3D(FVector(0.55, 0.55, 1.0));
	Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AVelorneCompanion::Setup(const velorne::CompanionDef& D)
{
	Def = D; CompanionId = UTF8_TO_TCHAR(D.Id.c_str());
	if (UMaterialInterface* M = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")))
	{
		UMaterialInstanceDynamic* Mi = UMaterialInstanceDynamic::Create(M, this);
		Mi->SetVectorParameterValue(TEXT("Color"), D.Ranged ? FLinearColor(0.85f, 0.7f, 0.35f) : FLinearColor(0.2f, 0.12f, 0.3f));   // couleur provisoire : archer doré, panthère sombre
		Body->SetMaterial(0, Mi);
	}
}

int32 AVelorneCompanion::NearestTarget(const FVector& From, float MaxRange) const
{
	UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (!C) return INDEX_NONE;
	int32 Best = INDEX_NONE; float BestD = MaxRange;
	for (int32 i = 0; i < C->TargetCount(); ++i)
	{
		if (C->IsDead(i)) continue;
		const float D = FVector::Dist2D(C->TargetLocation(i), From);
		if (D < BestD) { BestD = D; Best = i; }
	}
	return Best;
}

void AVelorneCompanion::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	AttackT = FMath::Max(0.f, AttackT - DeltaSeconds);
	UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	APawn* Hero = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!C || !Hero) return;
	FVector P = GetActorLocation();
	const FVector HP = Hero->GetActorLocation();
	if (FVector::Dist2D(P, HP) > 1700.f) { P = HP - Hero->GetActorForwardVector() * 150.f + Hero->GetActorRightVector() * 100.f; SetActorLocation(P); }   // rejoint le héros s'il est distancé
	// cible : Suivre = ennemi proche du héros ; Attaquer = le plus proche du compagnon ; Rester = seulement à portée
	int32 Tg = INDEX_NONE;
	if (Ord == velorne::Order::Follow) Tg = NearestTarget(HP, 850.f);
	else if (Ord == velorne::Order::Attack) Tg = NearestTarget(P, 1500.f);
	else Tg = NearestTarget(P, static_cast<float>(Def.Range));
	FVector Goal = P;
	if (Ord != velorne::Order::Stay) Goal = HP - Hero->GetActorForwardVector() * 140.f + Hero->GetActorRightVector() * (Def.Ranged ? -110.f : 110.f);
	float Speed = static_cast<float>(Def.MoveSpeed);
	if (Tg != INDEX_NONE)
	{
		const FVector At = C->TargetLocation(Tg);
		const float D = FVector::Dist2D(At, P);
		if (D <= static_cast<float>(Def.Range))
		{
			if (Ord != velorne::Order::Stay) Goal = P;
			if (AttackT <= 0.f)
			{
				AttackT = static_cast<float>(Def.Cooldown);
				const double Roll = 0.85 + 0.3 * FMath::FRand();
				C->DamageFromAlly(Tg, velorne::CompanionDamage(Def, HeroLevel, Bond) * Roll);
				if (Def.Ranged) DrawDebugLine(GetWorld(), P + FVector(0, 0, 90.f), FVector(At.X, At.Y, P.Z + 90.f), FColor(232, 216, 160), false, 0.2f, 0, 3.f);
				else DrawDebugSphere(GetWorld(), At, 60.f, 8, FColor(120, 60, 160), false, 0.2f);
			}
			if (Def.Ranged && D < 260.f && Ord != velorne::Order::Stay) Goal = P + (P - At).GetSafeNormal2D() * 200.f;   // l'archer garde ses distances
		}
		else if (Ord != velorne::Order::Stay) { Goal = At; Speed *= 1.15f; }
	}
	const FVector To(Goal.X - P.X, Goal.Y - P.Y, 0.f);
	if (To.Size() > 60.f) { P += To.GetSafeNormal() * FMath::Min(To.Size(), Speed * DeltaSeconds); SetActorRotation(To.Rotation()); }
	P.Z = HP.Z - 40.f;
	SetActorLocation(P);
}
