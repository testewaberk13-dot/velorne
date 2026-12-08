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
class UAnimSequence;
class AVelorneDummy;
class USkeletalMeshComponent;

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

	// Apparence (création de personnage) : réglages du corps → formes MakeHuman, et coiffure.
	UPROPERTY(EditAnywhere, Category = "Velorne|Apparence") float Genre = 1.f;
	UPROPERTY(EditAnywhere, Category = "Velorne|Apparence") float Age = 0.55f;
	UPROPERTY(EditAnywhere, Category = "Velorne|Apparence") float Muscle = 0.6f;
	UPROPERTY(EditAnywhere, Category = "Velorne|Apparence") float Poids = 0.5f;
	UPROPERTY(EditAnywhere, Category = "Velorne|Apparence") float Taille = 0.55f;
	UPROPERTY(EditAnywhere, Category = "Velorne|Apparence") FString Coiffure = TEXT("short02");

	/** Applique les réglages du corps aux formes du maillage (corps et cheveux). */
	UFUNCTION(BlueprintCallable, Category = "Velorne|Apparence")
	void ApplyAppearance();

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
	void HeavyAttack(const FInputActionValue& Value);
	void NextWeapon(const FInputActionValue& Value);
	void FireSpell(const FInputActionValue& Value);
	void SpellSlotKey(const FInputActionValue& Value);
	void SpellSelect(const FInputActionValue& Value);
	void CastSlot(int32 Slot);
	void DoAttack(bool bHeavy);
	float AimYaw() const;
	AVelorneDummy* FindAimTarget(float MaxDistance) const;
	void MagicSpin(const FInputActionValue& Value);
	void SpawnTrainingDummies();
	void SetupHumanMesh();
	void UpdateAnimation(float DeltaSeconds);
	void PlayAnim(const FString& Name, bool bLoop, float Rate = 1.f);

	UPROPERTY() UInputMappingContext* Mapping = nullptr;
	UPROPERTY() UInputAction* MoveAction = nullptr;
	UPROPERTY() UInputAction* LookAction = nullptr;
	UPROPERTY() UInputAction* JumpAction = nullptr;
	UPROPERTY() UInputAction* SprintAction = nullptr;
	UPROPERTY() UInputAction* AimAction = nullptr;
	UPROPERTY() UInputAction* AttackAction = nullptr;
	UPROPERTY() UInputAction* SpellAction = nullptr;
	UPROPERTY() UInputAction* SpinAction = nullptr;
	UPROPERTY() UInputAction* HeavyAction = nullptr;
	UPROPERTY() UInputAction* WeaponAction = nullptr;
	UPROPERTY() UInputAction* SlotKeyAction = nullptr;
	UPROPERTY() UInputAction* SlotSelectAction = nullptr;
	int32 SelectedSlot = 1;   // sort de Feu choisi pour R1 (1 à 10)

	UPROPERTY() USkeletalMeshComponent* Hair = nullptr;
	UPROPERTY() TMap<FString, UAnimSequence*> Anims;
	FString CurrentAnim;
	float ActionTime = 0.f;   // durée restante d'une animation d'attaque jouée une fois
	bool bHumanMesh = false;
	bool bAiming = false;
	float AttackCooldown = 0.f;
	int32 SpinsSinceEpic = 0;
	uint64 SpinSeed = 0;
};
