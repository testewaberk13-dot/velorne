// Gestionnaire du monde (RegionStreamer + RegionManager de Godot) : charge les régions autour du héros et décharge les
// autres (portable à 2 cœurs : peu de régions à la fois), place le héros au départ, voyage rapide entre les relais.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VelorneRegion.h"
#include "VelorneMecaniques.h"
#include "Engine/StaticMeshActor.h"
#include "VelorneRoutes.h"
#include "VelorneRandom.h"
#include "VelorneWorldNet.h"
#include "VelorneSwamp.h"
#include "VelorneMine.h"
#include "VelorneOcean.h"
#include "VelorneRegionQuests.h"
#include "VelorneIntro.h"
#include "VelorneBruLife.h"
#include "VelorneBruAnimals.h"
#include "VelorneMonde.generated.h"

class AVelorneRegionActor;
class AVelorneAlphaPack;
class AVelorneEnemy;

UCLASS()
class VELORNE_API AVelorneMonde : public AActor
{
	GENERATED_BODY()

public:
	AVelorneMonde();
	/** Marge de chargement autour du héros (m) et marge de déchargement (m). */
	UPROPERTY(EditAnywhere, Category = "Velorne") float LoadMargin = 25.f;
	UPROPERTY(EditAnywhere, Category = "Velorne") float UnloadMargin = 60.f;
	/** Distance d'affichage des objets (cm) : basse pour un portable. */
	UPROPERTY(EditAnywhere, Category = "Velorne") float CullDistance = 6000.f;
	bool HasWorldData() const { return Index.Regions.size() > 0; }
	/** Nom de la région où se trouve le point (cm), ou vide. */
	FString RegionNameAt(const FVector& At) const;
	/** Relais de voyage connus (identifiant, nom, position en cm). */
	struct FTravel { FString Id, Name, Region; FVector At; };
	const TArray<FTravel>& Travels() const { return TravelPoints; }
	/** Hauteur du sol (cm) si une région chargée couvre le point. */
	bool GroundZ(const FVector& At, float& OutZ) const;
	AVelorneRegionActor* RegionActorAt(const FVector& At) const;
	/** Charge la région sous le point, puis (bAll) ses voisines. Sans bAll, une seule région par appel : la carte graphique
	 *  intégrée ne supporte pas 60 000 objets créés dans la même image. */
	void LoadAround(const FVector& At, bool bAll = false);
	/** Réglages graphiques minimum (Intel HD) appliqués au lancement. */
	void ApplyLowEndSettings();
	/** Gouverneur graphique : si le jeu tombe sous ~7 images/s, coupe des effets par étapes (journalisé). */
	void ApplyGovStep(int32 Level);   // une étape du secours graphique (gouverneur ou mode secours)
	void UpdateGovernor(float DeltaSeconds);
	double GovLast = 0.0;
	float GovSum = 0.f, GovFrames = 0.f, GovWindow = 0.f, GovCool = 10.f;
	int32 GovLevel = 0;

