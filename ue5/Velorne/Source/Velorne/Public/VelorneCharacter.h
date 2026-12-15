// Héros jouable (équivalent de la Phase 1 Godot validée par le créateur) : déplacement, course, saut, caméra épaule,
// visée (L2), attaque (R2) sur le noyau de combat, Magic Spin d'essai. Commandes créées dans le code (Enhanced Input),
// pour ne dépendre d'aucun fichier .uasset.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "VelorneHero.h"
#include "VelorneSummons.h"
#include "VelorneArsenal.h"
#include "VelorneAerial.h"
#include "VelorneMecaniques.h"
#include "VelorneNyx.h"
#include "VelorneItems.h"
#include "VelorneRace.h"
#include "VelorneCamp.h"
#include "VelorneBindings.h"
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

	// ---- état du héros (vie, endurance, états, mort et reprise, progression) : noyau VelorneHero, testé hors d'Unreal
	/** Coup reçu (couleur du télégraphe : rouge, jaune, bleu). Renvoie le résultat : esquive, parade, garde, garde_brisee, touche. */
	FString ReceiveHit(double Damage, const FString& Color, const FString& Source);
	const velorne::HeroState& GetHeroState() const { return Hero; }
	velorne::HeroState& GetHeroStateMutable() { return Hero; }
	/** Ennemi vaincu : expérience, or, compteur. */
	void Reward(int32 Xp, int32 Gold);
	void AddMessage(const FString& Text, float Seconds = 3.f);
	const TArray<TPair<FString, float>>& GetMessages() const { return Messages; }
	AVelorneDummy* GetLockTarget() const { return LockTarget; }
	FString GetFlightState() const;
	/** Combat aérien : secondes de vol restantes au rythme actuel (-1 : au sol) et nom du profil aérien. */
	float FlightSecondsLeft() const;
	FString AerialProfileName() const;
	bool IsAirborneCombat() const { return Aerial.InAir(); }
	/** Pierres de Nyx possédées. */
	int32 GetNyxStones() const { return Nyx.Stones; }
	/** Console de développement (touche ² ou ~) : ajoute des Pierres de Nyx pour tester les tirages. */
	UFUNCTION(Exec) void VelorneNyx(int32 Count);
	/** Console de développement : bascule le vol universel (règle à trancher) pour tester les deux règles. */
	UFUNCTION(Exec) void VelorneVolUniversel();
	/** Console de développement : fixe le niveau du personnage (tests du vol appris). */
	UFUNCTION(Exec) void VelorneNiveau(int32 NewLevel);
	/** Console : fait venir les arènes de boss, le camp de créatures et les mannequins d'essai autour du héros. */
	UFUNCTION(Exec) void VelorneCampEssai();
	/** Nom de la région où se trouve le héros. */
	FString GetRegionName() const;
	/** Objet le plus proche avec lequel interagir (pour l'invite à l'écran). */
	FString GetInteractPrompt() const;
	/** Invocations : deux emplacements, énergie (M-01 à M-05). */
	velorne::SummonSlots Summons;
	int32 GetSelectedSlot() const { return SelectedSlot; }
	bool IsGuarding() const { return Hero.Guarding; }
	/** Sauvegarde (Saved/velorne_sauvegarde.json, format vel_td_save_v1) ; Extra : données des autres systèmes. */
	bool SaveGame();
	bool LoadGame();
	void NewGame();
	/** Point de reprise après la mort (village, feu de camp…). */
	UPROPERTY(EditAnywhere, Category = "Velorne|Heros") FVector RespawnPoint = FVector::ZeroVector;
	/** Données des autres systèmes à sauvegarder (village, narration, monde) : chaque système y écrit sa clé. */
	velorne::Json SaveExtra = velorne::Json::MakeObject();

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void PawnClientRestart() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;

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
	void HeavyRelease(const FInputActionValue& Value);
	void GripKey(const FInputActionValue& Value);
	void DrawKey(const FInputActionValue& Value);
	void TechniqueKey(const FInputActionValue& Value);
	void ArsenalKey(const FInputActionValue& Value);
	/** Menu Armes (touche L) : maîtrise, combos, techniques, arbres. */
	void OpenArsenal(int32 Page = 0);
	/** Recopie dans le héros les fenêtres de parade, la garde et le bouclier de la famille équipée. */
	void ConfigureDefense();
	/** Contexte de l'arsenal : position, visée, en l'air, course. */
	velorne::ArsContext ArsenalContext() const;
	void HandleArsenalEvents();
	void NextWeapon(const FInputActionValue& Value);
	void FireSpell(const FInputActionValue& Value);
	void SpellSlotKey(const FInputActionValue& Value);
	void SpellSelect(const FInputActionValue& Value);
	void CastSlot(int32 Slot);
	void BotStep(float Dt);   // essai automatique (-VelorneBot) : le héros se bat seul, pour tester sans clavier
	void DoAttack(bool bHeavy);
	float AimYaw() const;
	AVelorneDummy* FindAimTarget(float MaxDistance) const;
	void MagicSpin(const FInputActionValue& Value);
	void DodgePressed(const FInputActionValue& Value);
	void GuardOn(const FInputActionValue& Value);
	void GuardOff(const FInputActionValue& Value);
	void LockPressed(const FInputActionValue& Value);
	void LevitatePressed(const FInputActionValue& Value);
	void AscendOn(const FInputActionValue& Value);
	void AscendOff(const FInputActionValue& Value);
	void DescendOn(const FInputActionValue& Value);
	void DescendOff(const FInputActionValue& Value);
	void JumpPressed(const FInputActionValue& Value);
	void SaveKey(const FInputActionValue& Value);
	void LoadKey(const FInputActionValue& Value);
	void NewGameKey(const FInputActionValue& Value);
	void InteractKey(const FInputActionValue& Value);
	void TravelKey(const FInputActionValue& Value);
	void MapKey(const FInputActionValue& Value);
	void JournalKey(const FInputActionValue& Value);
	void AttributesKey(const FInputActionValue& Value);
	/** Menu Personnage (touche I) : cinq attributs, aperçu puis confirmation avant de dépenser un point. */
	void OpenAttributes();
	/** Envoie les bonus d'attributs au combat (Force selon l'arme, Magie, mana max). */
	void SyncProgression();
	/** Message de montée de niveau. */
	void AnnounceLevels(int32 Gained);
	void GrappleKey(const FInputActionValue& Value);
	void OpenTravel(int32 Page);
	void SummonKey(const FInputActionValue& Value);
	void AbilityKey(const FInputActionValue& Value);
	void UpdateSummons(float DeltaSeconds);
	void PlaceAtStart();
	bool DialogOpen() const;
	void UpdateHero(float DeltaSeconds);
	void UpdateLock(float DeltaSeconds);
	void UpdateFlight(float DeltaSeconds);
	void UpdateMecaniques(float DeltaSeconds);   // froid, chaleur, courants, monture, alternance Lumière/Ombre (fiches/mecaniques.json)
	void Die();
	void RespawnHero();
