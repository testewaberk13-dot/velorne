#include "VelorneMonde.h"
#include "VelorneGpu.h"
#include "VelorneRegionActor.h"
#include "VelorneJsonFiles.h"
#include "Engine/World.h"
#include "HAL/FileManager.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/Paths.h"
#include "Engine/DirectionalLight.h"
#include "Components/LightComponent.h"
#include "EngineUtils.h"
#include "HAL/PlatformTime.h"
#include "Components/LightComponent.h"
#include "Engine/GameInstance.h"
#include "VelorneNarrativeSubsystem.h"
#include "VelorneEnemy.h"
#include "VelorneNpc.h"
#include "VelorneCharacter.h"
#include "VelorneChest.h"
#include "VelorneAlphaPack.h"
#include "VelorneCritter.h"
#include <cmath>
#include "Engine/StaticMeshActor.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInterface.h"
#include "Engine/StaticMesh.h"
#include "HAL/IConsoleManager.h"
#include "Misc/CommandLine.h"
#include "HAL/PlatformMisc.h"
#include "Misc/Parse.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "VelorneBossActor.h"
#include "VelorneDummy.h"
#include "VelorneCombatSubsystem.h"
#include "VelorneSpin.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"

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
	ApplyLowEndSettings();
	// mode secours (Outils\lancer_jeu_secours.bat) : démarre directement à l'étape N du gouverneur graphique
	// (1 ciel simple, 2 résolution 50 % sans ombres, 3 village masqué et objets à 12 m, 4 objets masqués)
	int32 Secours = 0;
	if (FParse::Value(FCommandLine::Get(), TEXT("VelorneSecours="), Secours) && Secours > 0)
	{
		GovLevel = FMath::Clamp(Secours, 1, 4);
		for (int32 L = 1; L <= GovLevel; ++L) ApplyGovStep(L);
		UE_LOG(LogVelorneMonde, Warning, TEXT("Mode secours demandé : étape %d dès le départ"), GovLevel);
	}
	else if (!FParse::Param(FCommandLine::Get(), TEXT("VelorneCielComplet")))
	{
		// essais du 09/12 : l'Intel HD 520 (pilote de 2017) décroche (DXGI HUNG) avec le ciel détaillé (atmosphère, lumière du ciel,
		// brouillard), et tient 30 images/s sans lui, village affiché. Carte Intel intégrée : ciel simple dès le départ.
		// Une carte puissante garde le ciel complet ; -VelorneCielComplet le force partout.
		const FString Gpu = FPlatformMisc::GetPrimaryGPUBrand();
		if (VelorneGpu::UltraLight())
		{
			// profil ultra léger (demande du créateur : « alléger de 90 % s'il le faut » pour ce portable)
			static const TCHAR* const Light[][2] = {
				{TEXT("r.ViewDistanceScale"), TEXT("0.5")}, {TEXT("r.StaticMeshLODDistanceScale"), TEXT("3")}, {TEXT("r.ShadowQuality"), TEXT("0")},
				{TEXT("r.Shadow.CSM.MaxCascades"), TEXT("0")}, {TEXT("r.DistanceFieldShadowing"), TEXT("0")}, {TEXT("r.Tonemapper.Quality"), TEXT("0")},
				{TEXT("r.PostProcessAAQuality"), TEXT("0")}, {TEXT("r.AntiAliasingMethod"), TEXT("0")}, {TEXT("r.LightFunctionQuality"), TEXT("0")},
				{TEXT("r.MaterialQualityLevel"), TEXT("0")}, {TEXT("r.SceneColorFringeQuality"), TEXT("0")}, {TEXT("r.EyeAdaptationQuality"), TEXT("0")},
				{TEXT("r.Streaming.PoolSize"), TEXT("300")}, {TEXT("r.SkeletalMeshLODBias"), TEXT("2")}, {TEXT("r.ParticleLightQuality"), TEXT("0")},
			};
			for (const auto& L : Light)
				if (IConsoleVariable* V = IConsoleManager::Get().FindConsoleVariable(L[0])) V->Set(L[1], ECVF_SetByCode);
			LoadMargin = FMath::Min(LoadMargin, 12.f);   // région voisine chargée seulement tout près de la frontière
			// 09/12 15 h 39 : le plantage revient au hasard (pendant un combat) même sans le ciel : la carte est à bout.
			// On allège aussi chaque image : résolution interne 50 %, sans ombre du soleil (étape 2).
			GovLevel = 2;
			ApplyGovStep(1);
			ApplyGovStep(2);
			UE_LOG(LogVelorneMonde, Warning, TEXT("Carte graphique intégrée (%s) : profil ultra léger (ciel simple, résolution 50 %%, sans ombres, décor réduit)"), *Gpu);
		}
	}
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
	{ const FString HP = FPaths::Combine(Dir, TEXT("armes_cachees.json")); if (IFileManager::Get().FileExists(*HP)) VelorneFiles::Read(HP, Hidden); }
	{ const FString LP = FPaths::Combine(Dir, TEXT("brumeval_vie.json")); if (IFileManager::Get().FileExists(*LP)) VelorneFiles::Read(LP, Life.Data); }
	{
		Json G, Rd; const FString GP = FPaths::Combine(Dir, TEXT("regions.json")), RP = FPaths::Combine(Dir, TEXT("roads.json"));
		if (IFileManager::Get().FileExists(*GP) && VelorneFiles::Read(GP, G) && Geo.Load(G)
			&& IFileManager::Get().FileExists(*RP) && VelorneFiles::Read(RP, Rd) && Net.Load(Rd, &Geo))
			Named.Build(Geo, Net);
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
	if (GovLevel >= 3) A->Degrade(GovLevel);
	LastRegionLoad = GetWorld()->GetTimeSeconds();
	if (Id == TEXT("marais")) { Swamp.Setup(*D); SwampRegion = A; }   // l'île engloutie doit être connue avant de placer la faux
	PlaceHiddenWeapons(Id, A);
	PlacePacks(Id, A);
	if (Id == TEXT("cote") || Id == TEXT("fjord") || Id == TEXT("archipel")) OnSeaRegion(Id, A);
	if (Id == TEXT("brumeval"))
		for (TActorIterator<AVelorneNpc> It(GetWorld()); It; ++It)
		{
			static const TCHAR* Keys[] = {TEXT("theobald"), TEXT("orvael"), TEXT("kaelen"), TEXT("aldric"), TEXT("isolde")};
			for (const TCHAR* K : Keys)
				if (It->NpcKey == K) { TWeakObjectPtr<AVelorneNpc> W = *It; It->OnTalk = [this, W]() { if (W.IsValid()) TalkIntro(W.Get()); }; }
			static const TCHAR* Services[] = {TEXT("borin"), TEXT("maelys"), TEXT("liora")};   // forge, boutique et artisanat, alchimie
			for (const TCHAR* K : Services)
				if (It->NpcKey == K) { TWeakObjectPtr<AVelorneNpc> W = *It; It->OnTalk = [this, W]() { if (W.IsValid()) TalkService(W.Get()); }; }
		}
	if (Id == TEXT("marais"))
	{
		BuildSwampExtras(A);
		for (TActorIterator<AVelorneNpc> It(GetWorld()); It; ++It)
		{
			const FString Nm = It->NpcName;
			const bool bShop = Nm.StartsWith(TEXT("Gobo"));
			if (bShop || !RQuests.GiverQuests(TCHAR_TO_UTF8(*Nm)).empty()) It->OnTalk = [this, Nm, bShop]() { TalkRegionNpc(Nm, bShop); };
		}
	}
	UE_LOG(LogVelorneMonde, Log, TEXT("Région chargée : %s (%d objets)"), *Id, static_cast<int32>(D->InstanceCount()));
}

void AVelorneMonde::LoadAround(const FVector& At, bool bAll)
{
	// d'abord la région sous le point (le héros doit avoir un sol), puis les voisines
	if (const velorne::RegionRect* Here = Index.At(At.X / 100.0, At.Y / 100.0))
	{
		const FString F = UTF8_TO_TCHAR(Here->Id.c_str());
		if (!Loaded.Contains(F)) { LoadRegion(F); if (!bAll) return; }
	}
	for (const std::string& Id : Index.Wanted(At.X / 100.0, At.Y / 100.0, LoadMargin))
	{
		const FString F = UTF8_TO_TCHAR(Id.c_str());
		if (!Loaded.Contains(F)) { LoadRegion(F); if (!bAll) return; }
	}
}

void AVelorneMonde::ApplyLowEndSettings()
{
	static const TCHAR* const Settings[][2] = {
		{TEXT("sg.ShadowQuality"), TEXT("0")}, {TEXT("sg.PostProcessQuality"), TEXT("0")}, {TEXT("sg.EffectsQuality"), TEXT("0")},
		{TEXT("sg.FoliageQuality"), TEXT("0")}, {TEXT("sg.TextureQuality"), TEXT("0")}, {TEXT("sg.ViewDistanceQuality"), TEXT("0")},
		{TEXT("sg.ReflectionQuality"), TEXT("0")}, {TEXT("sg.GlobalIlluminationQuality"), TEXT("0")}, {TEXT("sg.AntiAliasingQuality"), TEXT("0")},
		{TEXT("r.ScreenPercentage"), TEXT("70")}, {TEXT("r.Shadow.CSM.MaxCascades"), TEXT("1")}, {TEXT("r.Shadow.MaxResolution"), TEXT("512")},
		{TEXT("r.Shadow.DistanceScale"), TEXT("0.4")}, {TEXT("r.SSR.Quality"), TEXT("0")}, {TEXT("r.AmbientOcclusionLevels"), TEXT("0")},
		{TEXT("r.BloomQuality"), TEXT("0")}, {TEXT("r.VolumetricFog"), TEXT("0")}, {TEXT("r.MaxAnisotropy"), TEXT("0")},
		{TEXT("foliage.DensityScale"), TEXT("0.5")}, {TEXT("t.MaxFPS"), TEXT("30")},
		{TEXT("r.VolumetricCloud"), TEXT("0")}, {TEXT("r.LightShaftQuality"), TEXT("0")}, {TEXT("r.DepthOfFieldQuality"), TEXT("0")}, {TEXT("r.MotionBlurQuality"), TEXT("0")},
		{TEXT("r.SkyAtmosphere.AerialPerspectiveLUT.FastApplyOnOpaque"), TEXT("1")},
		// plantage DXGI HUNG du 09/12 13 h 27 : le pilote a décroché en lisant une requête d'occlusion (D3D11Query.cpp) ;
		// des centaines de groupes d'instances en émettent chacun. Plein air, peu d'objets cachés : on s'en passe.
		{TEXT("r.AllowOcclusionQueries"), TEXT("0")}, {TEXT("r.HZBOcclusion"), TEXT("0")},
		{TEXT("foliage.MaxOcclusionQueriesPerComponent"), TEXT("0")}, {TEXT("r.Streaming.PoolSize"), TEXT("400")},
	};
	for (const auto& S : Settings)
		if (IConsoleVariable* V = IConsoleManager::Get().FindConsoleVariable(S[0])) V->Set(S[1], ECVF_SetByCode);
	// Le niveau vide d'Unreal contient des nuages volumétriques : trop lourds pour une carte graphique intégrée (écran figé puis « HUNG »).
	if (UWorld* Wd = GetWorld())
	{
		TArray<AActor*> Nuages;
		for (TActorIterator<AActor> It(Wd); It; ++It)
			if (It->GetClass()->GetName() == TEXT("VolumetricCloud")) Nuages.Add(*It);
		for (AActor* Nu : Nuages) Nu->Destroy();
	}
}

void AVelorneMonde::UpdateGovernor(float DeltaSeconds)
{
	const double Now = FPlatformTime::Seconds();
	const float Real = GovLast > 0.0 ? static_cast<float>(Now - GovLast) : 0.f;   // temps réel de l'image (DeltaSeconds est plafonné à 0,4 s)
	GovLast = Now;
	GovSum += Real; GovFrames += 1.f; GovWindow += Real; GovCool -= Real;
	if (GovWindow < 4.f) return;
	const float Avg = GovSum / FMath::Max(1.f, GovFrames);
	UE_LOG(LogVelorneMonde, Log, TEXT("Fluidité : %.1f images/s (image moyenne %.0f ms), étape de secours %d, %d régions"), GovFrames / GovWindow, Avg * 1000.f, GovLevel, Loaded.Num());
	GovSum = 0.f; GovFrames = 0.f; GovWindow = 0.f;
	if (Avg < 0.15f || GovCool > 0.f || GovLevel >= 4) return;
	++GovLevel; GovCool = 8.f;
	UE_LOG(LogVelorneMonde, Warning, TEXT("Secours graphique : étape %d (image moyenne %.0f ms)"), GovLevel, Avg * 1000.f);
	ApplyGovStep(GovLevel);
}

void AVelorneMonde::ApplyGovStep(int32 Level)
{
	if (Level == 1)
	{
		if (IConsoleVariable* Cv = IConsoleManager::Get().FindConsoleVariable(TEXT("r.SkyLight.RealTimeReflectionCapture"))) Cv->Set(TEXT("0"), ECVF_SetByCode);
		if (UWorld* Wd = GetWorld())
		{
			TArray<AActor*> Lourds;
			for (TActorIterator<AActor> It(Wd); It; ++It)
			{
				const FString Nom = It->GetClass()->GetName();
				if (Nom == TEXT("SkyAtmosphere") || Nom == TEXT("ExponentialHeightFog") || Nom == TEXT("SkyLight") || Nom == TEXT("VolumetricCloud")) Lourds.Add(*It);
			}
			for (AActor* Lo : Lourds) { UE_LOG(LogVelorneMonde, Warning, TEXT("Secours : %s retiré"), *Lo->GetClass()->GetName()); Lo->Destroy(); }
		}
	}
	else if (Level == 2)
	{
		if (IConsoleVariable* Cv = IConsoleManager::Get().FindConsoleVariable(TEXT("r.ScreenPercentage"))) Cv->Set(TEXT("50"), ECVF_SetByCode);
		if (!Sun) for (TActorIterator<ADirectionalLight> It(GetWorld()); It; ++It) { Sun = *It; break; }   // appelé dès le départ (mode secours)
		if (Sun && Sun->GetLightComponent()) Sun->GetLightComponent()->SetCastShadows(false);
	}
	else
		for (const auto& Kv : Loaded) if (IsValid(Kv.Value)) Kv.Value->Degrade(Level);
}

void AVelorneMonde::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (DeltaSeconds > 0.25f) UE_LOG(LogVelorneMonde, Warning, TEXT("Image longue : %.0f ms (%d régions chargées)"), DeltaSeconds * 1000.f, Loaded.Num());   // aide au diagnostic des plantages graphiques
	UpdateGovernor(DeltaSeconds);
	UpdateDay(DeltaSeconds);
	UpdateRoads(DeltaSeconds);
	UpdateSwamp(DeltaSeconds);
	UpdateMirages(DeltaSeconds);
	UpdateMines(DeltaSeconds);
	UpdateAnimals(DeltaSeconds);
	UpdateOcean(DeltaSeconds);
	UpdateIntro(DeltaSeconds);
	Timer -= DeltaSeconds;
	if (Timer > 0.f || !HasWorldData()) return;
	Timer = 0.5f;
	APawn* Hero = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!Hero) return;
	const FVector P = Hero->GetActorLocation();
	bool bBusy = false;   // pas de nouvelle région dans les 15 s qui suivent le début de la précédente (sinon le héros atteindrait un bord sans sol)
	for (const auto& KV : Loaded) if (IsValid(KV.Value) && KV.Value->BuildAge() < 15.f) bBusy = true;
	if (!bBusy && GetWorld()->GetTimeSeconds() - LastRegionLoad > 8.f) LoadAround(P);   // une région à la fois, 8 s pour que la carte graphique absorbe
	// déchargement : régions au-delà de la grande marge (hystérésis : pas de va-et-vient en bordure)
	const std::vector<std::string> Keep = Index.Wanted(P.X / 100.0, P.Y / 100.0, UnloadMargin);
	TArray<FString> Drop;
	for (const auto& KV : Loaded)
		if (std::find(Keep.begin(), Keep.end(), std::string(TCHAR_TO_UTF8(*KV.Key))) == Keep.end()) Drop.Add(KV.Key);
	for (const FString& Id : Drop) { if (IsValid(Loaded[Id])) Loaded[Id]->Destroy(); Loaded.Remove(Id); UE_LOG(LogVelorneMonde, Log, TEXT("Région déchargée : %s"), *Id); }
	// sécurité : héros tombé sous le sol d'une région chargée → remis dessus
	float Z = 0.f;
	if (InsideMine.IsEmpty() && Sea.Site.empty() && GroundZ(P, Z) && P.Z < Z - 500.f) Hero->SetActorLocation(FVector(P.X, P.Y, Z + 150.f), false, nullptr, ETeleportType::TeleportPhysics);
}

