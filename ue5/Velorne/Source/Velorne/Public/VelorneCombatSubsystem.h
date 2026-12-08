// Pont entre Unreal et le noyau de combat de Vélorne (Core/VelorneCombat.h, testé contre Godot).
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "VelorneCombatSubsystem.generated.h"

struct FVelorneCombatState;   // contient velorne::CombatWorld (défini dans le .cpp)

UCLASS()
class VELORNE_API UVelorneCombatSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	/** Enregistre une cible (PV, résistances par élément) ; renvoie son indice. */
	int32 AddTarget(const FVector& Location, double Hp, const TMap<FString, double>& Resistances, bool bBoss, bool bHeavy);
	/** Coup du héros sur une cible (formule du jeu : atk ou mag × multiplicateur × hasard 0,9–1,1, critique, résistances). */
	double Strike(int32 Target, const FVector& From, double Mult, bool bMagic, const FString& Element);
	/** Frappe innée d'une famille (rareté) + effet d'état (burn, slow, root, stun). */
	void InnateHit(int32 Target, const FVector& From, double Mult, const FString& Status, int32 FamilyTier, const FString& Element);
	/** Avance le temps du combat (brûlures, états). */
	void Step(float DeltaSeconds);

	double GetHp(int32 Target) const;
	double GetMaxHp(int32 Target) const;
	bool IsDead(int32 Target) const;
	/** Derniers dégâts infligés à la cible depuis l'appel précédent (pour l'affichage). */
	TArray<double> TakeNewDamage(int32 Target);

	/** Statistiques du héros (à terme : attributs du Gameplay Ability System). */
	void SetCasterStats(double Atk, double Mag, double Crit, double CritDmg);

private:
	TSharedPtr<FVelorneCombatState> State;
};
