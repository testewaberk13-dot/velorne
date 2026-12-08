#include "VelorneNpc.h"
#include "VelorneNarrativeSubsystem.h"
#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/GameInstance.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

AVelorneNpc::AVelorneNpc()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickInterval = 0.1f;
	Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Corps"));
	RootComponent = Body;
	Head = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Tete"));
	Head->SetupAttachment(Body);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cyl(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Sph(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (Cyl.Succeeded()) Body->SetStaticMesh(Cyl.Object);
	if (Sph.Succeeded()) Head->SetStaticMesh(Sph.Object);
	Body->SetWorldScale3D(FVector(0.5, 0.5, 1.5));
	Head->SetRelativeLocation(FVector(0, 0, 62)); Head->SetRelativeScale3D(FVector(0.6, 0.6, 0.22));
	Body->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	Head->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AVelorneNpc::BeginPlay()
{
	Super::BeginPlay();
	// teinte selon le rôle (garde, marchand, saga) : repère visuel en attendant les vrais modèles
	if (UMaterialInterface* M = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")))
	{
		UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(M, this);
		const FLinearColor C = Look.Contains(TEXT("guard")) ? FLinearColor(0.35f, 0.4f, 0.55f) : (Role == TEXT("shop") ? FLinearColor(0.6f, 0.45f, 0.2f) : (!Saga.IsEmpty() ? FLinearColor(0.55f, 0.25f, 0.6f) : FLinearColor(0.5f, 0.42f, 0.34f)));
		D->SetVectorParameterValue(TEXT("Color"), C);
		Body->SetMaterial(0, D);
		UMaterialInstanceDynamic* H = UMaterialInstanceDynamic::Create(M, this); H->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.85f, 0.7f, 0.55f)); Head->SetMaterial(0, H);
	}
}

TArray<FString> AVelorneNpc::Keys() const
{
	TArray<FString> K;
	if (!NpcKey.IsEmpty()) K.Add(NpcKey);
	K.Add(NpcName);
	if (!RegionId.IsEmpty()) K.Add(RegionId + TEXT("_") + NpcName.ToLower().Replace(TEXT(" "), TEXT("_")).Left(24));
	return K;
}

void AVelorneNpc::Talk()
{
	if (UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>())
	{
		N->Notify(TEXT("talk"), NpcKey.IsEmpty() ? NpcName : NpcKey);
		N->Talk(Keys(), NpcName, Where.IsEmpty() ? RegionId : Where);
	}
}

void AVelorneNpc::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	SetActorHiddenInGame(!bShown);
	APawn* P = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!bShown || !P || FVector::Dist(P->GetActorLocation(), GetActorLocation()) > 1800.f) return;
	DrawDebugString(GetWorld(), GetActorLocation() + FVector(0, 0, 150), NpcName, nullptr, FColor(255, 235, 180), 0.12f, true);
}