void AVelorneMonde::UpdateDay(float DeltaSeconds)
{
	const float NewHour = Hour + DeltaSeconds * HoursPerSecond;
	if (NewHour >= 24.f) { ++Day; for (auto& KV : Mines) for (velorne::MiningNode& Nd : KV.Value.Nodes) Nd.OnDay(Day); }
	Hour = FMath::Fmod(NewHour, 24.f);
	if (UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>()) N->Hour = Hour;
	if (!Sun) for (TActorIterator<ADirectionalLight> It(GetWorld()); It; ++It) { Sun = *It; break; }
	if (!Sun) return;
	// soleil : lever à 6 h, zénith à 12 h, coucher à 18 h ; la nuit, lumière faible et bleutée (lune)
	const float DayK = (Hour - 6.f) / 12.f;
	const bool bDay = DayK >= 0.f && DayK <= 1.f;
	const float Pitch = bDay ? -FMath::Sin(DayK * PI) * 70.f - 5.f : -35.f;
	Sun->SetActorRotation(FRotator(Pitch, 30.f + DayK * 120.f, 0.f));
	if (ULightComponent* L = Sun->GetLightComponent())
	{
		L->SetIntensity(bDay ? 2.5f + 6.f * FMath::Sin(DayK * PI) : 0.35f);
		L->SetLightColor(bDay ? FLinearColor(1.f, 0.93f, 0.85f) : FLinearColor(0.55f, 0.65f, 1.f));
	}
}

// ---------------------------------------------------------------- routes : dangers, embuscades, traques (P4)

void AVelorneMonde::Toast(const FString& Text)
{
	if (AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0))) H->AddMessage(Text, 4.f);
}

AVelorneEnemy* AVelorneMonde::SpawnFoe(const FString& Kind, const FVector& At, const FString& Name, float HpMult)
{
	float Z = At.Z;
	if (At.Z > -3000.f) GroundZ(At, Z); else Z = At.Z - 100.f;   // sous terre : le point donné est déjà sur le sol de la mine
	const FTransform T(FVector(At.X, At.Y, Z + 100.f));
	AVelorneEnemy* E = GetWorld()->SpawnActorDeferred<AVelorneEnemy>(AVelorneEnemy::StaticClass(), T);
	if (!E) return nullptr;
	E->EnemyId = Kind; E->RespawnSeconds = -1.f; E->NameOverride = Name; E->HpMult = HpMult;
	E->FinishSpawning(T);
	return E;
}

void AVelorneMonde::SpawnBoard()
{
	if (Board || !RegionActorAt(FVector(5220.f, 7000.f, 0.f))) return;   // tableau des primes de Brumeval (4,2 ; 12 en local)
	float Z = 0.f; GroundZ(FVector(5220.f, 7000.f, 0.f), Z);
	const FTransform T(FVector(5220.f, 7000.f, Z + 75.f));
	AVelorneNpc* N = GetWorld()->SpawnActorDeferred<AVelorneNpc>(AVelorneNpc::StaticClass(), T);
	if (!N) return;
	N->NpcName = TEXT("Tableau des primes"); N->NpcRole = TEXT("shop");
	N->OnTalk = [this]() { OpenBountyBoard(); };
	N->FinishSpawning(T);
	Board = N;
}

void AVelorneMonde::OpenBountyBoard()
{
	UVelorneNarrativeSubsystem* S = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	if (!S) return;
	TArray<TPair<FString, TFunction<void()>>> Opts;
	FString Txt = FString::Printf(TEXT("Écus Noirs : %d"), Bounties.BlackCoins);
	for (const velorne::Bounty& B : velorne::BountyList())
	{
		const FString Id(UTF8_TO_TCHAR(B.Id.c_str()));
		const FString Chief(UTF8_TO_TCHAR(B.Chief.c_str()));
		const FString Poster(UTF8_TO_TCHAR(B.Poster.c_str()));
		const std::string St = Bounties.S[B.Id].State;
		AVelorneMonde* Self = this;
		if (St == "affiche")
		{
			const FString Label = FString::Printf(TEXT("%s (niv. %d, %d or)"), *Chief, B.Lvl, B.Gold);
			TFunction<void()> Accept = [Self, Id]() { if (Self->Bounties.Accept(std::string(TCHAR_TO_UTF8(*Id)))) Self->Toast(TEXT("Prime acceptée")); };
			TFunction<void()> Open = [Self, S, Poster, Accept]()
			{
				TArray<TPair<FString, TFunction<void()>>> Sub;
				Sub.Add(TPair<FString, TFunction<void()>>(TEXT("Accepter"), Accept));
				Sub.Add(TPair<FString, TFunction<void()>>(TEXT("Plus tard"), nullptr));
				S->ShowDialog(TEXT("Prime"), Poster, Sub);
			};
			Opts.Add(TPair<FString, TFunction<void()>>(Label, Open));
		}
		else if (St == "chef_vaincu")
		{
			const FString Label = FString::Printf(TEXT("Réclamer : %s"), *Chief);
			TFunction<void()> Claim = [Self, Id]()
			{
				int32 Gold = 0; std::string Relic;
				if (!Self->Bounties.Claim(std::string(TCHAR_TO_UTF8(*Id)), Gold, Relic)) return;
				if (AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(Self, 0))) H->Reward(0, Gold);
				if (UVelorneNarrativeSubsystem* N = Self->GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>()) N->Give(FString(UTF8_TO_TCHAR(Relic.c_str())));
				const std::string M = Self->Factions.Gain("garde", 100);
				if (!M.empty()) Self->Toast(FString(UTF8_TO_TCHAR(M.c_str())));
				Self->Toast(FString::Printf(TEXT("Prime payée : %d or, 1 Écu Noir"), Gold));
			};
			Opts.Add(TPair<FString, TFunction<void()>>(Label, Claim));
		}
		else
		{
			FString Etat;
			if (St == "acceptee") Etat = FString::Printf(TEXT("traque en cours (%d/2 indices)"), Bounties.S[B.Id].Clues);
			else if (St == "repaire") Etat = TEXT("repaire connu");
			else Etat = TEXT("prime touchée");
			Txt += FString::Printf(TEXT("\n%s : %s"), *Chief, *Etat);
		}
	}
	Opts.Add(TPair<FString, TFunction<void()>>(TEXT("Fermer"), nullptr));
	S->ShowDialog(TEXT("Tableau des primes"), Txt, Opts);
}

void AVelorneMonde::UpdateRoads(float DeltaSeconds)
{
	SpawnBoard();
	if (!InsideMine.IsEmpty() || !Sea.Site.empty()) return;   // sous terre ou sous l'eau : pas d'embuscade ni de route
	APawn* Hero = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!Hero) return;
	const FVector P = Hero->GetActorLocation();
	const velorne::RegionRect* R = Index.At(P.X / 100.0, P.Y / 100.0);
	const std::string Rid = R ? R->Id : "";
	const bool bSafe = Rid.empty() || AVelorneRegionActor::InSafeZone(P.X / 100.0, P.Y / 100.0);
	// route nommée sous les pieds du héros
	const std::vector<std::string> OnRoutes = Named.RoutesAt(velorne::P2{P.X / 100.0, P.Y / 100.0});
	FString RouteName;
	if (!OnRoutes.empty()) for (const velorne::NamedRoute& NR : Named.Built) if (NR.Id == OnRoutes.front()) RouteName = UTF8_TO_TCHAR(NR.Name.c_str());
	if (RouteName != CurrentRouteName) { CurrentRouteName = RouteName; if (!RouteName.IsEmpty()) Toast(FString::Printf(TEXT("Tu es sur la %s."), *RouteName)); }
	bool bCalm = true;
	for (TActorIterator<AVelorneEnemy> It(GetWorld()); It; ++It) if (It->IsAlerted() && FVector::Dist(It->GetActorLocation(), P) < 1312.f) { bCalm = false; break; }
	const bool bNight = Hour < 6.f || Hour >= 20.f;
	// repaire d'un chef de traque à portée : il apparaît
	const std::string Lair = Bounties.LairNear(velorne::Vec2{P.X / 100.0, P.Y / 100.0});
	if (!Lair.empty())
		if (const velorne::Bounty* B = velorne::Bounties::Find(Lair))
			for (const velorne::CriminalFaction& F : velorne::CriminalList())
				if (F.Id == B->Faction)
				{
					AVelorneEnemy* C = SpawnFoe(UTF8_TO_TCHAR(F.Enemy.c_str()), FVector(B->At.X * 100.0, B->At.Y * 100.0, P.Z), FString::Printf(TEXT("%s (niv. %d)"), UTF8_TO_TCHAR(B->Chief.c_str()), B->Lvl), velorne::Bounties::ChiefHpMult);
					Chiefs.Add(UTF8_TO_TCHAR(Lair.c_str()), C);
					Toast(FString::Printf(TEXT("%s est là. %s"), UTF8_TO_TCHAR(B->Chief.c_str()), UTF8_TO_TCHAR(F.Name.c_str())));
				}
	for (auto It = Chiefs.CreateIterator(); It; ++It)
		if (!It->Value.IsValid() || Cast<AVelorneDummy>(It->Value.Get())->DeadTime >= 0.f)
		{
			Bounties.ChiefDown(TCHAR_TO_UTF8(*It->Key));
			Toast(TEXT("Chef vaincu. Retourne au tableau des primes de Brumeval."));
			if (It->Value.IsValid()) It->Value->SetLifeSpan(5.f);
			It.RemoveCurrent();
		}
	// événement en cours
	if (Ev.Kind != velorne::RoadEvent::K::None)
	{
		Ev.T += DeltaSeconds;
		auto AllDown = [this]() { for (const auto& F : Ev.Foes) if (F.IsValid() && Cast<AVelorneDummy>(F.Get())->DeadTime < 0.f) return false; return true; };
		bool bEnd = false;
		if (Ev.Kind == velorne::RoadEvent::K::Traveler) bEnd = Ev.T > 110.f;
		else if (Ev.Kind == velorne::RoadEvent::K::Ambush && !Ev.bSprung && (Ev.T >= 4.f || FVector::Dist(P, Ev.At) < 600.f))
		{
			Ev.bSprung = true;
			for (const velorne::CriminalFaction& F : velorne::CriminalList())
				if (F.Id == TCHAR_TO_UTF8(*Ev.Faction))
				{
					Toast(UTF8_TO_TCHAR(F.Spring.c_str()));
					for (int32 k = 0; k < F.Gang; ++k) { const float A = k * 2.f * PI / F.Gang; Ev.Foes.Add(SpawnFoe(UTF8_TO_TCHAR(F.Enemy.c_str()), P + FVector(FMath::Cos(A), FMath::Sin(A), 0.f) * 600.f)); }
				}
		}
		else if (Ev.Foes.Num() > 0 && AllDown())
		{
			AVelorneCharacter* H = Cast<AVelorneCharacter>(Hero);
			if (Ev.Kind == velorne::RoadEvent::K::Caravan)
			{
				const int32 Gold = 20 + (H ? H->GetHeroState().Level() : 1) * 6;
				if (H) H->Reward(0, Gold);
				Toast(TEXT("Le caravanier est sauf. Merci, voyageur !"));
				const std::string M = Factions.Gain("garde", 25); if (!M.empty()) Toast(UTF8_TO_TCHAR(M.c_str()));
			}
			else
			{
				if (H) H->Reward(0, 40);
				const std::string M = Factions.Gain("garde", 30); if (!M.empty()) Toast(UTF8_TO_TCHAR(M.c_str()));
				const std::string C = Bounties.AmbushCleared(TCHAR_TO_UTF8(*Ev.Faction), velorne::Vec2{P.X / 100.0, P.Y / 100.0});
				if (!C.empty()) Toast(UTF8_TO_TCHAR(C.c_str()));
			}
			bEnd = true;
		}
		if (Ev.T > 300.f) bEnd = true;   // abandonné (le héros est parti)
		if (bEnd)
		{
			if (Ev.Npc.IsValid()) Ev.Npc->Destroy();
			for (const auto& F : Ev.Foes) if (F.IsValid()) F->SetLifeSpan(5.f);
			Ev = FEvent(); Events.Done(Rng);
		}
		return;
	}
	const velorne::RoadEvent E = Events.Step(DeltaSeconds, Rng, bSafe, bCalm, velorne::CriminalsAt(Rid, OnRoutes, bNight));
	if (E.Kind == velorne::RoadEvent::K::None) return;
	Ev.Kind = E.Kind; Ev.Faction = UTF8_TO_TCHAR(E.Faction.c_str()); Ev.At = P + Hero->GetActorForwardVector() * 1200.f;
	if (E.Kind == velorne::RoadEvent::K::Ambush)
	{
		for (const velorne::CriminalFaction& F : velorne::CriminalList()) if (F.Id == E.Faction) Toast(UTF8_TO_TCHAR(F.Lure.c_str()));
		return;
	}
	// voyageur ou caravanier : un PNJ sur la route devant le héros
	static const TCHAR* Names[] = {TEXT("Une colporteuse"), TEXT("Un pèlerin"), TEXT("Une éclaireuse"), TEXT("Un vieux berger"), TEXT("Un messager"), TEXT("Une chasseuse"), TEXT("Un ménestrel"), TEXT("Une marchande de sel")};
	float Z = P.Z; GroundZ(Ev.At, Z);
	const FTransform T(FVector(Ev.At.X, Ev.At.Y, Z + 75.f));
	AVelorneNpc* N = GetWorld()->SpawnActorDeferred<AVelorneNpc>(AVelorneNpc::StaticClass(), T);
	if (!N) { Ev = FEvent(); Events.Done(Rng); return; }
	const bool bCaravan = E.Kind == velorne::RoadEvent::K::Caravan;
	N->NpcName = bCaravan ? TEXT("Caravanier") : Names[static_cast<int32>(Rng.Next01() * 8) % 8];
	const FString Where = UTF8_TO_TCHAR(R ? R->Name.c_str() : "");
	N->OnTalk = [this, bCaravan, Where]() {
		if (UVelorneNarrativeSubsystem* S = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>())
			S->ShowDialog(bCaravan ? TEXT("Caravanier") : TEXT("Voyageur"), bCaravan ? TEXT("À l'aide ! Des bêtes nous attaquent !") : FString::Printf(TEXT("La route est longue à travers %s. On dit que des ruines oubliées se cachent plus loin, hors des chemins."), *Where), {TPair<FString, TFunction<void()>>(TEXT("Au revoir"), nullptr)});
	};
	N->FinishSpawning(T); Ev.Npc = N;
	if (bCaravan)
	{
		Toast(TEXT("Un caravanier est attaqué ! Défends-le."));
		// trois créatures de la région (points d'apparition) autour du caravanier
		FString Kind = TEXT("wolf_brute");
		if (AVelorneRegionActor* RA = RegionActorAt(P)) if (RA->GetData() && !RA->GetData()->Spawns.empty()) for (const velorne::RegionSpawn& Sp : RA->GetData()->Spawns) if (!Sp.Boss) { Kind = UTF8_TO_TCHAR(Sp.Kind.c_str()); break; }
		for (int32 k = 0; k < 3; ++k) { const float A = k * 2.f * PI / 3.f; Ev.Foes.Add(SpawnFoe(Kind, Ev.At + FVector(FMath::Cos(A), FMath::Sin(A), 0.f) * 400.f)); }
	}
}

velorne::Json AVelorneMonde::SaveSystems() const
{
	velorne::Json J = velorne::Json::MakeObject();
	velorne::Json F = velorne::Json::MakeObject(); for (const auto& KV : Factions.Rep) F.Set(KV.first, KV.second);
	J.Set("factions", F); J.Set("primes", Bounties.ToJson());
	velorne::Json Al = velorne::Json::MakeArray(); for (const FString& A : AlphasDead) Al.Push(std::string(TCHAR_TO_UTF8(*A)));
	J.Set("alphas_vaincus", Al);
	velorne::Json Mj = velorne::Json::MakeObject(); for (const auto& KV : Mines) Mj.Set(std::string(TCHAR_TO_UTF8(*KV.Key)), KV.Value.ToJson());
	J.Set("mines", Mj);
	J.Set("jour", Day);
	J.Set("ocean", Sea.ToJson());
	J.Set("rquests", RQuests.ToJson());
	J.Set("intro", Intro.ToJson());
	J.Set("vie", Life.ToJson());
	J.Set("planche_marais", Swamp.PlankRepaired);
	return J;
}