public:
	/** Sortie de secours si le héros reste coincé dans le décor : retour au départ de Brumeval (menu). */
	void ReturnToStart() { PlaceAtStart(); }
	/** Une sauvegarde existe (menu principal : Continuer et Charger sont grisés sinon). */
	bool HasSave() const;
	/** Carte du monde ouverte (touche N) : dessinée par le HUD. */
	bool bMapOpen = false;
	/** Journal de Brumeval (touche K ; J est le grappin). */
	bool bJournalOpen = false;

	/** Vrai tant qu'un écran plein cadre du HUD est ouvert (fiche, menu…) : le héros n'agit plus. */
	bool bUiOpen = false;

	/** Sac et équipement du héros ; marchand (catalogue provisoire, à valider). L'or est celui du héros (GetHeroState().Gold). */
	velorne::Inventory Pack;
	velorne::Merchant Shop;
	/** Recalcule vie maximale et bonus d'équipement après un changement d'équipement, de niveau ou d'attribut. */
	void RefreshEquipment();

	// ---- RPG : race, consommables, métiers, camp, compagnons, commandes (VelorneCharacterRpg.cpp) ----
	velorne::RaceState RaceSt;
	FString HeroName = TEXT("Voyageur");
	bool bCreated = false;                 // création du personnage faite (sinon l'écran de création s'ouvre)
	velorne::Buffs Buff;                   // élixirs et toniques
	velorne::CraftState Craft;             // niveaux de métier et recettes apprises
	velorne::CampState Camp;               // compagnon emmené, lien, repas, repos
	velorne::Bindings Binds;               // touches modifiées par le joueur
	/** Demande faite par un PNJ ou le menu : 1 artisanat (PendingStation 0 forge, 1 artisan, 2 alchimie), 2 marchand, 3 création. Lue puis remise à 0 par le HUD. */
	int32 PendingScreen = 0, PendingStation = 0;
	UPROPERTY() class AVelorneCompanion* CompanionActor = nullptr;
	double MaxManaBonus = 0;   // équipement, race, repas
	float SpeedExtra = 0.f;    // vitesse de race (fraction)
	void LoadRpgData();
	void ApplyRpgStats();                  // PV, mana, défense, vitesse, régénération : race, équipement, repas, élixirs
	double RpgPhysPct() const;             // bonus de dégâts physiques hors progression (en fraction)
	double RpgMagPct() const;
	bool UseItem(const FString& Id);       // consommable du sac (touche rapide ou clic)
	void QuickPotion(); void QuickEther(); void QuickOther();
	void ActivateRace();
	void CycleCompanionOrder();
	void SyncCompanion();
	bool CompanionUnlocked(const FString& Id) const;
	bool DangerNear(float Radius = 1400.f) const;
	bool RestAtCamp();
	bool CookMeal(const FString& MealId);
	/** Fabrique une recette (métier : Alchimiste +5 % de chance par niveau d'une potion de plus) ; renvoie vrai si fait, Msg = résultat ou raison. */
	bool CraftRecipe(const FString& RecipeId, FString& Msg);
	/** Améliore un objet (Index : case du sac, ou -1 - emplacement porté) chez le forgeron : -3 % d'or par niveau de forgeron. */
	bool UpgradeItem(int32 Index, FString& Msg);
	void ChooseRace(const FString& Id);
	void FinishCreation();
	void ApplyBindings();                  // reconstruit le contexte de commandes depuis Binds
	void SaveBindings() const;
	void LoadBindings();
	void TickRpg(float Dt);
	void OnEnemyDefeated();
	void SaveRpg(velorne::Json& Extra) const;
	void LoadRpg(const velorne::Json& Extra);
	void ResetRpg();
	void RaceKey(const FInputActionValue& V); void PotionKey(const FInputActionValue& V); void EtherKey(const FInputActionValue& V);
	void OtherConsoKey(const FInputActionValue& V); void CompanionKey(const FInputActionValue& V);
	/** Investit un point dans l'attribut A (0 à 4) si possible ; renvoie vrai si c'est fait. */
	bool InvestAttribute(int32 A);
	/** Entrée de déplacement redirigée vers le bateau (poussée, gouvernail). */
	FVector2D BoatInput = FVector2D::ZeroVector;
	bool IsAscendHeld() const { return bAscendHeld; }
	/** Magie innée (vide avant le rituel d'Orvael), rareté (1 à 5) et ses 10 compétences (touches 1 à 0). */
	FString Magic;
	int32 MagicTier = 0;
	TArray<FString> MagicSlots;
	void SetMagic(const FString& Family, int32 Tier);
	/** Magic Spin réel (taux du canon, garantie Épique au 5e tirage) : renvoie la rareté tirée. */
	int32 RitualSpin(bool& bForced);
	/** Menu Magie (touche P) : magie actuelle, Pierres de Nyx, tirages Épique et Légendaire, historique. */
	void OpenMagic(int32 Page = 0);
	/** Présentation d'un tirage (rareté garantie, coût, solde, magies admissibles, chances, règle de remplacement). */
	void OpenNyx(const FString& Kind);
	/** Décision sur un résultat de même rareté ou inférieur (accepter / conserver). */
	void ShowNyxDecision();
	bool IsDescendHeld() const { return bDescendHeld; }
	/** Multiplicateur de vitesse du terrain (boue, eau peu profonde, tourbière) posé par le monde. */
	float TerrainSpeed = 1.f;
	class AVelorneMonde* GetMonde() const { return Monde; }
