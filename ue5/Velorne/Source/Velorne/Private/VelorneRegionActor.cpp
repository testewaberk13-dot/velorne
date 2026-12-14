#include "VelorneRegionActor.h"
#include "VelorneGpu.h"
#include "VelorneMecaniques.h"
#include "HAL/PlatformMisc.h"
#include "Misc/Parse.h"
#include "Misc/CommandLine.h"
#include "Materials/Material.h"
#include "VelorneBossActor.h"
#include "VelorneEnemy.h"
#include "VelorneNpc.h"
#include "VelorneChest.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "VelorneLoadBudget.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "ProceduralMeshComponent.h"
#include "Math/RandomStream.h"
#include "Components/InstancedStaticMeshComponent.h"
#include <cmath>

using namespace velorne;

namespace
{
	FVector UeVec(double X, double Y, double Z) { return FVector(X * 100.0, Y * 100.0, Z * 100.0); }
	/** Collision des deux côtés : on ajoute chaque triangle dans l'autre sens. */
	void DoubleSided(TArray<int32>& T)
	{
		const int32 N = T.Num();
		for (int32 i = 0; i < N; i += 3) T.Append({T[i], T[i + 2], T[i + 1]});
	}
	FLinearColor WaterColor(const std::string& K)
	{
		if (K == "lava") return FLinearColor(1.f, 0.3f, 0.05f);
		if (K == "swamp") return FLinearColor(0.2f, 0.28f, 0.15f);
		if (K == "ice") return FLinearColor(0.7f, 0.85f, 0.95f);
		return FLinearColor(0.12f, 0.32f, 0.5f);
	}
}

AVelorneRegionActor::AVelorneRegionActor()
{
	PrimaryActorTick.bCanEverTick = true;   // seulement pour les dragons en vol (activé à la demande)
	PrimaryActorTick.bStartWithTickEnabled = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Racine"));
	Collision = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Collisions"));
	Collision->SetupAttachment(RootComponent);
	Collision->bUseComplexAsSimpleCollision = true;
	Collision->SetCollisionProfileName(TEXT("BlockAll"));
}

bool AVelorneRegionActor::InSafeZone(double X, double Y)
{
	return X >= 21.0 && X <= 72.0 && Y >= 31.0 && Y <= 72.0;   // zone surveillée par le garde de Brumeval (décision 4 du créateur)
}

float AVelorneRegionActor::GroundZ(const FVector& At) const
{
	return Data ? static_cast<float>(Data->Height(At.X / 100.0, At.Y / 100.0) * 100.0) : At.Z;
}

void AVelorneRegionActor::Build(TSharedPtr<RegionData> InData, const TMap<FString, FString>& Manifest, const TMap<FString, FString>& BossFiles, float CullDistance)
{
	Data = InData;
	if (!Data) return;
	BuildGround(Manifest);
	BuildInstances(Manifest, CullDistance);
	BuildWalls();
	BuildWater();
	BuildDecor();
	Populate(BossFiles);
}

void AVelorneRegionActor::BuildGround(const TMap<FString, FString>& Manifest)
{
	const RegionData& R = *Data;
	// relief → maillage de collision (et visible si le sol importé manque)
	TArray<FVector> V; TArray<int32> T; TArray<FVector> N; TArray<FVector2D> UV; TArray<FLinearColor> C; TArray<FProcMeshTangent> Tg;
	const int32 Nx = R.Nx, Nz = R.Nz;
	V.Reserve(Nx * Nz);
	for (int32 j = 0; j < Nz; ++j)
		for (int32 i = 0; i < Nx; ++i) { V.Add(UeVec(R.X0 + i * R.Step, R.Z0 + j * R.Step, R.H[j * Nx + i])); UV.Add(FVector2D(i * 0.25f, j * 0.25f)); N.Add(FVector::UpVector); }
	for (int32 j = 0; j < Nz - 1; ++j)
		for (int32 i = 0; i < Nx - 1; ++i)
		{
			const int32 a = j * Nx + i, b = a + 1, c = a + Nx, d = c + 1;
			T.Append({a, c, b, b, c, d});
		}
	DoubleSided(T);
	Collision->CreateMeshSection_LinearColor(0, V, T, N, UV, C, Tg, true);
	const FString* SolPath = Manifest.Find(FString::Printf(TEXT("Sol_%s"), UTF8_TO_TCHAR(R.Id.c_str())));
	UStaticMesh* Sol = SolPath ? LoadObject<UStaticMesh>(nullptr, **SolPath) : nullptr;
	if (VelorneGpu::Without(TEXT("sol"))) Sol = nullptr;   // essai de diagnostic : sol simple
	if (Sol)
	{
		Collision->SetMeshSectionVisible(0, false);
		UStaticMeshComponent* S = NewObject<UStaticMeshComponent>(this, TEXT("Sol"));
		S->SetupAttachment(RootComponent); S->SetStaticMesh(Sol); S->SetCollisionEnabled(ECollisionEnabled::NoCollision); S->RegisterComponent();
	}
	else if (UMaterialInterface* M = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")))
	{
		UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(M, this);
		D->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.22f, 0.3f, 0.16f));
		Collision->SetMaterial(0, D);
	}
	const FString* ObjPath = Manifest.Find(FString::Printf(TEXT("Objets_%s"), UTF8_TO_TCHAR(R.Id.c_str())));
	PendingObjects = (ObjPath && !VelorneGpu::Without(TEXT("village"))) ? LoadObject<UStaticMesh>(nullptr, **ObjPath) : nullptr;   // affiché plus tard (BuildGroupsStep)
}

