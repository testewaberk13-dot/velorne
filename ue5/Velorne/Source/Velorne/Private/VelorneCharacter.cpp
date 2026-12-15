#include "VelorneCharacter.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "VelorneCombatSubsystem.h"
#include "VelorneDummy.h"
#include "VelorneBossActor.h"
#include "VelorneEnemy.h"
#include "VelorneMonde.h"
#include "VelorneSummon.h"
#include "VelorneNpc.h"
#include "VelorneChest.h"
#include "VelorneNarrativeSubsystem.h"
#include "Engine/GameInstance.h"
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
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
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
#include "VelorneJsonFiles.h"
#include "DrawDebugHelpers.h"
#include "HAL/FileManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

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
	Hero.ApplyProgression(true);   // 600 PV, 100 d'endurance, 100 de mana, 100 de lévitation au niveau 1
	SyncProgression();
	LoadRpgData();   // objets, races, touches ; marchand général (boutique du jeu 3D)
	LoadMagicSystems();
	if (RespawnPoint.IsZero()) RespawnPoint = GetActorLocation();
	// arènes et camp d'essai (prototype d'avant le monde) : seulement sans monde chargé. Dans le monde, ils apparaissaient
	// autour du point de départ et attaquaient le héros dès l'arrivée à Brumeval. Commande VelorneCampEssai pour les faire venir.
	if (!IFileManager::Get().FileExists(*FPaths::Combine(VelorneFiles::DataDir(), TEXT("monde"), TEXT("regions_index.json")))) SpawnTrainingDummies();
	for (TActorIterator<AVelorneMonde> It(GetWorld()); It; ++It) Monde = *It;
	if (!Monde) Monde = GetWorld()->SpawnActor<AVelorneMonde>(AVelorneMonde::StaticClass(), FTransform::Identity);
	if (IFileManager::Get().FileExists(*SavePath())) LoadGame();   // « Continuer » (Godot : menu Continuer / Nouvelle partie)
	else { PlaceAtStart(); PendingScreen = 3; }   // première partie : écran de création du personnage
	if (PendingScreen == 0) PendingScreen = 4;     // chaque lancement arrive sur le menu
	AddMessage(TEXT("I : personnage (attributs) | K : journal de Brumeval | ZQSD : bouger | Maj : courir | Espace : sauter | Ctrl/C : esquiver | F : garde | clic gauche : frapper | R : coup lourd | E : sort | 1-0 / molette : choisir le sort | T : arme | Tab : verrouiller | V : voler (Espace maintenu monter, C descendre, Maj accélérer, C+Maj plonger, Ctrl esquive aérienne) | P : magie et Pierres de Nyx | F5 sauver, F9 charger, F8 nouvelle partie"), 14.f);
	bBot = FParse::Param(FCommandLine::Get(), TEXT("VelorneBot"));
	if (bBot) { VelorneNiveau(20); SpawnTrainingDummies(); UE_LOG(LogTemp, Warning, TEXT("Vélorne : héros automatique (essai) : monstres et boss placés, combat sans clavier")); }
}

void AVelorneCharacter::EndPlay(const EEndPlayReason::Type Reason)
{
	if (!bBot && !Hero.Dead()) SaveGame();   // sauvegarde à la fermeture (SaveSystem Godot)
	Super::EndPlay(Reason);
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
			if (Boss) { Boss->BossFile = Files[b]; Boss->LabelOffset = b * 70.f; if (b == 1) Boss->EnemyId = TEXT("boss_orc_chief"); Boss->FinishSpawning(At); }
		}
	}
	// Camp d'essai de créatures sauvages (profils WILD_PROFILES de Brumeval), derrière le héros, s'il n'y en a pas déjà
	if (!TActorIterator<AVelorneEnemy>(GetWorld()))
	{
		const TCHAR* Wild[] = {TEXT("slime"), TEXT("bee"), TEXT("goblin_rogue"), TEXT("orc_warrior"), TEXT("dark_mage"), TEXT("lizard_spearman")};
		for (int32 i = 0; i < 6; ++i)
		{
			const float A = i * PI / 3.f;
			const FVector At = GetActorLocation() - GetActorForwardVector() * 2200.f + FVector(FMath::Cos(A), FMath::Sin(A), 0.f) * 500.f;
			AVelorneEnemy* E = GetWorld()->SpawnActorDeferred<AVelorneEnemy>(AVelorneEnemy::StaticClass(), FTransform(At));
			if (E) { E->EnemyId = Wild[i]; E->LabelOffset = (i % 2) * 40.f; E->FinishSpawning(FTransform(At)); }
		}
	}
	for (TActorIterator<AVelorneDummy> It(GetWorld()); It; ++It) if (!It->IsA<AVelorneBoss>() && !It->IsA<AVelorneEnemy>()) return;   // mannequins déjà présents
	const FVector Fwd = GetActorForwardVector(); const FVector Right = GetActorRightVector();
	const TCHAR* Ids[] = {TEXT("wolf_brute"), TEXT("boss_cote"), TEXT("wolf_brute")};
	for (int32 i = 0; i < 3; ++i)
	{
		const FVector At = GetActorLocation() + Fwd * 600.f + Right * (i - 1) * 300.f;
		AVelorneDummy* D = GetWorld()->SpawnActorDeferred<AVelorneDummy>(AVelorneDummy::StaticClass(), FTransform(At));
		if (D) { D->EnemyId = Ids[i]; D->LabelOffset = i * 40.f; D->FinishSpawning(FTransform(At)); }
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

	DodgeAction = MakeAction(TEXT("Esquiver"), EInputActionValueType::Boolean);
	GuardAction = MakeAction(TEXT("Garde"), EInputActionValueType::Boolean);
	LockAction = MakeAction(TEXT("Verrouiller"), EInputActionValueType::Boolean);
	LevitateAction = MakeAction(TEXT("Voler"), EInputActionValueType::Boolean);
	AscendAction = MakeAction(TEXT("Monter"), EInputActionValueType::Boolean);
	DescendAction = MakeAction(TEXT("Descendre"), EInputActionValueType::Boolean);
	SaveAction = MakeAction(TEXT("Sauvegarder"), EInputActionValueType::Boolean);
	LoadAction = MakeAction(TEXT("Charger"), EInputActionValueType::Boolean);
	NewGameAction = MakeAction(TEXT("NouvellePartie"), EInputActionValueType::Boolean);
	InteractAction = MakeAction(TEXT("Interagir"), EInputActionValueType::Boolean);
	TravelAction = MakeAction(TEXT("Voyager"), EInputActionValueType::Boolean);
	MapAction = MakeAction(TEXT("CarteDuMonde"), EInputActionValueType::Boolean);
	JournalAction = MakeAction(TEXT("JournalDeBrumeval"), EInputActionValueType::Boolean);
	AttributesAction = MakeAction(TEXT("Personnage"), EInputActionValueType::Boolean);
	GrappleAction = MakeAction(TEXT("Grappin"), EInputActionValueType::Boolean);
	SummonAction = MakeAction(TEXT("Invoquer"), EInputActionValueType::Boolean);
	AbilityAction = MakeAction(TEXT("CapaciteInvocation"), EInputActionValueType::Boolean);
	GripAction = MakeAction(TEXT("ChangerPrise"), EInputActionValueType::Boolean);
	DrawAction = MakeAction(TEXT("PostureDegainage"), EInputActionValueType::Boolean);
	TechniqueAction = MakeAction(TEXT("TechniqueArme"), EInputActionValueType::Boolean);
	ArsenalAction = MakeAction(TEXT("MenuArmes"), EInputActionValueType::Boolean);
	RaceAction = MakeAction(TEXT("CapaciteRace"), EInputActionValueType::Boolean);
	PotionAction = MakeAction(TEXT("PotionDeSoin"), EInputActionValueType::Boolean);
	EtherAction = MakeAction(TEXT("Ether"), EInputActionValueType::Boolean);
	OtherConsoAction = MakeAction(TEXT("AutreConsommable"), EInputActionValueType::Boolean);
	CompanionAction = MakeAction(TEXT("OrdreCompagnon"), EInputActionValueType::Boolean);
	LoadBindings();
	ApplyBindings();   // touches par défaut ou choisies par le joueur (Saved/Velorne_touches.json) : VelorneCharacterRpg.cpp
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
	In->BindAction(JumpAction, ETriggerEvent::Started, this, &AVelorneCharacter::JumpPressed);
	In->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
	In->BindAction(SprintAction, ETriggerEvent::Started, this, &AVelorneCharacter::SprintOn);
	In->BindAction(SprintAction, ETriggerEvent::Completed, this, &AVelorneCharacter::SprintOff);
	In->BindAction(AimAction, ETriggerEvent::Started, this, &AVelorneCharacter::AimOn);
	In->BindAction(AimAction, ETriggerEvent::Completed, this, &AVelorneCharacter::AimOff);
	In->BindAction(AttackAction, ETriggerEvent::Started, this, &AVelorneCharacter::Attack);
	In->BindAction(SpellAction, ETriggerEvent::Started, this, &AVelorneCharacter::FireSpell);
	In->BindAction(SpinAction, ETriggerEvent::Started, this, &AVelorneCharacter::MagicSpin);
	In->BindAction(HeavyAction, ETriggerEvent::Started, this, &AVelorneCharacter::HeavyAttack);
	In->BindAction(HeavyAction, ETriggerEvent::Completed, this, &AVelorneCharacter::HeavyRelease);
	In->BindAction(GripAction, ETriggerEvent::Started, this, &AVelorneCharacter::GripKey);
	In->BindAction(DrawAction, ETriggerEvent::Started, this, &AVelorneCharacter::DrawKey);
	In->BindAction(TechniqueAction, ETriggerEvent::Started, this, &AVelorneCharacter::TechniqueKey);
	In->BindAction(ArsenalAction, ETriggerEvent::Started, this, &AVelorneCharacter::ArsenalKey);
	In->BindAction(WeaponAction, ETriggerEvent::Started, this, &AVelorneCharacter::NextWeapon);
	In->BindAction(SlotKeyAction, ETriggerEvent::Started, this, &AVelorneCharacter::SpellSlotKey);
	In->BindAction(SlotSelectAction, ETriggerEvent::Started, this, &AVelorneCharacter::SpellSelect);
	In->BindAction(DodgeAction, ETriggerEvent::Started, this, &AVelorneCharacter::DodgePressed);
	In->BindAction(GuardAction, ETriggerEvent::Started, this, &AVelorneCharacter::GuardOn);
	In->BindAction(GuardAction, ETriggerEvent::Completed, this, &AVelorneCharacter::GuardOff);
	In->BindAction(LockAction, ETriggerEvent::Started, this, &AVelorneCharacter::LockPressed);
	In->BindAction(LevitateAction, ETriggerEvent::Started, this, &AVelorneCharacter::LevitatePressed);
	In->BindAction(AscendAction, ETriggerEvent::Started, this, &AVelorneCharacter::AscendOn);
	In->BindAction(AscendAction, ETriggerEvent::Completed, this, &AVelorneCharacter::AscendOff);
	In->BindAction(DescendAction, ETriggerEvent::Started, this, &AVelorneCharacter::DescendOn);
	In->BindAction(DescendAction, ETriggerEvent::Completed, this, &AVelorneCharacter::DescendOff);
	In->BindAction(SaveAction, ETriggerEvent::Started, this, &AVelorneCharacter::SaveKey);
	In->BindAction(LoadAction, ETriggerEvent::Started, this, &AVelorneCharacter::LoadKey);
	In->BindAction(NewGameAction, ETriggerEvent::Started, this, &AVelorneCharacter::NewGameKey);
	In->BindAction(InteractAction, ETriggerEvent::Started, this, &AVelorneCharacter::InteractKey);
	In->BindAction(TravelAction, ETriggerEvent::Started, this, &AVelorneCharacter::TravelKey);
	In->BindAction(MapAction, ETriggerEvent::Started, this, &AVelorneCharacter::MapKey);
	In->BindAction(JournalAction, ETriggerEvent::Started, this, &AVelorneCharacter::JournalKey);
	In->BindAction(AttributesAction, ETriggerEvent::Started, this, &AVelorneCharacter::AttributesKey);
	In->BindAction(GrappleAction, ETriggerEvent::Started, this, &AVelorneCharacter::GrappleKey);
	In->BindAction(SummonAction, ETriggerEvent::Started, this, &AVelorneCharacter::SummonKey);
	In->BindAction(AbilityAction, ETriggerEvent::Started, this, &AVelorneCharacter::AbilityKey);
	In->BindAction(RaceAction, ETriggerEvent::Started, this, &AVelorneCharacter::RaceKey);
	In->BindAction(PotionAction, ETriggerEvent::Started, this, &AVelorneCharacter::PotionKey);
	In->BindAction(EtherAction, ETriggerEvent::Started, this, &AVelorneCharacter::EtherKey);
	In->BindAction(OtherConsoAction, ETriggerEvent::Started, this, &AVelorneCharacter::OtherConsoKey);
	In->BindAction(CompanionAction, ETriggerEvent::Started, this, &AVelorneCharacter::CompanionKey);
}

void AVelorneCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D V = Value.Get<FVector2D>();
	if (Monde && Monde->IsSteering()) { BoatInput = V; return; }   // à la barre du bateau ou à la perche de la barque
	if (!Controller || !Hero.CanAct() || Hero.DodgeT > 0.0 || DialogOpen()) return;   // mort, étourdi, en pleine esquive ou en conversation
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

void AVelorneCharacter::SprintOn(const FInputActionValue&) { bSprintHeld = true; }
void AVelorneCharacter::SprintOff(const FInputActionValue&) { bSprintHeld = false; }
void AVelorneCharacter::AimOn(const FInputActionValue&) { bAiming = true; GetCharacterMovement()->bOrientRotationToMovement = false; bUseControllerRotationYaw = true; }
void AVelorneCharacter::AimOff(const FInputActionValue&) { bAiming = false; GetCharacterMovement()->bOrientRotationToMovement = true; bUseControllerRotationYaw = false; }

void AVelorneCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (bStartPending && Monde && Monde->HasWorldData()) PlaceAtStart();
	AttackCooldown = FMath::Max(0.f, AttackCooldown - DeltaSeconds);
	SyncProgression();   // l'arme a pu changer : affinité Force
	ConfigureDefense();  // fenêtres de parade, garde, bouclier de la famille équipée
	if (UVelorneCombatSubsystem* Ars = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>()) { if (!Hero.Dead()) Ars->StepArsenal(Hero, ArsenalContext(), DeltaSeconds); }
	HandleArsenalEvents();
	UpdateHero(DeltaSeconds);
	UpdateSummons(DeltaSeconds);
	TickRpg(DeltaSeconds);
	if (DodgeBuffer > 0.f)
	{
		DodgeBuffer -= DeltaSeconds;
		if (DodgeBuffer > 0.f) { bDodgeRetry = true; DodgePressed(FInputActionValue()); bDodgeRetry = false; }
	}
	UpdateFlight(DeltaSeconds);
	UpdateMecaniques(DeltaSeconds);
	BotStep(DeltaSeconds);
	UpdateLock(DeltaSeconds);
	UpdateAnimation(DeltaSeconds);
	if (UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>()) Combat->Step(DeltaSeconds);
	// visée : caméra plus proche, plus décalée, champ plus étroit (comme la caméra Godot)
	const float K = FMath::Min(1.f, DeltaSeconds * 8.f);
	CameraBoom->TargetArmLength = FMath::Lerp(CameraBoom->TargetArmLength, bAiming ? AimDistance : CameraDistance, K);
	CameraBoom->SocketOffset.Y = FMath::Lerp(CameraBoom->SocketOffset.Y, Shoulder * (bAiming ? 1.6f : 1.f), K);
	FollowCamera->FieldOfView = FMath::Lerp(FollowCamera->FieldOfView, bAiming ? AimFov : Fov, K);
	if (UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>())
	{
		for (const FVector& P : C->GetProjectiles(GetActorLocation().Z)) DrawDebugSphere(GetWorld(), P, 12.f, 6, FColor(255, 200, 80), false, -1.f, 0, 2.f);
		// trajectoires d'énergie (combat aérien) : traînées lumineuses, sans cercle magique
		TArray<FVector> Heads, Tails; C->GetTrajectoryTrails(Heads, Tails);
		for (int32 i = 0; i < Heads.Num(); ++i) { DrawDebugLine(GetWorld(), Tails[i], Heads[i], FColor(255, 220, 120), false, -1.f, 0, 6.f); DrawDebugPoint(GetWorld(), Heads[i], 9.f, FColor(255, 250, 210), false, -1.f); }
	}
	for (int32 i = Messages.Num() - 1; i >= 0; --i) { Messages[i].Value -= DeltaSeconds; if (Messages[i].Value <= 0.f) Messages.RemoveAt(i); }
	// saga : messages, or et expérience donnés par les dialogues et les coffres
	if (UVelorneNarrativeSubsystem* S = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>())
	{
		for (const FString& M : S->PendingMessages) AddMessage(M, 3.5f);
		S->PendingMessages.Empty();
		if (S->PendingGold || S->PendingXp) { Hero.Gold += S->PendingGold; const int32 Lv = Hero.GainXp(S->PendingXp); AddMessage(FString::Printf(TEXT("+%d or, +%d XP"), S->PendingGold, S->PendingXp), 2.5f); AnnounceLevels(Lv); S->PendingGold = S->PendingXp = 0; }
		S->CheckPosition(GetActorLocation().X / 100.f, GetActorLocation().Y / 100.f);   // étapes « aller à »
		S->HoldPosition(GetActorLocation().X / 100.f, GetActorLocation().Y / 100.f, DeltaSeconds);   // étapes « tenir la position »
	}
	AutosaveTimer += DeltaSeconds;
	if (AutosaveTimer >= AutosaveSeconds) { AutosaveTimer = 0.f; if (!bBot && !Hero.Dead()) SaveGame(); }   // sauvegarde automatique toutes les 15 s
}