private:
	FString SavePath() const;
	void SpawnTrainingDummies();
	void SetupHumanMesh();
	void UpdateAnimation(float DeltaSeconds);
	void PlayAnim(const FString& Name, bool bLoop, float Rate = 1.f);

	UPROPERTY() UInputMappingContext* Mapping = nullptr;
	UPROPERTY() UInputAction* RaceAction = nullptr;
	UPROPERTY() UInputAction* PotionAction = nullptr;
	UPROPERTY() UInputAction* EtherAction = nullptr;
	UPROPERTY() UInputAction* OtherConsoAction = nullptr;
	UPROPERTY() UInputAction* CompanionAction = nullptr;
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
	UPROPERTY() UInputAction* DodgeAction = nullptr;
	UPROPERTY() UInputAction* GuardAction = nullptr;
	UPROPERTY() UInputAction* LockAction = nullptr;
	UPROPERTY() UInputAction* LevitateAction = nullptr;
	UPROPERTY() UInputAction* AscendAction = nullptr;
	UPROPERTY() UInputAction* DescendAction = nullptr;
	UPROPERTY() UInputAction* SaveAction = nullptr;
	UPROPERTY() UInputAction* LoadAction = nullptr;
	UPROPERTY() UInputAction* NewGameAction = nullptr;
	UPROPERTY() UInputAction* InteractAction = nullptr;
	UPROPERTY() UInputAction* TravelAction = nullptr;
	UPROPERTY() UInputAction* MapAction = nullptr;
	UPROPERTY() UInputAction* JournalAction = nullptr;
	UPROPERTY() UInputAction* AttributesAction = nullptr;
	UPROPERTY() UInputAction* GrappleAction = nullptr;
	UPROPERTY() UInputAction* SummonAction = nullptr;
	UPROPERTY() UInputAction* AbilityAction = nullptr;
	UPROPERTY() UInputAction* GripAction = nullptr;
	UPROPERTY() UInputAction* DrawAction = nullptr;
	UPROPERTY() UInputAction* TechniqueAction = nullptr;
	UPROPERTY() UInputAction* ArsenalAction = nullptr;
	FVector LungeDir = FVector::ZeroVector;
	float LungeSpeed = 0.f, LungeT = 0.f;
	bool bShieldWas = false;
	UPROPERTY() class AVelorneSummon* Summoned[velorne::SummonSlots::MaxSlots] = {nullptr, nullptr};
	int32 NextAbilitySlot = 0;
	UPROPERTY() class AVelorneMonde* Monde = nullptr;
	int32 SelectedSlot = 1;   // sort de Feu choisi pour R1 (1 à 10)

	UPROPERTY() USkeletalMeshComponent* Hair = nullptr;
	UPROPERTY() TMap<FString, UAnimSequence*> Anims;
	FString CurrentAnim;
	float ActionTime = 0.f;   // durée restante d'une animation d'attaque jouée une fois
	bool bHumanMesh = false;
	bool bAiming = false;
	float AttackCooldown = 0.f;
	float DodgeBuffer = 0.f; bool bDodgeRetry = false;   // esquive mémorisée
	bool bStartPending = false;   // départ de Brumeval à placer dès que les données du monde sont lues
	bool bBot = false; float BotClock = 0.f, BotCast = 0.f, BotHit = 0.f, BotMove = 0.f; FVector BotDir = FVector::ForwardVector;
	int32 SpinsSinceEpic = 0;
	uint64 SpinSeed = 0;

	velorne::HeroState Hero;
	velorne::AerialMotion Aerial;
	velorne::AerialRules AirRules;
	bool bAirRules = false;
	UPROPERTY() UStaticMeshComponent* MountMesh = nullptr;
	velorne::Mecaniques Meca; bool bMeca = false; double MecaClock = 0, MecaHeatAcc = 0; velorne::MecEffets MecaFx;
	velorne::NyxSystem Nyx;
	bool bNyx = false;
	float LockHiddenT = 0.f;     // cible masquée par un obstacle depuis ce temps
	float AirDodgeSpeed = 0.f;
	void LoadMagicSystems();
	void RefreshAerialProfile();
	/** Applique une magie obtenue par les Pierres de Nyx (remplace l'unique magie possédée). */
	void ApplyNyxMagic(const velorne::NyxDraw& D);
	TArray<TPair<FString, float>> Messages;
	UPROPERTY() AVelorneDummy* LockTarget = nullptr;
	bool bSprintHeld = false;
	bool bAscendHeld = false;
	bool bDescendHeld = false;
	bool bWasDead = false;
	FVector DodgeDir = FVector::ZeroVector;
	float AutosaveTimer = 0.f;
	static constexpr float DodgeSpeed = 1100.f;   // 11 m/s (Godot)
	static constexpr float LockRange = 2000.f;    // 20 m
	static constexpr float AutosaveSeconds = 15.f;
};