void AVelorneRegionActor::BuildInstances(const TMap<FString, FString>& Manifest, float CullDistance)
{
	// Les groupes sont construits quelques-uns par image (BuildGroupsStep) : tout créer d'un coup fait « décrocher » la carte graphique.
	GroupManifest = Manifest;
	GroupCull = CullDistance;
	NextGroup = VelorneGpu::Without(TEXT("kits")) ? static_cast<int32>(Data->Groups.size()) : 0;   // essai de diagnostic : sans les objets
	GroupsMissing = 0;
	GroupWait = LoadBudget::StartDelay;      // le temps que le héros apparaisse et que la première image soit dessinée
	GroupElapsed = 0.f;
	bGroupsPending = NextGroup < static_cast<int32>(Data->Groups.size()) || PendingObjects != nullptr;
	if (bGroupsPending) SetActorTickEnabled(true);
}

void AVelorneRegionActor::Degrade(int32 Level)
{
	DegradeLevel = Level;
	if (Level >= 3 && Village) Village->SetVisibility(false);
	for (UHierarchicalInstancedStaticMeshComponent* Hm : Hisms)
	{
		if (!IsValid(Hm)) continue;
		if (Level >= 3) Hm->SetCullDistances(0, 1200);
		if (Level >= 4) Hm->SetVisibility(false);
	}
}

void AVelorneRegionActor::BuildGroupsStep(float DeltaSeconds)
{
	// Démarrage très lent : un groupe toutes les 0,4 s, puis de plus en plus vite (≈ 1 groupe par image après 40 s).
	GroupElapsed += DeltaSeconds;
#if WITH_EDITOR
	const bool bVillageReady = PendingObjects && !PendingObjects->IsCompiling();   // pas d'image bloquée pendant sa préparation
#else
	const bool bVillageReady = PendingObjects != nullptr;
#endif
	if (bVillageReady && GroupElapsed > 2.5f)   // le village (maillage lourd) : seul, 2,5 s après le sol
	{
		UStaticMeshComponent* O = NewObject<UStaticMeshComponent>(this, TEXT("Decors"));
		O->SetupAttachment(RootComponent); O->SetStaticMesh(PendingObjects); O->SetCollisionEnabled(ECollisionEnabled::NoCollision); O->SetCastShadow(false); O->RegisterComponent();
		Village = O;
		DeferMaterials(O);
		if (DegradeLevel >= 3) O->SetVisibility(false);
		UE_LOG(LogTemp, Log, TEXT("Vélorne : village affiché (%s) à %.1f s"), UTF8_TO_TCHAR(Data->Id.c_str()), GroupElapsed);
		PendingObjects = nullptr;
		GroupWait = FMath::Max(GroupWait, 1.5f);
	}
	GroupWait -= DeltaSeconds;
	if (GroupWait > 0.f) return;
	const LoadBudget::Pace Pc = LoadBudget::PaceAt(GroupElapsed);
	const bool bLight = VelorneGpu::UltraLight();
	GroupWait = bLight ? FMath::Max(0.15f, Pc.Wait * 2.5f) : Pc.Wait;   // ultra léger : un groupe à la fois, plus espacés
	const int32 RgStepGroups = bLight ? 1 : Pc.Groups;
	int32 Made = 0;
	while (NextGroup < static_cast<int32>(Data->Groups.size()) && Made < RgStepGroups)
	{
		const InstanceGroup& G = Data->Groups[NextGroup];
		const FString* Path = GroupManifest.Find(UTF8_TO_TCHAR(G.Mesh.c_str()));
		UStaticMesh* Mesh = Path ? LoadObject<UStaticMesh>(nullptr, **Path) : nullptr;
		if (!Mesh) { ++NextGroup; ++GroupsMissing; continue; }
#if WITH_EDITOR
		// jeu lancé sans cuisson : le maillage se prépare en arrière-plan. L'attacher maintenant bloquait l'image
		// (« Waiting on static mesh … being ready », images de 400 ms juste avant le plantage) : on attend sans bloquer,
		// et on lance déjà la préparation des deux groupes suivants.
		if (Mesh->IsCompiling())
		{
			for (int32 Ahead = 1; Ahead <= 2 && NextGroup + Ahead < static_cast<int32>(Data->Groups.size()); ++Ahead)
				if (const FString* P2 = GroupManifest.Find(UTF8_TO_TCHAR(Data->Groups[NextGroup + Ahead].Mesh.c_str()))) LoadObject<UStaticMesh>(nullptr, **P2);
			GroupWait = FMath::Max(GroupWait, 0.1f);
			++MeshWaits;
			break;
		}
#endif
		++NextGroup;
		const float Rad = Mesh->GetBounds().SphereRadius;
		float Cull = LoadBudget::CullFor(Rad, GroupCull);   // les petits objets disparaissent plus près
		if (bLight) Cull = Rad < 60.f ? FMath::Min(Cull, 900.f) : (Rad < 250.f ? FMath::Min(Cull, 1800.f) : FMath::Min(Cull, 4000.f));
		UHierarchicalInstancedStaticMeshComponent* H = NewObject<UHierarchicalInstancedStaticMeshComponent>(this);
		H->SetupAttachment(RootComponent);
		H->SetStaticMesh(Mesh);
		H->SetCollisionEnabled(ECollisionEnabled::NoCollision);   // les obstacles viennent du masque des cases bloquées (comme Godot)
		H->SetCullDistances(0, static_cast<int32>(Cull));
		H->bAffectDistanceFieldLighting = false;
		H->SetCastShadow(false);   // 30 000 objets avec ombres dynamiques font décrocher une carte graphique intégrée
		H->RegisterComponent();
		DeferMaterials(H);
		Hisms.Add(H);
		if (DegradeLevel >= 3) H->SetCullDistances(0, 1200);
		if (DegradeLevel >= 4) H->SetVisibility(false);
		const int32 Total = static_cast<int32>(G.Items.size());
		const int32 Stride = bLight ? FMath::Max(LoadBudget::Stride(Total), (Total + 299) / 300) : LoadBudget::Stride(Total);   // ultra léger : 300 objets par maillage au plus
		TArray<FTransform> Xf; Xf.Reserve(Total / Stride + 1);
		for (int32 k = 0; k < Total; k += Stride)
		{
			const InstanceXf& I = G.Items[k];
			FMatrix M = FMatrix::Identity;
			M.SetAxis(0, FVector(I.AxisX.X, I.AxisX.Y, I.AxisX.Z));
			M.SetAxis(1, FVector(I.AxisY.X, I.AxisY.Y, I.AxisY.Z));
			M.SetAxis(2, FVector(I.AxisZ.X, I.AxisZ.Y, I.AxisZ.Z));
			M.SetOrigin(UeVec(I.Origin.X, I.Origin.Y, I.Origin.Z));
			Xf.Add(FTransform(M));
		}
		H->AddInstances(Xf, false);
		UE_LOG(LogTemp, Log, TEXT("Vélorne : groupe %d/%d %s : %d objets, rayon %.0f cm, disparition %.0f m, à %.1f s"), NextGroup, static_cast<int32>(Data->Groups.size()), UTF8_TO_TCHAR(G.Mesh.c_str()), Xf.Num(), Rad, Cull / 100.f, GroupElapsed);
		++Made;
	}
	if (NextGroup >= static_cast<int32>(Data->Groups.size()) && !PendingObjects)
	{
		bGroupsPending = false;
		if (Flyers.Num() == 0 && PendingMaterialNext >= PendingMaterials.Num()) SetActorTickEnabled(false);
		if (MeshWaits > 0) UE_LOG(LogTemp, Log, TEXT("Vélorne : région %s, %d attentes de maillages en préparation (sans bloquer l'image)"), UTF8_TO_TCHAR(Data->Id.c_str()), MeshWaits);
		if (GroupsMissing > 0) UE_LOG(LogTemp, Warning, TEXT("Vélorne : région %s, %d objets non importés (lancer Outils/importer_monde.bat)"), UTF8_TO_TCHAR(Data->Id.c_str()), GroupsMissing);
	}
}