float AVelorneCharacter::AimYaw() const
{
	// angle de visée sur le plan du sol (radians) : direction de la caméra en visée, sinon celle du héros
	if (LockTarget) { const FVector To = LockTarget->GetActorLocation() - GetActorLocation(); return FMath::Atan2(To.Y, To.X); }
	const float Yaw = bAiming ? GetControlRotation().Yaw : GetActorRotation().Yaw;
	// aide à la visée au corps à corps : sans verrouillage ni visée, l'attaque se tourne vers l'ennemi vivant le plus proche
	// devant le héros (portée 5 m, cône de ±60°), pour que les coups ne partent pas dans le vide
	if (!bAiming)
	{
		UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
		const FVector Fwd = FVector(FMath::Cos(FMath::DegreesToRadians(Yaw)), FMath::Sin(FMath::DegreesToRadians(Yaw)), 0.f);
		float Best = 500.f; float BestYaw = Yaw; bool bFound = false;
		for (TActorIterator<AVelorneDummy> It(GetWorld()); It; ++It)
		{
			if (Combat && Combat->IsDead(It->CombatIndex)) continue;
			const FVector To = (It->GetActorLocation() - GetActorLocation()) * FVector(1.f, 1.f, 0.f);
			const float D = To.Size();
			if (D > Best || D < 1.f) continue;
			if (FVector::DotProduct(Fwd, To / D) < 0.5f) continue;   // plus de 60° : pas d'aide
			Best = D; BestYaw = FMath::RadiansToDegrees(FMath::Atan2(To.Y, To.X)); bFound = true;
		}
		if (bFound) return FMath::DegreesToRadians(BestYaw);
	}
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
	if (!Combat || !Hero.CanAct() || DialogOpen()) return;
	if (Combat->ArsenalEquipped())
	{
		velorne::Arsenal* Ars = Combat->GetArsenal();
		if (Hero.Guarding) { if (!Ars->CanAttackFromGuard()) return; Hero.SetGuard(false); }   // riposte : la garde tombe
		if (bHeavy) { Ars->HeavyDown(ArsenalContext()); return; }                            // lourde au relâchement (chargée si maintenue)
		const std::string Why = Ars->Light(Hero, ArsenalContext());
		if (!Why.empty() && Why != "Pas assez d'endurance") AddMessage(UTF8_TO_TCHAR(Why.c_str()), 1.5f);
		return;
	}
	if (Hero.Guarding) return;
	const int32 Hits = Combat->WeaponAttack(GetActorLocation(), AimYaw(), bHeavy);   // arc : règles d'avant (WeaponStyleSystem)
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

void AVelorneCharacter::HeavyRelease(const FInputActionValue&)
{
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (!Combat || !Combat->ArsenalEquipped()) return;
	velorne::Arsenal* Ars = Combat->GetArsenal();
	if (!Ars->Charging()) return;
	if (!Hero.CanAct() || DialogOpen()) { Ars->HeavyUp(Hero, ArsenalContext()); return; }
	const std::string Why = Ars->HeavyUp(Hero, ArsenalContext());
	if (!Why.empty() && Why != "Pas assez d'endurance") AddMessage(UTF8_TO_TCHAR(Why.c_str()), 1.5f);
}

velorne::ArsContext AVelorneCharacter::ArsenalContext() const
{
	velorne::ArsContext C;
	const FVector P = GetActorLocation();
	C.Pos = velorne::Vec2{P.X / 100.0, P.Y / 100.0};
	C.Aim = AimYaw();
	const UCharacterMovementComponent* Move = GetCharacterMovement();
	C.Airborne = (Move && Move->IsFalling()) || Aerial.InAir();   // en vol aussi : attaques aériennes des dossiers d'armes
	C.Z = P.Z / 100.0;
	C.VerticalReach = bAirRules ? AirRules.MeleeVerticalReach : 2.5;
	C.Sprinting = bSprintHeld && GetVelocity().Size2D() > 10.f && Move && Move->IsMovingOnGround();
	return C;
}

void AVelorneCharacter::HandleArsenalEvents()
{
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	velorne::Arsenal* Ars = Combat ? Combat->GetArsenal() : nullptr;
	if (!Ars) return;
	for (const velorne::ArsEvent& E : Ars->TakeEvents())
	{
		const FString Text = UTF8_TO_TCHAR(E.Text.c_str());
		switch (E.Kind)
		{
		case velorne::ArsEvent::K::Start:
		{
			// élan de l'attaque (avancée ou recul) pendant la préparation et la frappe ; collisions gérées par le déplacement
			if (!bAiming) SetActorRotation(FRotator(0.f, FMath::RadiansToDegrees(AimYaw()), 0.f));   // le héros se tourne vers sa cible : coup franc, animation lisible
			if (FMath::Abs(E.Lunge) > 0.01 && E.LungeTime > 0.01)
			{
				const float Yaw = AimYaw();
				LungeDir = FVector(FMath::Cos(Yaw), FMath::Sin(Yaw), 0.f) * (E.Lunge > 0 ? 1.f : -1.f);
				LungeSpeed = static_cast<float>(FMath::Abs(E.Lunge) * 100.0 / E.LungeTime);
				LungeT = static_cast<float>(E.LungeTime);
			}
			if (Text.Contains(TEXT("parfait"))) AddMessage(Text, 1.5f);
			if (bHumanMesh)
			{
				const FString Coup = E.Heavy ? TEXT("attaque2") : (FMath::RandBool() ? TEXT("attaque") : TEXT("attaque2"));
				CurrentAnim.Empty();
				float Rate = E.Heavy ? 1.2f : 1.6f;
				if (UAnimSequence** A = Anims.Find(Coup))
					if (*A && E.Duration > 0.05) Rate = FMath::Clamp(static_cast<float>((*A)->GetPlayLength() / E.Duration), 0.6f, 2.5f);
				PlayAnim(Coup, false, Rate);
				ActionTime = static_cast<float>(E.Duration);
			}
			break;
		}
		case velorne::ArsEvent::K::Combo: AddMessage(FString::Printf(TEXT("Combo : %s"), *Text), 2.f); break;
		case velorne::ArsEvent::K::Rank: AddMessage(Text + TEXT(" (touche L)"), 5.f); break;
		case velorne::ArsEvent::K::Message: AddMessage(Text, 1.8f); break;
		default: break;
		}
	}
}

void AVelorneCharacter::ConfigureDefense()
{
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (!Combat) return;
	Hero.GuardMult = Combat->GuardMult(); Hero.ParryWindow = Combat->ParryWindow();
	velorne::Arsenal* Ars = Combat->ArsenalEquipped() ? Combat->GetArsenal() : nullptr;
	if (!Ars)
	{
		Hero.ParryNormalWindow = 0; Hero.ParryRecovery = 0; Hero.ShieldMode = false; Hero.GuardCostMult = 1.0;
		Hero.ParryCostPerfect = 8; Hero.ParryCostNormal = 12; bShieldWas = false;
		return;
	}
	const double PCost = Ars->ParryCostMult();
	Hero.ParryNormalWindow = Ars->NormalWindow(); Hero.ParryRecovery = Ars->ParryRecovery();
	Hero.ParryCostPerfect = 8.0 * PCost; Hero.ParryCostNormal = 12.0 * PCost; Hero.GuardCostMult = Ars->GuardCostMult();
	Hero.ShieldMode = Ars->ShieldMode();
	const double Max = Ars->StabilityMax();
	if (Hero.ShieldMode && !bShieldWas) Hero.Stability = Max;   // le bouclier arrive avec sa stabilité pleine
	Hero.StabilityMax = Max; Hero.Stability = FMath::Min(Hero.Stability, Max);
	Hero.StabilityRegen = 25.0 * Ars->StabilityRegenMult();
	bShieldWas = Hero.ShieldMode;
}

void AVelorneCharacter::GripKey(const FInputActionValue&)
{
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (Combat && Combat->GetArsenal() && !DialogOpen()) AddMessage(UTF8_TO_TCHAR(Combat->GetArsenal()->ToggleGrip().c_str()), 1.5f);
}

void AVelorneCharacter::DrawKey(const FInputActionValue&)
{
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (Combat && Combat->GetArsenal() && !DialogOpen() && Hero.CanAct()) AddMessage(UTF8_TO_TCHAR(Combat->GetArsenal()->ToggleDraw().c_str()), 1.5f);
}

void AVelorneCharacter::TechniqueKey(const FInputActionValue&)
{
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (!Combat || !Combat->ArsenalEquipped() || DialogOpen()) { if (Combat && !Combat->ArsenalEquipped()) AddMessage(TEXT("Pas de technique d'arme pour l'arc"), 1.5f); return; }
	velorne::Arsenal* Ars = Combat->GetArsenal();
	if (Hero.Guarding) { if (!Ars->CanAttackFromGuard()) return; Hero.SetGuard(false); }
	const std::string Why = Ars->Special(Hero, ArsenalContext());
	if (!Why.empty()) AddMessage(UTF8_TO_TCHAR(Why.c_str()), 2.f);
}

void AVelorneCharacter::ArsenalKey(const FInputActionValue&) { OpenArsenal(0); }

void AVelorneCharacter::NextWeapon(const FInputActionValue&)
{
	if (UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>())
	{
		Combat->NextStyle();
		AddMessage(FString::Printf(TEXT("Arme : %s"), *Combat->CurrentStyleName()), 2.f);
		ConfigureDefense();
	}
}

void AVelorneCharacter::CastSlot(int32 Slot)
{
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (!Combat || !Hero.CanAct() || DialogOpen()) return;
	const int32 Si = FMath::Clamp(Slot, 1, 10);
	const FString Id = MagicSlots.IsValidIndex(Si - 1) ? MagicSlots[Si - 1] : FString::Printf(TEXT("F%d"), Si);   // magie innée, sinon Feu (avant le rituel)
	AVelorneDummy* T = LockTarget ? LockTarget : FindAimTarget(1800.f);
	const FVector Point = T ? T->GetActorLocation() : GetActorLocation() + FRotator(0.f, FMath::RadiansToDegrees(AimYaw()), 0.f).Vector() * 600.f;
	const FString Refus = Combat->CastSkill(Id, GetActorLocation(), T ? T->CombatIndex : INDEX_NONE, Point, AimYaw());
	if (!Refus.IsEmpty()) AddMessage(FString::Printf(TEXT("%s : %s"), *Id, *Refus), 2.f);
}

void AVelorneCharacter::BotStep(float Dt)
{
	if (!bBot || Hero.Dead()) return;
	BotClock += Dt;
	if (BotClock < 5.f) return;   // laisse le monde apparaître
	BotCast -= Dt; BotHit -= Dt; BotMove -= Dt;
	if (BotCast <= 0.f) { BotCast = 0.7f; CastSlot(FMath::RandRange(1, 10)); }
	if (BotHit <= 0.f) { BotHit = 0.5f; DoAttack(FMath::RandBool()); }
	if (BotMove <= 0.f) { BotMove = 1.5f; BotDir = FRotator(0.f, FMath::FRandRange(0.f, 360.f), 0.f).Vector(); }
	AddMovementInput(BotDir, 1.f);
}

void AVelorneCharacter::FireSpell(const FInputActionValue&) { CastSlot(SelectedSlot); }
void AVelorneCharacter::SpellSlotKey(const FInputActionValue& Value)
{
	const int32 N = FMath::RoundToInt(Value.Get<float>());
	if (DialogOpen()) { if (UVelorneNarrativeSubsystem* S = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>()) S->Choose(N - 1); return; }   // options 1, 2, 3…
	CastSlot(N);
}

void AVelorneCharacter::SpellSelect(const FInputActionValue& Value)
{
	SelectedSlot = 1 + ((SelectedSlot - 1 + (Value.Get<float>() > 0.f ? 1 : 9)) % 10);
	AddMessage(FString::Printf(TEXT("Sort choisi : F%d"), SelectedSlot), 1.5f);
}

void AVelorneCharacter::MagicSpin(const FInputActionValue&)
{
	// touche P : menu Magie (magie unique, Pierres de Nyx). Le Magic Spin d'éveil reste le rituel d'Orvael au Cercle des Arcanes.
	if (DialogOpen()) return;
	OpenMagic(0);
}

int32 AVelorneCharacter::RitualSpin(bool& bForced)
{
	velorne::SpinRules Rules;   // taux canon 5/25/35/25/10, garantie au 5e tirage
	velorne::XorShiftRandom Rng((++SpinSeed + static_cast<uint64>(FDateTime::Now().GetTicks())) * 0x9E3779B97F4A7C15ull);
	const velorne::SpinResult R = Rules.Spin(Rng, SpinsSinceEpic);
	SpinsSinceEpic = R.Since; bForced = R.Forced;
	return R.Tier;
}

void AVelorneCharacter::SetMagic(const FString& Family, int32 Tier)
{
	Magic = Family; MagicTier = Tier; MagicSlots.Reset();
	if (UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>()) MagicSlots = C->LoadoutIds(Family);
}

// ---------------------------------------------------------------- état du héros (Phase 1 Godot)

void AVelorneCharacter::AddMessage(const FString& Text, float Seconds)
{
	Messages.Add(TPair<FString, float>(Text, Seconds));
	if (Messages.Num() > 6) Messages.RemoveAt(0);
}

FString AVelorneCharacter::ReceiveHit(double Damage, const FString& Color, const FString& Source)
{
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	velorne::Arsenal* Ars = (Combat && Combat->ArsenalEquipped()) ? Combat->GetArsenal() : nullptr;
	if (Ars) Damage *= Ars->HeroDamageTakenMult();   // coup de protection du bouclier
	if (bMeca) Damage *= MecaFx.DegatsSubis;          // Ombre des Confins : +12 % de dégâts subis
	const velorne::HeroHitResult R = Hero.ReceiveHit(Damage, TCHAR_TO_UTF8(*Color));
	const FString Res = UTF8_TO_TCHAR(R.Result.c_str());
	if (Ars) Ars->OnDefense(R.Result);   // riposte, interruption, maîtrise
	if (Res == TEXT("parade")) AddMessage(FString::Printf(TEXT("Parade parfaite ! (%s)"), *Source), 1.5f);
	else if (Res == TEXT("parade_normale")) AddMessage(TEXT("Parade"), 1.2f);
	else if (Res == TEXT("deviation")) AddMessage(TEXT("Déviation !"), 1.2f);
	else if (Res == TEXT("garde_brisee")) AddMessage(TEXT("Garde brisée !"), 1.5f);
	if (Hero.Dead() && !bWasDead) Die();
	return Res;
}

void AVelorneCharacter::Reward(int32 Xp, int32 Gold)
{
	const int32 Before = Hero.Level();
	if (Xp > 0) Xp = FMath::RoundToInt(Xp * static_cast<float>(velorne::FindRace(RaceSt.Id) ? velorne::BonusFor(*velorne::FindRace(RaceSt.Id)).XpMul : 1.0));   // Humain : +10 % d'XP
	Hero.Reward(Xp, Gold);
	if (Xp > 0) { Summons.OnEnemyKilled(); OnEnemyDefeated(); }   // +15 d'énergie par ennemi vaincu
	AddMessage(FString::Printf(TEXT("+%d XP, +%d or"), Xp, Gold), 2.5f);
	if (Xp > 0)   // butin provisoire : 30 % une peau, 15 % du minerai (taux à valider)
	{
		// butin provisoire (taux à valider) : matériaux réels de objets.json, ceux qui servent aux recettes
		static const char* Loot[][3] = {{"cuir", "0.30", "Cuir épais"}, {"fer", "0.15", "Minerai de fer"}, {"herbe", "0.20", "Herbe"}, {"gelee", "0.10", "Gelée verte"}, {"croc", "0.08", "Croc de bête"}};
		for (const auto& Lt : Loot) if (FMath::FRand() < FCString::Atof(UTF8_TO_TCHAR(Lt[1])) && Pack.Add(Lt[0], 1)) AddMessage(FString::Printf(TEXT("+1 %s"), UTF8_TO_TCHAR(Lt[2])), 2.5f);
	}
	AnnounceLevels(Hero.Level() - Before);
}

void AVelorneCharacter::UpdateHero(float DeltaSeconds)
{
	UCharacterMovementComponent* Move = GetCharacterMovement();
	const bool bMoving = GetVelocity().Size2D() > 10.f;
	// course : 12 d'endurance par seconde ; impossible en garde, en visée ou épuisé
	bool bSprint = bSprintHeld && bMoving && !Hero.Guarding && !bAiming && Move->IsMovingOnGround();
	if (bSprint) bSprint = Hero.Stamina.Drain(velorne::HeroStamina::CostSprint, DeltaSeconds);
	velorne::Arsenal* Ars = nullptr;
	if (UVelorneCombatSubsystem* Cs = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>()) Ars = Cs->ArsenalEquipped() ? Cs->GetArsenal() : nullptr;
	const float GuardSpeed = Ars ? static_cast<float>(Ars->GuardMove()) : 0.45f;   // bouclier : selon sa catégorie
	const float Mult = static_cast<float>(Hero.Status.SpeedMult()) * TerrainSpeed * (Hero.Guarding ? GuardSpeed : (bAiming ? 0.45f : 1.f)) * (Ars ? static_cast<float>(Ars->MoveMult()) : 1.f) * static_cast<float>(bMeca ? MecaFx.VitesseMult : 1.0);
	Move->MaxWalkSpeed = (bSprint ? SprintSpeed : WalkSpeed) * Mult * static_cast<float>(1.0 + Hero.Prog.SpeedBonus() + SpeedExtra);   // Agilité : +9 % au plus ; race (Elfe, Pas sylvestre)
	Move->MaxFlySpeed = 500.f * Mult;   // 5 m/s en vol (lévitation)
	// esquive : élan de 11 m/s pendant 0,3 s
	if (Hero.DodgeT > 0.0)
	{
		const FVector V = DodgeDir * DodgeSpeed;
		Move->Velocity.X = V.X; Move->Velocity.Y = V.Y;
	}
	else if (LungeT > 0.f)
	{
		LungeT -= DeltaSeconds;   // élan d'une attaque (percée, charge, retrait)
		const FVector V = LungeDir * LungeSpeed;
		Move->Velocity.X = V.X; Move->Velocity.Y = V.Y;
	}
	if (Hero.Step(DeltaSeconds)) RespawnHero();
	if (Hero.Dead() && !bWasDead) Die();
}

void AVelorneCharacter::Die()
{
	bWasDead = true;
	Hero.Guarding = false; LockTarget = nullptr;
	GetCharacterMovement()->StopMovementImmediately();
	GetCharacterMovement()->DisableMovement();
	AddMessage(TEXT("Vous êtes tombé…"), 3.f);
}

void AVelorneCharacter::RespawnHero()
{
	bWasDead = false;
	Aerial.Reset();
	SetActorLocation(RespawnPoint, false, nullptr, ETeleportType::TeleportPhysics);
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	AddMessage(TEXT("De retour au point de reprise"), 2.5f);
}

void AVelorneCharacter::JumpPressed(const FInputActionValue&)
{
	if (Aerial.Flying()) return;                           // en vol, Espace sert à monter
	if (!GetCharacterMovement()->IsMovingOnGround()) return;
	if (!Hero.Jump()) { AddMessage(TEXT("Pas assez d'endurance pour sauter"), 1.5f); return; }
	Jump();
}

void AVelorneCharacter::DodgePressed(const FInputActionValue&)
{
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	const float Cost = RaceSt.DodgeFree() ? 0.f : (Combat ? Combat->DodgeCostMult() : 1.f);   // Elfe, Pas sylvestre : esquives gratuites
	velorne::Arsenal* Ars = (Combat && Combat->ArsenalEquipped()) ? Combat->GetArsenal() : nullptr;
	// entrée mémorisée : une esquive demandée un peu trop tôt (fin d'attaque, recharge) part dès que c'est possible (0,25 s)
	if ((Ars && !Ars->CanDodge()) || Hero.DodgeT > 0.0 || (Hero.DodgeCd > 0.0 && Hero.DodgeCd < 0.25))
	{
		if (!bDodgeRetry && Hero.CanAct() && !Aerial.Flying()) DodgeBuffer = 0.25f;
		return;   // attaque engagée : pas d'annulation par l'esquive
	}
	DodgeBuffer = 0.f;
	if (Aerial.Flying())
	{
		// esquive aérienne : direction du déplacement (sinon vers l'avant), Espace = ascendante, C = plongeante ; coûte de l'énergie de lévitation
		if (!Hero.CanAct()) return;
		FVector Dir = GetLastMovementInputVector().GetSafeNormal2D();
		if (Dir.IsNearlyZero()) Dir = GetVelocity().GetSafeNormal2D();
		if (Dir.IsNearlyZero()) Dir = GetActorForwardVector().GetSafeNormal2D();
		const int32 Kind = bAscendHeld ? 1 : (bDescendHeld ? 2 : 0);
		const double V = Aerial.Dodge(Kind, Hero.Lev);
		if (V < 0.0) { if (!Aerial.Message.empty()) { AddMessage(UTF8_TO_TCHAR(Aerial.Message.c_str()), 1.5f); Aerial.Message.clear(); } return; }
		DodgeDir = Dir; AirDodgeSpeed = static_cast<float>(V);
		Hero.Guarding = false;
		if (Combat) Combat->OnDodge(GetActorLocation(), DodgeDir * AirDodgeSpeed * 100.f);
		if (Ars) Ars->OnDodge();
		LungeT = 0.f;
		return;
	}
	if (!Hero.Dodge(Cost))
	{
		if (Hero.CanAct() && Hero.DodgeCd <= 0.0) AddMessage(TEXT("Pas assez d'endurance pour esquiver"), 1.5f);
		return;
	}
	FVector Dir = GetLastMovementInputVector().GetSafeNormal2D();
	if (Dir.IsNearlyZero()) Dir = -GetActorForwardVector();   // sans direction : pas en arrière
	DodgeDir = Dir;
	Hero.Guarding = false;
	if (Combat) Combat->OnDodge(GetActorLocation(), DodgeDir * DodgeSpeed);
	if (Ars) Ars->OnDodge();
	LungeT = 0.f;
}

void AVelorneCharacter::GuardOn(const FInputActionValue&)
{
	if (UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>())
		if (Combat->ArsenalEquipped() && !Combat->GetArsenal()->CanGuard()) return;   // pas de garde au milieu d'une attaque
	ConfigureDefense();
	Hero.SetGuard(true);
}
void AVelorneCharacter::GuardOff(const FInputActionValue&) { Hero.SetGuard(false); }

void AVelorneCharacter::LockPressed(const FInputActionValue&)
{
	if (LockTarget) { LockTarget = nullptr; AddMessage(TEXT("Verrouillage levé"), 1.f); return; }
	// TargetLockController : ennemi vivant et visible le plus proche du centre de l'écran, dans 20 m, en trois dimensions
	// (score = distance + angle × 8 ; cibles au-dessus ou en dessous comprises)
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	const FVector Fwd = FollowCamera->GetForwardVector();
	const FVector Eye = FollowCamera->GetComponentLocation();
	float Best = 1e9f;
	for (TActorIterator<AVelorneDummy> It(GetWorld()); It; ++It)
	{
		if (Combat && Combat->IsDead(It->CombatIndex)) continue;
		const FVector To = It->GetActorLocation() - GetActorLocation();
		const float D = To.Size();
		if (D > LockRange) continue;
		FHitResult Hit; FCollisionQueryParams Q; Q.AddIgnoredActor(this); Q.AddIgnoredActor(*It);
		if (GetWorld()->LineTraceSingleByChannel(Hit, Eye, It->GetActorLocation(), ECC_Visibility, Q)) continue;   // masquée par un obstacle
		const FVector Dir = (It->GetActorLocation() - Eye).GetSafeNormal();
		const float Ang = FMath::Acos(FMath::Clamp(FVector::DotProduct(Fwd, Dir), -1.f, 1.f));
		const float Score = D / 100.f + Ang * 8.f;
		if (Score < Best) { Best = Score; LockTarget = *It; }
	}
	LockHiddenT = 0.f;
	AddMessage(LockTarget ? TEXT("Cible verrouillée") : TEXT("Aucune cible visible à portée"), 1.f);
}

void AVelorneCharacter::UpdateLock(float DeltaSeconds)
{
	if (!LockTarget) return;
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (!IsValid(LockTarget) || (Combat && Combat->IsDead(LockTarget->CombatIndex))) { LockTarget = nullptr; return; }
	const FVector To = LockTarget->GetActorLocation() - GetActorLocation();
	if (To.Size() > LockRange * 1.5f) { LockTarget = nullptr; AddMessage(TEXT("Cible hors de portée"), 1.5f); return; }
	// cible masquée par un obstacle plus d'une seconde et demie : le verrouillage est perdu, le joueur reprend la caméra
	FHitResult Hit; FCollisionQueryParams Q; Q.AddIgnoredActor(this); Q.AddIgnoredActor(LockTarget);
	LockHiddenT = GetWorld()->LineTraceSingleByChannel(Hit, FollowCamera->GetComponentLocation(), LockTarget->GetActorLocation(), ECC_Visibility, Q) ? LockHiddenT + DeltaSeconds : 0.f;
	if (LockHiddenT > 1.5f) { LockTarget = nullptr; AddMessage(TEXT("Cible perdue derrière un obstacle"), 1.5f); return; }
	if (Controller)
	{
		// la caméra s'incline vers une cible plus haute ou plus basse, sans à-coup (interpolation)
		const float Dist2D = FMath::Max(100.f, To.Size2D());
		const float Pitch = FMath::Clamp(FMath::RadiansToDegrees(FMath::Atan2(To.Z, Dist2D)) - 12.f, -60.f, 45.f);
		const FRotator Want(Pitch, To.Rotation().Yaw, 0.f);
		Controller->SetControlRotation(FMath::RInterpTo(Controller->GetControlRotation(), Want, DeltaSeconds, 6.f));
	}
	if (!Hero.Dead()) SetActorRotation(FRotator(0.f, To.Rotation().Yaw, 0.f));
	// repère de cible : losange au-dessus de la tête (aucun cercle sous l'adversaire)
	const FVector Top = LockTarget->GetActorLocation() + FVector(0, 0, 150.f);
	const FVector Rgt = FollowCamera->GetRightVector() * 22.f;
	const FVector Up(0, 0, 26.f);
	const FColor Col(255, 220, 60);
	DrawDebugLine(GetWorld(), Top + Up, Top + Rgt, Col, false, -1.f, 0, 3.f);
	DrawDebugLine(GetWorld(), Top + Rgt, Top - Up, Col, false, -1.f, 0, 3.f);
	DrawDebugLine(GetWorld(), Top - Up, Top - Rgt, Col, false, -1.f, 0, 3.f);
	DrawDebugLine(GetWorld(), Top - Rgt, Top + Up, Col, false, -1.f, 0, 3.f);
}

FString AVelorneCharacter::GetFlightState() const { return UTF8_TO_TCHAR(velorne::AerialMotion::Name(Aerial.St)); }
FString AVelorneCharacter::AerialProfileName() const { return UTF8_TO_TCHAR(Aerial.P.Name.c_str()); }

float AVelorneCharacter::FlightSecondsLeft() const
{
	if (!Aerial.InAir()) return -1.f;
	velorne::AirInput In; In.Up = bAscendHeld; In.Down = bDescendHeld; In.Boost = bSprintHeld; In.Moving = GetVelocity().Size2D() > 50.f;
	return static_cast<float>(Aerial.SecondsLeft(Hero.Lev, In));
}

void AVelorneCharacter::LoadMagicSystems()
{
	const FString Dir = FPaths::Combine(VelorneFiles::DataDir(), TEXT("fiches"));
	std::string Err;
	{
		velorne::Json J;
		bAirRules = VelorneFiles::Read(FPaths::Combine(Dir, TEXT("aerien.json")), J) && AirRules.LoadJson(J, &Err);
		if (!bAirRules) UE_LOG(LogTemp, Warning, TEXT("Combat aérien : aerien.json illisible (%s)"), UTF8_TO_TCHAR(Err.c_str()));
	}
	{
		velorne::Json J; Err.clear();
		bNyx = VelorneFiles::Read(FPaths::Combine(Dir, TEXT("magie_nyx.json")), J) && Nyx.LoadJson(J, &Err);
		if (!bNyx) UE_LOG(LogTemp, Warning, TEXT("Pierres de Nyx : magie_nyx.json illisible (%s)"), UTF8_TO_TCHAR(Err.c_str()));
		Nyx.FamilyTier.clear();
		if (UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>())
			for (int32 Tier = 1; Tier <= 5; ++Tier) for (const FString& F : C->FamiliesOfTier(Tier)) Nyx.FamilyTier[TCHAR_TO_UTF8(*F)] = Tier;
	}
	RefreshAerialProfile();
}

void AVelorneCharacter::RefreshAerialProfile()
{
	if (!bAirRules) return;
	if (!AirRules.LearnQuest.empty())
	{
		const UGameInstance* GI = GetGameInstance();
		const UVelorneNarrativeSubsystem* Narr = GI ? GI->GetSubsystem<UVelorneNarrativeSubsystem>() : nullptr;
		AirRules.Learned = Narr && Narr->IsQuestDone(UTF8_TO_TCHAR(AirRules.LearnQuest.c_str()));
	}
	const velorne::AerialProfile Want = AirRules.ProfileFor(TCHAR_TO_UTF8(*Magic), Hero.Level());
	Aerial.TakeoffRatio = AirRules.TakeoffRatio;
	if (Want.Id != Aerial.P.Id) Aerial.SetProfile(Want);
}

void AVelorneCharacter::LevitatePressed(const FInputActionValue&)
{
	if (!Hero.CanAct() || DialogOpen()) return;
	UCharacterMovementComponent* Move = GetCharacterMovement();
	RefreshAerialProfile();
	Aerial.Toggle(Move->IsMovingOnGround(), GetActorLocation().Z / 100.0, Hero.Lev);
	if (Aerial.Flying()) Move->SetMovementMode(MOVE_Flying);
}

void AVelorneCharacter::UpdateMecaniques(float DeltaSeconds)
{
	if (!bMeca)
	{
		static bool bTried = false;
		if (bTried) return;
		bTried = true;
		bMeca = Meca.LoadFile(TCHAR_TO_UTF8(*FPaths::Combine(VelorneFiles::DataDir(), TEXT("fiches"), TEXT("mecaniques.json"))));
		if (!bMeca) UE_LOG(LogTemp, Warning, TEXT("Mécaniques de zone : mecaniques.json illisible"));
		return;
	}
	if (Hero.Dead()) return;
	MecaClock = GetWorld()->GetTimeSeconds();   // même horloge que l'eau et les mirages
	const double X = GetActorLocation().X / 100.0, Y = GetActorLocation().Y / 100.0;
	const bool bConfins = X >= 192.0 && X < 288.0 && Y >= 504.0 && Y < 576.0;
	bool bMonte = false;
	if (bSprintHeld) if (UVelorneNarrativeSubsystem* S = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>()) bMonte = S->HasFlag(TEXT("monture_apprise"));
	MecaFx = Meca.Evaluer(X, Y, MecaClock, bMonte, bConfins ? "confins" : "");
	{   // monture : un volume brun sous le héros, visible seulement quand il court monté (aucun modèle fourni : à remplacer par un cheval)
		const bool bShow = bMonte && MecaFx.VitesseMult > 1.0 && GetVelocity().Size2D() > 50.f;
		if (bShow && !MountMesh)
		{
			UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
			UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
			if (Cube)
			{
				MountMesh = NewObject<UStaticMeshComponent>(this, TEXT("Monture"));
				MountMesh->SetupAttachment(GetRootComponent()); MountMesh->RegisterComponent();
				MountMesh->SetStaticMesh(Cube); MountMesh->SetCastShadow(false);
				MountMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
				MountMesh->SetRelativeLocation(FVector(0.f, 0.f, -70.f)); MountMesh->SetRelativeScale3D(FVector(1.6f, 0.55f, 0.8f));
				if (Base) { UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(Base, this); D->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.35f, 0.22f, 0.12f)); MountMesh->SetMaterial(0, D); }
			}
		}
		if (MountMesh) MountMesh->SetVisibility(bShow);
	}
	if (MecaFx.Froid) Hero.Stamina.Drain(MecaFx.EnduranceDrainPs, DeltaSeconds);   // froid : l'endurance ne remonte plus
	if (MecaFx.Chaleur)                                                            // chaleur : dégâts par pas de 0,5 s
	{
		MecaHeatAcc += DeltaSeconds;
		if (MecaHeatAcc >= 0.5) { Hero.Health.Damage(Hero.Health.Max * MecaFx.PvPertePs * MecaHeatAcc); MecaHeatAcc = 0; }
	}
	else MecaHeatAcc = 0;
	if (MecaFx.Courant) AddActorWorldOffset(FVector(MecaFx.PousseX, MecaFx.PousseY, 0.0) * 100.0 * DeltaSeconds, true);   // courants : poussée constante
	if (MecaFx.RegenPvPs > 0.0) Hero.Health.Heal(MecaFx.RegenPvPs * DeltaSeconds);   // Lumière : régénération
}

