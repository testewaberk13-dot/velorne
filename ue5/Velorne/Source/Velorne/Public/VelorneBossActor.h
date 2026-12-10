// Boss Vaelor (prototype vertical, dossier PvE v1.2 E1) : le cerveau vient du noyau C++ testé hors d'Unreal (VelorneBoss).
// Le corps est provisoire (forme simple). Les volumes de danger sont dessinés en debug.
#pragma once

#include "CoreMinimal.h"
#include "VelorneDummy.h"
#include "VelorneBoss.h"
#include "VelorneRandom.h"
#include "VelorneDragonArena.h"
#include "VelorneAirBoss.h"
#include "VelorneBossActor.generated.h"

UCLASS()
class VELORNE_API AVelorneBoss : public AVelorneDummy
{
	GENERATED_BODY()

public:
	AVelorneBoss();
	virtual ~AVelorneBoss() override;

	/** Fichier du boss dans Content/Data/boss. */
	UPROPERTY(EditAnywhere, Category = "Velorne")
	FString BossFile = TEXT("vaelor.json");

	/** Nombre de coups reçus par le héros (en attendant les points de vie du héros). */
	int32 HitsOnHero = 0;

	/** Phase courante du boss (0 si le cerveau n'est pas prêt) : affichée par le HUD, jamais inventée. */
	int32 CurrentPhase() const;

protected:
	virtual bool IsTrainingTarget() const override { return false; }
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	FVector ArenaOrigin = FVector::ZeroVector;
	TUniquePtr<velorne::boss::BossDef> Def;
	TUniquePtr<velorne::XorShiftRandom> Random;
	TUniquePtr<velorne::boss::Cerveau> Brain;
	FString LastHit;
	float LastHitTime = -10.f;
	bool bBossRewarded = false;
	/** Dragons légendaires : ombres, sol brûlant, plongée, courants, paratonnerres, charge statique, vent. */
	velorne::DragonArena Arena;
	const void* LastPattern = nullptr;
	/** Combat aérien V1.0 : phases en vol, plongée, contre, riposte anti-aérienne (boss_aerien.json). */
	velorne::AirBossLayer AirLayer;
	bool bAirLayer = false;
	FVector2D AirOffset = FVector2D::ZeroVector;   // décalage visuel après une plongée (revient en douceur)
	double HeroAltitude() const;
};