void AVelorneRegionActor::BuildWalls()
{
	// cases bloquées : une boîte de 3 m de haut par suite de cases d'une ligne, regroupées dans un seul maillage invisible
	TArray<FVector> V; TArray<int32> T;
	const double S = Data->Step;
	for (const RegionData::WallRun& W : Data->WallRuns())
	{
		const double Cx = (W.XA + W.XB) * 0.5;
		const double Z = Data->Height(Cx, W.Y) - 0.3;
		const FVector Mn = UeVec(W.XA, W.Y - S * 0.5, Z), Mx = UeVec(W.XB, W.Y + S * 0.5, Z + 3.0);
		const int32 b = V.Num();
		V.Append({FVector(Mn.X, Mn.Y, Mn.Z), FVector(Mx.X, Mn.Y, Mn.Z), FVector(Mx.X, Mx.Y, Mn.Z), FVector(Mn.X, Mx.Y, Mn.Z),
			FVector(Mn.X, Mn.Y, Mx.Z), FVector(Mx.X, Mn.Y, Mx.Z), FVector(Mx.X, Mx.Y, Mx.Z), FVector(Mn.X, Mx.Y, Mx.Z)});
		const int32 F[36] = {0, 2, 1, 0, 3, 2, 4, 5, 6, 4, 6, 7, 0, 1, 5, 0, 5, 4, 1, 2, 6, 1, 6, 5, 2, 3, 7, 2, 7, 6, 3, 0, 4, 3, 4, 7};
		for (int32 k = 0; k < 36; ++k) T.Add(b + F[k]);
	}
	// murs du village (segments épais et cercles de collision de jeu3d) : boîtes orientées et prismes à 8 faces
	auto Prism = [&](const TArray<FVector2D>& Base, double Z0, double Z1) {
		const int32 b = V.Num(), n = Base.Num();
		for (const FVector2D& P : Base) V.Add(FVector(P.X, P.Y, Z0 * 100.0));
		for (const FVector2D& P : Base) V.Add(FVector(P.X, P.Y, Z1 * 100.0));
		for (int32 k = 0; k < n; ++k) { const int32 a = b + k, c = b + (k + 1) % n; T.Append({a, c, a + n, c, c + n, a + n}); }
		for (int32 k = 1; k < n - 1; ++k) { T.Append({b, b + k + 1, b + k}); T.Append({b + n, b + n + k, b + n + k + 1}); }
	};
	for (const Json& M : Data->Extra.Get("murs").Items())
	{
		const double Hh = M.GetOr("h", 3.0).ToFloat();
		if (M.Has("seg"))
		{
			const Json& S4 = M.Get("seg"); const double Ep = M.GetOr("ep", 0.2).ToFloat() * 0.5;
			const FVector2D A(S4[0].ToFloat(), S4[1].ToFloat()), B(S4[2].ToFloat(), S4[3].ToFloat());
			FVector2D D = B - A; if (D.IsNearlyZero()) continue; D.Normalize(); const FVector2D Nn(-D.Y, D.X);
			const double Z = FMath::Min(Data->Height(A.X, A.Y), Data->Height(B.X, B.Y)) - 0.3;
			Prism({(A - Nn * Ep) * 100.0, (B - Nn * Ep) * 100.0, (B + Nn * Ep) * 100.0, (A + Nn * Ep) * 100.0}, Z, Z + Hh);
		}
		else if (M.Has("cercle"))
		{
			const FVector2D C(M.Get("cercle")[0].ToFloat(), M.Get("cercle")[1].ToFloat()); const double Rr = M.GetOr("r", 0.4).ToFloat();
			TArray<FVector2D> P; for (int32 k = 0; k < 8; ++k) P.Add((C + FVector2D(FMath::Cos(k * PI / 4.0), FMath::Sin(k * PI / 4.0)) * Rr) * 100.0);
			const double Z = Data->Height(C.X, C.Y) - 0.3;
			Prism(P, Z, Z + Hh);
		}
	}
	if (V.Num() == 0) return;
	DoubleSided(T);
	Collision->CreateMeshSection_LinearColor(1, V, T, {}, {}, {}, {}, true);
	Collision->SetMeshSectionVisible(1, false);
}

