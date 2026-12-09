#include "VelorneRegionActor.h"
#include "VelorneBossActor.h"
#include "VelorneEnemy.h"
#include "VelorneNpc.h"
#include "VelorneChest.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "ProceduralMeshComponent.h"
#include "Math/RandomStream.h"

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
	PrimaryActorTick.bCanEverTick = false;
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
	if (UStaticMesh* Obj = ObjPath ? LoadObject<UStaticMesh>(nullptr, **ObjPath) : nullptr)
	{
		UStaticMeshComponent* O = NewObject<UStaticMeshComponent>(this, TEXT("Decors"));
		O->SetupAttachment(RootComponent); O->SetStaticMesh(Obj); O->SetCollisionEnabled(ECollisionEnabled::NoCollision); O->RegisterComponent();
	}
}

void AVelorneRegionActor::BuildInstances(const TMap<FString, FString>& Manifest, float CullDistance)
{
	int32 Missing = 0;
	for (const InstanceGroup& G : Data->Groups)
	{
		const FString* Path = Manifest.Find(UTF8_TO_TCHAR(G.Mesh.c_str()));
		UStaticMesh* Mesh = Path ? LoadObject<UStaticMesh>(nullptr, **Path) : nullptr;
		if (!Mesh) { ++Missing; continue; }
		UHierarchicalInstancedStaticMeshComponent* H = NewObject<UHierarchicalInstancedStaticMeshComponent>(this);
		H->SetupAttachment(RootComponent);
		H->SetStaticMesh(Mesh);
		H->SetCollisionEnabled(ECollisionEnabled::NoCollision);   // les obstacles viennent du masque des cases bloquées (comme Godot)
		H->SetCullDistances(0, static_cast<int32>(CullDistance));
		H->bAffectDistanceFieldLighting = false;
		H->SetCastShadow(false);   // 30 000 objets avec ombres dynamiques font décrocher une carte graphique intégrée
		H->RegisterComponent();
		TArray<FTransform> Xf; Xf.Reserve(G.Items.size());
		for (const InstanceXf& I : G.Items)
		{
			FMatrix M = FMatrix::Identity;
			M.SetAxis(0, FVector(I.AxisX.X, I.AxisX.Y, I.AxisX.Z));
			M.SetAxis(1, FVector(I.AxisY.X, I.AxisY.Y, I.AxisY.Z));
			M.SetAxis(2, FVector(I.AxisZ.X, I.AxisZ.Y, I.AxisZ.Z));
			M.SetOrigin(UeVec(I.Origin.X, I.Origin.Y, I.Origin.Z));
			Xf.Add(FTransform(M));
		}
		H->AddInstances(Xf, false);
	}
	if (Missing > 0) UE_LOG(LogTemp, Warning, TEXT("Vélorne : région %s, %d objets non importés (lancer Outils/importer_monde.bat)"), UTF8_TO_TCHAR(Data->Id.c_str()), Missing);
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
