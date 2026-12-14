// Une région du monde (RegionNode Godot) construite au chargement : sol, décors, objets en instances, collisions du relief
// et des cases bloquées, eau, créatures et boss. Les maillages viennent de l'import (Outils/importer_monde.bat) ;
// sans import, un sol de remplacement est construit depuis le relief.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VelorneRegion.h"
#include "VelorneRegionActor.generated.h"

class UProceduralMeshComponent;
class UMeshComponent;
class UMaterialInterface;
class UStaticMesh;
class UStaticMeshComponent;
class UHierarchicalInstancedStaticMeshComponent;
class UInstancedStaticMeshComponent;
class AVelorneDummy;

UCLASS()
class VELORNE_API AVelorneRegionActor : public AActor
{
	GENERATED_BODY()

public:
	AVelorneRegionActor();
	/** Construit la région (données déjà lues). Manifeste : nom d'origine → objet Unreal ; Boss : ennemi → fichier de boss. */
	void Build(TSharedPtr<velorne::RegionData> InData, const TMap<FString, FString>& Manifest, const TMap<FString, FString>& BossFiles, float CullDistance);
	const velorne::RegionData* GetData() const { return Data.Get(); }
	/** Mode secours graphique (1 à 4) : 3 = village caché et objets proches seulement, 4 = objets cachés. */
	void Degrade(int32 Level);
	/** Vrai tant que les objets de la région se construisent progressivement. */
	bool IsBuilding() const { return bGroupsPending; }
	/** Secondes depuis le début de la construction progressive (très grand si terminée). */
	/** Temps depuis le début de la construction (très grand si finie). Ultra léger : « en construction » tant que le décor ou ses matériaux arrivent. */
	float BuildAge() const;
	/** Hauteur du sol (cm) au point donné (cm). */
	float GroundZ(const FVector& At) const;
	virtual void Destroyed() override;
	virtual void Tick(float DeltaSeconds) override;

	/** Zone sûre (village de Brumeval) : aucune créature n'y poursuit le héros. */
	static bool InSafeZone(double X, double Y);
	/** Un acteur placé par un autre système, détruit avec la région. */
	void Adopt(AActor* A) { Spawned.Add(A); }

private:
	void BuildGround(const TMap<FString, FString>& Manifest);
	void BuildInstances(const TMap<FString, FString>& Manifest, float CullDistance);
	/** Construit quelques groupes d'instances par image (la carte graphique intégrée ne supporte pas tout d'un coup). */
	void BuildGroupsStep(float DeltaSeconds);
	void BuildWalls();
	void BuildWater();
	UPROPERTY() UProceduralMeshComponent* WaterComp = nullptr;   // eau : monte et descend avec la marée sur les côtes
	bool bTide = false;
	void Populate(const TMap<FString, FString>& BossFiles);
	/** Décors en primitives des régions procédurales (Monde des Dragons : falaises, rochers, nids, stèles, dragons perchés ou en vol). */
	void BuildDecor();
	USceneComponent* BuildDragon(const FVector& At, float Yaw, const FLinearColor& Col, float S, bool bFly, USceneComponent*& WingL, USceneComponent*& WingR);
	struct FFlyer { USceneComponent* Pivot = nullptr; USceneComponent* WingL = nullptr; USceneComponent* WingR = nullptr; double Cx = 0, Cz = 0, R = 0, H = 0, A = 0, V = 0; };
	TArray<FFlyer> Flyers;
	float FlapT = 0.f;

	TSharedPtr<velorne::RegionData> Data;
	TMap<FString, FString> GroupManifest;
	int32 NextGroup = 0;
	int32 GroupsMissing = 0;
	int32 MeshWaits = 0;   // maillages encore en préparation : groupe reporté sans bloquer l'image
	float GroupCull = 6000.f;
	bool bGroupsPending = false;
	UPROPERTY() UStaticMesh* PendingObjects = nullptr;
	UPROPERTY() UStaticMeshComponent* Village = nullptr;
	// carte intégrée : les matériaux d'origine sont rendus un par un (première utilisation d'un matériau = pic de travail
	// du pilote ; tous à la fois, à l'apparition du village, la carte Intel décrochait : DXGI HUNG)
	struct FPendingMaterial { TWeakObjectPtr<UMeshComponent> Comp; int32 Slot = 0; TWeakObjectPtr<UMaterialInterface> Mat; };
	TArray<FPendingMaterial> PendingMaterials;
	int32 PendingMaterialNext = 0;
	float MaterialWait = 0.f;
	void DeferMaterials(UMeshComponent* Comp);
	void RestoreMaterialsStep(float DeltaSeconds);
	UPROPERTY() TArray<UHierarchicalInstancedStaticMeshComponent*> Hisms;
	int32 DegradeLevel = 0;   // village : posé après le sol, pas à la même image
	float GroupWait = 0.f;      // temps avant le prochain groupe
	float GroupElapsed = 0.f;   // temps écoulé depuis le début de la construction
	UPROPERTY() UProceduralMeshComponent* Collision = nullptr;
	UPROPERTY() TArray<AActor*> Spawned;
};
