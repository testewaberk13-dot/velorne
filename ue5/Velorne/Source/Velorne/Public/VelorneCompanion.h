// Compagnon IA (Kaël l'archer, panthère d'ombre) : suit le héros, attaque les ennemis, ne meurt pas (règle du jeu 3D). Corps provisoire.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VelorneCamp.h"
#include "VelorneCompanion.generated.h"

class UStaticMeshComponent;

UCLASS()
class VELORNE_API AVelorneCompanion : public AActor
{
	GENERATED_BODY()

public:
	AVelorneCompanion();
	void Setup(const velorne::CompanionDef& Def);
	FString CompanionId;
	/** Ordre (suivre, attaquer, rester) et niveau de lien, mis à jour par le héros. */
	velorne::Order Ord = velorne::Order::Follow;
	int32 Bond = 1;
	int32 HeroLevel = 1;

protected:
	virtual void Tick(float DeltaSeconds) override;
	UPROPERTY(VisibleAnywhere) UStaticMeshComponent* Body;

private:
	velorne::CompanionDef Def{};
	float AttackT = 0.f;
	int32 NearestTarget(const FVector& From, float MaxRange) const;
};