void AVelorneCharacter::UpdateFlight(float DeltaSeconds)
{
	UCharacterMovementComponent* Move = GetCharacterMovement();
	RefreshAerialProfile();
	if (!Hero.Dead() && !(Monde && Monde->IsSteering()))
	{
		// hauteur au-dessus du sol : rayon vers le bas
		FHitResult Hit; const FVector From = GetActorLocation();
		FCollisionQueryParams Q; Q.AddIgnoredActor(this);
		const bool bGround = GetWorld()->LineTraceSingleByChannel(Hit, From, From - FVector(0, 0, 5000), ECC_Visibility, Q);
		const float Feet = From.Z - GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
		const double Alt = bGround ? (Feet - Hit.Location.Z) / 100.0 : 50.0;
		// combat aérien : les sorts lancés en vol gagnent une trajectoire d'énergie ; les effets centrés sur le héros suivent sa hauteur
		if (UVelorneCombatSubsystem* Cs = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>())
			Cs->SetCasterAir(Alt > 1.0 && !Move->IsMovingOnGround(), From.Z, bGround ? Hit.Location.Z : Feet);
		velorne::AirInput In;
		In.OnFloor = Aerial.Flying() ? Alt < 0.05 : Move->IsMovingOnGround();
		In.Z = Feet / 100.0; In.Altitude = Alt;
		In.Up = bAscendHeld; In.Down = bDescendHeld; In.Boost = bSprintHeld; In.Moving = GetVelocity().Size2D() > 50.f;
		In.Falling = GetVelocity().Z <= 0.f;
		if (UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>()) if (C->ArsenalEquipped()) In.Attacking = C->GetArsenal()->Busy();
		double LandStun = 0.0;
		const double Vz = Aerial.Step(DeltaSeconds, In, Hero.Lev, bAirRules ? AirRules.FallStunHeight : 4.0, bAirRules ? AirRules.FallStun : 0.6, LandStun);
		if (LandStun > 0.0) Hero.Status.Apply("stun", LandStun);
		if (Aerial.Iframes > 0.0) Hero.Iframes = FMath::Max(Hero.Iframes, Aerial.Iframes);   // fenêtre de protection de l'esquive aérienne
		if (Aerial.Flying())
		{
			if (Move->MovementMode != MOVE_Flying) Move->SetMovementMode(MOVE_Flying);
			Move->Velocity.Z = static_cast<float>(Vz * 100.0);
			if (Aerial.St == velorne::AirState::Dodge) { const FVector V = DodgeDir * AirDodgeSpeed * 100.f; Move->Velocity.X = V.X; Move->Velocity.Y = V.Y; }
		}
		else
		{
			if (Move->MovementMode == MOVE_Flying) Move->SetMovementMode(MOVE_Falling);
			if (Aerial.St == velorne::AirState::Glide && Move->IsFalling() && Move->Velocity.Z < Vz * 100.0) Move->Velocity.Z = static_cast<float>(Vz * 100.0);   // chute contrôlée
		}
		// en vol : le regard suit la caméra, le déplacement reste libre (reculer, contourner, se décaler en gardant la cible)
		const bool bStrafe = Aerial.Flying() || bAiming;
		Move->bOrientRotationToMovement = !bStrafe;
		bUseControllerRotationYaw = bStrafe && !LockTarget;
	}
	if (!Aerial.Message.empty()) { AddMessage(UTF8_TO_TCHAR(Aerial.Message.c_str()), 1.8f); Aerial.Message.clear(); }
}

