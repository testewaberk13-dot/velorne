#include "VelorneCharacter.h"
#include "VelorneCombatSubsystem.h"
#include "VelorneDummy.h"
#include "VelorneBossActor.h"
#include "VelorneSpin.h"
#include "VelorneAppearance.h"
#include "Misc/DateTime.h"
#include "Animation/AnimSequence.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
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
	SetupHumanMesh();
	if (UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>())
	{
		Combat->SetCasterStats(30.0, 40.0, 0.05, 1.6);   // valeurs du héros de la Phase 1 Godot (p1_combat_bridge.gd)
		Combat->EquipStyle(TEXT("epee"));                 // puis l'arme fixe l'attaque et le critique (WeaponStyleSystem.equip)
	}
	SpawnTrainingDummies();
	if (GEngine)
		GEngine->AddOnScreenDebugMessage(-1, 12.f, FColor::Cyan,
			TEXT("Velorne (UE5) - ZQSD/fleches ou stick gauche : bouger | souris/stick droit : camera | Maj/L3 : courir | Espace/Croix : sauter | clic droit/L2 : viser | clic gauche/R2 : frapper | E/Triangle : coup lourd | Tab/Croix droite : changer d'arme | 1-0 : sorts de Feu, F/R1 : sort choisi (croix haut/bas) | P/Options : Magic Spin"));
}

static const TCHAR* HumainDir = TEXT("/Game/Personnages/Humain/");

void AVelorneCharacter::SetupHumanMesh()
{
	// Vrai personnage (MakeHuman CC0 + capture de mouvement CMU), importé par Outils/importer_personnage.bat.
	USkeletalMesh* Corps = LoadObject<USkeletalMesh>(nullptr, *FString::Printf(TEXT("%sVelorne_Corps.Velorne_Corps"), HumainDir));
	if (!Corps) return;   // pas encore importé : la silhouette provisoire reste affichée
	bHumanMesh = true;
	GetMesh()->SetSkeletalMesh(Corps);
	GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -90.f));   // pieds au bas de la capsule
	GetMesh()->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));  // l'avant du modèle vers l'avant du personnage
	Body->SetVisibility(false);
	const FString HairPath = FString::Printf(TEXT("%sCheveux/Velorne_Cheveux_%s.Velorne_Cheveux_%s"), HumainDir, *Coiffure, *Coiffure);
	if (USkeletalMesh* HairMesh = LoadObject<USkeletalMesh>(nullptr, *HairPath))
	{
		Hair = NewObject<USkeletalMeshComponent>(this, TEXT("Cheveux"));
		Hair->SetupAttachment(GetMesh());
		Hair->RegisterComponent();
		Hair->SetSkeletalMesh(HairMesh);
		Hair->SetMasterPoseComponent(GetMesh());   // suit le squelette du corps
	}
	for (const TCHAR* Name : {TEXT("repos"), TEXT("marche"), TEXT("course"), TEXT("garde"), TEXT("attaque"), TEXT("attaque2")})
		if (UAnimSequence* A = LoadObject<UAnimSequence>(nullptr, *FString::Printf(TEXT("%sAnimations/A_%s.A_%s"), HumainDir, Name, Name))) Anims.Add(Name, A);
	ApplyAppearance();
	PlayAnim(TEXT("repos"), true);
}

void AVelorneCharacter::ApplyAppearance()
{
	if (!bHumanMesh) return;
	velorne::AppearanceSettings S;
	S.Genre = Genre; S.Age = Age; S.Muscle = Muscle; S.Poids = Poids; S.Taille = Taille;
	for (const auto& W : velorne::MorphWeights(S))
	{
		const FName Morph(UTF8_TO_TCHAR(W.first.c_str()));
		GetMesh()->SetMorphTarget(Morph, static_cast<float>(W.second));
		if (Hair) Hair->SetMorphTarget(Morph, static_cast<float>(W.second));
	}
}

void AVelorneCharacter::PlayAnim(const FString& Name, bool bLoop, float Rate)
{
	if (!bHumanMesh || CurrentAnim == Name) { if (bHumanMesh) GetMesh()->SetPlayRate(Rate); return; }
	UAnimSequence** A = Anims.Find(Name);
	if (!A || !*A) return;
	GetMesh()->PlayAnimation(*A, bLoop);
	GetMesh()->SetPlayRate(Rate);
	CurrentAnim = Name;
}