	// ---- géographie : régions de jeu3d, chemins, routes nommées (carte du monde)
	velorne::WorldGeo Geo;
	velorne::RoadNet Net;
	velorne::NamedRoutes Named;
	/** Marais de Grisebrume : marée, boue, sangsues, gaz. */
	velorne::SwampModel Swamp;
	/** Action contextuelle (touche Parler) : perche pour sortir de la boue. Vrai si elle a servi. */
	bool SwampAction();
	/** Mines (Mithral, Monts de Fer, Cavernes de Lave) : entrée près du relais de la région, sortie au refuge. Vrai si l'action a servi. */
	bool MineAction();
	FString InsideMine;
	/** Obscurité de la salle de mine où se tient le héros (0 à 3), -1 hors des mines. */
	int32 MineDarkness() const;
	/** Grappin (Harpon des Abysses Côtières) : attire une cible légère, ou tire le héros vers une cible lourde. */
	bool Grapple();
	/** Océan : bateau, plongée sur les sites marqués, air. */
	velorne::Ocean Sea;
	bool OceanAction();
	bool IsUnderwater() const { return !Sea.Site.empty(); }
	/** À la barre (bateau de mer ou barque du marais) : les touches de déplacement pilotent. */
	bool IsSteering() const { return Sea.OnBoat || bOnBarque; }
	/** Quêtes de région (marais : Mère Odile, Brin, Gobo). */
	velorne::RegionQuests RQuests;
	/** Quête d'introduction de Brumeval : Théobald → Orvael (Magic Spin) → Kaelen (initiation à l'épée). */
	velorne::IntroQuest Intro;
	/** Vie de Brumeval : objets à examiner, 7 secrets, énigmes, évolution du village. */
	velorne::BruLife Life;
	bool LifeAction();
	/** Jour de jeu (les filons réapparaissent au bout de 3 jours). */
	int32 Day = 0;
	/** Route nommée sous les pieds du héros (vide si aucune). */
	FString CurrentRouteName;