// ---------------------------------------------------------------- magie unique et Pierres de Nyx (dossier V1.1)

void AVelorneCharacter::VelorneNyx(int32 Count) { Nyx.Stones = FMath::Max(0, Nyx.Stones + Count); AddMessage(FString::Printf(TEXT("[dev] Pierres de Nyx : %d"), Nyx.Stones), 3.f); }
void AVelorneCharacter::VelorneVolUniversel()
{
	AirRules.Universal = !AirRules.Universal; RefreshAerialProfile();
	AddMessage(FString::Printf(TEXT("[dev] Vol universel : %s (profil : %s)"), AirRules.Universal ? TEXT("oui") : TEXT("non"), *AerialProfileName()), 4.f);
}
void AVelorneCharacter::VelorneCampEssai()
{
	SpawnTrainingDummies();
	AddMessage(TEXT("Camp d'essai : boss, créatures et mannequins placés autour de toi."), 3.f);
}

void AVelorneCharacter::VelorneNiveau(int32 NewLevel)
{
	Hero.Prog.Level = FMath::Clamp(NewLevel, 1, static_cast<int32>(velorne::Progression::MaxLevel)); Hero.Prog.XpInLevel = 0;
	RefreshEquipment(); RefreshAerialProfile();
	AddMessage(FString::Printf(TEXT("[dev] Niveau %d (profil aérien : %s)"), Hero.Level(), *AerialProfileName()), 4.f);
}

void AVelorneCharacter::ApplyNyxMagic(const velorne::NyxDraw& D)
{
	const bool bFirst = Magic.IsEmpty();
	SetMagic(UTF8_TO_TCHAR(D.Family.c_str()), D.Tier);   // l'ancienne magie n'est plus possédée : ses compétences sont retirées
	if (bFirst && Monde) Monde->Intro.RitualDone();
	RefreshAerialProfile();
	UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	AddMessage(FString::Printf(TEXT("Nouvelle magie : %s (%s) — compétences équipées (touches 1 à 0)"), C ? *C->FamilyName(Magic) : *Magic, UTF8_TO_TCHAR(velorne::SpinRules::TierName(D.Tier))), 6.f);
}

void AVelorneCharacter::OpenMagic(int32 Page)
{
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (!N || !C) return;
	using FOpt = TPair<FString, TFunction<void()>>;
	auto U = [](const std::string& X) { return FString(UTF8_TO_TCHAR(X.c_str())); };
	TArray<FOpt> Opts;
	FString T;
	if (Page == 1)
	{
		T = TEXT("Historique des tirages (les plus récents en bas) :");
		if (Nyx.History.empty()) T += TEXT("\naucun tirage");
		for (const std::string& L : Nyx.History)
		{
			const size_t A = L.find(':'), B = L.find(':', A + 1);
			if (A == std::string::npos || B == std::string::npos) continue;
			T += FString::Printf(TEXT("\n%s : %s — %s"), *U(velorne::NyxSystem::KindName(L.substr(0, A))), *C->FamilyName(U(L.substr(A + 1, B - A - 1))), *U(L.substr(B + 1)));
		}
		Opts.Add(FOpt(TEXT("Retour"), [this]() { OpenMagic(0); }));
		Opts.Add(FOpt(TEXT("Fermer"), nullptr));
		N->ShowDialog(TEXT("Magie"), T, Opts);
		return;
	}
	T = Magic.IsEmpty() ? FString(TEXT("Magie actuelle : aucune. Le Maître Mage Orvael éveille la magie au Cercle des Arcanes."))
		: FString::Printf(TEXT("Magie actuelle : %s (%s) — ta seule magie."), *C->FamilyName(Magic), UTF8_TO_TCHAR(velorne::SpinRules::TierName(MagicTier)));
	T += FString::Printf(TEXT("\nMobilité aérienne : %s"), *AerialProfileName());
	T += FString::Printf(TEXT("\nPierres de Nyx : %d"), Nyx.Stones);
	T += TEXT("\n\nUn personnage ne possède qu'une magie. Un résultat plus rare remplace la tienne automatiquement ; un résultat de même rareté ou moins rare te sera proposé : tu pourras l'accepter ou garder ta magie (les Pierres dépensées ne sont pas rendues).");
	if (!bNyx) T += TEXT("\n\n(magie_nyx.json illisible : tirages indisponibles)");
	if (bNyx && Nyx.HasPending) Opts.Add(FOpt(TEXT("Résultat en attente : décider"), [this]() { ShowNyxDecision(); }));
	if (bNyx)
	{
		Opts.Add(FOpt(FString::Printf(TEXT("Spin Épique (%d Pierres)"), Nyx.Costs["epique"]), [this]() { OpenNyx(TEXT("epique")); }));
		Opts.Add(FOpt(FString::Printf(TEXT("Spin Légendaire (%d Pierres)"), Nyx.Costs["legendaire"]), [this]() { OpenNyx(TEXT("legendaire")); }));
		Opts.Add(FOpt(TEXT("Historique des tirages"), [this]() { OpenMagic(1); }));
	}
	Opts.Add(FOpt(TEXT("Fermer"), nullptr));
	N->ShowDialog(TEXT("Magie"), T, Opts);
}

