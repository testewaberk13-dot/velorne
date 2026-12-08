// Héros jouable (équivalent de la Phase 1 Godot validée par le créateur) : déplacement, course, saut, caméra épaule,
// visée (L2), attaque (R2) sur le noyau de combat, Magic Spin d'essai. Commandes créées dans le code (Enhanced Input),
// pour ne dépendre d'aucun fichier .uasset.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "VelorneCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UStaticMeshComponent;
class UInputAction;
class UInputMappingContext;

UCLASS()
class VELORNE_API AVelorneCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AVelorneCharacter();
	virtual void Tick(float DeltaSeconds) override;

	// Réglages repris de la Phase 1 Godot (mètres → centimètres).
	UPROPERTY(EditAnywhere, Category = "Velorne|Deplacement") float WalkSpeed = 450.f;
	UPROPERTY(EditAnywhere, Category = "Velorne|Deplacement") float SprintSpeed = 750.f;
	UPROPERTY(EditAnywhere, Category = "Velorne|Camera") float CameraDistance = 520.f;
	UPROPERTY(EditAnywhere, Category = "Velorne|Camera") float AimDistance = 260.f;
	UPROPERTY(EditAnywhere, Category = "Velorne|Camera") float Shoulder = 55.f;
	UPROPERTY(EditAnywhere, Category = "Velorne|Camera") float Fov = 70.f;
	UPROPERTY(EditAnywhere, Category = "Velorne|Camera") float AimFov = 52.f;
	UPROPERTY(EditAnywhere, Category = "Velorne|Combat") float AttackRange = 250.f;

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void PawnClientRestart() override;

	UPROPERTY(VisibleAnywhere, Category = "Velorne") USpringArmComponent* CameraBoom;
	UPROPERTY(VisibleAnywhere, Category = "Velorne") UCameraComponent* FollowCamera;
	UPROPERTY(VisibleAnywhere, Category = "Velorne") UStaticMeshComponent* Body;   // silhouette provisoire

private:
	void BuildInput();
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void SprintOn(const FInputActionValue& Value);
	void SprintOff(const FInputActionValue& Value);
	void AimOn(const FInputActionValue& Value);
	void AimOff(const FInputActionValue& Value);
	void Attack(const FInputActionValue& Value);
	void FireSpell(const FInputActionValue& Value);
	void MagicSpin(const FInputActionValue& Value);
	void SpawnTrainingDummies();

	UPROPERTY() UInputMappingContext* Mapping = nullptr;
	UPROPERTY() UInputAction* MoveAction = nullptr;
	UPROPERTY() UInputAction* LookAction = nullptr;
	UPROPERTY() UInputAction* JumpAction = nullptr;
	UPROPERTY() UInputAction* SprintAction = nullptr;
	UPROPERTY() UInputAction* AimAction = nullptr;
	UPROPERTY() UInputAction* AttackAction = nullptr;
	UPROPERTY() UInputAction* SpellAction = nullptr;
	UPROPERTY() UInputAction* SpinAction = nullptr;

	bool bAiming = false;
	float AttackCooldown = 0.f;
	int32 SpinsSinceEpic = 0;
	uint64 SpinSeed = 0;
};