void AVelorneCharacter::UpdateAnimation(float DeltaSeconds)
{
	if (!bHumanMesh) return;
	if (ActionTime > 0.f) { ActionTime -= DeltaSeconds; return; }   // une attaque se joue jusqu'au bout
	const float Speed = GetVelocity().Size2D();
	if (Speed > 520.f) PlayAnim(TEXT("course"), true, Speed / 700.f);
	else if (Speed > 15.f) PlayAnim(TEXT("marche"), true, FMath::Max(0.6f, Speed / 450.f));
	else PlayAnim(bAiming ? TEXT("garde") : TEXT("repos"), true);
}

void AVelorneCharacter::SpawnTrainingDummies()
{
	// Prototype de boss (Vaelor, dossier PvE v1.2) : placé loin devant, s'il n'est pas déjà dans la carte.
	if (!TActorIterator<AVelorneBoss>(GetWorld()))
	{
		// Deux arènes provisoires : Vaelor droit devant, Grakhul sur la gauche (à 25 m l'un de l'autre).
		const TCHAR* Files[] = {TEXT("vaelor.json"), TEXT("grakhul.json")};
		const FVector Spots[] = {GetActorForwardVector() * 1800.f, GetActorForwardVector() * 1800.f - GetActorRightVector() * 2500.f};
		for (int32 b = 0; b < 2; ++b)
		{
			const FTransform At(GetActorLocation() + Spots[b]);
			AVelorneBoss* Boss = GetWorld()->SpawnActorDeferred<AVelorneBoss>(AVelorneBoss::StaticClass(), At);
			if (Boss) { Boss->BossFile = Files[b]; if (b == 1) Boss->EnemyId = TEXT("boss_orc_chief"); Boss->FinishSpawning(At); }
		}
	}
	for (TActorIterator<AVelorneDummy> It(GetWorld()); It; ++It) if (!It->IsA<AVelorneBoss>()) return;   // mannequins déjà présents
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
	HeavyAction = MakeAction(TEXT("CoupLourd"), EInputActionValueType::Boolean);
	WeaponAction = MakeAction(TEXT("ChangerArme"), EInputActionValueType::Boolean);
	SlotKeyAction = MakeAction(TEXT("SortNumero"), EInputActionValueType::Axis1D);
	SlotSelectAction = MakeAction(TEXT("ChoisirSort"), EInputActionValueType::Axis1D);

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
	Mapping->MapKey(HeavyAction, EKeys::E);                 Mapping->MapKey(HeavyAction, EKeys::Gamepad_FaceButton_Top);    // Triangle
	Mapping->MapKey(WeaponAction, EKeys::Tab);              Mapping->MapKey(WeaponAction, EKeys::Gamepad_DPad_Right);
	// touches 1 à 0 : la valeur de l'action donne le numéro du sort (1..10)
	const FKey Numbers[10] = {EKeys::One, EKeys::Two, EKeys::Three, EKeys::Four, EKeys::Five, EKeys::Six, EKeys::Seven, EKeys::Eight, EKeys::Nine, EKeys::Zero};
	for (int32 i = 0; i < 10; ++i)
	{
		FEnhancedActionKeyMapping& M = Mapping->MapKey(SlotKeyAction, Numbers[i]);
		UInputModifierScalar* Sc = NewObject<UInputModifierScalar>(this); Sc->Scalar = FVector(i + 1, 1.0, 1.0); M.Modifiers.Add(Sc);
	}
	Mapping->MapKey(SlotSelectAction, EKeys::Gamepad_DPad_Up);
	{
		FEnhancedActionKeyMapping& Down = Mapping->MapKey(SlotSelectAction, EKeys::Gamepad_DPad_Down);
		Down.Modifiers.Add(NewObject<UInputModifierNegate>(this));
	}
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
	In->BindAction(HeavyAction, ETriggerEvent::Started, this, &AVelorneCharacter::HeavyAttack);
	In->BindAction(WeaponAction, ETriggerEvent::Started, this, &AVelorneCharacter::NextWeapon);
	In->BindAction(SlotKeyAction, ETriggerEvent::Started, this, &AVelorneCharacter::SpellSlotKey);
	In->BindAction(SlotSelectAction, ETriggerEvent::Started, this, &AVelorneCharacter::SpellSelect);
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
	UpdateAnimation(DeltaSeconds);
	if (UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>()) Combat->Step(DeltaSeconds);
	// visée : caméra plus proche, plus décalée, champ plus étroit (comme la caméra Godot)
	const float K = FMath::Min(1.f, DeltaSeconds * 8.f);
	CameraBoom->TargetArmLength = FMath::Lerp(CameraBoom->TargetArmLength, bAiming ? AimDistance : CameraDistance, K);
	CameraBoom->SocketOffset.Y = FMath::Lerp(CameraBoom->SocketOffset.Y, Shoulder * (bAiming ? 1.6f : 1.f), K);
	FollowCamera->FieldOfView = FMath::Lerp(FollowCamera->FieldOfView, bAiming ? AimFov : Fov, K);
	if (UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>())
		if (GEngine) GEngine->AddOnScreenDebugMessage(9001, 0.f, FColor::White, FString::Printf(TEXT("Arme : %s   |   Mana %.0f / %.0f   |   Sort choisi : F%d (recharge %.1f s)"),
			*C->CurrentStyleName(), C->GetMana(), C->GetMaxMana(), SelectedSlot, C->GetCooldown(FString::Printf(TEXT("F%d"), SelectedSlot))));
}