void AVelorneCharacter::OpenNyx(const FString& Kind)
{
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (!N || !C || !bNyx) return;
	using FOpt = TPair<FString, TFunction<void()>>;
	const std::string K = TCHAR_TO_UTF8(*Kind);
	const std::string Cur = TCHAR_TO_UTF8(*Magic);
	const int32 Cost = Nyx.Costs.count(K) ? Nyx.Costs[K] : 0;
	const int32 Tier = Nyx.Guaranteed.count(K) ? Nyx.Guaranteed[K] : 0;
	FString T = FString::Printf(TEXT("%s — rareté garantie : %s\nCoût : %d Pierres de Nyx  ·  Tu en possèdes : %d\n"),
		UTF8_TO_TCHAR(velorne::NyxSystem::KindName(K).c_str()), UTF8_TO_TCHAR(velorne::SpinRules::TierName(Tier)), Cost, Nyx.Stones);
	T += Magic.IsEmpty() ? FString(TEXT("Magie actuelle : aucune\n")) : FString::Printf(TEXT("Magie actuelle : %s (%s), exclue du tirage\n"), *C->FamilyName(Magic), UTF8_TO_TCHAR(velorne::SpinRules::TierName(MagicTier)));
	const std::string Rule = velorne::NyxSystem::Behavior(!Magic.IsEmpty(), MagicTier, Tier);
	T += Rule == "attribution" ? TEXT("Règle : la magie obtenue te sera attribuée directement.")
		: (Rule == "automatique" ? TEXT("Règle : résultat plus rare que ta magie, remplacement automatique.")
		: TEXT("Règle : résultat de même rareté ou moins rare, tu choisiras de l'accepter ou de garder ta magie (Pierres non rendues en cas de refus)."));
	T += TEXT("\n\nMagies possibles et chances :");
	for (const velorne::NyxCandidate& Cd : Nyx.Candidates(K, Cur))
		T += FString::Printf(TEXT("\n%s — %.2f %%"), *C->FamilyName(UTF8_TO_TCHAR(Cd.Family.c_str())), Cd.Chance);
	TArray<FOpt> Opts;
	const std::string Why = Nyx.CanDraw(K, Cur);
	if (Why.empty())
		Opts.Add(FOpt(FString::Printf(TEXT("Confirmer le tirage (%d Pierres)"), Cost), [this, K]() {
			velorne::XorShiftRandom Rng((++SpinSeed + static_cast<uint64>(FDateTime::Now().GetTicks())) * 0x9E3779B97F4A7C15ull);
			velorne::NyxDraw D; std::string W;
			if (!Nyx.Draw(K, TCHAR_TO_UTF8(*Magic), MagicTier, Rng, D, &W)) { AddMessage(UTF8_TO_TCHAR(W.c_str()), 3.f); return; }
			if (D.Behavior == "confirmation") { SaveGame(); ShowNyxDecision(); return; }
			ApplyNyxMagic(D);
			SaveGame();
			UVelorneCombatSubsystem* Cs = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
			if (UVelorneNarrativeSubsystem* Ns = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>())
				Ns->ShowDialog(TEXT("Pierres de Nyx"), FString::Printf(TEXT("%s : %s (%s).\n%s"), UTF8_TO_TCHAR(velorne::NyxSystem::KindName(D.Kind).c_str()),
					Cs ? *Cs->FamilyName(Magic) : *Magic, UTF8_TO_TCHAR(velorne::SpinRules::TierName(D.Tier)),
					D.Behavior == "automatique" ? TEXT("Plus rare que ta magie précédente : elle la remplace automatiquement.") : TEXT("C'est désormais ta magie.")),
					{TPair<FString, TFunction<void()>>(TEXT("Continuer"), nullptr)});
		}));
	else T += FString::Printf(TEXT("\n\nTirage impossible : %s."), UTF8_TO_TCHAR(Why.c_str()));
	Opts.Add(FOpt(TEXT("Annuler (aucune Pierre dépensée)"), [this]() { OpenMagic(0); }));
	N->ShowDialog(TEXT("Pierres de Nyx"), T, Opts);
}

void AVelorneCharacter::ShowNyxDecision()
{
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (!N || !C || !Nyx.HasPending) return;
	using FOpt = TPair<FString, TFunction<void()>>;
	const FString New = C->FamilyName(UTF8_TO_TCHAR(Nyx.Pending.Family.c_str()));
	const FString Old = Magic.IsEmpty() ? FString(TEXT("aucune")) : C->FamilyName(Magic);
	const FString T = FString::Printf(TEXT("Résultat : %s (%s)\nTa magie actuelle : %s (%s)\n\nACCEPTER LA NOUVELLE MAGIE : ton ancienne magie est remplacée, %s devient ta seule magie.\nCONSERVER MA MAGIE ACTUELLE : le résultat est refusé, %s reste active. Les Pierres dépensées ne sont pas rendues.\n\n(Fermer cette fenêtre ne décide rien : touche P pour y revenir.)"),
		*New, UTF8_TO_TCHAR(velorne::SpinRules::TierName(Nyx.Pending.Tier)), *Old, UTF8_TO_TCHAR(velorne::SpinRules::TierName(MagicTier)), *New, *Old);
	N->ShowDialog(TEXT("Pierres de Nyx"), T, {
		FOpt(TEXT("ACCEPTER LA NOUVELLE MAGIE"), [this]() { velorne::NyxDraw D; if (Nyx.Accept(D)) { ApplyNyxMagic(D); SaveGame(); } }),
		FOpt(TEXT("CONSERVER MA MAGIE ACTUELLE"), [this]() { Nyx.Refuse(); SaveGame(); AddMessage(TEXT("Tu gardes ta magie actuelle."), 3.f); }) });
}

// ---------------------------------------------------------------- sauvegarde (SaveSystem Godot, format vel_td_save_v1)

FString AVelorneCharacter::SavePath() const { return FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("velorne_sauvegarde.json")); }
bool AVelorneCharacter::HasSave() const { return IFileManager::Get().FileExists(*SavePath()); }

bool AVelorneCharacter::SaveGame()
{
	velorne::HeroSave S;
	const FVector P = GetActorLocation();
	S.X = P.X / 100.0; S.Y = P.Y / 100.0; S.Z = P.Z / 100.0;
	if (Controller) { S.CamYaw = Controller->GetControlRotation().Yaw; S.CamPitch = Controller->GetControlRotation().Pitch; }
	if (UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>()) { S.Mp = C->GetMana(); S.Ult = C->GetUlt(); S.Style = TCHAR_TO_UTF8(*C->GetStyleId()); }
	S.SelectedSpell = SelectedSlot;
	S.Date = TCHAR_TO_UTF8(*FDateTime::Now().ToString(TEXT("%Y-%m-%d %H:%M:%S")));
	S.Extra = SaveExtra;
	if (Monde) { S.Extra.Set("heure", static_cast<double>(Monde->Hour)); S.Extra.Set("monde", Monde->SaveSystems()); }
	S.Extra.Set("magie", std::string(TCHAR_TO_UTF8(*Magic))); S.Extra.Set("magie_rang", MagicTier); S.Extra.Set("spin_pity", SpinsSinceEpic);
	if (UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>()) if (C->GetArsenal()) S.Extra.Set("arsenal", C->GetArsenal()->Save());
	if (bNyx) S.Extra.Set("nyx", Nyx.Save());
	S.Extra.Set("objets", Pack.ToJson());
	SaveRpg(S.Extra);
	if (UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>())
	{
		velorne::Json Saga; if (velorne::Json::Parse(TCHAR_TO_UTF8(*N->SaveToString()), Saga)) S.Extra.Set("narr", Saga);
		velorne::Json Inv = velorne::Json::MakeObject(); for (const auto& KV : N->Inventory) Inv.Set(TCHAR_TO_UTF8(*KV.Key), static_cast<double>(KV.Value));
		S.Extra.Set("inventory", Inv);
	}
	const velorne::Json J = velorne::SaveHero(Hero, S);
	return FFileHelper::SaveStringToFile(UTF8_TO_TCHAR(J.Dump().c_str()), *SavePath(), FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM);
}

bool AVelorneCharacter::LoadGame()
{
	velorne::Json J;
	if (!VelorneFiles::Read(SavePath(), J)) return false;
	velorne::HeroSave S;
	if (!velorne::LoadHero(J, Hero, S)) { AddMessage(TEXT("Sauvegarde illisible"), 3.f); return false; }
	bWasDead = false; Aerial.Reset();
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	SetActorLocation(FVector(S.X * 100.0, S.Y * 100.0, S.Z * 100.0), false, nullptr, ETeleportType::TeleportPhysics);
	if (Controller) Controller->SetControlRotation(FRotator(S.CamPitch, S.CamYaw, 0.f));
	if (UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>()) { C->EquipStyle(UTF8_TO_TCHAR(S.Style.c_str())); SyncProgression(); C->SetMana(static_cast<float>(S.Mp)); }
	SelectedSlot = FMath::Clamp(S.SelectedSpell, 1, 10);
	if (UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>()) if (C->GetArsenal()) { C->GetArsenal()->LoadSave(S.Extra.Get("arsenal")); ConfigureDefense(); }
	Nyx.LoadSave(S.Extra.Get("nyx"));
	Pack.FromJson(S.Extra.Get("objets"));   // ancienne sauvegarde : sac vide
	LoadRpg(S.Extra);   // race, métiers, camp, compagnon (anciennes sauvegardes : Humain, rien)
	RefreshEquipment();   // ancienne sauvegarde : 0 Pierre, rien en attente
	SaveExtra = S.Extra;
	if (Monde && S.Extra.Has("heure")) Monde->Hour = static_cast<float>(S.Extra.Get("heure").ToFloat());
	if (Monde && S.Extra.Has("monde")) Monde->LoadSystems(S.Extra.Get("monde"));
	SpinsSinceEpic = static_cast<int32>(S.Extra.Get("spin_pity").ToInt());
	if (S.Extra.Has("magie") && !S.Extra.Get("magie").Str().empty()) SetMagic(UTF8_TO_TCHAR(S.Extra.Get("magie").Str().c_str()), static_cast<int32>(S.Extra.Get("magie_rang").ToInt())); else { Magic.Reset(); MagicTier = 0; MagicSlots.Reset(); }
	if (UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>())
	{
		if (S.Extra.Has("narr")) N->LoadFromString(UTF8_TO_TCHAR(S.Extra.Get("narr").Dump().c_str()));
		N->Inventory.Empty();
		for (const auto& KV : S.Extra.Get("inventory").Members()) N->Inventory.Add(UTF8_TO_TCHAR(KV.first.c_str()), static_cast<int32>(KV.second.ToInt()));
	}
	if (FMath::Abs(S.X) < 1.0 && FMath::Abs(S.Y) < 1.0) PlaceAtStart();   // sauvegarde faite à l'origine du monde (héros coincé dans le décor) : retour au départ de Brumeval
	if (Monde) Monde->LoadAround(GetActorLocation());
	AddMessage(FString::Printf(TEXT("Partie chargée (%s)"), UTF8_TO_TCHAR(S.Date.c_str())), 3.f);
	return true;
}

void AVelorneCharacter::NewGame()
{
	IFileManager::Get().Delete(*SavePath());
	Hero = velorne::HeroState();
	Pack = velorne::Inventory();   // nouvelle partie : sac et équipement vides
	ResetRpg(); PendingScreen = 3;   // métiers, camp, race remis à zéro ; l'écran de création s'ouvre
	Hero.ApplyProgression(true);
	SyncProgression();
	if (UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>()) { C->SetMana(C->GetMaxMana()); if (C->GetArsenal()) C->GetArsenal()->LoadSave(velorne::Json::MakeObject()); }
	Nyx.LoadSave(velorne::Json::MakeObject()); Aerial.Reset();
	SaveExtra = velorne::Json::MakeObject();
	Magic.Reset(); MagicTier = 0; MagicSlots.Reset(); SpinsSinceEpic = 0;
	if (Monde) Monde->LoadSystems(velorne::Json::MakeObject());
	if (UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>()) { N->LoadFromString(TEXT("{}")); N->Inventory.Empty(); }
	PlaceAtStart();
	RespawnHero();
	AddMessage(TEXT("Nouvelle partie"), 2.5f);
}

