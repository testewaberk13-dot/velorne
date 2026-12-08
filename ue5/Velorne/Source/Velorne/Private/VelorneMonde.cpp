#include "VelorneMonde.h"
#include "VelorneRegionActor.h"
#include "VelorneJsonFiles.h"
#include "Engine/World.h"
#include "HAL/FileManager.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/Paths.h"
#include "Engine/DirectionalLight.h"
#include "Components/LightComponent.h"
#include "EngineUtils.h"
#include "Engine/GameInstance.h"
#include "VelorneNarrativeSubsystem.h"

DEFINE_LOG_CATEGORY_STATIC(LogVelorneMonde, Log, All);
using namespace velorne;

AVelorneMonde::AVelorneMonde()
{
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Racine"));
}

void AVelorneMonde::BeginPlay()
{
	Super::BeginPlay();
	const FString Dir = FPaths::Combine(VelorneFiles::DataDir(), TEXT("monde"));
	Json Idx;
	if (IFileManager::Get().FileExists(*FPaths::Combine(Dir, TEXT("regions_index.json"))) && VelorneFiles::Read(FPaths::Combine(Dir, TEXT("regions_index.json")), Idx))
		for (const Json& R : Idx.Items())
		{
			const Json& Rc = R.Get("rect");
			const FString Id = UTF8_TO_TCHAR(R.Get("id").Str().c_str());
			if (!IFileManager::Get().FileExists(*FPaths::Combine(Dir, TEXT("regions"), Id, TEXT("region.json")))) continue;   // données non copiées
			Index.Regions.push_back({R.Get("id").Str(), R.Get("nom").Str(), Rc[0].ToFloat(), Rc[1].ToFloat(), Rc[2].ToFloat(), Rc[3].ToFloat()});
			if (R.Get("voyage_xy").IsArray())
				TravelPoints.Add({UTF8_TO_TCHAR(R.Get("voyage").Str().c_str()), UTF8_TO_TCHAR(R.Get("voyage_nom").Str().c_str()), Id,
					FVector(R.Get("voyage_xy")[0].ToFloat() * 100.0, R.Get("voyage_xy")[1].ToFloat() * 100.0, 0.0)});
		}
	Json Man;
	if (IFileManager::Get().FileExists(*FPaths::Combine(Dir, TEXT("maillages.json"))) && VelorneFiles::Read(FPaths::Combine(Dir, TEXT("maillages.json")), Man))
		for (const auto& KV : Man.Members()) Manifest.Add(UTF8_TO_TCHAR(KV.first.c_str()), UTF8_TO_TCHAR(KV.second.Str().c_str()));
	for (const FString& F : VelorneFiles::List(FPaths::Combine(VelorneFiles::DataDir(), TEXT("boss"))))
	{
		Json B; if (VelorneFiles::Read(F, B) && B.Has("ennemi")) BossFiles.Add(UTF8_TO_TCHAR(B.Get("ennemi").Str().c_str()), FPaths::GetCleanFilename(F));
	}
	UE_LOG(LogVelorneMonde, Log, TEXT("Monde : %d régions, %d objets importés, %d boss, %d relais"),
		static_cast<int32>(Index.Regions.size()), Manifest.Num(), BossFiles.Num(), TravelPoints.Num());
}

FString AVelorneMonde::RegionNameAt(const FVector& At) const
{
	const RegionRect* R = Index.At(At.X / 100.0, At.Y / 100.0);
	return R ? FString(UTF8_TO_TCHAR(R->Name.c_str())) : FString();
}

AVelorneRegionActor* AVelorneMonde::RegionActorAt(const FVector& At) const
{
	const RegionRect* R = Index.At(At.X / 100.0, At.Y / 100.0);
	if (!R) return nullptr;
	AVelorneRegionActor* const* A = Loaded.Find(UTF8_TO_TCHAR(R->Id.c_str()));
	return A ? *A : nullptr;
}

bool AVelorneMonde::GroundZ(const FVector& At, float& OutZ) const
{
	if (AVelorneRegionActor* A = RegionActorAt(At)) { OutZ = A->GroundZ(At); return true; }
	return false;
}