void AVelorneRegionActor::BuildWater()
{
	if (VelorneGpu::Without(TEXT("eau"))) return;
	const auto Tiles = Data->WaterTiles();
	if (Tiles.empty()) return;
	const double Y = Data->WaterKind == "lava" ? -0.25 : -0.35;
	TArray<FVector> V; TArray<int32> T; TArray<FVector> N;
	for (const auto& P : Tiles)
	{
		const int32 b = V.Num();
		V.Append({UeVec(P.first - 0.5, P.second - 0.5, Y), UeVec(P.first + 0.5, P.second - 0.5, Y), UeVec(P.first + 0.5, P.second + 0.5, Y), UeVec(P.first - 0.5, P.second + 0.5, Y)});
		N.Append({FVector::UpVector, FVector::UpVector, FVector::UpVector, FVector::UpVector});
		T.Append({b, b + 2, b + 1, b, b + 3, b + 2});
	}
	UProceduralMeshComponent* W = NewObject<UProceduralMeshComponent>(this, TEXT("Eau"));
	W->SetupAttachment(RootComponent); W->RegisterComponent();
	W->CreateMeshSection_LinearColor(0, V, T, N, {}, {}, {}, false);
	W->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	WaterComp = W; bTide = Data->Id == "cote" || Data->Id == "archipel" || Data->Id == "fjord";   // marées sur les côtes (cycle déterministe de 12 min)
	if (bTide) SetActorTickEnabled(true);
	UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Monde/Materiaux/M_Eau.M_Eau"));
	const bool bOwn = Base != nullptr;
	if (!Base) Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (Base)
	{
		UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(Base, this);
		D->SetVectorParameterValue(bOwn ? TEXT("Couleur") : TEXT("Color"), WaterColor(Data->WaterKind));
		if (bOwn && Data->WaterKind == "lava") D->SetScalarParameterValue(TEXT("Lumiere"), 1.6f);
		W->SetMaterial(0, D);
	}
}