void AVelorneCharacter::SaveKey(const FInputActionValue&) { AddMessage(SaveGame() ? TEXT("Partie sauvegardée") : TEXT("Échec de la sauvegarde"), 2.f); }
void AVelorneCharacter::LoadKey(const FInputActionValue&) { if (!LoadGame()) AddMessage(TEXT("Aucune sauvegarde"), 2.f); }
void AVelorneCharacter::NewGameKey(const FInputActionValue&) { NewGame(); }
void AVelorneCharacter::AscendOn(const FInputActionValue&) { bAscendHeld = true; }
void AVelorneCharacter::AscendOff(const FInputActionValue&) { bAscendHeld = false; }
void AVelorneCharacter::DescendOn(const FInputActionValue&) { bDescendHeld = true; }
void AVelorneCharacter::DescendOff(const FInputActionValue&) { bDescendHeld = false; }

// ---------------------------------------------------------------- monde, interaction, voyage

bool AVelorneCharacter::DialogOpen() const
{
	const UVelorneNarrativeSubsystem* S = GetGameInstance() ? GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>() : nullptr;
	return bUiOpen || (S && S->IsDialogOpen());   // un écran du HUD ouvert bloque aussi les actions du héros
}

bool AVelorneCharacter::InvestAttribute(int32 A)
{
	if (A < 0 || A > 4 || !Hero.Prog.Invest(static_cast<velorne::Attr>(A))) return false;
	RefreshEquipment();
	return true;
}

void AVelorneCharacter::PlaceAtStart()
{
	// départ : Brumeval, devant l'auberge (hero_spawn de brumeval_world.gd : 48,5 ; 66)
	if (!Monde || !Monde->HasWorldData()) { bStartPending = true; return; }   // monde pas encore lu : on réessaie à chaque image (héros coincé à l'origine sinon)
	bStartPending = false;
	for (const AVelorneMonde::FTravel& T : Monde->Travels())
		if (T.Id == TEXT("brumeval"))
		{
			Monde->LoadAround(T.At);
			float Z = 0.f; Monde->GroundZ(T.At, Z);
			SetActorLocation(FVector(T.At.X, T.At.Y, Z + 120.f), false, nullptr, ETeleportType::TeleportPhysics);
			RespawnPoint = GetActorLocation();
			return;
		}
}

FString AVelorneCharacter::GetRegionName() const { return Monde ? Monde->RegionNameAt(GetActorLocation()) : FString(); }

static const float TalkRange = 250.f;

FString AVelorneCharacter::GetInteractPrompt() const
{
	if (DialogOpen()) return FString();
	float Best = TalkRange; FString P;
	for (TActorIterator<AVelorneNpc> It(GetWorld()); It; ++It)
	{
		const float D = FVector::Dist(It->GetActorLocation(), GetActorLocation());
		if (It->bShown && D < Best) { Best = D; P = FString::Printf(TEXT("G : parler à %s"), *It->NpcName); }
	}
	for (TActorIterator<AVelorneChest> It(GetWorld()); It; ++It)
	{
		const float D = FVector::Dist(It->GetActorLocation(), GetActorLocation());
		if (!It->IsOpened() && D < Best) { Best = D; P = TEXT("G : ouvrir le coffre"); }
	}
	return P;
}

void AVelorneCharacter::InteractKey(const FInputActionValue&)
{
	UVelorneNarrativeSubsystem* S = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	if (!S) return;
	if (S->IsDialogOpen()) { if (S->DialogOptions().Num() == 1) S->Choose(0); return; }   // Entrée : continuer
	if (Hero.Dead()) return;
	if (Monde && Monde->LifeAction()) return;    // Brumeval : objets à examiner, secrets
	if (Monde && Monde->OceanAction()) return;   // bateau, plongée, récompenses sous-marines
	if (Monde && Monde->MineAction()) return;   // entrée et sortie des mines
	if (Monde && Monde->SwampAction()) return;   // perche : se dégager de la boue
	AActor* Best = nullptr; float BestD = TalkRange;
	for (TActorIterator<AVelorneNpc> It(GetWorld()); It; ++It)
	{ const float D = FVector::Dist(It->GetActorLocation(), GetActorLocation()); if (It->bShown && D < BestD) { BestD = D; Best = *It; } }
	for (TActorIterator<AVelorneChest> It(GetWorld()); It; ++It)
	{ const float D = FVector::Dist(It->GetActorLocation(), GetActorLocation()); if (!It->IsOpened() && D < BestD) { BestD = D; Best = *It; } }
	if (AVelorneNpc* N = Cast<AVelorneNpc>(Best)) { N->Talk(); return; }
	if (AVelorneChest* C = Cast<AVelorneChest>(Best))
	{
		const FString Got = C->Open();
		if (Got.StartsWith(TEXT("!"))) S->ShowDialog(C->DisplayLabel.IsEmpty() ? TEXT("Coffre") : C->DisplayLabel, Got.Mid(1), {TPair<FString, TFunction<void()>>(TEXT("Fermer"), nullptr)});
		else if (!Got.IsEmpty()) S->ShowDialog(C->DisplayLabel.IsEmpty() ? TEXT("Coffre") : C->DisplayLabel, FString::Printf(TEXT("Vous trouvez : %s."), *Got), {TPair<FString, TFunction<void()>>(TEXT("Fermer"), nullptr)});
	}
}

void AVelorneCharacter::TravelKey(const FInputActionValue&) { OpenTravel(0); }
void AVelorneCharacter::MapKey(const FInputActionValue&) { bMapOpen = !bMapOpen; }
void AVelorneCharacter::JournalKey(const FInputActionValue&) { bJournalOpen = !bJournalOpen; }
void AVelorneCharacter::AttributesKey(const FInputActionValue&) { OpenAttributes(); }

void AVelorneCharacter::SyncProgression()
{
	if (UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>())
		C->ApplyProgression(Hero.Prog.PhysBonus() + RpgPhysPct(), Hero.Prog.MagBonus() + RpgMagPct(), Hero.Prog.MaxMana() + MaxManaBonus);
}

void AVelorneCharacter::RefreshEquipment()
{
	Hero.ApplyProgression(false);
	ApplyRpgStats();   // PV, défense, vitesse, régénération : équipement, race, repas
	SyncProgression();
}

void AVelorneCharacter::AnnounceLevels(int32 Gained)
{
	if (Gained <= 0) return;
	RefreshEquipment();
	AddMessage(FString::Printf(TEXT("Niveau %d ! +%d point%s d'attribut (touche I)"), Hero.Level(), Gained, Gained > 1 ? TEXT("s") : TEXT("")), 5.f);
}

void AVelorneCharacter::OpenAttributes()
{
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	if (!N) return;
	using FOpt = TPair<FString, TFunction<void()>>;
	const velorne::Progression& P = Hero.Prog;
	FString T = FString::Printf(TEXT("Niveau %d  ·  XP %lld / %lld  ·  Points disponibles : %d\n"), P.Level, P.XpInLevel, velorne::Progression::XpToNext(P.Level), P.AttrPoints);
	T += FString::Printf(TEXT("\nForce %d (%d investis) : dégâts physiques +%.2f %%"), P.Value(velorne::Attr::Force), P.Invested[0], P.PhysBonus() * 100.0);
	T += FString::Printf(TEXT("\nMagie %d (%d investis) : puissance magique +%.2f %%"), P.Value(velorne::Attr::Magie), P.Invested[1], P.MagBonus() * 100.0);
	T += FString::Printf(TEXT("\nIntelligence %d (%d investis) : mana %.0f, lévitation %.0f"), P.Value(velorne::Attr::Intelligence), P.Invested[2], P.MaxMana(), P.MaxLevitation());
	T += FString::Printf(TEXT("\nVitalité %d (%d investis) : PV %.0f, endurance %.0f"), P.Value(velorne::Attr::Vitalite), P.Invested[3], P.MaxHp(), P.MaxStamina());
	T += FString::Printf(TEXT("\nAgilité %d (%d investis) : vitesse +%.2f %%, esquive −%.2f %%, parade +%.2f %%"), P.Value(velorne::Attr::Agilite), P.Invested[4], P.SpeedBonus() * 100.0, P.DodgeCostReduction() * 100.0, P.ParryBonus() * 100.0);
	TArray<FOpt> Opts;
	if (P.AttrPoints > 0)
		for (int32 A = 0; A < 5; ++A)
		{
			const velorne::Attr At = static_cast<velorne::Attr>(A);
			Opts.Add(FOpt(FString::Printf(TEXT("Investir en %s"), UTF8_TO_TCHAR(velorne::Progression::Name(At))), [this, N, At]()
			{
				const FString Prev(UTF8_TO_TCHAR(Hero.Prog.Preview(At).c_str()));
				N->ShowDialog(TEXT("Personnage — aperçu"), Prev, {
					FOpt(TEXT("Confirmer (1 point)"), [this, At]() { if (Hero.Prog.Invest(At)) { RefreshEquipment(); } OpenAttributes(); }),
					FOpt(TEXT("Retour"), [this]() { OpenAttributes(); })});
			}));
		}
	Opts.Add(FOpt(TEXT("Fermer"), nullptr));
	N->ShowDialog(TEXT("Personnage"), T, Opts);
}