void AVelorneMonde::LoadSystems(const velorne::Json& J)
{
	Factions.Rep.clear();
	for (const auto& KV : J.Get("factions").Members()) Factions.Rep[KV.first] = static_cast<int>(KV.second.ToInt());
	if (J.Has("primes")) Bounties.FromJson(J.Get("primes"));
	AlphasDead.Empty(); for (const velorne::Json& A : J.Get("alphas_vaincus").Items()) AlphasDead.Add(UTF8_TO_TCHAR(A.Str().c_str()));
	Day = static_cast<int32>(J.Get("jour").ToInt());
	if (J.Has("ocean")) { ClearSite(); Sea.FromJson(J.Get("ocean")); PlaceBoat(); }
	RQuests.FromJson(J.Get("rquests"));
	ClearTrial(); Intro = velorne::IntroQuest(); Intro.FromJson(J.Get("intro"));
	Life.FromJson(J.Get("vie"));
	if (Intro.TrialActive) { const int Left = Intro.TrialLeft; Intro.TrialActive = false; StartTrial(); Intro.TrialLeft = Left; }
	if (J.Get("planche_marais").Truthy() && Swamp.RepairPlank() && PlankActor.IsValid()) PlankActor->SetActorHiddenInGame(false);
	for (const auto& KV : J.Get("mines").Members())
	{
		const FString Key = UTF8_TO_TCHAR(KV.first.c_str());
		velorne::MineLevel& M = Mines.FindOrAdd(Key);
		if (M.Rooms.empty()) M.Build(KV.first, 0.0, 0.0);   // l'origine réelle est recalculée à l'entrée ; l'état (parois, étais, filons) est restauré
		M.FromJson(KV.second);
	}
}

// ---------------------------------------------------------------- armes cachées (P9) : présentoirs, accès, indices

void AVelorneMonde::PlaceHiddenWeapons(const FString& Id, AVelorneRegionActor* A)
{
	const velorne::RegionData* D = A ? A->GetData() : nullptr;
	if (!D) return;
	for (const velorne::Json& W : Hidden.Items())
	{
		if (W.Get("region").Str() != TCHAR_TO_UTF8(*Id)) continue;
		{ bool bMine = false; for (const velorne::MineDef& Md : velorne::MineDefs()) if (!Md.Hidden.empty() && Md.Hidden == W.Get("id").Str()) bMine = true; for (const velorne::OceanSite& Os : velorne::OceanSites()) if (Os.Reward == W.Get("id").Str()) bMine = true; if (bMine) continue; }   // dans la salle secrète de la mine
		double X = (D->RectX0 + D->RectX1) * 0.5, Y = (D->RectY0 + D->RectY1) * 0.5;
		const velorne::Json& XY = W.Get("xy");
		if (XY.IsArray() && (XY[0].ToFloat() != 0.0 || XY[1].ToFloat() != 0.0)) { X = XY[0].ToFloat(); Y = XY[1].ToFloat(); }
		else if (W.Get("acces").Str() == "STORM")
		{   // point atteignable le plus haut de la région
			double Best = -1e9;
			for (int32 k = 0; k < static_cast<int32>(D->Reach.size()); ++k)
				if (D->Reach[k] == 1 && D->H[k] > Best) { Best = D->H[k]; X = D->X0 + (k % D->Nx) * D->Step; Y = D->Z0 + (k / D->Nx) * D->Step; }
		}
		double Ox = X, Oy = Y; D->NearestReachable(X, Y, 20.0, Ox, Oy);
		double Oz = D->Height(Ox, Oy) + 1.0;
		if (W.Get("acces").Str() == "NIGHT_TIDE" && Swamp.Ready() && Swamp.HasIsland) { Ox = Swamp.IslandX; Oy = Swamp.IslandZ; Oz = -0.35 + 0.6; }   // sur l'île engloutie
		const FTransform T(FVector(Ox * 100.0, Oy * 100.0, Oz * 100.0));
		AVelorneChest* C = GetWorld()->SpawnActorDeferred<AVelorneChest>(AVelorneChest::StaticClass(), T);
		if (!C) continue;
		const std::string Wid = W.Get("id").Str(), Acc = W.Get("acces").Str(), Nom = W.Get("nom").Str();
		C->ChestId = UTF8_TO_TCHAR(Wid.c_str()); C->Items.Add(UTF8_TO_TCHAR(Wid.c_str())); C->DisplayLabel = UTF8_TO_TCHAR(Nom.c_str());
		std::string BossKind; for (const velorne::RegionSpawn& S : D->Spawns) if (S.Boss) BossKind = S.Kind;
		C->Gate = [this, Acc, BossKind, Wid]() -> FString {
			const UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
			if (N && N->HasFlag(UTF8_TO_TCHAR(("acces_" + Wid).c_str()))) return FString();
			if (Acc == "BOSS_GUARD") return (N && N->HasFlag(UTF8_TO_TCHAR(("tue_" + BossKind).c_str()))) ? FString() : FString(TEXT("Le gardien de la région veille encore sur cette arme."));
			if (Acc == "STORM") return FString(TEXT("L'arme ne se laisse saisir qu'au cœur de la tempête (météo : à venir)."));
			if (Acc == "DIVE") return FString(TEXT("L'arme repose sous l'eau : il faudra savoir plonger (à venir)."));
			if (Acc == "NIGHT_TIDE") return Swamp.IslandOpen(Hour) ? FString() : FString(TEXT("L'île est sous l'eau : seule la marée basse, la nuit, la découvre."));
			if (Acc == "WALL_BREAK") return FString(TEXT("Une paroi fissurée barre l'accès (mines : à venir)."));
			return FString(TEXT("Une énigme garde cette arme (énigmes : à venir)."));
		};
		C->FinishSpawning(T);
		A->Adopt(C);
	}
}

void AVelorneMonde::HearHint(const FString& NpcName)
{
	for (const velorne::Json& W : Hidden.Items())
		for (const velorne::Json& H : W.Get("indices").Items())
		{
			const FString Src = UTF8_TO_TCHAR(H.Str().c_str());
			const FString Id = UTF8_TO_TCHAR(W.Get("id").Str().c_str());
			if (!HintsHeard.Contains(Id) && (NpcName.StartsWith(Src) || Src.StartsWith(NpcName)))
			{ HintsHeard.Add(Id); Toast(FString::Printf(TEXT("Rumeur : %s"), UTF8_TO_TCHAR(W.Get("indice").Str().c_str()))); }
		}
}

// ---------------------------------------------------------------- alphas de meute (P12)

void AVelorneMonde::PlacePacks(const FString& RegionId, AVelorneRegionActor* A)
{
	const velorne::RegionData* D = A ? A->GetData() : nullptr;
	if (!D) return;
	for (const velorne::AlphaDef& Def : velorne::AlphaDefs())
	{
		const FString Aid = UTF8_TO_TCHAR(Def.Id.c_str());
		if (UTF8_TO_TCHAR(Def.Region.c_str()) != RegionId || (Packs.Contains(Aid) && IsValid(Packs[Aid]))) continue;
		double X = Def.NearX, Y = Def.NearY;
		if (X == 0.0 && Y == 0.0) continue;   // mines et récifs : sites sous terre / sous l'eau, pas encore migrés
		double Ox = X, Oy = Y;
		D->NearestReachable(X, Y, 20.0, Ox, Oy, [](double Px, double Py) { return !AVelorneRegionActor::InSafeZone(Px, Py); });
		const FVector At(Ox * 100.0, Oy * 100.0, (D->Height(Ox, Oy) + 0.5) * 100.0);
		AVelorneAlphaPack* P = GetWorld()->SpawnActor<AVelorneAlphaPack>(AVelorneAlphaPack::StaticClass(), At, FRotator::ZeroRotator);
		if (!P) continue;
		P->Setup(this, Aid, At, 3000.f);
		P->SpawnPack();
		A->Adopt(P);
		for (AActor* E : P->Everything()) A->Adopt(E);
		Packs.Add(Aid, P);
	}
}

// ---------------------------------------------------------------- marais (P11-M)

void AVelorneMonde::UpdateSwamp(float Dt)
{
	AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!H) return;
	const FVector P = H->GetActorLocation();
	AVelorneRegionActor* A = RegionActorAt(P);
	const velorne::RegionData* D = A ? A->GetData() : nullptr;
	if (!D || D->Id != "marais") { H->TerrainSpeed = 1.f; if (bOnBarque) { bOnBarque = false; SetBoatCollision(false); } return; }
	if (SwampRegion.Get() != A) { Swamp.Setup(*D); SwampRegion = A; }
	if (!Swamp.Ready()) return;
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	auto Has = [N](const TCHAR* Item) { return N && N->Inventory.FindRef(Item) > 0; };
	velorne::SwampModel::In In;
	In.X = P.X / 100.0; In.Z = P.Y / 100.0; In.Dt = Dt; In.Hour = Hour;
	In.Moving = H->GetVelocity().Size2D() > 5.f;
	In.Bottes = Has(TEXT("bottes")); In.Sels = Has(TEXT("sels")); In.Perche = Has(TEXT("perche"));
	const velorne::SwampModel::Out O = Swamp.Step(In);
	H->TerrainSpeed = static_cast<float>(O.Speed);
	if (O.Damage > 0.0) H->GetHeroStateMutable().Health.Damage(O.Damage);
	for (const std::string& M : O.Messages) H->AddMessage(FString(UTF8_TO_TCHAR(M.c_str())), 3.f);
	const double Px = P.X / 100.0, Pz = P.Y / 100.0;
	const bool bNight = Swamp.IsNight(Hour);
	// île engloutie : émerge à marée basse la nuit
	if (IslandActor.IsValid())
	{
		const bool bOpen = Swamp.IslandOpen(Hour);
		const FVector L = IslandActor->GetActorLocation();
		const float Target = bOpen ? -5.f : -150.f;
		if (FMath::Abs(L.Z - Target) > 1.f) IslandActor->SetActorLocation(FVector(L.X, L.Y, FMath::FInterpTo(L.Z, Target, Dt, 0.8f)));
	}
	for (TWeakObjectPtr<AActor>& Wp : WispActors) if (Wp.IsValid()) Wp->SetActorHiddenInGame(!bNight);
	// dernier point sûr (berge) et planche pourrie
	if (!bOnBarque && Swamp.Kind == "berge") SwampSafe = P;
	if (!bOnBarque && Swamp.StepOnPlank(Px, Pz))
	{
		if (PlankActor.IsValid()) PlankActor->SetActorHiddenInGame(true);
		H->AddMessage(TEXT("Craaac ! La planche pourrie cède sous ton poids…"), 3.f);
		if (!SwampSafe.IsZero()) H->SetActorLocation(SwampSafe, false, nullptr, ETeleportType::TeleportPhysics);
	}
	// barque à la perche : sur l'eau seulement, vers où l'on pousse (repère de la caméra)
	if (bOnBarque)
	{
		const FVector2D Bi = H->BoatInput; H->BoatInput = FVector2D::ZeroVector;
		const float Yaw = FMath::DegreesToRadians(H->GetControlRotation().Yaw);
		const double Dx = (FMath::Cos(Yaw) * Bi.Y - FMath::Sin(Yaw) * Bi.X) * 2.5 * Dt, Dz = (FMath::Sin(Yaw) * Bi.Y + FMath::Cos(Yaw) * Bi.X) * 2.5 * Dt;
		if (Swamp.IsWater(BarqueX + Dx, BarqueZ + Dz)) { BarqueX += Dx; BarqueZ += Dz; }
		if (BarqueActor.IsValid()) BarqueActor->SetActorLocationAndRotation(FVector(BarqueX * 100.0, BarqueZ * 100.0, -30.0), FRotator(0.f, H->GetControlRotation().Yaw, 0.f));
		H->GetCharacterMovement()->Velocity = FVector::ZeroVector;
		H->SetActorLocation(FVector(BarqueX * 100.0, BarqueZ * 100.0, 70.0), false, nullptr, ETeleportType::TeleportPhysics);
	}
	// quêtes : racines de vase (marée basse), feux-follets (nuit), drapeaux
	std::vector<std::string> Qm;
	if (Swamp.Level < velorne::SwampModel::Low)
		for (int32 i = RootPts.Num() - 1; i >= 0; --i)
			if (FVector2D::Distance(RootPts[i], FVector2D(Px, Pz)) < 1.4)
			{
				N->Give(TEXT("racine_vase")); RQuests.Collect("racine_vase", Qm);
				if (RootActors.IsValidIndex(i) && RootActors[i].IsValid()) RootActors[i]->Destroy();
				RootPts.RemoveAt(i); if (RootActors.IsValidIndex(i)) RootActors.RemoveAt(i);
			}
	if (bNight && RQuests.Active("m_follets"))
	{
		const auto& Pt = velorne::SwampModel::Peat();
		for (int32 i = 0; i < static_cast<int32>(Pt.size()); ++i)
			if (!WispsSeen.Contains(i) && FMath::Abs(Px - Pt[static_cast<size_t>(i)].first) < 3.0 && FMath::Abs(Pz - Pt[static_cast<size_t>(i)].second) < 3.0)
			{ WispsSeen.Add(i); RQuests.Visit("wisp", Qm); }
	}
	RQuests.CheckFlags([N](const std::string& F) {
		if (F == "hidden_faux_marais") return N->HasFlag(TEXT("coffre_hid_faux_marais")) || N->Inventory.FindRef(TEXT("hid_faux_marais")) > 0;
		return N->HasFlag(UTF8_TO_TCHAR(F.c_str())); }, Qm);
	for (const std::string& M : Qm) H->AddMessage(UTF8_TO_TCHAR(M.c_str()), 3.f);
}

bool AVelorneMonde::SwampAction()
{
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!N || !H || !Swamp.Ready()) return false;
	const FVector P = H->GetActorLocation();
	const double Px = P.X / 100.0, Pz = P.Y / 100.0;
	// barque : monter depuis un ponton, descendre près d'un ponton
	for (const velorne::SwampModel::Dock& Dk : Swamp.Docks)
	{
		if (!bOnBarque && FMath::Abs(Px - Dk.LandX) < 2.5 && FMath::Abs(Pz - Dk.LandZ) < 2.5)
		{
			bOnBarque = true; BarqueX = Dk.WaterX; BarqueZ = Dk.WaterZ; SetBoatCollision(true);
			H->GetCharacterMovement()->SetMovementMode(MOVE_Flying);
			H->AddMessage(TEXT("Tu montes dans la barque. Avance à la perche ; reviens vers un ponton et Parle pour descendre."), 4.f);
			return true;
		}
		if (bOnBarque && FMath::Abs(BarqueX - Dk.WaterX) < 6.0 && FMath::Abs(BarqueZ - Dk.WaterZ) < 6.0)
		{
			bOnBarque = false; SetBoatCollision(false);
			H->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
			H->SetActorLocation(FVector(Dk.LandX * 100.0, Dk.LandZ * 100.0, (SwampRegion.IsValid() && SwampRegion->GetData() ? SwampRegion->GetData()->Height(Dk.LandX, Dk.LandZ) : 0.0) * 100.0 + 120.0), false, nullptr, ETeleportType::TeleportPhysics);
			H->AddMessage(TEXT("Tu descends de la barque."), 2.f);
			return true;
		}
	}
	if (bOnBarque) { H->AddMessage(TEXT("Approche d'un ponton pour descendre."), 2.f); return true; }
	// passerelle : remplacer la planche pourrie
	if (Swamp.HasPlank && !Swamp.PlankRepaired && FMath::Abs(Px - Swamp.PlankX) < 3.0 && FMath::Abs(Pz - Swamp.PlankZ) < 3.0)
	{
		if (N->Inventory.FindRef(TEXT("planche")) <= 0) { H->AddMessage(TEXT("Il faut une planche (Gobo le passeur en vend)."), 3.f); return true; }
		N->Inventory.Add(TEXT("planche"), N->Inventory.FindRef(TEXT("planche")) - 1);
		Swamp.RepairPlank();
		if (PlankActor.IsValid()) PlankActor->SetActorHiddenInGame(false);
		H->AddMessage(TEXT("Planche remplacée : la passerelle tient."), 3.f);
		return true;
	}
	if (N->Inventory.FindRef(TEXT("perche")) <= 0 || !Swamp.UsePole()) return false;
	H->AddMessage(TEXT("Tu t'appuies sur la perche et te dégages de la boue."), 3.f);
	return true;
}

void AVelorneMonde::OpenSwampShop()
{
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!N || !H) return;
	TArray<TPair<FString, TFunction<void()>>> Opts;
	for (const auto& It : velorne::SwampModel::Shop())
	{
		const FString Item(UTF8_TO_TCHAR(It.first.c_str())); const int32 Price = It.second;
		FString Label = Item; if (Label.Len() > 0) Label[0] = FChar::ToUpper(Label[0]);
		Opts.Add(TPair<FString, TFunction<void()>>(FString::Printf(TEXT("%s (%d or)"), *Label, Price), [N, H, Item, Price]()
		{
			if (H->GetHeroState().Gold < Price) { H->AddMessage(TEXT("Pas assez d'or."), 3.f); return; }
			H->GetHeroStateMutable().Gold -= Price; N->Give(Item); H->AddMessage(FString::Printf(TEXT("Acheté : %s"), *Item), 3.f);
		}));
	}
	Opts.Add(TPair<FString, TFunction<void()>>(TEXT("Au revoir"), nullptr));
	N->ShowDialog(TEXT("Gobo le passeur"), TEXT("Bottes, sels contre les sangsues, perches, lanternes, planches… Tout ce qu'il faut pour le marais."), Opts);
}

