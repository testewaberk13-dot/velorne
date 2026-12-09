// Animal du village de Brumeval : corps provisoire (forme simple teintée) piloté par le noyau VelorneBruAnimals.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VelorneCritter.generated.h"

class UStaticMeshComponent;

UCLASS()
class VELORNE_API AVelorneCritter : public AActor
{
	GENERATED_BODY()

public:
	AVelorneCritter();
	/** Forme (cm) et teinte selon l'espèce. */
	void Setup(const FVector& SizeCm, const FLinearColor& Tint);
	UPROPERTY(VisibleAnywhere, Category = "Velorne") UStaticMeshComponent* Body;
	float GroundZCm = 0.f;   // dernière hauteur du sol connue
};