void AVelorneCharacter::OpenArsenal(int32 Page)
{
	// Menu Armes : page 0 = résumé, 1 = combos, 2 = techniques, 3 à 5 = branches de l'arbre, 6 = maîtrise de toutes les armes
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	velorne::Arsenal* Ars = Combat ? Combat->GetArsenal() : nullptr;
	if (!N || !Ars) return;
	using FOpt = TPair<FString, TFunction<void()>>;
	auto U = [](const std::string& X) { return FString(UTF8_TO_TCHAR(X.c_str())); };
	TArray<FOpt> Opts;
	const velorne::ArsFamily* F = Ars->Family();
	if (!F && Page != 6)
	{
		N->ShowDialog(TEXT("Armes"), TEXT("L'arc garde ses règles d'avant : il n'a pas encore de dossier (combos, maîtrise, arbre).\nChangez d'arme avec T."),
			{FOpt(TEXT("Maîtrise de toutes les armes"), [this]() { OpenArsenal(6); }), FOpt(TEXT("Fermer"), nullptr)});
		return;
	}
	const std::string Fam = Ars->Current;
	const int32 Points = Ars->SkillPointsAvailable(Hero.Prog);
	FString T;
	if (Page == 0)
	{
		T = FString::Printf(TEXT("%s — maîtrise %d/5 : %s (%.0f %% vers le rang suivant)\n"), *U(F->Name), Ars->Rank(Fam), *U(Ars->RankName(Fam)), Ars->RankProgress(Fam) * 100.0);
		T += U(F->Identity) + TEXT("\nSignature : ") + U(F->Signature) + TEXT("\nForces : ") + U(F->Strengths) + TEXT("\nFaiblesses : ") + U(F->Weaknesses);
		T += FString::Printf(TEXT("\nAffinité Force %.2f%s  ·  Points de compétence : %d"), F->ForceAffinity, F->Secondary.empty() ? TEXT("") : *(TEXT(" (et ") + U(F->Secondary) + TEXT(")")), Points);
		if (Fam == "katana") T += Ars->TwoHanded ? TEXT("\nPrise : deux mains (Y pour changer)  ·  Alt : posture de dégainage") : TEXT("\nPrise : une main (Y pour changer)  ·  Alt : posture de dégainage");
		if (const velorne::ArsShield* Sh = Ars->Shield()) T += FString::Printf(TEXT("\nBouclier : %s — stabilité %.0f, dégâts bloqués %.0f %%"), *U(Sh->Name), Ars->StabilityMax(), (1.0 - Ars->GuardMult()) * 100.0);
		T += TEXT("\n\nCommandes : clic gauche légère · R lourde (maintenir = chargée) · O technique · F garde/parade · Ctrl esquive");
		Opts.Add(FOpt(TEXT("Combos"), [this]() { OpenArsenal(1); }));
		Opts.Add(FOpt(TEXT("Techniques spéciales"), [this]() { OpenArsenal(2); }));
		for (int32 B = 0; B < static_cast<int32>(F->Branches.size()); ++B) { const int32 Pg = 3 + B; Opts.Add(FOpt(TEXT("Arbre : ") + U(F->Branches[B]), [this, Pg]() { OpenArsenal(Pg); })); }
		Opts.Add(FOpt(TEXT("Maîtrise de toutes les armes"), [this]() { OpenArsenal(6); }));
		Opts.Add(FOpt(TEXT("Fermer"), nullptr));
		N->ShowDialog(TEXT("Armes"), T, Opts);
		return;
	}
	if (Page == 1)
	{
		T = TEXT("L légère · H lourde · C chargée · R en courant · A/J en l'air (légère/lourde) · D après esquive · P après parade parfaite · V après déviation · B après blocage · G posture de dégainage\n");
		for (const velorne::ArsCombo& C : F->Combos)
		{
			FString Seq; for (const std::string& Tk : C.Tokens) Seq += (Seq.IsEmpty() ? TEXT("") : TEXT("-")) + U(Tk);
			const bool Ok = Ars->ComboAvailable(*F, C);
			FString Why;
			if (!Ok) { if (Ars->Rank(Fam) < C.Rank) Why = FString::Printf(TEXT(" — maîtrise %d"), C.Rank); else if (!C.Node.empty() && !Ars->Owns(Fam, C.Node)) Why = TEXT(" — nœud ") + U(C.Node); else Why = TEXT(" — autre prise"); }
			T += FString::Printf(TEXT("\n%s %s : %s (%s)%s"), Ok ? TEXT("[X]") : TEXT("[ ]"), *Seq, *U(C.Name), *U(C.Category), *Why);
		}
	}
	else if (Page == 2)
	{
		const velorne::ArsTechnique* Eq = Ars->EquippedTechnique();
		T = TEXT("Technique équipée (touche O) : ") + (Eq ? U(Eq->Name) : FString(TEXT("aucune")));
		for (const velorne::ArsTechnique& Tq : F->Techniques)
		{
			const bool Ok = Ars->Rank(Fam) >= Tq.Rank;
			T += FString::Printf(TEXT("\n%s %s — %.0f endurance, recharge %.0f s%s : %s"), Ok ? TEXT("[X]") : TEXT("[ ]"), *U(Tq.Name), Tq.Cost, Tq.Cooldown, Ok ? TEXT("") : *FString::Printf(TEXT(" (maîtrise %d)"), Tq.Rank), *U(Tq.Text));
			if (Ok && (!Eq || Eq->Id != Tq.Id)) { const std::string Id = Tq.Id; Opts.Add(FOpt(TEXT("Équiper : ") + U(Tq.Name), [this, Ars, Id]() { Ars->EquipTechnique(Id); OpenArsenal(2); })); }
		}
	}
	else if (Page >= 3 && Page <= 5)
	{
		const int32 B = Page - 3;
		if (B >= static_cast<int32>(F->Branches.size())) { OpenArsenal(0); return; }
		const std::string Branch = F->Branches[B];
		T = FString::Printf(TEXT("Branche %s  ·  Points disponibles : %d\n(rythme provisoire : 1 point de compétence par niveau, en attendant ta décision)\n"), *U(Branch), Points);
		for (const velorne::ArsNode& Nd : F->Nodes)
		{
			if (Nd.Branch != Branch) continue;
			const std::string St = Ars->NodeStatus(Fam, Nd, Hero.Prog);
			T += FString::Printf(TEXT("\n%s %s — %s [%s]"), Ars->Owns(Fam, Nd.Id) ? TEXT("[X]") : TEXT("[ ]"), *U(Nd.Name), *U(Nd.Text), *U(St));
			if (St.rfind("disponible", 0) == 0)
			{
				const std::string Id = Nd.Id; const std::string Fm = Fam;
				Opts.Add(FOpt(TEXT("Apprendre : ") + U(Nd.Name), [this, Ars, Id, Fm, Page]() {
					const std::string R = Ars->BuyNode(Fm, Id, Hero.Prog);
					if (!R.empty()) AddMessage(UTF8_TO_TCHAR(R.c_str()), 2.f);
					ConfigureDefense(); OpenArsenal(Page); }));
			}
		}
	}
	else if (Page == 6)
	{
		T = TEXT("Maîtrise par arme (indépendante du niveau du personnage) :");
		for (const std::string& Id : Ars->Order)
		{
			const velorne::ArsFamily& Fa = Ars->Families[Id];
			T += FString::Printf(TEXT("\n%s — rang %d %s"), *U(Fa.Name), Ars->Rank(Id), *U(Ars->RankName(Id)));
			if (Ars->Rank(Id) < 5) T += FString::Printf(TEXT(" (%.0f %%)"), Ars->RankProgress(Id) * 100.0);
		}
		T += TEXT("\nArc : règles d'avant, sans dossier.");
	}
	Opts.Add(FOpt(TEXT("Retour"), [this]() { OpenArsenal(0); }));
	Opts.Add(FOpt(TEXT("Fermer"), nullptr));
	N->ShowDialog(TEXT("Armes"), T, Opts);
}

void AVelorneCharacter::GrappleKey(const FInputActionValue&) { if (Monde && !Hero.Dead()) Monde->Grapple(); }

void AVelorneCharacter::OpenTravel(int32 Page)
{
	// voyage rapide entre les relais (en attendant la carte du monde et les routes) : 7 relais par page
	UVelorneNarrativeSubsystem* S = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	if (!S || !Monde || (S->IsDialogOpen() && Page == 0) || Hero.Dead()) return;
	TArray<TPair<FString, TFunction<void()>>> Opts;
	const TArray<AVelorneMonde::FTravel>& T = Monde->Travels();
	const int32 PerPage = 7, First = Page * PerPage;
	for (int32 i = First; i < T.Num() && i < First + PerPage; ++i)
	{
		const AVelorneMonde::FTravel Dest = T[i];
		Opts.Add(TPair<FString, TFunction<void()>>(Dest.Name, [this, Dest]() {
			Monde->LoadAround(Dest.At);
			float Z = 0.f; Monde->GroundZ(Dest.At, Z);
			Aerial.Reset(); GetCharacterMovement()->SetMovementMode(MOVE_Walking);
			SetActorLocation(FVector(Dest.At.X, Dest.At.Y, Z + 120.f), false, nullptr, ETeleportType::TeleportPhysics);
			RespawnPoint = GetActorLocation();
			AddMessage(FString::Printf(TEXT("Arrivée : %s"), *Dest.Name), 3.f);
		}));
	}
	const int32 Next = (First + PerPage < T.Num()) ? Page + 1 : 0;
	if (T.Num() > PerPage) Opts.Add(TPair<FString, TFunction<void()>>(TEXT("Autres relais…"), [this, Next]() { OpenTravel(Next); }));
	Opts.Add(TPair<FString, TFunction<void()>>(TEXT("Annuler"), nullptr));
	S->ShowDialog(TEXT("Voyage"), TEXT("Rejoindre un relais (touches 1 à 9) :"), Opts);
}

// ---------------------------------------------------------------- invocations (M-01 à M-05)

void AVelorneCharacter::SummonKey(const FInputActionValue&)
{
	UVelorneNarrativeSubsystem* S = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	if (!S || S->IsDialogOpen() || Hero.Dead()) return;
	TArray<TPair<FString, TFunction<void()>>> Opts;
	for (const velorne::SummonType& T : velorne::SummonType::All())
	{
		const std::string Id = T.Id;
		Opts.Add(TPair<FString, TFunction<void()>>(FString::Printf(TEXT("%s : %.0f PV, %.0f dégâts, coût %.0f — %s"), UTF8_TO_TCHAR(T.Id.c_str()), T.Hp, T.Damage, T.Cost, UTF8_TO_TCHAR(T.Ability.c_str())), [this, Id]() {
			std::string Why;
			const int32 Slot = Summons.Summon(Id, &Why);
			if (Slot < 0) { AddMessage(FString::Printf(TEXT("Invocation impossible : %s"), UTF8_TO_TCHAR(Why.c_str())), 2.5f); return; }
			const FTransform At(GetActorLocation() + GetActorRightVector() * (Slot == 0 ? -150.f : 150.f));
			AVelorneSummon* C = GetWorld()->SpawnActor<AVelorneSummon>(AVelorneSummon::StaticClass(), At);
			if (C) { C->Setup(*velorne::SummonType::Find(Id), Slot); Summoned[Slot] = C; }
			AddMessage(FString::Printf(TEXT("%s invoqué (emplacement %d)"), UTF8_TO_TCHAR(Id.c_str()), Slot + 1), 2.f);
		}));
	}
	Opts.Add(TPair<FString, TFunction<void()>>(TEXT("Annuler"), nullptr));
	S->ShowDialog(TEXT("Invocation"), FString::Printf(TEXT("Énergie %.0f / 100 · emplacements : %s, %s"), Summons.Energy,
		Summons.Active(0) ? UTF8_TO_TCHAR(Summons.Ids[0].c_str()) : (Summons.Cooldowns[0] > 0 ? *FString::Printf(TEXT("attente %.0f s"), Summons.Cooldowns[0]) : TEXT("libre")),
		Summons.Active(1) ? UTF8_TO_TCHAR(Summons.Ids[1].c_str()) : (Summons.Cooldowns[1] > 0 ? *FString::Printf(TEXT("attente %.0f s"), Summons.Cooldowns[1]) : TEXT("libre"))), Opts);
}

void AVelorneCharacter::AbilityKey(const FInputActionValue&)
{
	// capacité de la créature suivante (alterne entre les deux emplacements)
	for (int32 k = 0; k < velorne::SummonSlots::MaxSlots; ++k)
	{
		const int32 Slot = (NextAbilitySlot + k) % velorne::SummonSlots::MaxSlots;
		AVelorneSummon* C = Summoned[Slot];
		if (!C || C->IsDead()) continue;
		const velorne::SummonType* T = velorne::SummonType::Find(TCHAR_TO_UTF8(*C->TypeId));
		if (!T) continue;
		NextAbilitySlot = (Slot + 1) % velorne::SummonSlots::MaxSlots;
		if (C->AbilityCd > 0.f) { AddMessage(FString::Printf(TEXT("%s en recharge (%.0f s)"), UTF8_TO_TCHAR(T->Ability.c_str()), C->AbilityCd), 1.5f); return; }
		if (Summons.Energy < T->AbilityCost) { AddMessage(TEXT("Énergie insuffisante"), 1.5f); return; }
		if (C->UseAbility()) { Summons.SpendAbility(T->AbilityCost); AddMessage(FString::Printf(TEXT("%s : %s"), *C->TypeId, UTF8_TO_TCHAR(T->Ability.c_str())), 1.5f); }
		else AddMessage(TEXT("Aucune cible à portée"), 1.5f);
		return;
	}
	AddMessage(TEXT("Aucune créature invoquée (B pour invoquer)"), 1.5f);
}

void AVelorneCharacter::UpdateSummons(float DeltaSeconds)
{
	Summons.Step(DeltaSeconds);
	for (int32 s = 0; s < velorne::SummonSlots::MaxSlots; ++s)
		if (Summoned[s] && (Summoned[s]->IsDead() || Hero.Dead()))
		{
			Summoned[s]->Destroy(); Summoned[s] = nullptr;
			Summons.Kill(s);   // 60 s avant de pouvoir réinvoquer dans cet emplacement
			AddMessage(FString::Printf(TEXT("Emplacement %d libéré (60 s d'attente)"), s + 1), 2.f);
		}
}
