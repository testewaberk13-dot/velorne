// Créature invoquée (M04Creature / M05Creature) : suit le héros, attaque l'ennemi le plus proche (à distance pour le
// Chasseur et le Mage), capacité (Tir perforant, Provocation, Explosion). Corps provisoire.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VelorneSummons.h"
#include "VelorneSummon.generated.h"

class UStaticMeshComponent;

UCLASS()
class VELORNE_API AVelorneSummon : public AActor
{
	GENERATED_BODY()

public:
	AVelorneSummon();
	void Setup(const velorne::SummonType& Type, int32 InSlot);
	void TakeHit(double Damage);
	bool IsDead() const { return Hp <= 0.0; }
	int32 Slot = 0;
	FString TypeId;
	/** Capacité : renvoie vrai si elle a servi (une cible à portée). */
	bool UseAbility();
	float AbilityCd = 0.f;
	double Hp = 1, MaxHp = 1, Shield = 0;
	float TauntT = 0.f;

protected:
	virtual void Tick(float DeltaSeconds) override;
	UPROPERTY(VisibleAnywhere) UStaticMeshComponent* Body;

private:
	velorne::SummonType T{};
	float AttackT = 0.f;
	int32 NearestTarget(float MaxRange) const;
};
