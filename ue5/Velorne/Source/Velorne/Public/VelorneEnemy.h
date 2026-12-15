// Ennemi vivant (P1Enemy + EnemyAI de Godot) : cerveau du noyau VelorneEnemyAI (testé hors d'Unreal), déplacement au sol,
// télégraphes dessinés, coups, projectiles et zones sur le héros, réapparition. Corps provisoire (forme simple).
#pragma once

#include "CoreMinimal.h"
#include "VelorneDummy.h"
#include "VelorneEnemyAI.h"
#include "VelorneAirEnemy.h"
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
	/** En alerte ou en combat (le calme n'est pas revenu). */
	bool IsAlerted() const { return bAir ? (Air.St != velorne::AirBrain::S::Hover && Air.St != velorne::AirBrain::S::Return && Air.St != velorne::AirBrain::S::Dead)
		: (Brain.St != velorne::EnemyBrain::S::Patrol && Brain.St != velorne::EnemyBrain::S::Dead); }
	/** Ennemi volant (combat aérien V1.0) : rôle d'aerien_ennemis.json. */
	bool IsFlying() const { return bAir; }
	/** L'ennemi arme une attaque (télégraphe) : sert à l'alerte « Attaque ennemie ! » du HUD. */
	bool IsTelegraphing() const { return bAir ? Air.Telegraphing() : Brain.Telegraphing(); }
	/** Nom affiché à la place de celui de la fiche (chef de traque). */
	FString NameOverride;
	/** Multiplicateur des PV de la fiche (chef de traque : × 6). */
	float HpMult = 1.f;
	/** Rayon de détection (m) : la meute désorganisée ne détecte plus qu'à 2 m. */
	void SetDetect(double Meters) { Brain.Prof.Detect = Meters; Air.P.Detect = Meters; }
	double GetDetect() const { return bAir ? Air.P.Detect : Brain.Prof.Detect; }
	/** Déséquilibre l'ennemi (grappin : 0,5 s, comme EnemyAI.stagger de Godot). */
	void StaggerFor(double Seconds) { if (bAir) Air.Stagger(Seconds); else Brain.Stagger(Seconds, false); }
	/** Vrai si l'ennemi a reçu un coup dans la dernière demi-seconde (interrompt un signal d'alpha). */
	bool RecentlyHit() const { return GetWorld() && GetWorld()->GetTimeSeconds() - LastDamageTime < 0.5f; }

protected:
	virtual bool IsTrainingTarget() const override { return false; }
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void OnTookDamage(double Damage) override;
	virtual void OnRespawned() override;

private:
	velorne::EnemyBrain Brain;
	velorne::EnemyHazards Hazards;
	float LastDamageTime = -100.f;
	FVector Home = FVector::ZeroVector;
	float HalfHeight = 90.f;
	float GroundZ(const FVector& At) const;
	// combat aérien V1.0 : ennemis volants et tirs en 3D
	bool bAir = false;
	velorne::AirBrain Air;
	velorne::AirShots Shots3D;   // tirs en 3D (nom distinct du type : MSVC refuse un membre homonyme de sa classe)
	void TickAir(float DeltaSeconds, class UVelorneCombatSubsystem* Combat, class AVelorneCharacter* Hero);
	void StepAirShots(float DeltaSeconds, class AVelorneCharacter* Hero);
	void ApplyParry(const FString& R);
};
