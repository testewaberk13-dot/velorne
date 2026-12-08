// Mannequin d'entraînement : cible du noyau de combat, statistiques lues dans la table des ennemis.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VelorneDummy.generated.h"

class UStaticMeshComponent;

UCLASS()
class VELORNE_API AVelorneDummy : public AActor
{
	GENERATED_BODY()

public:
	AVelorneDummy();

	/** Identifiant de l'ennemi dans la table « ennemis » (PV, résistances, boss). */
	UPROPERTY(EditAnywhere, Category = "Velorne")
	FString EnemyId = TEXT("wolf_brute");

	int32 CombatIndex = INDEX_NONE;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(VisibleAnywhere, Category = "Velorne")
	UStaticMeshComponent* Body;

private:
	FString DisplayName;
	TArray<TPair<double, float>> Numbers;   // dégâts affichés, temps restant
};