	// ---- systèmes de la route (P4) : factions, dangers de voyage, embuscades, traques
	velorne::Factions Factions;
	velorne::Bounties Bounties;
	void OpenBountyBoard();
	velorne::Json SaveSystems() const;
	void LoadSystems(const velorne::Json& J);
	/** Parler à un PNJ cité comme source d'indice d'une arme cachée : la rumeur s'affiche une fois. */
	void HearHint(const FString& NpcName);
	TSet<FString> HintsHeard;
	/** Alphas de meute vaincus (ils ne reviennent pas) ; sauvegardés avec les systèmes du monde. */
	TSet<FString> AlphasDead;
	/** Fait apparaître un ennemi ; posé sur le sol de la région, sauf sous terre (mines : Z < -30 m). */
	AVelorneEnemy* SpawnFoe(const FString& Kind, const FVector& At, const FString& Name = FString(), float HpMult = 1.f);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	void LoadRegion(const FString& Id);
	void PlaceHiddenWeapons(const FString& Id, class AVelorneRegionActor* A);
	velorne::Json Hidden;
	velorne::RegionIndex Index;
	TMap<FString, FString> Manifest;
	TMap<FString, FString> BossFiles;
	UPROPERTY() TMap<FString, AVelorneRegionActor*> Loaded;
	TArray<FTravel> TravelPoints;
	float Timer = 0.f;
	float LastRegionLoad = -100.f;
	void UpdateRoads(float DeltaSeconds);
	void SpawnBoard();
	void Toast(const FString& Text);
	velorne::RoadEvents Events;
	velorne::XorShiftRandom Rng{12345};
	struct FEvent { velorne::RoadEvent::K Kind = velorne::RoadEvent::K::None; FString Faction; TArray<TWeakObjectPtr<AActor>> Foes; TWeakObjectPtr<AActor> Npc; float T = 0.f; bool bSprung = false; FVector At; };
	FEvent Ev;
	TMap<FString, TWeakObjectPtr<AActor>> Chiefs;
	UPROPERTY() AActor* Board = nullptr;
	UPROPERTY() TMap<FString, AVelorneAlphaPack*> Packs;
	void PlacePacks(const FString& RegionId, AVelorneRegionActor* A);
	void UpdateDay(float DeltaSeconds);
	void UpdateSwamp(float DeltaSeconds);
	/** Mirages du désert et de l'oasis : faux décors visibles de 11 h à 16 h, qui s'évanouissent à moins de 4 m. */
	void UpdateMirages(float DeltaSeconds);
	velorne::Mecaniques MirageDef; bool bMirageLoaded = false, bMirageTried = false;
	UPROPERTY() TArray<AStaticMeshActor*> MirageActors;
	void OpenSwampShop();
	TWeakObjectPtr<AVelorneRegionActor> SwampRegion;
	TMap<FString, velorne::MineLevel> Mines;
	/** Points d'interaction de la mine courante : sortie, échelles, ascenseur, raccourci, leviers, lampes, paroi, filons, étais, marchand. */
	struct FMineSpot { FString Kind, Id; FVector At; int32 Index = 0; FVector Dest = FVector::ZeroVector; };
	TArray<FMineSpot> MineSpots;
	TArray<TWeakObjectPtr<AActor>> MineProps;
	TMap<FString, TWeakObjectPtr<AActor>> MineVisuals;
	TWeakObjectPtr<AActor> MineWagon;
	TWeakObjectPtr<class UPointLightComponent> MineLantern;
	FVector SurfaceReturn = FVector::ZeroVector;
	int32 MineRoomIndex = -1;
	void BuildMine(velorne::MineLevel& M);
	void ClearMine();
	void UpdateMines(float DeltaSeconds);
	/** Animaux du village de Brumeval : créés à l'approche (moins de 100 m), retirés au-delà de 160 m. */
	void UpdateAnimals(float DeltaSeconds);
	velorne::BruAnimals Animals;
	bool bAnimalsReady = false;
	float CritterZTimer = 0.f;
	UPROPERTY() TArray<class AVelorneCritter*> CritterActors;
	void OpenMineShop();
	// océan
	struct FDock { FVector Water, Land; FString Region; };
	TArray<FDock> Docks;
	TMap<FString, TWeakObjectPtr<AActor>> DiveMarks;
	TArray<TWeakObjectPtr<AActor>> SiteProps;
	TWeakObjectPtr<AActor> BoatActor;
	float SiteSurfaceZ = 0.f;
	TArray<FVector> SitePockets;
	FVector SiteReward = FVector::ZeroVector;
	FVector LastPort = FVector::ZeroVector;
	uint32 SeaSeed = 12345u;
	void OnSeaRegion(const FString& Id, AVelorneRegionActor* A);
	void BuildSite(const FString& Id);
	void ClearSite();
	void PlaceBoat();
	void UpdateOcean(float DeltaSeconds);
	// marais : barque, pontons, île engloutie, planche pourrie, feux-follets, racines de vase
	void BuildSwampExtras(AVelorneRegionActor* A);
	void TalkRegionNpc(const FString& Npc, bool bShop);
	/** Forgeron, marchande, herboriste de Brumeval : conversation et services (forge, artisanat, alchimie, boutique). */
	void TalkService(class AVelorneNpc* Npc);
	void SpawnRoots();
	void SetBoatCollision(bool bOnWater);
	// Brumeval : PNJ de l'introduction, rituel, initiation
	void TalkIntro(class AVelorneNpc* Npc);
	bool IntroDialog(const FString& Key, const FString& Name);
	void OrvaelPage(const FString& Name, int32 Page);
	void StartRitual(const FString& Name);
	void StartTrial();
	void ClearTrial();
	void UpdateIntro(float DeltaSeconds);
	TArray<TWeakObjectPtr<class AVelorneDummy>> TrialDummies;
	TSet<int32> TrialSeenDead;
	void SayLines(const velorne::BruLife::Say& S, int32 I);
	bool bOnBarque = false;
	double BarqueX = 0, BarqueZ = 0;
	TWeakObjectPtr<AActor> BarqueActor, IslandActor, PlankActor;
	TArray<TWeakObjectPtr<AActor>> WispActors, RootActors;
	TArray<FVector2D> RootPts;
	TSet<int32> WispsSeen;
	FVector SwampSafe = FVector::ZeroVector;
	int32 MineToolLevel() const;
	UPROPERTY() class ADirectionalLight* Sun = nullptr;
public:
	/** Heure du jour (0-24) : 24 h de jeu en 480 s réelles. */
	float Hour = 9.f;
	static constexpr float HoursPerSecond = 24.f / 480.f;
};
