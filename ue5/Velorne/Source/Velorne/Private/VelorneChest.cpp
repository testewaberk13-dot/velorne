#include "VelorneChest.h"
#include "VelorneNarrativeSubsystem.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

AVelorneChest::AVelorneChest()
{
	Box = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Coffre"));
	RootComponent = Box;
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (Cube.Succeeded()) Box->SetStaticMesh(Cube.Object);
	Box->SetWorldScale3D(FVector(0.8, 0.55, 0.5));
	Box->SetCollisionProfileName(TEXT("BlockAllDynamic"));
}

void AVelorneChest::BeginPlay()
{
	Super::BeginPlay();
	AddActorWorldOffset(FVector(0, 0, -75.f));   // posé au sol (le point d'apparition est 1 m au-dessus)
	if (UMaterialInterface* M = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")))
	{
		UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(M, this);
		D->SetVectorParameterValue(TEXT("Color"), IsOpened() ? FLinearColor(0.25f, 0.2f, 0.15f) : FLinearColor(0.75f, 0.55f, 0.15f));
		Box->SetMaterial(0, D);
	}
}

bool AVelorneChest::IsOpened() const
{
	const UVelorneNarrativeSubsystem* N = GetGameInstance() ? GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>() : nullptr;
	return N && N->HasFlag(TEXT("coffre_") + ChestId);
}

FString AVelorneChest::Open()
{
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	if (!N || IsOpened()) return FString();
	if (Gate) { const FString Refus = Gate(); if (!Refus.IsEmpty()) return TEXT("!") + Refus; }
	N->SetFlag(TEXT("coffre_") + ChestId);   // ouvert une fois pour toutes (sauvegardé avec la saga)
	TArray<FString> Got;
	for (const FString& It : Items)
	{
		N->Give(It, 1);
		Got.Add(It.StartsWith(TEXT("gold:")) ? FString::Printf(TEXT("%s or"), *It.Mid(5)) : It.Replace(TEXT("_"), TEXT(" ")));
	}
	if (UMaterialInstanceDynamic* D = Cast<UMaterialInstanceDynamic>(Box->GetMaterial(0))) D->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.25f, 0.2f, 0.15f));
	return FString::Join(Got, TEXT(", "));
}