// ---------------------------------------------------------------- mines (P10)

namespace
{
	FVector MU(const velorne::V3& V, double Up = 0.0) { return FVector(V.X * 100.0, V.Z * 100.0, (V.Y + Up) * 100.0); }
	velorne::V3 Off(const velorne::V3& V, double X, double Y, double Z) { return {V.X + X, V.Y + Y, V.Z + Z}; }
}

void AVelorneMonde::ClearMine()
{
	if (TWeakObjectPtr<AActor>* Gc = Chiefs.Find(TEXT("Q-CRIM-03")))   // le héros quitte la mine : Garrik n'est pas « vaincu », il reste au fond
		if (!Gc->IsValid() || Cast<AVelorneDummy>(Gc->Get())->DeadTime < 0.f) { Chiefs.Remove(TEXT("Q-CRIM-03")); Bounties.ChiefLeft("Q-CRIM-03"); }
	for (TWeakObjectPtr<AActor>& A : MineProps) if (A.IsValid()) A->Destroy();
	MineProps.Reset(); MineVisuals.Reset(); MineSpots.Reset(); MineWagon.Reset(); MineRoomIndex = -1;
	if (MineLantern.IsValid()) MineLantern->DestroyComponent();
	MineLantern.Reset();
	if (AVelorneAlphaPack** P = Packs.Find(TEXT("taupe_fer")))
		if (IsValid(*P) && (*P)->GetActorLocation().Z < -3000.f) { for (AActor* E : (*P)->Everything()) if (IsValid(E)) E->Destroy(); (*P)->Destroy(); Packs.Remove(TEXT("taupe_fer")); }
}

void AVelorneMonde::BuildMine(velorne::MineLevel& M)
{
	ClearMine();
	UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (!Cube) return;
	auto Mat = [&](const FLinearColor& Col) -> UMaterialInterface* {
		if (!Base) return nullptr;
		UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(Base, this); D->SetVectorParameterValue(TEXT("Color"), Col); return D; };
	// roche (murs, plafonds) et sols : deux composants instanciés avec collision, un seul acteur
	AActor* Rock = GetWorld()->SpawnActor<AActor>(AActor::StaticClass(), FTransform::Identity);
	if (!Rock) return;
	USceneComponent* Root = NewObject<USceneComponent>(Rock, TEXT("Racine")); Rock->SetRootComponent(Root); Root->RegisterComponent();
	auto MakeIsm = [&](const TCHAR* Name, const FLinearColor& Col) {
		UInstancedStaticMeshComponent* I = NewObject<UInstancedStaticMeshComponent>(Rock, Name);
		I->SetupAttachment(Root); I->SetStaticMesh(Cube); I->SetCollisionProfileName(TEXT("BlockAll")); I->SetCastShadow(false);
		if (UMaterialInterface* Mi = Mat(Col)) I->SetMaterial(0, Mi);
		I->RegisterComponent(); return I; };
	UInstancedStaticMeshComponent* RockI = MakeIsm(TEXT("Roche"), FLinearColor(0.3f, 0.27f, 0.24f));
	UInstancedStaticMeshComponent* FloorI = MakeIsm(TEXT("Sol"), FLinearColor(0.25f, 0.22f, 0.2f));
	MineProps.Add(Rock);
	auto Add = [](UInstancedStaticMeshComponent* I, const velorne::V3& C, double Sx, double Sy, double Sz) { I->AddInstance(FTransform(FRotator::ZeroRotator, MU(C), FVector(Sx, Sz, Sy))); };
	const double R = velorne::MineLevel::Room, In = R - 2.0;
	for (const velorne::MineRoom& Rm : M.Rooms)
	{
		const velorne::V3 C = Rm.Center;
		Add(FloorI, Off(C, 0, -0.25, 0), In, 0.5, In);
		Add(RockI, Off(C, 0, 4.2, 0), In, 0.4, In);
		const int Dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
		for (const auto& D : Dirs)
		{
			const int Nc = Rm.C + D[0], Nr = Rm.R + D[1];
			bool bOpen = false;
			if (Nc >= 0 && Nc < velorne::MineLevel::Cols && Nr >= 0 && Nr < velorne::MineLevel::Rows)
			{ const int Nb = velorne::MineLevel::Index(Nc, Nr, Rm.L); for (int L : Rm.Links) if (L == Nb) bOpen = true; }
			const velorne::V3 Wc = Off(C, D[0] * In * 0.5, 2.0, D[1] * In * 0.5);
			if (bOpen)
				for (double S : {-1.0, 1.0})
				{
					if (D[0] != 0) Add(RockI, Off(Wc, 0, 0, S * 3.25), 0.5, 4.0, 3.5);
					else Add(RockI, Off(Wc, S * 3.25, 0, 0), 3.5, 4.0, 0.5);
				}
			else if (D[0] != 0) Add(RockI, Wc, 0.5, 4.0, In);
			else Add(RockI, Wc, In, 4.0, 0.5);
			if ((D[0] == 1 || D[1] == 1) && bOpen)
				Add(FloorI, Off(C, D[0] * R * 0.5, -0.25, D[1] * R * 0.5), D[0] != 0 ? 2.4 : 2.6, 0.5, D[0] != 0 ? 2.6 : 2.4);
		}
	}
	// objets visibles (retirables) : un cube coloré par point
	auto Prop = [&](const FString& Id, const FVector& At, const FVector& Size, const FLinearColor& Col, bool bCollide) -> AActor* {
		AStaticMeshActor* A = GetWorld()->SpawnActor<AStaticMeshActor>(AStaticMeshActor::StaticClass(), FTransform(FRotator::ZeroRotator, At, Size));
		if (!A) return nullptr;
		A->SetMobility(EComponentMobility::Movable);
		UStaticMeshComponent* Sm = A->GetStaticMeshComponent();
		Sm->SetStaticMesh(Cube); Sm->SetCastShadow(false);
		if (UMaterialInterface* Mi = Mat(Col)) Sm->SetMaterial(0, Mi);
		Sm->SetCollisionProfileName(bCollide ? TEXT("BlockAll") : TEXT("NoCollision"));
		A->SetActorScale3D(Size);
		MineProps.Add(A); if (!Id.IsEmpty()) MineVisuals.Add(Id, A);
		return A; };
	auto Spot = [&](const TCHAR* Kind, const FString& Id, const FVector& At, int32 Idx = 0, const FVector& Dest = FVector::ZeroVector) {
		FMineSpot S; S.Kind = Kind; S.Id = Id; S.At = At; S.Index = Idx; S.Dest = Dest; MineSpots.Add(S); };
	const velorne::MineDef* Def = velorne::FindMine(M.Id);
	// sortie et marchand du refuge
	const velorne::V3 Ref = M.At(0, 0, 0).Center;
	Prop(TEXT("sortie"), MU(Off(Ref, -3.5, 1.5, -3.5)), FVector(1.2, 0.3, 3.0), FLinearColor(0.85f, 0.75f, 0.35f), false);
	Spot(TEXT("sortie"), TEXT("sortie"), MU(Off(Ref, -3.5, 0.5, -3.5)));
	Prop(TEXT("marchand"), MU(Off(Ref, 3.5, 0.9, -3.5)), FVector(1.5, 0.7, 1.8), FLinearColor(0.4f, 0.55f, 0.3f), true);
	Spot(TEXT("marchand"), TEXT("marchand"), MU(Off(Ref, 3.5, 0.5, -3.5)));
	// échelles, puits, ascenseur (dans les deux sens) et raccourci (du fond vers l'entrée, à sens unique)
	for (const velorne::MineLink& L : M.Links)
	{
		if (L.Kind == "couloir") continue;
		const velorne::MineRoom& A = M.Rooms[static_cast<size_t>(L.A)];
		const velorne::MineRoom& B = M.Rooms[static_cast<size_t>(L.B)];
		const double Ox = L.Kind == "ascenseur" ? 3.5 : -3.5, Oz = L.Kind == "ascenseur" ? -3.5 : 3.5;
		const FVector Pa = MU(Off(A.Center, Ox, 0.5, Oz)), Pb = MU(Off(B.Center, Ox, 0.5, Oz));
		const FString Kind = UTF8_TO_TCHAR(L.Kind.c_str());
		const FLinearColor Col = L.Kind == "ascenseur" ? FLinearColor(0.6f, 0.6f, 0.65f) : L.Kind == "raccourci" ? FLinearColor(0.3f, 0.6f, 0.9f) : FLinearColor(0.5f, 0.35f, 0.2f);
		Prop(FString(), MU(Off(A.Center, Ox, 0.0, Oz)), L.Kind == "ascenseur" ? FVector(3.0, 3.0, 0.2) : FVector(0.6, 0.6, 3.5), Col, false);
		Spot(*Kind, Kind, Pa, 0, L.Kind == "raccourci" ? MU(Off(Ref, 0, 0.5, 0)) : Pb);
		if (L.Kind != "raccourci")
		{
			Prop(FString(), MU(Off(B.Center, Ox, 0.0, Oz)), L.Kind == "ascenseur" ? FVector(3.0, 3.0, 0.2) : FVector(0.6, 0.6, 3.5), Col, false);
			Spot(*Kind, Kind, Pb, 0, Pa);
		}
	}
	// lampes
	for (const velorne::MineLamp& L : M.Lamps)
	{
		const FString Id = UTF8_TO_TCHAR(L.Id.c_str());
		Prop(Id, MU(L.At), FVector(0.3, 0.3, 0.5), L.Lit ? FLinearColor(1.f, 0.8f, 0.3f) : FLinearColor(0.15f, 0.15f, 0.15f), false);
		if (!L.Lit) Spot(TEXT("lampe"), Id, MU(L.At, -2.0));
		else if (UPointLightComponent* Pl = NewObject<UPointLightComponent>(Rock)) { Pl->SetupAttachment(Root); Pl->SetWorldLocation(MU(L.At)); Pl->SetIntensity(3000.f); Pl->SetAttenuationRadius(900.f); Pl->SetCastShadows(false); Pl->RegisterComponent(); }
	}
	// paroi fissurée vers la salle secrète
	for (const velorne::MineCracked& W : M.Cracked)
		if (!W.Broken) { const FString Id = UTF8_TO_TCHAR(W.Id.c_str()); Prop(Id, MU(W.At), FVector(3.0, 0.6, 4.0), FLinearColor(0.42f, 0.36f, 0.3f), true); Spot(TEXT("paroi"), Id, MU(W.At, -1.5)); }
	// filons
	for (const velorne::MiningNode& N : M.Nodes)
		if (!N.Depleted) { const FString Id = UTF8_TO_TCHAR(N.Id.c_str()); Prop(Id, MU(N.At), FVector(0.9, 0.9, 0.9), FLinearColor(0.55f, 0.65f, 0.8f), true); Spot(TEXT("filon"), Id, MU(N.At)); }
	// étais
	for (const velorne::MineProp& P : M.Props)
	{
		const FString Id = UTF8_TO_TCHAR(P.Id.c_str());
		Prop(Id, MU(P.At), FVector(0.3, 0.3, 3.6), P.Broken ? FLinearColor(0.6f, 0.2f, 0.1f) : FLinearColor(0.45f, 0.32f, 0.2f), false);
		Spot(TEXT("etai"), Id, MU(P.At, -1.3));
	}
	// leviers (salle mécanisme du niveau 1, ou de n'importe quel niveau) et levier du circuit ferroviaire
	int32 Mech = -1;
	for (int32 k = 0; k < static_cast<int32>(M.Rooms.size()); ++k) if (M.Rooms[static_cast<size_t>(k)].Tpl == "mecanisme" && (Mech < 0 || M.Rooms[static_cast<size_t>(k)].L == 1)) Mech = k;
	if (Mech >= 0)
		for (int32 i = 0; i < 3; ++i)
		{
			const velorne::V3 Lp = Off(M.Rooms[static_cast<size_t>(Mech)].Center, -3.0 + 3.0 * i, 0.8, 4.0);
			Prop(FString::Printf(TEXT("levier_%d"), i), MU(Lp), FVector(0.25, 0.25, 1.2), FLinearColor(0.7f, 0.7f, 0.2f), false);
			Spot(TEXT("levier"), FString::Printf(TEXT("levier_%d"), i), MU(Lp, -0.3), i);
		}
	{
		const velorne::V3 Rl = Off(M.At(1, 0, 0).Center, 0, 0.8, -4.0);
		Prop(TEXT("rails"), MU(Rl), FVector(0.25, 0.25, 1.2), FLinearColor(0.3f, 0.3f, 0.9f), false);
		Spot(TEXT("rails"), TEXT("rails"), MU(Rl, -0.3));
		MineWagon = Prop(TEXT("wagon"), MU(Off(M.At(1, 0, 0).Center, 0, 0.6, 0)), FVector(1.6, 1.0, 1.0), FLinearColor(0.35f, 0.25f, 0.2f), false);
	}
	// salle secrète : arme cachée de la mine (ouverte par la paroi ou par les leviers)
	if (Def && !Def->Hidden.empty())
		for (const velorne::Json& W : Hidden.Items())
		{
			if (W.Get("id").Str() != Def->Hidden) continue;
			const FTransform T(MU(Off(M.At(1, 2, 1).Center, 0, 1.0, 0)));
			AVelorneChest* Ch = GetWorld()->SpawnActorDeferred<AVelorneChest>(AVelorneChest::StaticClass(), T);
			if (!Ch) break;
			const std::string Wid = Def->Hidden;
			Ch->ChestId = UTF8_TO_TCHAR(Wid.c_str()); Ch->Items.Add(Ch->ChestId); Ch->DisplayLabel = UTF8_TO_TCHAR(W.Get("nom").Str().c_str());
			Ch->Gate = [this, Wid]() -> FString {
				const UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
				return (N && N->HasFlag(UTF8_TO_TCHAR(("acces_" + Wid).c_str()))) ? FString() : FString(TEXT("Un mécanisme ou une paroi garde encore cette salle."));
			};
			Ch->FinishSpawning(T);
			MineProps.Add(Ch);
			break;
		}
	// ennemis de mine (niveaux 1 et 2) et alpha du fond
	if (Def)
		for (const velorne::MineRoom& Rm : M.Rooms)
			if ((Rm.Tpl == "galerie" || Rm.Tpl == "minage" || Rm.Tpl == "carrefour") && Rm.L >= 1)
				if (AVelorneEnemy* E = SpawnFoe(UTF8_TO_TCHAR(Def->Enemy.c_str()), MU(Off(Rm.Center, 2, 0.1, 2))))
				{ E->RespawnSeconds = 60.f; MineProps.Add(E); }
	if (M.Id == "monts" && Bounties.ChiefDue("Q-CRIM-03"))   // Garrik Bras-d'Enclume au fond (prime Q-CRIM-03)
		if (const velorne::Bounty* B = velorne::Bounties::Find("Q-CRIM-03"))
			for (const velorne::CriminalFaction& F : velorne::CriminalList())
				if (F.Id == B->Faction)
				{
					const FVector At = MU(Off(M.At(3, 2, 2).Center, 0, 0.2, 0));
					if (AVelorneEnemy* C = SpawnFoe(UTF8_TO_TCHAR(F.Enemy.c_str()), At, FString::Printf(TEXT("%s (niv. %d)"), UTF8_TO_TCHAR(B->Chief.c_str()), B->Lvl), velorne::Bounties::ChiefHpMult))
					{ Chiefs.Add(TEXT("Q-CRIM-03"), C); MineProps.Add(C); Toast(FString::Printf(TEXT("%s est là. %s"), UTF8_TO_TCHAR(B->Chief.c_str()), UTF8_TO_TCHAR(F.Name.c_str()))); }
				}
	if (M.Id == "mines")
	{
		const FVector Lair = MU(Off(M.At(3, 2, 2).Center, 0, 0.2, 0));
		if (AVelorneAlphaPack* P = GetWorld()->SpawnActor<AVelorneAlphaPack>(AVelorneAlphaPack::StaticClass(), Lair, FRotator::ZeroRotator))
		{ P->Setup(this, TEXT("taupe_fer"), Lair, 900.f); P->SpawnPack(); Packs.Add(TEXT("taupe_fer"), P); }
	}
}

