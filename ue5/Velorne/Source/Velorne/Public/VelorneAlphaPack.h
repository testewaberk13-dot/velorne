// Alpha de meute (PackAlpha de Godot, P12) côté Unreal : un monstre unique nommé et sa meute dans un territoire.
// Les règles (attaques, ordres, signal, renforts, aura) viennent du noyau VelornePack, testé hors d'Unreal.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VelornePack.h"
#include "VelorneAlphaPack.generated.h"

class AVelorneEnemy;
class AVelorneMonde;

UCLASS()
class VELORNE_API AVelorneAlphaPack : public AActor
{
	GENERATED_BODY()

public:
	AVelorneAlphaPack();
	/** Prépare l'alpha : définition, centre du repaire (cm) et taille du territoire (cm). */
	void Setup(AVelorneMonde* InMonde, const FString& AlphaId, const FVector& Lair, float TerritorySize);
	/** Place l'alpha (ou la meute secondaire s'il est déjà vaincu) et ses membres. */
	void SpawnPack();
	bool AlphaAlive() const { return State.Alive; }
	/** Acteurs à détruire avec la région. */
	TArray<AActor*> Everything() const;

protected:
	virtual void Tick(float DeltaSeconds) override;

private:
	AVelorneMonde* Monde = nullptr;
	velorne::PackState State;
	velorne::XorShiftRandom Rng{777};
	FVector Lair = FVector::ZeroVector;
	FBox2D Territory;
	UPROPERTY() AVelorneEnemy* Alpha = nullptr;
	UPROPERTY() TArray<AVelorneEnemy*> Members;
	void AddMember(float K);
	void OnAlphaDied();
	float AttackTimer = 3.f;
	float SignalCooldown = 8.f;
	bool bDeadHandled = false;
};