float AVelorneCharacter::AimYaw() const
{
	// angle de visée sur le plan du sol (radians) : direction de la caméra en visée, sinon celle du héros
	const float Yaw = bAiming ? GetControlRotation().Yaw : GetActorRotation().Yaw;
	return FMath::DegreesToRadians(Yaw);
}

AVelorneDummy* AVelorneCharacter::FindAimTarget(float MaxDistance) const
{
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	const FVector Fwd = bAiming ? FollowCamera->GetForwardVector().GetSafeNormal2D() : GetActorForwardVector();
	AVelorneDummy* Best = nullptr; float BestD = MaxDistance;
	for (TActorIterator<AVelorneDummy> It(GetWorld()); It; ++It)
	{
		const FVector To = It->GetActorLocation() - GetActorLocation();
		if (Combat && !Combat->IsDead(It->CombatIndex) && To.Size() < BestD && FVector::DotProduct(To.GetSafeNormal2D(), Fwd) > 0.5f) { Best = *It; BestD = To.Size(); }
	}
	return Best;
}

void AVelorneCharacter::DoAttack(bool bHeavy)
{
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (!Combat) return;
	const int32 Hits = Combat->WeaponAttack(GetActorLocation(), AimYaw(), bHeavy);   // règles des 7 styles (WeaponStyleSystem)
	if (Hits < 0) return;   // coup déjà en cours
	if (bHumanMesh)
	{
		const FString Coup = bHeavy ? TEXT("attaque2") : (FMath::RandBool() ? TEXT("attaque") : TEXT("attaque2"));
		CurrentAnim.Empty(); PlayAnim(Coup, false, bHeavy ? 1.2f : 1.6f);
		if (UAnimSequence** A = Anims.Find(Coup)) ActionTime = (*A) ? (*A)->GetPlayLength() / (bHeavy ? 1.2f : 1.6f) : 0.f;
	}
}

void AVelorneCharacter::Attack(const FInputActionValue&) { DoAttack(false); }
void AVelorneCharacter::HeavyAttack(const FInputActionValue&) { DoAttack(true); }

void AVelorneCharacter::NextWeapon(const FInputActionValue&)
{
	if (UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>())
	{
		Combat->NextStyle();
		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Silver, FString::Printf(TEXT("Arme : %s"), *Combat->CurrentStyleName()));
	}
}

void AVelorneCharacter::CastSlot(int32 Slot)
{
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (!Combat) return;
	const FString Id = FString::Printf(TEXT("F%d"), FMath::Clamp(Slot, 1, 10));   // famille Feu (les autres familles viendront avec le grimoire)
	AVelorneDummy* T = FindAimTarget(1800.f);
	const FVector Point = T ? T->GetActorLocation() : GetActorLocation() + FRotator(0.f, FMath::RadiansToDegrees(AimYaw()), 0.f).Vector() * 600.f;
	const FString Refus = Combat->CastSkill(Id, GetActorLocation(), T ? T->CombatIndex : INDEX_NONE, Point, AimYaw());
	if (!Refus.IsEmpty() && GEngine) GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, FString::Printf(TEXT("%s : %s"), *Id, *Refus));
}

void AVelorneCharacter::FireSpell(const FInputActionValue&) { CastSlot(SelectedSlot); }
void AVelorneCharacter::SpellSlotKey(const FInputActionValue& Value) { CastSlot(FMath::RoundToInt(Value.Get<float>())); }

void AVelorneCharacter::SpellSelect(const FInputActionValue& Value)
{
	SelectedSlot = 1 + ((SelectedSlot - 1 + (Value.Get<float>() > 0.f ? 1 : 9)) % 10);
	if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Orange, FString::Printf(TEXT("Sort choisi : F%d"), SelectedSlot));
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
