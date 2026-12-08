#include "VelorneCharacter.h"
#include "VelorneCombatSubsystem.h"
#include "VelorneDummy.h"
#include "VelorneSpin.h"
#include "VelorneRandom.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "EngineUtils.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/Engine.h"
#include "Engine/LocalPlayer.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "UObject/ConstructorHelpers.h"

AVelorneCharacter::AVelorneCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	GetCapsuleComponent()->InitCapsuleSize(40.f, 90.f);
	bUseControllerRotationYaw = false;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	UCharacterMovementComponent* Move = GetCharacterMovement();
	Move->bOrientRotationToMovement = true;
	Move->RotationRate = FRotator(0.f, 720.f, 0.f);
	Move->MaxWalkSpeed = WalkSpeed;
	Move->JumpZVelocity = 750.f;
	Move->AirControl = 0.35f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = CameraDistance;
	CameraBoom->SocketOffset = FVector(0.f, Shoulder, 60.f);   // caméra épaule (D-004)
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->bEnableCameraLag = true;
	CameraBoom->CameraLagSpeed = 12.f;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
	FollowCamera->FieldOfView = Fov;

	Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	Body->SetupAttachment(RootComponent);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Capsule(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (Capsule.Succeeded()) Body->SetStaticMesh(Capsule.Object);
	Body->SetRelativeScale3D(FVector(0.6f, 0.6f, 1.8f));
	Body->SetRelativeLocation(FVector(0.f, 0.f, -90.f + 90.f));
	Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AVelorneCharacter::BeginPlay()
{
	Super::BeginPlay();
	SpinSeed = static_cast<uint64>(FDateTime::Now().GetTicks());
	if (UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>())
		Combat->SetCasterStats(30.0, 40.0, 0.05, 1.6);   // valeurs du héros de la Phase 1 Godot (p1_combat_bridge.gd)
	SpawnTrainingDummies();
	if (GEngine)
		GEngine->AddOnScreenDebugMessage(-1, 12.f, FColor::Cyan,
			TEXT("Vélorne (UE5) — ZQSD/flèches ou stick gauche : bouger · souris/stick droit : caméra · Maj/L3 : courir · Espace/Croix : sauter · clic droit/L2 : viser · clic gauche/R2 : frapper · F/R1 : sort de Feu · P/Options : Magic Spin"));
}

void AVelorneCharacter::SpawnTrainingDummies()
{
	if (TActorIterator<AVelorneDummy>(GetWorld())) return;   // déjà présents dans la carte
	const FVector Fwd = GetActorForwardVector(); const FVector Right = GetActorRightVector();
	const TCHAR* Ids[] = {TEXT("wolf_brute"), TEXT("boss_cote"), TEXT("wolf_brute")};
	for (int32 i = 0; i < 3; ++i)
	{
		const FVector At = GetActorLocation() + Fwd * 600.f + Right * (i - 1) * 300.f;
		AVelorneDummy* D = GetWorld()->SpawnActorDeferred<AVelorneDummy>(AVelorneDummy::StaticClass(), FTransform(At));
		if (D) { D->EnemyId = Ids[i]; D->FinishSpawning(FTransform(At)); }
	}
}

void AVelorneCharacter::BuildInput()
{
	if (Mapping) return;
	Mapping = NewObject<UInputMappingContext>(this, TEXT("VelorneCommandes"));
	auto MakeAction = [this](const TCHAR* Name, EInputActionValueType Type) {
		UInputAction* A = NewObject<UInputAction>(this, Name); A->ValueType = Type; return A;
	};
	MoveAction = MakeAction(TEXT("Bouger"), EInputActionValueType::Axis2D);
	LookAction = MakeAction(TEXT("Regarder"), EInputActionValueType::Axis2D);
	JumpAction = MakeAction(TEXT("Sauter"), EInputActionValueType::Boolean);
	SprintAction = MakeAction(TEXT("Courir"), EInputActionValueType::Boolean);
	AimAction = MakeAction(TEXT("Viser"), EInputActionValueType::Boolean);
	AttackAction = MakeAction(TEXT("Frapper"), EInputActionValueType::Boolean);
	SpellAction = MakeAction(TEXT("Sort"), EInputActionValueType::Boolean);
	SpinAction = MakeAction(TEXT("MagicSpin"), EInputActionValueType::Boolean);

	// Clavier : avant/arrière sur Y, gauche/droite sur X (ZQSD pour clavier français, WASD et flèches aussi).
	auto MapDir = [this](const FKey& Key, bool bSwizzle, bool bNegate) {
		FEnhancedActionKeyMapping& M = Mapping->MapKey(MoveAction, Key);
		if (bSwizzle) { UInputModifierSwizzleAxis* S = NewObject<UInputModifierSwizzleAxis>(this); S->Order = EInputAxisSwizzle::YXZ; M.Modifiers.Add(S); }
		if (bNegate) { M.Modifiers.Add(NewObject<UInputModifierNegate>(this)); }
	};
	for (const FKey& K : {EKeys::Z, EKeys::W, EKeys::Up}) MapDir(K, true, false);
	for (const FKey& K : {EKeys::S, EKeys::Down}) MapDir(K, true, true);
	for (const FKey& K : {EKeys::D, EKeys::Right}) MapDir(K, false, false);
	for (const FKey& K : {EKeys::Q, EKeys::A, EKeys::Left}) MapDir(K, false, true);
	Mapping->MapKey(MoveAction, EKeys::Gamepad_Left2D);
	{
		Mapping->MapKey(LookAction, EKeys::Mouse2D);
		FEnhancedActionKeyMapping& Pad = Mapping->MapKey(LookAction, EKeys::Gamepad_Right2D);
		UInputModifierScalar* Speed = NewObject<UInputModifierScalar>(this); Speed->Scalar = FVector(2.6, 2.6, 1.0); Pad.Modifiers.Add(Speed);
		UInputModifierNegate* InvY = NewObject<UInputModifierNegate>(this); InvY->bX = false; InvY->bY = true; InvY->bZ = false; Pad.Modifiers.Add(InvY);
	}
	Mapping->MapKey(JumpAction, EKeys::SpaceBar);           Mapping->MapKey(JumpAction, EKeys::Gamepad_FaceButton_Bottom);
	Mapping->MapKey(SprintAction, EKeys::LeftShift);        Mapping->MapKey(SprintAction, EKeys::Gamepad_LeftThumbstick);   // L3 (D-004)
	Mapping->MapKey(AimAction, EKeys::RightMouseButton);    Mapping->MapKey(AimAction, EKeys::Gamepad_LeftTrigger);         // L2 (D-004)
	Mapping->MapKey(AttackAction, EKeys::LeftMouseButton);  Mapping->MapKey(AttackAction, EKeys::Gamepad_RightTrigger);     // R2
	Mapping->MapKey(SpellAction, EKeys::F);                 Mapping->MapKey(SpellAction, EKeys::Gamepad_RightShoulder);     // R1
	Mapping->MapKey(SpinAction, EKeys::P);                  Mapping->MapKey(SpinAction, EKeys::Gamepad_Special_Right);      // Options
}

void AVelorneCharacter::PawnClientRestart()
{
	Super::PawnClientRestart();
	BuildInput();
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
		if (UEnhancedInputLocalPlayerSubsystem* Sub = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			Sub->ClearAllMappings();
			Sub->AddMappingContext(Mapping, 0);
		}
}

void AVelorneCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	BuildInput();
	UEnhancedInputComponent* In = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!In)
	{
		UE_LOG(LogTemp, Error, TEXT("Vélorne : Enhanced Input n'est pas actif (voir Config/DefaultInput.ini)."));
		return;
	}
	In->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AVelorneCharacter::Move);
	In->BindAction(LookAction, ETriggerEvent::Triggered, this, &AVelorneCharacter::Look);
	In->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
	In->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
	In->BindAction(SprintAction, ETriggerEvent::Started, this, &AVelorneCharacter::SprintOn);
	In->BindAction(SprintAction, ETriggerEvent::Completed, this, &AVelorneCharacter::SprintOff);
	In->BindAction(AimAction, ETriggerEvent::Started, this, &AVelorneCharacter::AimOn);
	In->BindAction(AimAction, ETriggerEvent::Completed, this, &AVelorneCharacter::AimOff);
	In->BindAction(AttackAction, ETriggerEvent::Started, this, &AVelorneCharacter::Attack);
	In->BindAction(SpellAction, ETriggerEvent::Started, this, &AVelorneCharacter::FireSpell);
	In->BindAction(SpinAction, ETriggerEvent::Started, this, &AVelorneCharacter::MagicSpin);
}

void AVelorneCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D V = Value.Get<FVector2D>();
	if (!Controller) return;
	const FRotator Yaw(0.f, Controller->GetControlRotation().Yaw, 0.f);
	AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::X), V.Y);
	AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::Y), V.X);
}

void AVelorneCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D V = Value.Get<FVector2D>();
	AddControllerYawInput(V.X);
	AddControllerPitchInput(-V.Y);
}

void AVelorneCharacter::SprintOn(const FInputActionValue&) { GetCharacterMovement()->MaxWalkSpeed = SprintSpeed; }
void AVelorneCharacter::SprintOff(const FInputActionValue&) { GetCharacterMovement()->MaxWalkSpeed = WalkSpeed; }
void AVelorneCharacter::AimOn(const FInputActionValue&) { bAiming = true; GetCharacterMovement()->bOrientRotationToMovement = false; bUseControllerRotationYaw = true; }
void AVelorneCharacter::AimOff(const FInputActionValue&) { bAiming = false; GetCharacterMovement()->bOrientRotationToMovement = true; bUseControllerRotationYaw = false; }

void AVelorneCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	AttackCooldown = FMath::Max(0.f, AttackCooldown - DeltaSeconds);
	if (UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>()) Combat->Step(DeltaSeconds);
	// visée : caméra plus proche, plus décalée, champ plus étroit (comme la caméra Godot)
	const float K = FMath::Min(1.f, DeltaSeconds * 8.f);
	CameraBoom->TargetArmLength = FMath::Lerp(CameraBoom->TargetArmLength, bAiming ? AimDistance : CameraDistance, K);
	CameraBoom->SocketOffset.Y = FMath::Lerp(CameraBoom->SocketOffset.Y, Shoulder * (bAiming ? 1.6f : 1.f), K);
	FollowCamera->FieldOfView = FMath::Lerp(FollowCamera->FieldOfView, bAiming ? AimFov : Fov, K);
}

