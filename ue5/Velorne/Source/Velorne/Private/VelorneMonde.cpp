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
#include "VelorneEnemy.h"
#include "VelorneNpc.h"
#include "VelorneCharacter.h"
#include "VelorneChest.h"
#include "VelorneAlphaPack.h"
#include "Engine/StaticMeshActor.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInterface.h"
#include "Engine/StaticMesh.h"
#include "HAL/IConsoleManager.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "VelorneBossActor.h"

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
	LastRegionLoad = GetWorld()->GetTimeSeconds();
	PlaceHiddenWeapons(Id, A);
	PlacePacks(Id, A);
	if (Id == TEXT("marais"))
		for (TActorIterator<AVelorneNpc> It(GetWorld()); It; ++It)
			if (It->NpcName.StartsWith(TEXT("Gobo")) && !It->OnTalk) It->OnTalk = [this]() { OpenSwampShop(); };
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
	};
	for (const auto& S : Settings)
		if (IConsoleVariable* V = IConsoleManager::Get().FindConsoleVariable(S[0])) V->Set(S[1], ECVF_SetByCode);
}

void AVelorneMonde::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	UpdateDay(DeltaSeconds);
	UpdateRoads(DeltaSeconds);
	UpdateSwamp(DeltaSeconds);
	UpdateMines(DeltaSeconds);
	Timer -= DeltaSeconds;
	if (Timer > 0.f || !HasWorldData()) return;
	Timer = 0.5f;
	APawn* Hero = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!Hero) return;
	const FVector P = Hero->GetActorLocation();
	if (GetWorld()->GetTimeSeconds() - LastRegionLoad > 2.f) LoadAround(P);   // une région à la fois, 2 s pour que la carte graphique absorbe
	// déchargement : régions au-delà de la grande marge (hystérésis : pas de va-et-vient en bordure)
	const std::vector<std::string> Keep = Index.Wanted(P.X / 100.0, P.Y / 100.0, UnloadMargin);
	TArray<FString> Drop;
	for (const auto& KV : Loaded)
		if (std::find(Keep.begin(), Keep.end(), std::string(TCHAR_TO_UTF8(*KV.Key))) == Keep.end()) Drop.Add(KV.Key);
	for (const FString& Id : Drop) { if (IsValid(Loaded[Id])) Loaded[Id]->Destroy(); Loaded.Remove(Id); UE_LOG(LogVelorneMonde, Log, TEXT("Région déchargée : %s"), *Id); }
	// sécurité : héros tombé sous le sol d'une région chargée → remis dessus
	float Z = 0.f;
	if (InsideMine.IsEmpty() && GroundZ(P, Z) && P.Z < Z - 500.f) Hero->SetActorLocation(FVector(P.X, P.Y, Z + 150.f), false, nullptr, ETeleportType::TeleportPhysics);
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
	if (!InsideMine.IsEmpty()) return;   // sous terre : pas d'embuscade ni de route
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
	return J;
}

void AVelorneMonde::LoadSystems(const velorne::Json& J)
{
	Factions.Rep.clear();
	for (const auto& KV : J.Get("factions").Members()) Factions.Rep[KV.first] = static_cast<int>(KV.second.ToInt());
	if (J.Has("primes")) Bounties.FromJson(J.Get("primes"));
	AlphasDead.Empty(); for (const velorne::Json& A : J.Get("alphas_vaincus").Items()) AlphasDead.Add(UTF8_TO_TCHAR(A.Str().c_str()));
	Day = static_cast<int32>(J.Get("jour").ToInt());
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
		{ bool bMine = false; for (const velorne::MineDef& Md : velorne::MineDefs()) if (!Md.Hidden.empty() && Md.Hidden == W.Get("id").Str()) bMine = true; if (bMine) continue; }   // dans la salle secrète de la mine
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
		const FTransform T(FVector(Ox * 100.0, Oy * 100.0, (D->Height(Ox, Oy) + 1.0) * 100.0));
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
			if (Acc == "NIGHT_TIDE") return FString(TEXT("Seule la marée de nuit découvre ce lieu (marais : à venir)."));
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
	if (!D || D->Id != "marais") { H->TerrainSpeed = 1.f; return; }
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
}

bool AVelorneMonde::SwampAction()
{
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!N || !H || !Swamp.Ready() || N->Inventory.FindRef(TEXT("perche")) <= 0 || !Swamp.UsePole()) return false;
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
	auto Spot = [&](const TCHAR* Kind, const FString& Id, const FVector& At, int32 Index = 0, const FVector& Dest = FVector::ZeroVector) {
		FMineSpot S; S.Kind = Kind; S.Id = Id; S.At = At; S.Index = Index; S.Dest = Dest; MineSpots.Add(S); };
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
	else Best->SetActorLocation(FVector(P.X, P.Y, E.Z) - Dir * 150.f, true, nullptr, ETeleportType::TeleportPhysics);
	H->AddMessage(TEXT("Grappin !"), 1.5f);
	return true;
}