void AVelorneRegionActor::Populate(const TMap<FString, FString>& BossFiles)
{
	if (VelorneGpu::Without(TEXT("pnj"))) return;   // essai de diagnostic : sans monstres ni boss
	const RegionData& R = *Data;
	FRandomStream Rng(GetTypeHash(FString(UTF8_TO_TCHAR(R.Id.c_str()))));
	auto Place = [&](double X, double Y) { return UeVec(X, Y, R.Height(X, Y) + 1.0); };
	bool bBoss = false;
	for (const RegionSpawn& S : R.Spawns)
	{
		const FString Kind = UTF8_TO_TCHAR(S.Kind.c_str());
		const int32 Count = S.Boss ? 1 : S.N;
		for (int32 k = 0; k < Count; ++k)
		{
			const double A = Rng.FRand() * 2.0 * PI, Rr = Rng.FRand() * S.R;
			double X, Y;
			if (!R.NearestReachable(S.X + FMath::Cos(A) * Rr, S.Y + FMath::Sin(A) * Rr, 12.0, X, Y, [](double px, double py) { return !InSafeZone(px, py); })) continue;
			const FTransform At(Place(X, Y));
			if (S.Boss && BossFiles.Contains(Kind))
			{
				AVelorneBoss* B = GetWorld()->SpawnActorDeferred<AVelorneBoss>(AVelorneBoss::StaticClass(), At);
				if (B) { B->BossFile = BossFiles[Kind]; B->FinishSpawning(At); Spawned.Add(B); }
			}
			else
			{
				AVelorneEnemy* E = GetWorld()->SpawnActorDeferred<AVelorneEnemy>(AVelorneEnemy::StaticClass(), At);
				if (E) { E->EnemyId = Kind; E->SafeZone = [](const FVector& P) { return InSafeZone(P.X / 100.0, P.Y / 100.0); }; E->FinishSpawning(At); Spawned.Add(E); }
			}
			bBoss |= S.Boss;
		}
	}
	// Brumeval : PNJ de l'introduction (postes fixes) et habitants à routine (positions des lieux du village)
	const Json& Vil = R.Extra.Get("village");
	if (Vil.IsObject())
	{
		const double OX = Vil.Get("OX").ToFloat(), OZ = Vil.Get("OZ").ToFloat();
		const Json& Pois = Vil.Get("pois");
		for (const Json& I : Vil.Get("intro").Items())
		{
			const double X = I.Get("xy")[0].ToFloat() + OX, Y = I.Get("xy")[1].ToFloat() + OZ;
			const FTransform At(Place(X, Y));
			AVelorneNpc* P = GetWorld()->SpawnActorDeferred<AVelorneNpc>(AVelorneNpc::StaticClass(), At);
			if (!P) continue;
			P->NpcName = UTF8_TO_TCHAR(I.Get("nom").Str().c_str()); P->NpcKey = UTF8_TO_TCHAR(I.Get("cle").Str().c_str());
			P->NpcRole = UTF8_TO_TCHAR(I.Get("role").Str().c_str()); P->Look = UTF8_TO_TCHAR(I.Get("look").Str().c_str()); P->Where = TEXT("Brumeval");
			P->FinishSpawning(At); Spawned.Add(P);
		}
		for (const Json& Hb : Vil.Get("habitants").Items())
		{
			const double X = Hb.Get("depart")[0].ToFloat() + OX, Y = Hb.Get("depart")[1].ToFloat() + OZ;
			const FTransform At(Place(X, Y));
			AVelorneNpc* P = GetWorld()->SpawnActorDeferred<AVelorneNpc>(AVelorneNpc::StaticClass(), At);
			if (!P) continue;
			P->NpcName = UTF8_TO_TCHAR(Hb.Get("nom").Str().c_str()); P->NpcKey = UTF8_TO_TCHAR(Hb.Get("id").Str().c_str()); P->Where = TEXT("Brumeval");
			P->WalkSpeed = 130.f * static_cast<float>(Hb.GetOr("vitesse", 1.0).ToFloat());
			for (const Json& E : Hb.Get("routine").Items())
			{
				const Json& Poi = Pois.Get(E[1].Str());
				if (!Poi.IsObject()) continue;
				P->Schedule.Add({static_cast<float>(E[0].ToFloat()), FVector2D((Poi.Get("x").ToFloat() + OX) * 100.0, (Poi.Get("z").ToFloat() + OZ) * 100.0), UTF8_TO_TCHAR(E[2].Str().c_str())});
			}
			P->FinishSpawning(At); Spawned.Add(P);
		}
	}
	for (const RegionNpc& N : R.Npcs)
	{
		const FTransform At(Place(N.X, N.Y));
		AVelorneNpc* P = GetWorld()->SpawnActorDeferred<AVelorneNpc>(AVelorneNpc::StaticClass(), At);
		if (!P) continue;
		P->NpcName = UTF8_TO_TCHAR(N.Name.c_str()); P->NpcRole = UTF8_TO_TCHAR(N.Role.c_str()); P->Saga = UTF8_TO_TCHAR(N.Saga.c_str());
		P->Look = UTF8_TO_TCHAR(N.Look.c_str()); P->RegionId = UTF8_TO_TCHAR(R.Id.c_str());
		P->FinishSpawning(At); Spawned.Add(P);
	}
	for (int32 i = 0; i < static_cast<int32>(R.Chests.size()); ++i)
	{
		const RegionChest& Ch = R.Chests[i];
		const FTransform At(Place(Ch.X, Ch.Y));
		AVelorneChest* C = GetWorld()->SpawnActorDeferred<AVelorneChest>(AVelorneChest::StaticClass(), At);
		if (!C) continue;
		C->ChestId = FString::Printf(TEXT("%s_%d"), UTF8_TO_TCHAR(R.Id.c_str()), i);
		for (const std::string& It : Ch.Items) C->Items.Add(UTF8_TO_TCHAR(It.c_str()));
		C->FinishSpawning(At); Spawned.Add(C);
	}
}

void AVelorneRegionActor::Destroyed()
{
	for (AActor* A : Spawned) if (IsValid(A)) A->Destroy();
	Spawned.Empty();
	Super::Destroyed();
}

// ---------------------------------------------------------------- décors du Monde des Dragons (DragonDecor, DragonModel)

namespace
{
	UStaticMesh* Shape(int32 K)
	{
		static const TCHAR* Paths[4] = {TEXT("/Engine/BasicShapes/Cube.Cube"), TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("/Engine/BasicShapes/Sphere.Sphere"), TEXT("/Engine/BasicShapes/Cone.Cone")};
		return LoadObject<UStaticMesh>(nullptr, Paths[K]);
	}
	FLinearColor Flat(float R, float G, float B) { return FLinearColor(R * 0.3f, G * 0.3f, B * 0.3f); }   // teintes assombries comme sous Godot
}