int32 AVelorneMonde::MineToolLevel() const
{
	const UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	if (!N) return 0;
	auto Has = [N](const TCHAR* I) { return N->Inventory.FindRef(I) > 0; };
	if (Has(TEXT("hid_pioche_eclat"))) return 4;
	if (Has(TEXT("pioche_mithril"))) return 3;
	if (Has(TEXT("pioche_acier"))) return 2;
	if (Has(TEXT("pioche"))) return 1;
	return 0;
}

void AVelorneMonde::OpenMineShop()
{
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!N || !H) return;
	struct FShopItem { const TCHAR* Key; int32 Value; };
	static const FShopItem Items[] = {
		{TEXT("pioche"), 50}, {TEXT("pioche_acier"), 200}, {TEXT("pioche_mithril"), 600}, {TEXT("huile"), 10},
		{TEXT("masse"), 150}, {TEXT("explosif"), 40}, {TEXT("planche"), 15}, {TEXT("lanterne"), 60} };
	TArray<TPair<FString, TFunction<void()>>> Opts;
	for (const auto& It : Items)
	{
		const FString Item = It.Key; const int32 Price = It.Value;
		Opts.Add(TPair<FString, TFunction<void()>>(FString::Printf(TEXT("%s (%d or)"), *Item, Price), [this, N, H, Item, Price]()
		{
			if (H->GetHeroState().Gold < Price) { H->AddMessage(TEXT("Pas assez d'or."), 3.f); return; }
			H->GetHeroStateMutable().Gold -= Price;
			if (Item == TEXT("huile")) { if (velorne::MineLevel* M = Mines.Find(InsideMine)) M->RefillOil(); H->AddMessage(TEXT("Lanterne remplie."), 3.f); return; }
			N->Give(Item); H->AddMessage(FString::Printf(TEXT("Acheté : %s"), *Item), 3.f);
		}));
	}
	Opts.Add(TPair<FString, TFunction<void()>>(TEXT("Au revoir"), nullptr));
	const velorne::MineDef* D = velorne::FindMine(std::string(TCHAR_TO_UTF8(*InsideMine)));
	N->ShowDialog(D ? FString(UTF8_TO_TCHAR(D->Refuge.c_str())) : FString(TEXT("Refuge")), TEXT("Pioches, huile, masses, explosifs, planches pour les étais… Ici, on ne descend pas les mains vides."), Opts);
}

bool AVelorneMonde::MineAction()
{
	AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	if (!H || !N) return false;
	const FVector P = H->GetActorLocation();
	if (InsideMine.IsEmpty())
	{
		for (const FTravel& T : TravelPoints)
		{
			if ((T.Region != TEXT("mines") && T.Region != TEXT("monts") && T.Region != TEXT("lave")) || FVector::Dist2D(T.At, P) > 400.f) continue;
			velorne::MineLevel& M = Mines.FindOrAdd(T.Region);
			const velorne::Json Saved = M.Rooms.empty() ? velorne::Json::MakeObject() : M.ToJson();
			M.Build(std::string(TCHAR_TO_UTF8(*T.Region)), T.At.X / 100.0, T.At.Y / 100.0);
			M.FromJson(Saved);
			SurfaceReturn = P;
			InsideMine = T.Region;
			BuildMine(M);
			H->SetActorLocation(MU(Off(M.At(0, 0, 0).Center, 0, 1.0, 0)), false, nullptr, ETeleportType::TeleportPhysics);
			if (!MineLantern.IsValid())
				if (UPointLightComponent* L = NewObject<UPointLightComponent>(H))
				{ L->SetupAttachment(H->GetRootComponent()); L->SetRelativeLocation(FVector(0, 0, 120)); L->SetAttenuationRadius(1400.f); L->SetCastShadows(false); L->RegisterComponent(); MineLantern = L; }
			const velorne::MineDef* D = velorne::FindMine(M.Id);
			H->AddMessage(FString::Printf(TEXT("Tu entres dans %s. Refuge : %s. La sortie est au fond du refuge."), D ? UTF8_TO_TCHAR(D->Name.c_str()) : TEXT("la mine"), D ? UTF8_TO_TCHAR(D->Refuge.c_str()) : TEXT("")), 4.f);
			return true;
		}
		return false;
	}
	velorne::MineLevel* M = Mines.Find(InsideMine);
	if (!M) { InsideMine.Reset(); return false; }
	const FMineSpot* Best = nullptr; float BestD = 260.f;
	for (const FMineSpot& S : MineSpots) { const float D = FVector::Dist(S.At, P); if (D < BestD) { BestD = D; Best = &S; } }
	if (!Best) return false;
	const FMineSpot S = *Best;
	auto Recolor = [this](const FString& Id, const FLinearColor& Col) {
		if (TWeakObjectPtr<AActor>* A = MineVisuals.Find(Id)) if (AStaticMeshActor* Sm = Cast<AStaticMeshActor>(A->Get()))
			if (UMaterialInstanceDynamic* D = Cast<UMaterialInstanceDynamic>(Sm->GetStaticMeshComponent()->GetMaterial(0))) D->SetVectorParameterValue(TEXT("Color"), Col); };
	auto Hide = [this](const FString& Id) { if (TWeakObjectPtr<AActor>* A = MineVisuals.Find(Id)) if (A->IsValid()) (*A)->Destroy(); MineVisuals.Remove(Id); };
	auto Say = [H](const std::vector<std::string>& Ms) { for (const std::string& Mm : Ms) H->AddMessage(UTF8_TO_TCHAR(Mm.c_str()), 3.5f); };
	if (S.Kind == TEXT("sortie"))
	{
		ClearMine();
		H->SetActorLocation(SurfaceReturn, false, nullptr, ETeleportType::TeleportPhysics);
		InsideMine.Reset();
		H->AddMessage(TEXT("Tu remontes à la surface."), 3.f);
		return true;
	}
	if (S.Kind == TEXT("marchand")) { OpenMineShop(); return true; }
	if (S.Kind == TEXT("echelle") || S.Kind == TEXT("puits") || S.Kind == TEXT("ascenseur") || S.Kind == TEXT("raccourci"))
	{
		H->SetActorLocation(S.Dest + FVector(0, 0, 60), false, nullptr, ETeleportType::TeleportPhysics);
		H->AddMessage(S.Kind == TEXT("ascenseur") ? TEXT("L'ascenseur grince et t'emporte.") : S.Kind == TEXT("raccourci") ? TEXT("Un vieux conduit te ramène au refuge.") : TEXT("Tu changes de niveau."), 2.5f);
		return true;
	}
	if (S.Kind == TEXT("lampe"))
	{
		if (M->LightLamp(TCHAR_TO_UTF8(*S.Id))) { Recolor(S.Id, FLinearColor(1.f, 0.8f, 0.3f)); H->AddMessage(TEXT("Tu rallumes la lampe."), 2.5f); }
		MineSpots.RemoveAll([&S](const FMineSpot& X) { return X.Id == S.Id; });
		return true;
	}
	if (S.Kind == TEXT("paroi"))
	{
		std::string Tool = "main";
		if (N->Inventory.FindRef(TEXT("rel_broyeroche")) > 0) Tool = "brise_paroi";
		else if (N->Inventory.FindRef(TEXT("masse")) > 0) Tool = "masse";
		else if (N->Inventory.FindRef(TEXT("explosif")) > 0) { Tool = "explosif"; N->Inventory.Add(TEXT("explosif"), N->Inventory.FindRef(TEXT("explosif")) - 1); }
		const velorne::MineLevel::Result Rs = M->BreakWall(TCHAR_TO_UTF8(*S.Id), Tool);
		Say(Rs.Messages);
		if (Rs.Ok)
		{
			Hide(S.Id); MineSpots.RemoveAll([&S](const FMineSpot& X) { return X.Id == S.Id; });
			if (!Rs.OpenAccess.empty()) N->SetFlag(UTF8_TO_TCHAR(("acces_" + Rs.OpenAccess).c_str()));
		}
		return true;
	}
	if (S.Kind == TEXT("filon"))
	{
		for (velorne::MiningNode& Nd : M->Nodes)
		{
			if (Nd.Id != TCHAR_TO_UTF8(*S.Id)) continue;
			const int32 Tool = MineToolLevel();
			if (Tool < Nd.ToolLevel) { H->AddMessage(FString::Printf(TEXT("Ce filon demande une pioche de niveau %d (la tienne : %d)."), Nd.ToolLevel, Tool), 3.f); return true; }
			if (Nd.Hit(Tool, Day))
			{
				for (const std::string& Dr : Nd.Drops) { N->Give(UTF8_TO_TCHAR(Dr.c_str())); H->AddMessage(FString::Printf(TEXT("Tu récoltes : %s"), UTF8_TO_TCHAR(Dr.c_str())), 3.f); }
				Hide(S.Id); MineSpots.RemoveAll([&S](const FMineSpot& X) { return X.Id == S.Id; });
			}
			else H->AddMessage(FString::Printf(TEXT("Tu frappes le filon (%d / %d)."), Nd.Hits, Nd.HitsToMine), 1.5f);
			return true;
		}
		return true;
	}
	if (S.Kind == TEXT("etai"))
	{
		for (velorne::MineProp& Pr : M->Props)
		{
			if (Pr.Id != TCHAR_TO_UTF8(*S.Id)) continue;
			if (!Pr.Broken) { H->AddMessage(Pr.Repaired ? TEXT("L'étai tient bon : tu l'as réparé.") : TEXT("Un vieil étai. Il craque un peu."), 2.5f); return true; }
			if (N->Inventory.FindRef(TEXT("planche")) <= 0) { H->AddMessage(TEXT("Il faut une planche pour réparer cet étai (marchand du refuge)."), 3.f); return true; }
			N->Inventory.Add(TEXT("planche"), N->Inventory.FindRef(TEXT("planche")) - 1);
			M->RepairProp(Pr.Id); Recolor(S.Id, FLinearColor(0.45f, 0.32f, 0.2f));
			H->AddMessage(TEXT("Tu cales l'étai avec une planche : le plafond tiendra."), 3.f);
			return true;
		}
		return true;
	}
	if (S.Kind == TEXT("levier"))
	{
		Recolor(S.Id, FLinearColor(0.9f, 0.3f, 0.1f));
		const velorne::MineLevel::Result Rs = M->Lever(S.Index);
		Say(Rs.Messages);
		if (M->LeverSeq.empty()) for (int32 i = 0; i < 3; ++i) Recolor(FString::Printf(TEXT("levier_%d"), i), FLinearColor(0.7f, 0.7f, 0.2f));
		if (!Rs.OpenAccess.empty()) N->SetFlag(UTF8_TO_TCHAR(("acces_" + Rs.OpenAccess).c_str()));
		return true;
	}
	if (S.Kind == TEXT("rails")) { Say(M->ActivateRails().Messages); return true; }
	return false;
}

int32 AVelorneMonde::MineDarkness() const
{
	if (InsideMine.IsEmpty() || MineRoomIndex < 0) return -1;
	const velorne::MineLevel* M = Mines.Find(InsideMine);
	return M ? M->DarknessAt(MineRoomIndex) : -1;
}

void AVelorneMonde::UpdateMines(float Dt)
{
	if (InsideMine.IsEmpty()) return;
	velorne::MineLevel* M = Mines.Find(InsideMine);
	AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!M || !H) return;
	const FVector P = H->GetActorLocation();
	if (P.Z > -3000.f) { ClearMine(); InsideMine.Reset(); return; }   // mort ou voyage : le héros est revenu en surface
	// salle courante
	const double Mx = P.X / 100.0, Mz = P.Y / 100.0, My = P.Z / 100.0;
	const int C = FMath::Clamp(FMath::RoundToInt(static_cast<float>((Mx - M->Origin.X) / velorne::MineLevel::Room)), 0, velorne::MineLevel::Cols - 1);
	const int R = FMath::Clamp(FMath::RoundToInt(static_cast<float>((Mz - M->Origin.Z) / velorne::MineLevel::Room)), 0, velorne::MineLevel::Rows - 1);
	const int L = FMath::Clamp(FMath::RoundToInt(static_cast<float>((M->Origin.Y - My + 1.0) / velorne::MineLevel::LevelH)), 0, velorne::MineLevel::Levels - 1);
	const int32 Room = velorne::MineLevel::Index(C, R, L);
	if (Room != MineRoomIndex)
	{
		MineRoomIndex = Room;
		const velorne::MineRoom& Rm = M->Rooms[static_cast<size_t>(Room)];
		if (Rm.Tpl == "refuge" && M->Oil < 100.0) M->RefillOil();
		// étai fatigué : il peut céder quand on passe (éboulement signalé 2,5 s avant)
		if (Rm.Tpl == "galerie" && Rm.L >= 1 && !M->Fall.Active && FMath::FRand() < 0.2f)
			for (velorne::MineProp& Pr : M->Props)
				if (!Pr.Repaired && !Pr.Broken && FMath::Abs(Pr.At.X - Rm.Center.X) < 1.0 && FMath::Abs(Pr.At.Z - Rm.Center.Z) < 1.0 && FMath::Abs(Pr.At.Y - Rm.Center.Y - 1.8) < 0.5)
				{
					Pr.Broken = true;
					const FString Id = UTF8_TO_TCHAR(Pr.Id.c_str());
					if (TWeakObjectPtr<AActor>* A = MineVisuals.Find(Id)) if (AStaticMeshActor* Sm = Cast<AStaticMeshActor>(A->Get()))
						if (UMaterialInstanceDynamic* D = Cast<UMaterialInstanceDynamic>(Sm->GetStaticMeshComponent()->GetMaterial(0))) D->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.6f, 0.2f, 0.1f));
					for (const std::string& Mm : M->StartRockfall({Mx, My, Mz}).Messages) H->AddMessage(UTF8_TO_TCHAR(Mm.c_str()), 3.f);
					break;
				}
	}
	const double Dmg = M->Step(Dt, true, FVector::Dist(P, FVector(M->Fall.At.X * 100.0, M->Fall.At.Z * 100.0, M->Fall.At.Y * 100.0)) / 100.0);
	if (Dmg > 0.0) { H->GetHeroStateMutable().Health.Damage(Dmg); H->AddMessage(TEXT("Des pierres s'abattent sur toi !"), 2.f); }
	// lanterne portée : plus faible quand l'huile est vide
	if (MineLantern.IsValid())
	{
		const UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
		const bool bLantern = N && N->Inventory.FindRef(TEXT("lanterne")) > 0;
		MineLantern->SetIntensity(bLantern && M->Oil > 0.0 ? 5000.f : 1200.f);
	}
	if (MineWagon.IsValid() && M->RailsOn)
	{
		const velorne::V3 C0 = M->At(1, 0, 0).Center;
		MineWagon->SetActorLocation(MU(Off(C0, FMath::Sin(GetWorld()->GetTimeSeconds() * 0.5f) * 10.0, 0.6, 0)));
	}
}

// ---------------------------------------------------------------- reliques (P5) : grappin

bool AVelorneMonde::Grapple()
{
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!N || !H) return false;
	if (N->Inventory.FindRef(TEXT("rel_harpon_abysses")) <= 0) { H->AddMessage(TEXT("Il te faudrait le Harpon des Abysses Côtières."), 2.5f); return false; }
	const FVector P = H->GetActorLocation(), Fwd = H->GetActorForwardVector();
	AVelorneEnemy* Best = nullptr; float BestScore = 1e9f;
	for (TActorIterator<AVelorneEnemy> It(GetWorld()); It; ++It)
	{
		if (It->DeadTime >= 0.f) continue;
		const FVector D = It->GetActorLocation() - P; const float Dist = D.Size();
		if (Dist > 1200.f || Dist < 1.f) continue;
		const float Facing = FVector::DotProduct(D / Dist, Fwd);
		if (Facing < 0.3f) continue;
		const float Score = Dist * (2.f - Facing);
		if (Score < BestScore) { BestScore = Score; Best = *It; }
	}
	if (!Best) { H->AddMessage(TEXT("Aucune cible à portée du grappin (12 m)."), 2.f); return false; }
	const FVector E = Best->GetActorLocation();
	const FVector Dir = (P - E).GetSafeNormal2D();
	const bool bHeavy = Cast<AVelorneBoss>(Best) != nullptr || Best->HpMult >= 4.f || Best->EnemyId.Contains(TEXT("golem"));
	if (bHeavy) H->SetActorLocation(FVector(E.X, E.Y, FMath::Max(E.Z, P.Z)) + Dir * 150.f, true, nullptr, ETeleportType::TeleportPhysics);
	else { Best->SetActorLocation(FVector(P.X, P.Y, E.Z) - Dir * 150.f, true, nullptr, ETeleportType::TeleportPhysics); Best->StaggerFor(0.5); }   // cible légère attirée, puis étourdie 0,5 s (relic_effects.gd)
	H->AddMessage(TEXT("Grappin !"), 1.5f);
	return true;
}

// ---------------------------------------------------------------- océan (P11-O)