void AVelorneCharacter::Attack(const FInputActionValue&)
{
	if (AttackCooldown > 0.f) return;
	AttackCooldown = 0.45f;
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (!Combat) return;
	for (TActorIterator<AVelorneDummy> It(GetWorld()); It; ++It)
	{
		const FVector To = It->GetActorLocation() - GetActorLocation();
		if (To.Size2D() <= AttackRange && FVector::DotProduct(To.GetSafeNormal2D(), GetActorForwardVector()) > 0.3f)
			Combat->Strike(It->CombatIndex, GetActorLocation(), 1.0, false, TEXT("physique"));
	}
}

void AVelorneCharacter::FireSpell(const FInputActionValue&)
{
	// Frappe innée de la famille Feu (rareté 3 dans les données) avec brûlure, sur la cible la plus proche devant le héros.
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (!Combat) return;
	AVelorneDummy* Best = nullptr; float BestD = 1800.f;
	for (TActorIterator<AVelorneDummy> It(GetWorld()); It; ++It)
	{
		const FVector To = It->GetActorLocation() - GetActorLocation();
		if (!Combat->IsDead(It->CombatIndex) && To.Size() < BestD && FVector::DotProduct(To.GetSafeNormal2D(), FollowCamera->GetForwardVector().GetSafeNormal2D()) > 0.5f) { Best = *It; BestD = To.Size(); }
	}
	if (Best) Combat->InnateHit(Best->CombatIndex, GetActorLocation(), 1.2, TEXT("burn"), 3, TEXT("feu"));
}

void AVelorneCharacter::MagicSpin(const FInputActionValue&)
{
	velorne::SpinRules Rules;   // taux canon 5/25/35/25/10, garantie au 5e tirage, double magie 0,5 %
	velorne::XorShiftRandom Rng(++SpinSeed * 0x9E3779B97F4A7C15ull);
	const velorne::SpinResult R = Rules.Spin(Rng, SpinsSinceEpic);
	SpinsSinceEpic = R.Since;
	FString Msg = FString::Printf(TEXT("Magic Spin : %s%s"), UTF8_TO_TCHAR(velorne::SpinRules::TierName(R.Tier)), R.Forced ? TEXT(" (garantie)") : TEXT(""));
	if (R.Double) Msg += FString::Printf(TEXT(" + double magie : %s"), UTF8_TO_TCHAR(velorne::SpinRules::TierName(R.Tier2)));
	if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 6.f, R.Tier >= 4 ? FColor::Yellow : FColor::White, Msg);
}
