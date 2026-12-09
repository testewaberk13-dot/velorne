// Gestionnaire du monde (RegionStreamer + RegionManager de Godot) : charge les régions autour du héros et décharge les
// autres (portable à 2 cœurs : peu de régions à la fois), place le héros au départ, voyage rapide entre les relais.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VelorneRegion.h"
#include "VelorneRoutes.h"
#include "VelorneRandom.h"
#include "VelorneWorldNet.h"
#include "VelorneSwamp.h"
#include "VelorneMine.h"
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
	static void ApplyLowEndSettings();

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
	void OpenSwampShop();
	TWeakObjectPtr<AVelorneRegionActor> SwampRegion;
	TMap<FString, velorne::MineLevel> Mines;
	TArray<TWeakObjectPtr<AActor>> MineProps;
	FVector SurfaceReturn = FVector::ZeroVector;
	void BuildMineGeometry(const velorne::MineLevel& M);
	void UpdateMines(float DeltaSeconds);
	UPROPERTY() class ADirectionalLight* Sun = nullptr;
public:
	/** Heure du jour (0-24) : 24 h de jeu en 480 s réelles. */
	float Hour = 9.f;
	static constexpr float HoursPerSecond = 24.f / 480.f;
};
