// Ennemi vivant (P1Enemy + EnemyAI de Godot) : cerveau du noyau VelorneEnemyAI (testé hors d'Unreal), déplacement au sol,
// télégraphes dessinés, coups, projectiles et zones sur le héros, réapparition. Corps provisoire (forme simple).
#pragma once

#include "CoreMinimal.h"
#include "VelorneDummy.h"
#include "VelorneEnemyAI.h"
#include "VelorneEnemy.generated.h"

UCLASS()
class VELORNE_API AVelorneEnemy : public AVelorneDummy
{
	GENERATED_BODY()

public:
	AVelorneEnemy();
	/** Profil d'attaque (sinon déduit de l'identifiant : WILD_PROFILES). */
	UPROPERTY(EditAnywhere, Category = "Velorne") FString ProfileKind;
	/** Rayon de la zone sûre autour d'un point (village) : aucune poursuite dedans. */
	TFunction<bool(const FVector&)> SafeZone;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void OnTookDamage(double Damage) override;
	virtual void OnRespawned() override;

private:
	velorne::EnemyBrain Brain;
	velorne::EnemyHazards Hazards;
	FVector Home = FVector::ZeroVector;
	float HalfHeight = 90.f;
	float GroundZ(const FVector& At) const;
};