void AVelorneRegionActor::BuildDecor()
{
	if (VelorneGpu::Without(TEXT("decor"))) return;
	const velorne::Json& L = Data->Extra.Get("decor");
	if (!L.IsArray()) return;
	UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	TMap<FString, UInstancedStaticMeshComponent*> Batches;
	auto Ism = [&](int32 K, const FLinearColor& Col) -> UInstancedStaticMeshComponent* {
		const FString Key = FString::Printf(TEXT("%d_%s"), K, *Col.ToFColor(false).ToHex());
		if (UInstancedStaticMeshComponent** F = Batches.Find(Key)) return *F;
		UInstancedStaticMeshComponent* I = NewObject<UInstancedStaticMeshComponent>(this);
		I->SetupAttachment(RootComponent); I->SetStaticMesh(Shape(K)); I->SetCollisionEnabled(ECollisionEnabled::NoCollision); I->SetCastShadow(false);
		I->SetCullDistances(0, 9000);
		if (Base) { UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(Base, this); D->SetVectorParameterValue(TEXT("Color"), Col); I->SetMaterial(0, D); }
		I->RegisterComponent(); Batches.Add(Key, I); return I; };
	const FLinearColor Basalt = Flat(0.22f, 0.21f, 0.25f), Stone = Flat(0.45f, 0.43f, 0.46f), Ochre = Flat(0.55f, 0.42f, 0.28f), Bone = Flat(0.86f, 0.82f, 0.7f);
	for (const velorne::Json& D : L.Items())
	{
		const double X = D.Get("x").ToFloat(), Z = D.Get("z").ToFloat(), S = D.Has("s") ? D.Get("s").ToFloat() : 1.0, Rot = D.Get("rot").ToFloat();
		const double Y = Data->Height(X, Z);
		const double Cr = std::cos(Rot), Sr = std::sin(Rot);
		// pièce : forme (0 cube, 1 cylindre, 2 sphère, 3 cône), décalage local Godot (x, y haut, z), taille en m (x, y haut, z)
		auto Part = [&](int32 K, const FLinearColor& Col, double Ox, double Oy, double Oz, double Sx, double Sy, double Sz) {
			const double Wx = Ox * Cr + Oz * Sr, Wz = -Ox * Sr + Oz * Cr;
			Ism(K, Col)->AddInstance(FTransform(FRotator(0.f, -FMath::RadiansToDegrees(static_cast<float>(Rot)), 0.f), FVector((X + Wx) * 100.0, (Z + Wz) * 100.0, (Y + Oy) * 100.0), FVector(Sx, Sz, Sy))); };
		auto Glow = [&D](float R, float G, float B) { const velorne::Json& Gl = D.Get("glow"); return Gl.IsArray() ? FLinearColor(static_cast<float>(Gl[0].ToFloat()), static_cast<float>(Gl[1].ToFloat()), static_cast<float>(Gl[2].ToFloat())) : FLinearColor(R, G, B); };
		const std::string T = D.Get("type").Str();
		if (T == "falaise") { Part(1, Basalt, 0, 3.0 * S, 0, 3.2 * S, 6.0 * S, 3.2 * S); Part(1, Basalt, 0.9 * S, 1.7 * S, 0.6 * S, 2.0 * S, 3.5 * S, 2.0 * S); }
		else if (T == "rocher") Part(2, Stone, 0, 0.45 * S, 0, 2.16 * S, 1.44 * S, 1.8 * S);
		else if (T == "menhir") { Part(0, Stone, 0, 1.2 * S, 0, 0.6 * S, 2.4 * S, 0.4 * S); Part(0, Glow(0.6f, 0.8f, 1.f), 0, 1.7 * S, 0, 0.62 * S, 0.18 * S, 0.42 * S); }
		else if (T == "nid")
		{
			for (int32 k = 0; k < 9; ++k) { const double A = 2.0 * PI * k / 9.0; Part(2, Ochre, std::cos(A) * S, 0.2 * S, std::sin(A) * S, 0.64 * S, 0.64 * S, 0.64 * S); }
			const int32 Eggs = D.Has("oeufs") ? static_cast<int32>(D.Get("oeufs").ToInt()) : 2;
			for (int32 k = 0; k < Eggs; ++k) Part(2, Flat(0.75f, 0.7f, 0.85f), (k - 1) * 0.35 * S, 0.35 * S, 0, 0.5 * S, 0.65 * S, 0.5 * S);
		}
		else if (T == "grotte") { Part(2, Basalt, 0, 1.0 * S, 0, 4.8 * S, 4.8 * S, 4.8 * S); Part(0, FLinearColor(0.01f, 0.01f, 0.015f), 0, 0.8 * S, 2.3 * S, 1.4 * S, 1.6 * S, 0.2 * S); }
		else if (T == "stele") { Part(0, Stone, 0, 1.4 * S, 0, 1.0 * S, 2.8 * S, 0.35 * S); Part(0, FLinearColor(0.9f, 0.75f, 0.4f), 0, 1.6 * S, 0.19 * S, 0.7 * S, 1.2 * S, 0.05 * S); }
		else if (T == "pilier") { Part(1, Stone, 0, 2.25 * S, 0, 1.4 * S, 4.5 * S, 1.4 * S); Part(1, Stone, 0, 4.6 * S, 0, 2.2 * S, 0.3 * S, 2.2 * S); }
		else if (T == "os") { for (int32 k = 0; k < 4; ++k) Part(1, Bone, 0, 0.7 * S, (k - 1.5) * 0.45 * S, 0.16 * S, 1.6 * S, 0.16 * S); Part(0, Bone, 0.9 * S, 0.25 * S, 0, 0.8 * S, 0.5 * S, 1.1 * S); }
		else if (T == "gradin") Part(0, Stone, 0, 0.25 * S, 0, 2.4 * S, 0.5 * S, 1.0 * S);
		else if (T == "fresque")
		{
			Part(0, Stone, 0, 1.6 * S, 0, 4.5 * S, 3.2 * S, 0.5 * S);
			Part(0, FLinearColor(0.95f, 0.8f, 0.45f), -1.2 * S, 1.8 * S, 0.27 * S, 0.5 * S, 1.6 * S, 0.06 * S);
			Part(0, FLinearColor(0.55f, 0.45f, 0.9f), 1.2 * S, 1.8 * S, 0.27 * S, 0.5 * S, 1.6 * S, 0.06 * S);
			Part(2, FLinearColor(0.5f, 0.75f, 0.65f), 0, 1.1 * S, 0.3 * S, 0.9 * S, 0.9 * S, 0.9 * S);
		}
		else if (T == "cristal") Part(1, Glow(0.6f, 0.4f, 1.f), 0, 0.9 * S, 0, 0.7 * S, 1.8 * S, 0.7 * S);
		else if (T == "dragon" || T == "vol")
		{
			const velorne::Json& C = D.Get("col");
			const FLinearColor Col = C.IsArray() ? FLinearColor(static_cast<float>(C[0].ToFloat()), static_cast<float>(C[1].ToFloat()), static_cast<float>(C[2].ToFloat())) : FLinearColor(0.4f, 0.35f, 0.45f);
			const bool bFly = T == "vol";
			const double H = bFly ? Y + D.Get("h").ToFloat() : Y;
			USceneComponent* Wl = nullptr; USceneComponent* Wr = nullptr;
			USceneComponent* Pv = BuildDragon(FVector(X * 100.0, Z * 100.0, H * 100.0), -FMath::RadiansToDegrees(static_cast<float>(Rot)), Col, static_cast<float>(S), bFly, Wl, Wr);
			FFlyer F; F.Pivot = Pv; F.WingL = Wl; F.WingR = Wr; F.Cx = X; F.Cz = Z; F.R = D.Get("r").ToFloat(); F.H = H; F.A = Rot; F.V = bFly ? 0.12 + 0.03 * Flyers.Num() : 0.0;
			Flyers.Add(F);
		}
	}
	if (Flyers.Num() > 0) SetActorTickEnabled(true);
}