namespace
{
	AStaticMeshActor* SeaBox(UWorld* W, UObject* Outer, const FVector& At, const FVector& SizeM, const FLinearColor& Col, bool bCollide)
	{
		UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
		UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
		AStaticMeshActor* A = Cube ? W->SpawnActor<AStaticMeshActor>(AStaticMeshActor::StaticClass(), FTransform(FRotator::ZeroRotator, At, SizeM)) : nullptr;
		if (!A) return nullptr;
		A->SetMobility(EComponentMobility::Movable);
		UStaticMeshComponent* Sm = A->GetStaticMeshComponent();
		Sm->SetStaticMesh(Cube); Sm->SetCastShadow(false);
		if (Base) { UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(Base, Outer); D->SetVectorParameterValue(TEXT("Color"), Col); Sm->SetMaterial(0, D); }
		Sm->SetCollisionProfileName(bCollide ? TEXT("BlockAll") : TEXT("NoCollision"));
		A->SetActorScale3D(SizeM);
		return A;
	}
}

void AVelorneMonde::OnSeaRegion(const FString& Id, AVelorneRegionActor* A)
{
	const velorne::RegionData* D = A ? A->GetData() : nullptr;
	if (!D) return;
	const auto Tiles = D->WaterTiles();
	if (Tiles.empty()) return;
	auto NearestWater = [&](double X, double Y) { double Bx = Tiles[0].first, By = Tiles[0].second, Bd = 1e18;
		for (const auto& T : Tiles) { if (!D->Covers(T.first, T.second)) continue; const double Dd = (T.first - X) * (T.first - X) + (T.second - Y) * (T.second - Y); if (Dd < Bd) { Bd = Dd; Bx = T.first; By = T.second; } }
		return std::make_pair(Bx, By); };
	// ponton : eau la plus proche du relais, terre atteignable la plus proche
	FVector Port((D->RectX0 + D->RectX1) * 50.0, (D->RectY0 + D->RectY1) * 50.0, 0.0);
	for (const FTravel& T : TravelPoints) if (T.Region == Id) Port = T.At;
	const auto W = NearestWater(Port.X / 100.0, Port.Y / 100.0);
	double Lx = W.first, Ly = W.second;
	if (!D->NearestReachable(W.first, W.second, 8.0, Lx, Ly)) { Lx = Port.X / 100.0; Ly = Port.Y / 100.0; }
	bool bKnown = false; for (const FDock& Dk : Docks) if (Dk.Region == Id) bKnown = true;
	if (!bKnown)
	{
		Docks.Add({FVector(W.first * 100.0, W.second * 100.0, -35.0), FVector(Lx * 100.0, Ly * 100.0, (D->Height(Lx, Ly) + 0.3) * 100.0), Id});
		if (!Sea.HasBoat) { Sea.SpawnBoat(W.first, W.second); PlaceBoat(); }
		if (AStaticMeshActor* Pt = SeaBox(GetWorld(), this, FVector(Lx * 100.0, Ly * 100.0, D->Height(Lx, Ly) * 100.0 + 20.0), FVector(2.0, 2.0, 0.3), FLinearColor(0.45f, 0.32f, 0.2f), false)) A->Adopt(Pt);
	}
	// bulles au-dessus des sites de plongée (entrée posée sur l'eau la plus proche)
	for (const velorne::OceanSite& S : velorne::OceanSites())
	{
		const FString Sid = UTF8_TO_TCHAR(S.Id.c_str());
		if (UTF8_TO_TCHAR(S.Region.c_str()) != Id || (DiveMarks.Contains(Sid) && DiveMarks[Sid].IsValid())) continue;
		const auto E = NearestWater(S.EntryX, S.EntryZ);
		Sea.EntryX[S.Id] = E.first; Sea.EntryZ[S.Id] = E.second;
		if (AStaticMeshActor* M = SeaBox(GetWorld(), this, FVector(E.first * 100.0, E.second * 100.0, -20.0), FVector(0.6, 0.6, 0.6), FLinearColor(0.85f, 0.95f, 1.f), false))
		{ A->Adopt(M); DiveMarks.Add(Sid, M); }
	}
}

void AVelorneMonde::PlaceBoat()
{
	if (!Sea.HasBoat) return;
	if (!BoatActor.IsValid())
	{
		AStaticMeshActor* Hull = SeaBox(GetWorld(), this, FVector(Sea.BoatX * 100.0, Sea.BoatZ * 100.0, Sea.BoatY() * 100.0), FVector(4.2, 1.8, 0.6), FLinearColor(0.5f, 0.33f, 0.2f), false);
		if (!Hull) return;
		if (AStaticMeshActor* Mast = SeaBox(GetWorld(), this, Hull->GetActorLocation() + FVector(0, 0, 160), FVector(0.12, 0.12, 3.0), FLinearColor(0.4f, 0.28f, 0.18f), false))
			Mast->AttachToActor(Hull, FAttachmentTransformRules::KeepWorldTransform);
		BoatActor = Hull;
	}
	BoatActor->SetActorLocationAndRotation(FVector(Sea.BoatX * 100.0, Sea.BoatZ * 100.0, Sea.BoatY() * 100.0 + 10.0), FRotator(0.f, 90.f - FMath::RadiansToDegrees(static_cast<float>(Sea.Heading)), 0.f));
}

void AVelorneMonde::ClearSite()
{
	for (TWeakObjectPtr<AActor>& A : SiteProps) if (A.IsValid()) A->Destroy();
	SiteProps.Reset(); SitePockets.Reset();
	if (AVelorneAlphaPack** P = Packs.Find(TEXT("roi_recifs")))
		if (IsValid(*P)) { for (AActor* E : (*P)->Everything()) if (IsValid(E)) E->Destroy(); (*P)->Destroy(); Packs.Remove(TEXT("roi_recifs")); }
}

void AVelorneMonde::BuildSite(const FString& Id)
{
	ClearSite();
	const velorne::OceanSite* S = velorne::FindOceanSite(TCHAR_TO_UTF8(*Id));
	if (!S) return;
	const double Ex = Sea.SiteEntryX(S->Id), Ez = Sea.SiteEntryZ(S->Id);
	const FVector Base(Ex * 100.0, Ez * 100.0, (-100.0 - S->Depth) * 100.0);
	SiteSurfaceZ = static_cast<float>(Base.Z + S->Depth * 100.0);
	auto Add = [this](AStaticMeshActor* A) { if (A) SiteProps.Add(A); return A; };
	Add(SeaBox(GetWorld(), this, Base + FVector(0, 5000, -50), FVector(120, 120, 1), FLinearColor(0.55f, 0.5f, 0.35f), true));   // fond (le chemin principal file vers +Y)
	const float H = static_cast<float>(S->Depth * 100.0);
	Add(SeaBox(GetWorld(), this, Base + FVector(6000, 5000, H * 0.5f), FVector(1, 120, S->Depth), FLinearColor(0.25f, 0.3f, 0.3f), true));
	Add(SeaBox(GetWorld(), this, Base + FVector(-6000, 5000, H * 0.5f), FVector(1, 120, S->Depth), FLinearColor(0.25f, 0.3f, 0.3f), true));
	Add(SeaBox(GetWorld(), this, Base + FVector(0, 11000, H * 0.5f), FVector(120, 1, S->Depth), FLinearColor(0.25f, 0.3f, 0.3f), true));
	Add(SeaBox(GetWorld(), this, Base + FVector(0, -1000, H * 0.5f), FVector(120, 1, S->Depth), FLinearColor(0.25f, 0.3f, 0.3f), true));
	Add(SeaBox(GetWorld(), this, Base + FVector(0, 5000, H + 60.f), FVector(120, 120, 0.2), FLinearColor(0.55f, 0.8f, 0.85f), true));   // surface vue d'en dessous (plafond)
	for (const std::vector<double>& P : velorne::Ocean::Pockets(*S))
	{
		const FVector At = Base + FVector(P[0] * 100.0, P[2] * 100.0, P[1] * 100.0);
		SitePockets.Add(At);
		Add(SeaBox(GetWorld(), this, At, FVector(1.6, 1.6, 1.6), FLinearColor(0.8f, 0.95f, 1.f), false));
	}
	SiteReward = Base + FVector(0, velorne::Ocean::RewardZ() * 100.0, 60.0);
	if (!Sea.Found.count(S->Id)) Add(SeaBox(GetWorld(), this, SiteReward, FVector(1.0, 0.7, 0.7), FLinearColor(0.6f, 0.45f, 0.2f), false));
	if (S->Alpha == "roi_recifs" && !AlphasDead.Contains(TEXT("roi_recifs")))
	{
		const FVector Lair = Base + FVector(0, 7000, 100);
		if (AVelorneAlphaPack* P = GetWorld()->SpawnActor<AVelorneAlphaPack>(AVelorneAlphaPack::StaticClass(), Lair, FRotator::ZeroRotator))
		{ P->Setup(this, TEXT("roi_recifs"), Lair, 2500.f); P->SpawnPack(); Packs.Add(TEXT("roi_recifs"), P); }
	}
}

bool AVelorneMonde::OceanAction()
{
	AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	if (!H || !N) return false;
	const FVector P = H->GetActorLocation();
	UCharacterMovementComponent* Move = H->GetCharacterMovement();
	if (!Sea.Site.empty())
	{
		if (!Sea.Found.count(Sea.Site) && FVector::Dist(P, SiteReward) < 300.f)
		{
			const std::string R = Sea.TakeReward(Sea.Site);
			const FString Item = UTF8_TO_TCHAR(R.c_str());
			if (R.rfind("hid_", 0) == 0) N->SetFlag(TEXT("acces_") + Item);
			N->Give(Item);
			H->AddMessage(FString::Printf(TEXT("Trouvé : %s"), *Item), 3.f);
			if (SiteProps.Num() > 0) for (TWeakObjectPtr<AActor>& A : SiteProps) if (A.IsValid() && FVector::Dist(A->GetActorLocation(), SiteReward) < 10.f) A->Destroy();
			return true;
		}
		if (Sea.Depth < 4.0)
		{
			const double Ex = Sea.SiteEntryX(Sea.Site), Ez = Sea.SiteEntryZ(Sea.Site);
			Sea.Surface(); ClearSite();
			Move->SetMovementMode(MOVE_Walking);
			Sea.OnBoat = Sea.HasBoat && FMath::Abs(Sea.BoatX - Ex) < 8.0 && FMath::Abs(Sea.BoatZ - Ez) < 8.0;
			SetBoatCollision(Sea.OnBoat);
			H->SetActorLocation(Sea.OnBoat ? FVector(Sea.BoatX * 100.0, Sea.BoatZ * 100.0, Sea.BoatY() * 100.0 + 120.0) : LastPort, false, nullptr, ETeleportType::TeleportPhysics);
			H->AddMessage(Sea.OnBoat ? TEXT("Tu remontes sur le bateau.") : TEXT("Tu remontes et regagnes le dernier port."), 3.f);
			return true;
		}
		return false;
	}
	// plongée : sur un site marqué, depuis le bateau ou l'eau
	const std::string Sid = Sea.NearestSite(P.X / 100.0, P.Y / 100.0, 5.0);
	if (!Sid.empty())
	{
		if (LastPort.IsZero()) LastPort = P;
		Sea.Dive(Sid); SetBoatCollision(false);
		BuildSite(UTF8_TO_TCHAR(Sid.c_str()));
		const velorne::OceanSite* S = velorne::FindOceanSite(Sid);
		H->SetActorLocation(FVector(Sea.SiteEntryX(Sid) * 100.0, Sea.SiteEntryZ(Sid) * 100.0, SiteSurfaceZ - 200.f), false, nullptr, ETeleportType::TeleportPhysics);
		Move->SetMovementMode(MOVE_Flying);
		H->AddMessage(FString::Printf(TEXT("Tu plonges : %s. Espace pour monter, X pour descendre ; remonte près de la surface et Parle pour sortir."), S ? UTF8_TO_TCHAR(S->Name.c_str()) : TEXT("")), 5.f);
		return true;
	}
	// ponton : embarquer / débarquer
	for (const FDock& D : Docks)
	{
		if (!Sea.OnBoat && FVector::Dist2D(P, D.Land) < 400.f)
		{
			Sea.SpawnBoat(D.Water.X / 100.0, D.Water.Y / 100.0); Sea.OnBoat = true; PlaceBoat(); SetBoatCollision(true);
			Move->SetMovementMode(MOVE_Flying); Move->Velocity = FVector::ZeroVector;
			H->AddMessage(TEXT("Tu embarques. Avancer : poussée ; gauche/droite : gouvernail. Parler près d'un ponton ou d'un site : débarquer ou plonger."), 5.f);
			return true;
		}
		if (Sea.OnBoat && FVector::Dist2D(P, D.Water) < 600.f)
		{
			Sea.OnBoat = false; SetBoatCollision(false); Move->SetMovementMode(MOVE_Walking);
			H->SetActorLocation(D.Land + FVector(0, 0, 100), false, nullptr, ETeleportType::TeleportPhysics);
			LastPort = D.Land + FVector(0, 0, 100);
			H->AddMessage(TEXT("Tu débarques."), 2.f);
			return true;
		}
	}
	return false;
}

void AVelorneMonde::UpdateOcean(float Dt)
{
	Sea.T += Dt;
	AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!H) return;
	UCharacterMovementComponent* Move = H->GetCharacterMovement();
	if (Sea.OnBoat && Sea.HasBoat)
	{
		const FVector2D In = H->BoatInput; H->BoatInput = FVector2D::ZeroVector;
		const velorne::Ocean::Out O = Sea.BoatStep(Dt, In.Y, In.X, [this](double X, double Z) {
			AVelorneRegionActor* RA = RegionActorAt(FVector(X * 100.0, Z * 100.0, 0.0));
			const velorne::RegionData* D = RA ? RA->GetData() : nullptr;
			return !D || !D->IsWater(X, Z); });
		for (const std::string& M : O.Messages) H->AddMessage(UTF8_TO_TCHAR(M.c_str()), 2.5f);
		std::vector<std::string> SeaEv; Sea.MarineEvent(Dt, Hour < 6.f || Hour >= 20.f, SeaSeed, SeaEv);
		for (const std::string& M : SeaEv) H->AddMessage(UTF8_TO_TCHAR(M.c_str()), 4.f);
		PlaceBoat();
		if (Move->MovementMode != MOVE_Flying) Move->SetMovementMode(MOVE_Flying);
		Move->Velocity = FVector::ZeroVector;
		H->SetActorLocation(FVector(Sea.BoatX * 100.0, Sea.BoatZ * 100.0, Sea.BoatY() * 100.0 + 120.0), false, nullptr, ETeleportType::TeleportPhysics);
		if (Sea.Surf.Storm && FMath::FRand() < Dt / 90.f) { Sea.Surf.Storm = false; H->AddMessage(TEXT("La tempête se calme."), 3.f); }
		return;
	}
	if (Sea.Site.empty()) return;
	const FVector P = H->GetActorLocation();
	if (P.Z > -3000.f) { Sea.Surface(); ClearSite(); Move->SetMovementMode(MOVE_Walking); return; }   // mort ou voyage
	// nage : vol lent, Espace / X pour monter et descendre, légère flottabilité négative
	if (Move->MovementMode != MOVE_Flying) Move->SetMovementMode(MOVE_Flying);
	const float Vz = H->IsAscendHeld() ? 250.f : H->IsDescendHeld() ? -250.f : -30.f;
	Move->Velocity.Z = Vz;
	if (P.Z > SiteSurfaceZ - 120.f && Vz > 0.f) Move->Velocity.Z = 0.f;
	bool bPocket = false; for (const FVector& Pk : SitePockets) if (FVector::Dist(P, Pk) < 250.f) bPocket = true;
	const UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	const bool bScaph = N && N->Inventory.FindRef(TEXT("scaphandre")) > 0;
	const double DepthNow = (SiteSurfaceZ - P.Z) / 100.0;
	const velorne::Ocean::Out O = Sea.UnderwaterStep(Dt, DepthNow, H->GetVelocity().Size() > 200.f, bPocket, bScaph);
	if (O.Damage > 0.0) H->GetHeroStateMutable().Health.Damage(O.Damage);
	for (const std::string& M : O.Messages) H->AddMessage(UTF8_TO_TCHAR(M.c_str()), 3.f);
	if (O.ForcedSurface)
	{
		ClearSite(); Move->SetMovementMode(MOVE_Walking);
		H->SetActorLocation(LastPort.IsZero() ? SurfaceReturn : LastPort, false, nullptr, ETeleportType::TeleportPhysics);
	}
}

// ---------------------------------------------------------------- marais (suite) et quêtes de région

