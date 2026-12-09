#include "VelorneCritter.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

AVelorneCritter::AVelorneCritter()
{
	PrimaryActorTick.bCanEverTick = false;
	Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Corps"));
	RootComponent = Body;
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Sph(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (Sph.Succeeded()) Body->SetStaticMesh(Sph.Object);
	Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);   // décor vivant : ne bloque ni le héros ni les coups
	Body->SetCastShadow(false);
}

void AVelorneCritter::Setup(const FVector& SizeCm, const FLinearColor& Tint)
{
	Body->SetWorldScale3D(SizeCm / 100.f);   // la sphère de base mesure 100 cm
	if (UMaterialInterface* M = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")))
	{
		UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(M, this);
		D->SetVectorParameterValue(TEXT("Color"), Tint);
		Body->SetMaterial(0, D);
	}
}