void AVelorneMonde::LoadRegion(const FString& Id)
{
	const FString Dir = FPaths::Combine(VelorneFiles::DataDir(), TEXT("monde"), TEXT("regions"), Id);
	Json R, I; std::string Err;
	if (!VelorneFiles::Read(FPaths::Combine(Dir, TEXT("region.json")), R)) return;
	TSharedPtr<RegionData> D = MakeShared<RegionData>();
	if (!D->Load(R, &Err)) { UE_LOG(LogVelorneMonde, Error, TEXT("Région %s : %s"), *Id, UTF8_TO_TCHAR(Err.c_str())); return; }
	if (IFileManager::Get().FileExists(*FPaths::Combine(Dir, TEXT("instances.json"))) && VelorneFiles::Read(FPaths::Combine(Dir, TEXT("instances.json")), I)) D->LoadInstances(I);
	AVelorneRegionActor* A = GetWorld()->SpawnActor<AVelorneRegionActor>(AVelorneRegionActor::StaticClass(), FTransform::Identity);
	if (!A) return;
	A->Build(D, Manifest, BossFiles, CullDistance);
	Loaded.Add(Id, A);
	UE_LOG(LogVelorneMonde, Log, TEXT("Région chargée : %s (%d objets)"), *Id, static_cast<int32>(D->InstanceCount()));
}

void AVelorneMonde::LoadAround(const FVector& At)
{
	for (const std::string& Id : Index.Wanted(At.X / 100.0, At.Y / 100.0, LoadMargin))
	{
		const FString F = UTF8_TO_TCHAR(Id.c_str());
		if (!Loaded.Contains(F)) LoadRegion(F);
	}
}

void AVelorneMonde::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	UpdateDay(DeltaSeconds);
	Timer -= DeltaSeconds;
	if (Timer > 0.f || !HasWorldData()) return;
	Timer = 0.5f;
	APawn* Hero = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!Hero) return;
	const FVector P = Hero->GetActorLocation();
	LoadAround(P);
	// déchargement : régions au-delà de la grande marge (hystérésis : pas de va-et-vient en bordure)
	const std::vector<std::string> Keep = Index.Wanted(P.X / 100.0, P.Y / 100.0, UnloadMargin);
	TArray<FString> Drop;
	for (const auto& KV : Loaded)
		if (std::find(Keep.begin(), Keep.end(), std::string(TCHAR_TO_UTF8(*KV.Key))) == Keep.end()) Drop.Add(KV.Key);
	for (const FString& Id : Drop) { if (IsValid(Loaded[Id])) Loaded[Id]->Destroy(); Loaded.Remove(Id); UE_LOG(LogVelorneMonde, Log, TEXT("Région déchargée : %s"), *Id); }
	// sécurité : héros tombé sous le sol d'une région chargée → remis dessus
	float Z = 0.f;
	if (GroundZ(P, Z) && P.Z < Z - 500.f) Hero->SetActorLocation(FVector(P.X, P.Y, Z + 150.f), false, nullptr, ETeleportType::TeleportPhysics);
}

void AVelorneMonde::UpdateDay(float DeltaSeconds)
{
	Hour = FMath::Fmod(Hour + DeltaSeconds * HoursPerSecond, 24.f);
	if (UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>()) N->Hour = Hour;
	if (!Sun) for (TActorIterator<ADirectionalLight> It(GetWorld()); It; ++It) { Sun = *It; break; }
	if (!Sun) return;
	// soleil : lever à 6 h, zénith à 12 h, coucher à 18 h ; la nuit, lumière faible et bleutée (lune)
	const float Day = (Hour - 6.f) / 12.f;
	const bool bDay = Day >= 0.f && Day <= 1.f;
	const float Pitch = bDay ? -FMath::Sin(Day * PI) * 70.f - 5.f : -35.f;
	Sun->SetActorRotation(FRotator(Pitch, 30.f + Day * 120.f, 0.f));
	if (ULightComponent* L = Sun->GetLightComponent())
	{
		L->SetIntensity(bDay ? 2.5f + 6.f * FMath::Sin(Day * PI) : 0.35f);
		L->SetLightColor(bDay ? FLinearColor(1.f, 0.93f, 0.85f) : FLinearColor(0.55f, 0.65f, 1.f));
	}
}