void AVelorneMonde::SetBoatCollision(bool bOnWater)
{
	// sur l'eau, les cases d'eau (murs invisibles des cases bloquées) ne bloquent plus le héros, comme sous Godot
	if (ACharacter* H = Cast<ACharacter>(UGameplayStatics::GetPlayerPawn(this, 0)))
		H->GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_WorldStatic, bOnWater ? ECR_Ignore : ECR_Block);
}

void AVelorneMonde::BuildSwampExtras(AVelorneRegionActor* A)
{
	const velorne::RegionData* D = A ? A->GetData() : nullptr;
	if (!D || !Swamp.Ready()) return;
	auto Keep = [A](AStaticMeshActor* X) { if (X) A->Adopt(X); return X; };
	for (const velorne::SwampModel::Dock& Dk : Swamp.Docks)
		Keep(SeaBox(GetWorld(), this, FVector(Dk.LandX * 100.0, Dk.LandZ * 100.0, D->Height(Dk.LandX, Dk.LandZ) * 100.0 + 10.0), FVector(1.8, 1.8, 0.2), FLinearColor(0.45f, 0.32f, 0.2f), false));
	if (!Swamp.Docks.empty())
	{
		BarqueX = Swamp.Docks[0].WaterX; BarqueZ = Swamp.Docks[0].WaterZ;
		BarqueActor = Keep(SeaBox(GetWorld(), this, FVector(BarqueX * 100.0, BarqueZ * 100.0, -30.0), FVector(2.6, 1.2, 0.35), FLinearColor(0.45f, 0.3f, 0.18f), false));
	}
	if (Swamp.HasPlank)
	{
		PlankActor = Keep(SeaBox(GetWorld(), this, FVector(Swamp.PlankX * 100.0, Swamp.PlankZ * 100.0, D->Height(Swamp.PlankX, Swamp.PlankZ) * 100.0 + 5.0), FVector(1.0, 0.5, 0.08),
			Swamp.PlankRepaired ? FLinearColor(0.6f, 0.45f, 0.28f) : FLinearColor(0.3f, 0.24f, 0.16f), false));
		if (PlankActor.IsValid() && Swamp.PlankBroken) PlankActor->SetActorHiddenInGame(true);
	}
	if (Swamp.HasIsland)
	{
		IslandActor = Keep(SeaBox(GetWorld(), this, FVector(Swamp.IslandX * 100.0, Swamp.IslandZ * 100.0, -150.0), FVector(4.4, 4.4, 0.6), FLinearColor(0.32f, 0.3f, 0.2f), true));
		if (AStaticMeshActor* I = Cast<AStaticMeshActor>(IslandActor.Get())) I->GetStaticMeshComponent()->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder")));
	}
	WispActors.Reset();
	for (const auto& Pt : velorne::SwampModel::Peat())
		if (AStaticMeshActor* W = Keep(SeaBox(GetWorld(), this, FVector(Pt.first * 100.0, Pt.second * 100.0, D->Height(Pt.first, Pt.second) * 100.0 + 120.0), FVector(0.36, 0.36, 0.36), FLinearColor(0.5f, 1.f, 0.6f), false)))
		{ W->GetStaticMeshComponent()->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere"))); W->SetActorHiddenInGame(!Swamp.IsNight(Hour)); WispActors.Add(W); }
	if (RQuests.Active("m_remedes")) SpawnRoots();
}

void AVelorneMonde::SpawnRoots()
{
	if (!Swamp.Ready() || !SwampRegion.IsValid() || RootPts.Num() > 0) return;
	for (const auto& R : Swamp.RootSpots(4))
	{
		if (AVelorneRegionActor::InSafeZone(R.first, R.second)) continue;
		RootPts.Add(FVector2D(R.first, R.second));
		AStaticMeshActor* A = SeaBox(GetWorld(), this, FVector(R.first * 100.0, R.second * 100.0, -15.0), FVector(0.4, 0.4, 0.4), FLinearColor(0.5f, 0.35f, 0.2f), false);
		if (A) { A->GetStaticMeshComponent()->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere"))); SwampRegion->Adopt(A); }
		RootActors.Add(A);
	}
}

void AVelorneMonde::TalkRegionNpc(const FString& Npc, bool bShop)
{
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!N || !H) return;
	const velorne::RegionQuests::Talk T = RQuests.TalkTo(TCHAR_TO_UTF8(*Npc));
	TArray<TPair<FString, TFunction<void()>>> Opts;
	if (!T.Offer.empty())
	{
		const std::string Id = T.Offer;
		FString Title; for (const velorne::RqDef& Q : velorne::RegionQuestList()) if (Q.Id == Id) Title = UTF8_TO_TCHAR(Q.Title.c_str());
		Opts.Add(TPair<FString, TFunction<void()>>(FString::Printf(TEXT("Accepter « %s »"), *Title), [this, H, Id, Title]() {
			RQuests.Accept(Id); H->AddMessage(TEXT("Quête : ") + Title, 3.f);
			if (Id == "m_remedes") SpawnRoots(); }));
		Opts.Add(TPair<FString, TFunction<void()>>(TEXT("Plus tard"), nullptr));
	}
	else if (!T.Done.empty())
	{
		H->Reward(T.Xp, T.Gold);
		H->AddMessage(FString::Printf(TEXT("Quête terminée (+%d or, +%d XP)"), T.Gold, T.Xp), 3.f);
	}
	if (bShop) Opts.Insert(TPair<FString, TFunction<void()>>(TEXT("Voir la marchandise"), [this]() { OpenSwampShop(); }), 0);
	if (Opts.Num() == 0 || T.Offer.empty()) Opts.Add(TPair<FString, TFunction<void()>>(TEXT("Au revoir"), nullptr));
	const FString Text = T.Any ? FString(UTF8_TO_TCHAR(T.Text.c_str())) : bShop ? FString(TEXT("Bottes, sels contre les sangsues, perches, lanternes, planches… Tout ce qu'il faut pour le marais.")) : FString(TEXT("Méfie-toi des marées, voyageur. Le marais rend rarement ce qu'il prend."));
	N->ShowDialog(Npc, Text, Opts);
}

// ---------------------------------------------------------------- Brumeval : quête d'introduction (P2-04 / P2-05)
// Textes repris mot pour mot de jeu3d (js/story.js, js/menus.js) via Godot (P2Dialogues) ; balises HTML retirées.

void AVelorneMonde::TalkIntro(AVelorneNpc* Npc)
{
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	if (!N || !Npc) return;
	HearHint(Npc->NpcName);
	N->Notify(TEXT("talk"), Npc->NpcKey);
	const FString Key = Npc->NpcKey, Name = Npc->NpcName;
	// la saga parle d'abord (étape ou scène de ce PNJ) ; tant que l'introduction n'est pas finie, la réplique habituelle passe avant ses offres
	N->Talk(Npc->Keys(), Name, TEXT("Brumeval"), [this, Key, Name]() { return IntroDialog(Key, Name); }, !Intro.HasStyle());
}

void AVelorneMonde::TalkService(AVelorneNpc* Npc)
{
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!N || !H || !Npc) return;
	using FOpt = TPair<FString, TFunction<void()>>;
	const FString Key = Npc->NpcKey, Name = Npc->NpcName;
	TWeakObjectPtr<AVelorneNpc> W = Npc;
	TArray<FOpt> Opts;
	FString Text;
	if (Key == TEXT("borin"))
	{
		Text = TEXT("Bienvenue à la forge. Je répare, j'améliore et je fabrique : armes, armures, lingots. Apporte-moi du fer et de l'or.");   // réplique provisoire
		Opts.Add(FOpt(TEXT("Forge : améliorer et fabriquer"), [H]() { H->PendingStation = 0; H->PendingScreen = 1; }));
	}
	else if (Key == TEXT("maelys"))
	{
		Text = TEXT("Bienvenue à mon échoppe ! Potions, matériaux, un peu d'équipement. Et je couds des tenues d'ombre et des bijoux sur commande.");   // réplique provisoire
		Opts.Add(FOpt(TEXT("Acheter et vendre"), [H]() { H->PendingScreen = 2; }));
		Opts.Add(FOpt(TEXT("Artisanat : accessoires et tenues"), [H]() { H->PendingStation = 1; H->PendingScreen = 1; }));
	}
	else
	{
		Text = TEXT("Les herbes de la forêt soignent bien des maux, si on sait les préparer. Je peux t'apprendre des potions et des élixirs.");   // réplique provisoire
		Opts.Add(FOpt(TEXT("Alchimie : potions et élixirs"), [H]() { H->PendingStation = 2; H->PendingScreen = 1; }));
	}
	Opts.Add(FOpt(TEXT("Discuter"), [this, W]() { if (W.IsValid()) TalkIntro(W.Get()); }));
	Opts.Add(FOpt(TEXT("Au revoir"), nullptr));
	N->ShowDialog(Name, Text, Opts);
}

bool AVelorneMonde::IntroDialog(const FString& Key, const FString& Name)
{
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (!N || !H) return false;
	using FOpt = TPair<FString, TFunction<void()>>;
	const FString MagicName = H->Magic.IsEmpty() ? FString() : (C ? C->FamilyName(H->Magic) : H->Magic);
	if (Key == TEXT("theobald"))
	{
		if (H->Magic.IsEmpty())
			N->ShowDialog(Name, TEXT("Bienvenue à Brumeval, voyageur. Tu arrives en des temps troublés : les orcs de Grakhul rôdent dans la forêt.\n\nMais avant de te battre, il faut savoir qui tu es. Chaque âme porte une magie innée endormie. Seul le Maître Mage Orvael peut la révéler. Son Cercle des Arcanes se trouve à l'est du village."),
				{FOpt(TEXT("J'y vais"), [this, H]() { if (!Intro.Accepted) { Intro.Accept(); H->AddMessage(FString::Printf(TEXT("Nouvelle quête : %s"), UTF8_TO_TCHAR(velorne::IntroQuest::Title())), 3.f); H->AddMessage(TEXT("Objectif : ") + FString(UTF8_TO_TCHAR(Intro.Objective().c_str())), 4.f); } })});
		else if (!Intro.HasStyle())
			N->ShowDialog(Name, FString::Printf(TEXT("Ta magie s'est éveillée : %s. Les anciens en parleront longtemps.\n\nMais la magie seule ne suffit pas. Kaelen, notre maîtresse d'armes, t'attend au terrain d'entraînement à l'ouest."), *MagicName), {FOpt(TEXT("Compris"), nullptr)});
		else if (!Intro.MainAccepted)
			N->ShowDialog(Name, TEXT("Voyageur ! Le chef de guerre orc Grakhul s'est installé dans la clairière au nord de la forêt. Ses gobelins pillent nos réserves. Peux-tu nous débarrasser de lui ?\n\nAu village : la forge de Borin, l'atelier de Maëlys, l'alchimiste Eldrin, Thalor le maître runique et Séraphine pour les reliques. Le Sanctuaire des lames et l'Autel de l'Exception sont au nord de la place."),
				{FOpt(TEXT("J'accepte"), [this, H]() { Intro.MainAccepted = true; H->AddMessage(TEXT("Nouvelle quête : Le chef de guerre"), 3.f); }), FOpt(TEXT("Plus tard"), nullptr)});
		else
			N->ShowDialog(Name, TEXT("Grakhul se terre au bout du chemin du nord. Améliore tes armes chez Borin avant de l'affronter, et utilise la parade parfaite contre ses coups lourds !"), {FOpt(TEXT("Compris"), nullptr)});
		return true;
	}
	if (Key == TEXT("orvael"))
	{
		if (!H->Magic.IsEmpty())
		{
			N->ShowDialog(Name, FString::Printf(TEXT("Ta magie innée : %s (%s).\n\n%s Ta magie grandira avec toi : c'est ta seule voie magique."),
				*MagicName, UTF8_TO_TCHAR(velorne::SpinRules::TierName(H->MagicTier)), C ? *C->FamilyDescription(H->Magic) : TEXT("")),
				{FOpt(TEXT("Restaure mes forces"), [H, C]() { H->GetHeroStateMutable().Health.Value = H->GetHeroState().Health.Max; if (C) C->SetMana(C->GetMaxMana()); }), FOpt(TEXT("Au revoir"), nullptr)});
			return true;
		}
		OrvaelPage(Name, 0);
		return true;
	}
	if (Key == TEXT("kaelen"))
	{
		static const TCHAR* Hello = TEXT("L'épée est le premier langage du combattant : garde, frappe, déplacement. Tout le reste en découle.");
		if (Intro.HasStyle())
			N->ShowDialog(Name, FString::Printf(TEXT("%s\n\nTu maîtrises le style Épée (maîtrise 1/10). Continue de t'entraîner : chaque coup porté avec ce style le renforce. C'est ton style actuel."), Hello), {FOpt(TEXT("Au revoir"), nullptr)});
		else if (Intro.TrialActive && Intro.TrialLeft > 0)
			N->ShowDialog(Name, FString::Printf(TEXT("Les mannequins t'attendent : encore %d à détruire avec le style Épée.\n\nAttaque : appuie pour enchaîner les coups, maintiens pour une attaque chargée. Esquive pour te repositionner."), Intro.TrialLeft),
				{FOpt(TEXT("J'y retourne"), nullptr), FOpt(TEXT("Abandonner l'initiation"), [this]() { ClearTrial(); Intro.AbandonTrial(); })});
		else if (Intro.TrialActive)
		{
			ClearTrial(); Intro.FinishTrial();
			H->Reward(velorne::IntroQuest::RewardXp, velorne::IntroQuest::RewardGold);
			H->AddMessage(FString::Printf(TEXT("Quête terminée : %s — récompense de test +%d XP, +%d or"), UTF8_TO_TCHAR(velorne::IntroQuest::Title()), velorne::IntroQuest::RewardXp, velorne::IntroQuest::RewardGold), 5.f);
			N->ShowDialog(Name, TEXT("Bien. Tu as compris l'essentiel.\n\nTu as appris le style Épée. L'arme d'entraînement est à toi.\n\nTu peux désormais quitter le village. Retourne voir l'Ancien Théobald : il a besoin de toi. D'autres maîtres enseignent leurs styles à travers Vélorne."), {FOpt(TEXT("Merci, maître"), nullptr)});
		}
		else if (H->Magic.IsEmpty())
			N->ShowDialog(Name, TEXT("Tu n'as pas encore traversé le rituel du Maître Mage. Reviens quand ton affinité sera éveillée : je t'entraînerai en conséquence."), {FOpt(TEXT("D'accord"), nullptr)});
		else
			N->ShowDialog(Name, FString::Printf(TEXT("%s\n\nJe peux t'enseigner le style Épée.\nTechnique : Taille tournoyante.\n\nPour l'initiation, je te prête une arme d'entraînement : détruis trois mannequins avec ce style."), Hello),
				{FOpt(TEXT("Commencer l'initiation"), [this]() { StartTrial(); }), FOpt(TEXT("Plus tard"), nullptr)});
		return true;
	}
	if (Key == TEXT("aldric"))
	{
		if (!Intro.HasStyle())
			N->ShowDialog(Name, FString(TEXT("Halte ! Personne ne quitte Brumeval sans formation : la forêt grouille de monstres. ")) + (H->Magic.IsEmpty() ? TEXT("Commence par rencontrer le Maître Mage Orvael, à l'est.") : TEXT("Va voir Kaelen au terrain d'entraînement, à l'ouest.")), {FOpt(TEXT("Compris"), nullptr)});
		else
			N->ShowDialog(Name, TEXT("Halte ! Au nord, la forêt est infestée. Les gobelins campent à l'est, et le vieux cimetière à l'ouest grouille de squelettes. On dit qu'un roi y est enterré…"), {FOpt(TEXT("Merci"), nullptr)});
		return true;
	}
	if (Key == TEXT("isolde"))
	{
		const FString T = H->Magic.IsEmpty() ? FString(TEXT("Je sens une magie endormie en toi… Seul le Maître Mage Orvael peut l'éveiller, au Cercle des Arcanes à l'est. Veux-tu que je restaure tes forces ?"))
			: FString::Printf(TEXT("La magie coule en toi : ta magie innée est %s. Associée au bon style d'arme, elle crée une synergie. Veux-tu que je restaure tes forces ?"), *MagicName);
		N->ShowDialog(Name, T, {FOpt(TEXT("Oui, restaure-moi"), [H, C]() { H->GetHeroStateMutable().Health.Value = H->GetHeroState().Health.Max; if (C) C->SetMana(C->GetMaxMana()); }), FOpt(TEXT("Non merci"), nullptr)});
		return true;
	}
	return false;
}