USceneComponent* AVelorneRegionActor::BuildDragon(const FVector& At, float Yaw, const FLinearColor& Col, float S, bool bFly, USceneComponent*& WingL, USceneComponent*& WingR)
{
	UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	auto MakeMat = [&](const FLinearColor& C) -> UMaterialInterface* { if (!Base) return nullptr; UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(Base, this); D->SetVectorParameterValue(TEXT("Color"), C); return D; };
	UMaterialInterface* Body = MakeMat(Col * 0.4f), *Belly = MakeMat(Col * 0.6f), *Horn = MakeMat(FLinearColor(0.9f, 0.85f, 0.7f)), *Eye = MakeMat(FLinearColor(1.f, 0.8f, 0.3f));
	USceneComponent* Pivot = NewObject<USceneComponent>(this);
	Pivot->SetupAttachment(RootComponent); Pivot->SetWorldLocationAndRotation(At, FRotator(0.f, Yaw, 0.f)); Pivot->RegisterComponent();
	// repère local du dragon : l'avant est +X (Unreal), le haut +Z ; mesures en m × taille
	auto Piece = [&](USceneComponent* Parent, int32 K, UMaterialInterface* M, const FVector& Loc, const FVector& Size, const FRotator& R = FRotator::ZeroRotator) {
		UStaticMeshComponent* C = NewObject<UStaticMeshComponent>(this);
		C->SetupAttachment(Parent); C->SetStaticMesh(Shape(K)); C->SetCollisionEnabled(ECollisionEnabled::NoCollision); C->SetCastShadow(false);
		if (M) C->SetMaterial(0, M);
		C->SetRelativeLocationAndRotation(Loc * 100.f * S, R); C->SetRelativeScale3D(Size * S); C->RegisterComponent(); return C; };
	const float Up = bFly ? 0.f : 1.1f;
	Piece(Pivot, 2, Body, FVector(0, 0, Up), FVector(2.6f, 1.1f, 1.1f));                                   // tronc
	Piece(Pivot, 2, Belly, FVector(0, 0, Up - 0.2f), FVector(2.0f, 0.85f, 0.8f));                          // ventre
	Piece(Pivot, 1, Body, FVector(1.25f, 0, Up + 0.55f), FVector(0.56f, 0.56f, 1.3f), FRotator(-40.f, 0, 0)); // cou
	Piece(Pivot, 0, Body, FVector(1.75f, 0, Up + 1.1f), FVector(0.7f, 0.5f, 0.42f));                        // tête
	Piece(Pivot, 0, Body, FVector(2.25f, 0, Up + 1.04f), FVector(0.5f, 0.36f, 0.26f));                      // museau
	Piece(Pivot, 3, Horn, FVector(1.55f, 0.18f, Up + 1.45f), FVector(0.12f, 0.12f, 0.4f), FRotator(-30.f, 0, 0));
	Piece(Pivot, 3, Horn, FVector(1.55f, -0.18f, Up + 1.45f), FVector(0.12f, 0.12f, 0.4f), FRotator(-30.f, 0, 0));
	Piece(Pivot, 2, Eye, FVector(2.0f, 0.2f, Up + 1.18f), FVector(0.08f, 0.08f, 0.08f));
	Piece(Pivot, 2, Eye, FVector(2.0f, -0.2f, Up + 1.18f), FVector(0.08f, 0.08f, 0.08f));
	Piece(Pivot, 3, Body, FVector(-2.0f, 0, Up), FVector(0.5f, 0.5f, 2.4f), FRotator(90.f, 0, 0));          // queue
	if (!bFly) for (int32 k = 0; k < 4; ++k) Piece(Pivot, 1, Body, FVector(k < 2 ? 0.7f : -0.7f, (k % 2) ? 0.4f : -0.4f, 0.55f), FVector(0.3f, 0.3f, 1.1f));
	for (int32 Side = 0; Side < 2; ++Side)
	{
		USceneComponent* W = NewObject<USceneComponent>(this);
		W->SetupAttachment(Pivot); W->SetRelativeLocation(FVector(0.2f, Side ? 0.45f : -0.45f, Up + 0.45f) * 100.f * S); W->RegisterComponent();
		Piece(W, 0, Body, FVector(0, Side ? 1.3f : -1.3f, 0), FVector(1.4f, 2.4f, 0.08f));
		(Side ? WingR : WingL) = W;
	}
	return Pivot;
}

void AVelorneRegionActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (bGroupsPending && Data) BuildGroupsStep(DeltaSeconds);
	if (PendingMaterialNext < PendingMaterials.Num()) RestoreMaterialsStep(DeltaSeconds);
	else if (!bGroupsPending && Flyers.Num() == 0 && !bTide) { SetActorTickEnabled(false); return; }
	if (bTide && WaterComp)   // ±45 cm autour du niveau moyen
		WaterComp->SetRelativeLocation(FVector(0.f, 0.f, static_cast<float>((velorne::Mecaniques::MareeDe(GetWorld()->GetTimeSeconds(), 720.0) - 0.5) * 90.0)));
	FlapT += DeltaSeconds;
	for (FFlyer& F : Flyers)
	{
		const float Flap = FMath::Sin(FlapT * (F.V > 0.0 ? 4.0f : 1.2f)) * (F.V > 0.0 ? 28.f : 8.f);
		if (F.WingL) F.WingL->SetRelativeRotation(FRotator(0.f, 0.f, -Flap));
		if (F.WingR) F.WingR->SetRelativeRotation(FRotator(0.f, 0.f, Flap));
		if (F.V <= 0.0 || !F.Pivot) continue;
		F.A += DeltaSeconds * F.V;
		F.Pivot->SetWorldLocationAndRotation(FVector((F.Cx + std::cos(F.A) * F.R) * 100.0, (F.Cz + std::sin(F.A) * F.R) * 100.0, (F.H + std::sin(F.A * 2.0) * 1.5) * 100.0),
			FRotator(0.f, FMath::RadiansToDegrees(static_cast<float>(F.A)) + 90.f, 0.f));
	}
}

void AVelorneRegionActor::DeferMaterials(UMeshComponent* Comp)
{
	if (!Comp) return;
	if (!VelorneGpu::UltraLight()) return;
	UMaterialInterface* Plain = UMaterial::GetDefaultMaterial(MD_Surface);   // toujours prêt, partagé par tous
	for (int32 i = 0; i < Comp->GetNumMaterials(); ++i)
	{
		UMaterialInterface* M = Comp->GetMaterial(i);
		if (!M || M == Plain) continue;
		FPendingMaterial P; P.Comp = Comp; P.Slot = i; P.Mat = M;
		PendingMaterials.Add(P);
		Comp->SetMaterial(i, Plain);
	}
	SetActorTickEnabled(true);
}

void AVelorneRegionActor::RestoreMaterialsStep(float DeltaSeconds)
{
	if (bGroupsPending) return;   // d'abord tous les objets (en matériau simple), ensuite seulement les vrais matériaux
	MaterialWait -= DeltaSeconds;
	if (MaterialWait > 0.f) return;
	MaterialWait = 0.4f;   // deux à trois matériaux par seconde : le pilote les prépare un à un
	while (PendingMaterialNext < PendingMaterials.Num())
	{
		const FPendingMaterial& P = PendingMaterials[PendingMaterialNext++];
		if (P.Comp.IsValid() && P.Mat.IsValid()) { P.Comp->SetMaterial(P.Slot, P.Mat.Get()); break; }
	}
	if (PendingMaterialNext >= PendingMaterials.Num())
	{
		UE_LOG(LogTemp, Log, TEXT("Vélorne : %d matériaux rendus un par un (carte intégrée)"), PendingMaterials.Num());
		PendingMaterials.Empty(); PendingMaterialNext = 0;
	}
}

float AVelorneRegionActor::BuildAge() const
{
	if (VelorneGpu::UltraLight()) return (bGroupsPending || PendingMaterialNext < PendingMaterials.Num()) ? FMath::Min(GroupElapsed, 14.f) : 1.0e9f;
	return bGroupsPending ? GroupElapsed : 1.0e9f;
}
