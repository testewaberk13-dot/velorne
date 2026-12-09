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
	/** Fiche de l'ennemi (table « ennemis ») : dégâts, vitesse, récompenses. */
	double BaseDamage = 10.0;
	int32 XpReward = 0, GoldMin = 0, GoldMax = 0;
	FString DisplayNameText() const { return DisplayName; }
	void SetDisplayName(const FString& N) { DisplayName = N; }
	/** Décalage vertical de l'étiquette (évite que les noms se chevauchent). */
	float LabelOffset = 0.f;
	/** Réapparition après la mort (secondes ; négatif = jamais). */
	float RespawnSeconds = 3.f;
	/** Temps écoulé depuis la mort (négatif = vivant). */
	float DeadTime = -1.f;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	/** Mannequin d'entraînement inoffensif : la maîtrise d'arme y progresse peu (anti-abus des dossiers d'armes). */
	virtual bool IsTrainingTarget() const { return true; }
	/** Appelé pour chaque coup reçu (arme ou sort). */
	virtual void OnTookDamage(double Damage) {}
	/** Appelé à la mort, puis à la réapparition. */
	virtual void OnDied() {}
	virtual void OnRespawned() {}
	void NotifyKill();

	UPROPERTY(VisibleAnywhere, Category = "Velorne")
	UStaticMeshComponent* Body;

private:
	FString DisplayName;
	bool bRewarded = false;
	TArray<TPair<double, float>> Numbers;   // dégâts affichés, temps restant
};