void AVelorneMonde::OrvaelPage(const FString& Name, int32 Page)
{
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	if (!N) return;
	static const TCHAR* Pages[3] = {
		TEXT("Approche, voyageur. Je suis Orvael, Maître Mage de Brumeval.\n\nChaque être naît avec une affinité magique. Elle dort au fond de l'âme tant qu'aucun rituel ne l'éveille. Beaucoup vivent toute leur vie sans jamais la connaître."),
		TEXT("Le rituel s'appelle le Magic Spin. Je trace le cercle des sceaux, j'appelle les courants du monde… et ton âme répond. Personne ne choisit : ni toi, ni moi. Certaines affinités sont répandues, d'autres n'apparaissent qu'une fois par génération."),
		TEXT("Sache une chose : la magie qui s'éveillera sera ta seule magie. Nul ne porte deux affinités à la fois. Seules les Pierres de Nyx, reliques d'une rareté extrême, pourraient un jour en éveiller une autre à sa place.\n\nEs-tu prêt à découvrir ce que tu es ?") };
	using FOpt = TPair<FString, TFunction<void()>>;
	if (Page < 2) N->ShowDialog(Name, Pages[Page], {FOpt(TEXT("Continuer"), [this, Name, Page]() { OrvaelPage(Name, Page + 1); }), FOpt(TEXT("Plus tard"), nullptr)});
	else N->ShowDialog(Name, Pages[2], {FOpt(TEXT("Commencer le rituel"), [this, Name]() { StartRitual(Name); }), FOpt(TEXT("Pas encore"), nullptr)});
}

void AVelorneMonde::StartRitual(const FString& Name)
{
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (!N || !H || !C || !H->Magic.IsEmpty()) return;
	bool bForced = false;
	const int32 Tier = H->RitualSpin(bForced);
	TArray<FString> Pool = C->FamiliesOfTier(Tier);
	const FString Fam = Pool.Num() > 0 ? Pool[FMath::RandRange(0, Pool.Num() - 1)] : FString(TEXT("feu"));
	H->SetMagic(Fam, Tier);
	Intro.RitualDone();
	const FString Mn = C->FamilyName(Fam);
	H->AddMessage(FString::Printf(TEXT("Magic Spin : %s (%s)%s"), *Mn, UTF8_TO_TCHAR(velorne::SpinRules::TierName(Tier)), bForced ? TEXT(" — garantie Épique") : TEXT("")), 6.f);
	H->AddMessage(FString::Printf(TEXT("Compétences de %s équipées (touches 1 à 0)."), *Mn), 5.f);
	H->AddMessage(TEXT("Objectif : ") + FString(UTF8_TO_TCHAR(Intro.Objective().c_str())), 5.f);
	N->ShowDialog(Name, FString::Printf(TEXT("Ta magie innée : %s (%s).\n\n%s Ta magie grandira avec toi : c'est ta seule voie magique."),
		*Mn, UTF8_TO_TCHAR(velorne::SpinRules::TierName(Tier)), *C->FamilyDescription(Fam)), {TPair<FString, TFunction<void()>>(TEXT("Continuer"), nullptr)});
}

void AVelorneMonde::ClearTrial()
{
	for (TWeakObjectPtr<AVelorneDummy>& D : TrialDummies) if (D.IsValid()) D->Destroy();
	TrialDummies.Reset(); TrialSeenDead.Reset();
}

void AVelorneMonde::StartTrial()
{
	AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!H || Intro.TrialActive || Intro.HasStyle()) return;
	Intro.StartTrial();
	if (UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>()) C->EquipStyle(TEXT("epee"));
	FVector Base = H->GetActorLocation();
	for (TActorIterator<AVelorneNpc> It(GetWorld()); It; ++It) if (It->NpcKey == TEXT("kaelen")) Base = It->GetActorLocation();
	ClearTrial();
	for (int32 k = 0; k < 3; ++k)
	{
		FVector At = Base + FVector(-300.f, (k - 1) * 250.f, 0.f);
		float Z = At.Z; if (GroundZ(At, Z)) At.Z = Z + 100.f;
		AVelorneDummy* D = GetWorld()->SpawnActorDeferred<AVelorneDummy>(AVelorneDummy::StaticClass(), FTransform(At));
		if (!D) continue;
		D->EnemyId = TEXT("dummy"); D->SetDisplayName(TEXT("Mannequin d'entraînement")); D->RespawnSeconds = 3.f;
		D->FinishSpawning(FTransform(At));
		TrialDummies.Add(D);
	}
	H->AddMessage(TEXT("Initiation : détruis trois mannequins avec le style Épée."), 4.f);
}

void AVelorneMonde::UpdateIntro(float)
{
	AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!H) return;
	// arrivée au Cercle des Arcanes (près d'Orvael)
	if (Intro.Accepted && Intro.Step == 1)
		for (TActorIterator<AVelorneNpc> It(GetWorld()); It; ++It)
			if (It->NpcKey == TEXT("orvael") && FVector::Dist2D(It->GetActorLocation(), H->GetActorLocation()) < 700.f)
			{ Intro.NearCircle(); H->AddMessage(TEXT("Objectif : ") + FString(UTF8_TO_TCHAR(Intro.Objective().c_str())), 4.f); break; }
	if (!Intro.TrialActive) return;
	UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	for (int32 i = 0; i < TrialDummies.Num(); ++i)
	{
		AVelorneDummy* D = TrialDummies[i].Get();
		if (!D) continue;
		if (D->DeadTime < 0.f) { TrialSeenDead.Remove(i); continue; }
		if (TrialSeenDead.Contains(i)) continue;
		TrialSeenDead.Add(i);
		const bool bSword = C && C->CurrentStyleId() == TEXT("epee");
		if (!bSword) { H->AddMessage(TEXT("Ce mannequin ne compte pas : utilise le style Épée."), 3.f); continue; }
		if (Intro.DummyDestroyed(true))
		{
			D->RespawnSeconds = -1.f;
			H->AddMessage(Intro.TrialLeft == 0 ? TEXT("Objectif : Retourner voir Kaelen") : *FString::Printf(TEXT("Mannequins : %d/3"), 3 - Intro.TrialLeft), 3.f);
		}
	}
}

// ---------------------------------------------------------------- vie de Brumeval (B-04) : objets, secrets, évolution

void AVelorneMonde::UpdateAnimals(float DeltaSeconds)
{
	APawn* Hero = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!Hero || !Life.Data.IsObject() || !GetWorld()) return;
	const double Ox = Life.Data.Get("OX").ToFloat(), Oz = Life.Data.Get("OZ").ToFloat();
	const FVector P = Hero->GetActorLocation();
	const double Lx = P.X / 100.0 - Ox, Lz = P.Y / 100.0 - Oz, Far = std::hypot(Lx, Lz);
	if (Far > 160.0)
	{
		for (AVelorneCritter* C : CritterActors) if (IsValid(C)) C->Destroy();
		CritterActors.Reset();
		return;
	}
	if (CritterActors.Num() == 0)
	{
		if (Far > 100.0) return;
		if (!bAnimalsReady) { Animals.Setup(Life.Data); bAnimalsReady = true; }
		const velorne::Json& An = Life.Data.Get("animaux");
		for (const velorne::Critter& Cr : Animals.C)
		{
			const velorne::Json& A = An.Get(Cr.Kind);
			const float W = static_cast<float>(A.Get("w").ToFloat() * A.Get("s").ToFloat() * 100.0 * Cr.Scale), Hh = static_cast<float>(A.Get("h").ToFloat() * A.Get("s").ToFloat() * 100.0 * Cr.Scale);
			FLinearColor Col(0.6f, 0.5f, 0.4f);   // teintes provisoires en attendant les vrais modèles
			if (Cr.Kind == "poule") Col = Cr.Tinted ? FLinearColor(0.7f, 0.42f, 0.2f) : FLinearColor(0.95f, 0.93f, 0.88f);
			else if (Cr.Kind == "mouton") Col = Cr.Tinted ? FLinearColor(0.35f, 0.32f, 0.3f) : FLinearColor(0.92f, 0.92f, 0.9f);
			else if (Cr.Kind == "cheval") Col = FLinearColor(0.42f, 0.27f, 0.14f);
			else if (Cr.Kind == "canard") Col = Cr.Tinted ? FLinearColor(0.85f, 0.82f, 0.75f) : FLinearColor(0.35f, 0.3f, 0.2f);
			else if (Cr.Kind == "oiseau") Col = FLinearColor(0.3f, 0.28f, 0.27f);
			else if (Cr.Kind == "chat") Col = FLinearColor(0.97f, 0.97f, 0.97f);
			else if (Cr.Kind == "chien") Col = FLinearColor(0.62f, 0.45f, 0.25f);
			else if (Cr.Kind == "renard") Col = FLinearColor(0.95f, 0.95f, 1.f);
			AVelorneCritter* C = GetWorld()->SpawnActor<AVelorneCritter>(AVelorneCritter::StaticClass(), FTransform(FRotator::ZeroRotator, FVector((Ox + Cr.Lx) * 100.0, (Oz + Cr.Lz) * 100.0, P.Z)));
			if (C) { C->Setup(FVector(W, W * 0.6f, Hh), Col); C->GroundZCm = P.Z - 90.f; }
			CritterActors.Add(C);
		}
		CritterZTimer = 0.f;
	}
	velorne::BruView V;
	V.Px = Lx; V.Pz = Lz; V.Hour = Hour; V.HeroFace = FMath::Atan2(Hero->GetActorForwardVector().X, Hero->GetActorForwardVector().Y);
	V.FoxFound = Life.Found.count("renard") > 0;
	V.Walkable = [this](double X, double Z) { return !Life.InBuilding(X, Z); };
	for (TActorIterator<AVelorneNpc> It(GetWorld()); It; ++It)
		if (It->Keys().Contains(TEXT("hugues")))
		{
			V.HasGuard = true; V.GuardShown = It->bShown;
			V.Gx = It->GetActorLocation().X / 100.0 - Ox; V.Gz = It->GetActorLocation().Y / 100.0 - Oz; V.Gf = FMath::Atan2(It->GetActorForwardVector().X, It->GetActorForwardVector().Y);
			break;
		}
	Animals.Update(DeltaSeconds, V);
	if (Animals.FoxVanished) { Animals.FoxVanished = false; Life.Flags.insert("renard"); Toast(TEXT("Le renard blanc a disparu près d’une souche creuse…")); }
	CritterZTimer -= DeltaSeconds;
	const bool bRefreshZ = CritterZTimer <= 0.f;
	if (bRefreshZ) CritterZTimer = 0.3f;
	float VillageZ = P.Z - 90.f;
	if (bRefreshZ) { float Zc = 0.f; if (GroundZ(FVector(Ox * 100.0, Oz * 100.0, P.Z), Zc)) VillageZ = Zc; }
	for (int32 I = 0; I < CritterActors.Num() && I < static_cast<int32>(Animals.C.size()); ++I)
	{
		AVelorneCritter* C = CritterActors[I]; const velorne::Critter& Cr = Animals.C[static_cast<size_t>(I)];
		if (!IsValid(C)) continue;
		const FVector At((Ox + Cr.Lx) * 100.0, (Oz + Cr.Lz) * 100.0, 0.f);
		if (bRefreshZ) { float Zc = 0.f; if (GroundZ(FVector(At.X, At.Y, P.Z), Zc)) C->GroundZCm = Zc; }
		const float Half = C->Body->Bounds.BoxExtent.Z;
		const float Z = Cr.Swim ? VillageZ - 68.f + Half : C->GroundZCm + Half + static_cast<float>(Cr.Fly) * 100.f;
		C->SetActorLocation(FVector(At.X, At.Y, Z));
		if (FMath::Abs(Cr.Vx) + FMath::Abs(Cr.Vz) > 0.05) C->SetActorRotation(FRotator(0.f, FMath::RadiansToDegrees(FMath::Atan2(Cr.Vz, Cr.Vx)), 0.f));
		C->SetActorHiddenInGame(!Cr.Visible);
	}
}

bool AVelorneMonde::LifeAction()
{
	AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!H || !Life.Data.IsObject()) return false;
	const FVector P = H->GetActorLocation();
	const double Lx = P.X / 100.0 - Life.Data.Get("OX").ToFloat(), Lz = P.Y / 100.0 - Life.Data.Get("OZ").ToFloat();
	if (Lx * Lx + Lz * Lz > 90.0 * 90.0) return false;
	if (bAnimalsReady && Animals.PetCat(Lx, Lz)) { SayLines(Life.Act("chat", Hour), 0); return true; }   // caresser Mousse (1,3 m)
	const std::string Id = Life.Nearest(Lx, Lz);
	if (Id.empty())
	{
		const std::vector<std::string> Closed = Life.ClosedDoor(Lx, Lz, Hour);   // porte factice ou verrouillée la nuit
		if (Closed.empty()) return false;
		velorne::BruLife::Say S; S.Lines = Closed; SayLines(S, 0);
		return true;
	}
	SayLines(Life.Act(Id, Hour), 0);
	return true;
}

void AVelorneMonde::SayLines(const velorne::BruLife::Say& S, int32 I)
{
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!N || !H || S.Lines.empty()) return;
	using FOpt = TPair<FString, TFunction<void()>>;
	const FString Line = UTF8_TO_TCHAR(S.Lines[static_cast<size_t>(FMath::Clamp(I, 0, static_cast<int32>(S.Lines.size()) - 1))].c_str());
	const bool bLast = I >= static_cast<int32>(S.Lines.size()) - 1;
	if (!bLast) { N->ShowDialog(TEXT("Brumeval"), Line, {FOpt(TEXT("Suite"), [this, S, I]() { SayLines(S, I + 1); })}); return; }
	// fin des répliques : énigme des livres, secret, suite de l'histoire, évolution du village
	auto Finish = [this, S, H]() {
		const std::string M = Life.Discover(S.Discover, Day + Hour / 24.0);
		if (!M.empty()) H->AddMessage(UTF8_TO_TCHAR(M.c_str()), 5.f);
		for (const std::string& E : Life.CheckEvolution(Day + Hour / 24.0)) H->AddMessage(UTF8_TO_TCHAR(E.c_str()), 4.f);
		if (!S.Then.empty()) { velorne::BruLife::Say T; for (const velorne::Json& L : Life.Data.Get("text").Get(S.Then).Items()) T.Lines.push_back(L.Str()); SayLines(T, 0); }
	};
	if (S.Book && S.Choices.empty()) { N->ShowDialog(TEXT("Brumeval"), Line, {FOpt(TEXT("Suite"), [this, S]() { SayLines(Life.Book(S.BookStep, -1), 0); })}); return; }
	if (S.Book)
	{
		TArray<FOpt> Opts;
		for (int32 k = 0; k < static_cast<int32>(S.Choices.size()); ++k)
			Opts.Add(FOpt(UTF8_TO_TCHAR(S.Choices[static_cast<size_t>(k)].c_str()), [this, S, k]() { SayLines(Life.Book(S.BookStep, k), 0); }));
		N->ShowDialog(TEXT("Brumeval"), Line, Opts);
		return;
	}
	N->ShowDialog(TEXT("Brumeval"), Line, {FOpt(TEXT("Fermer"), Finish)});
}

// ---------------------------------------------------------------- mirages (mécaniques de zone)

void AVelorneMonde::UpdateMirages(float)
{
	if (!bMirageLoaded)
	{
		if (bMirageTried) return;
		bMirageTried = true;
		bMirageLoaded = MirageDef.LoadFile(TCHAR_TO_UTF8(*FPaths::Combine(VelorneFiles::DataDir(), TEXT("fiches"), TEXT("mecaniques.json"))));
		if (!bMirageLoaded) return;
		MirageActors.SetNum(MirageDef.Mirages.size());
	}
	APawn* Hero = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!Hero) return;
	const FVector P = Hero->GetActorLocation();
	const bool bHeure = MirageDef.MirageActif(velorne::Mecaniques::HeureJeu(GetWorld()->GetTimeSeconds()));
	for (int32 i = 0; i < MirageActors.Num(); ++i)
	{
		const velorne::MirageSite& S = MirageDef.Mirages[static_cast<size_t>(i)];
		const double Dx = P.X / 100.0 - S.X, Dy = P.Y / 100.0 - S.Y;
		const double Dist = std::sqrt(Dx * Dx + Dy * Dy);
		AStaticMeshActor*& A = MirageActors[i];
		if (!A)
		{
			if (!bHeure || Dist > 70.0) continue;   // créé seulement quand le héros approche, aux heures de mirage
			float Z = 0.f;
			if (!GroundZ(FVector(S.X * 100.0, S.Y * 100.0, P.Z), Z)) continue;
			A = SeaBox(GetWorld(), this, FVector(S.X * 100.0, S.Y * 100.0, Z + static_cast<float>(S.Lz) * 50.f), FVector(S.Lx, S.Ly, S.Lz), FLinearColor(S.R, S.G, S.B), false);
			if (!A) continue;
		}
		// vrai tant que le héros est loin ; il disparaît quand on s'approche à portée de révélation (le décor n'a jamais été réel)
		const bool bVisible = bHeure && !MirageDef.MirageReel(Dist);
		A->SetActorHiddenInGame(!bVisible);
	}
}
