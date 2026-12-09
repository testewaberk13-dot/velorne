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

// ---------------------------------------------------------------- routes : dangers, embuscades, traques (P4)

void AVelorneMonde::Toast(const FString& Text)
{
	if (AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0))) H->AddMessage(Text, 4.f);
}

AVelorneEnemy* AVelorneMonde::SpawnFoe(const FString& Kind, const FVector& At, const FString& Name, float HpMult)
{
	float Z = At.Z; GroundZ(At, Z);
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
	return J;
}

void AVelorneMonde::LoadSystems(const velorne::Json& J)
{
	Factions.Rep.clear();
	for (const auto& KV : J.Get("factions").Members()) Factions.Rep[KV.first] = static_cast<int>(KV.second.ToInt());
	if (J.Has("primes")) Bounties.FromJson(J.Get("primes"));
	AlphasDead.Empty(); for (const velorne::Json& A : J.Get("alphas_vaincus").Items()) AlphasDead.Add(UTF8_TO_TCHAR(A.Str().c_str()));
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

void AVelorneMonde::BuildMineGeometry(const velorne::MineLevel& M)
{
	for (TWeakObjectPtr<AActor>& P : MineProps) if (P.IsValid()) P->Destroy();
	MineProps.Reset();
	UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	UMaterialInterface* Mat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (!Cube) return;
	auto Box = [&](const velorne::V3& C, const FVector& SizeM)
	{
		AStaticMeshActor* A = GetWorld()->SpawnActor<AStaticMeshActor>(AStaticMeshActor::StaticClass(), FTransform(FRotator::ZeroRotator, FVector(C.X * 100.0, C.Z * 100.0, C.Y * 100.0), SizeM));
		if (!A) return;
		A->SetMobility(EComponentMobility::Movable);
		A->GetStaticMeshComponent()->SetStaticMesh(Cube);
		if (Mat) A->GetStaticMeshComponent()->SetMaterial(0, Mat);
		A->SetActorScale3D(SizeM);
		MineProps.Add(A);
	};
	for (const velorne::MineRoom& R : M.Rooms)
	{
		// sol de la salle (12 m, 0,5 m d'épaisseur) et plafond bas ; les couloirs sont les salles contiguës
		Box({R.Center.X, R.Center.Y - 0.25, R.Center.Z}, FVector(velorne::MineLevel::Room, velorne::MineLevel::Room, 0.5));
		Box({R.Center.X, R.Center.Y + 4.5, R.Center.Z}, FVector(velorne::MineLevel::Room, velorne::MineLevel::Room, 0.5));
	}
	for (const velorne::MiningNode& N : M.Nodes) if (!N.Depleted) Box(N.At, FVector(0.8, 0.8, 0.8));
	for (const velorne::MineProp& P : M.Props) Box(P.At, FVector(0.3, 0.3, 3.0));
}

bool AVelorneMonde::MineAction()
{
	AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!H) return false;
	const FVector P = H->GetActorLocation();
	if (!InsideMine.IsEmpty())
	{
		velorne::MineLevel* M = Mines.Find(InsideMine);
		if (!M) { InsideMine.Reset(); return false; }
		const velorne::V3 E = M->At(0, 0, 0).Center;
		if (FVector::Dist2D(P, FVector(E.X * 100.0, E.Z * 100.0, 0.f)) > 300.f) return false;   // la sortie est au centre du refuge
		for (TWeakObjectPtr<AActor>& A : MineProps) if (A.IsValid()) A->Destroy();
		MineProps.Reset();
		H->SetActorLocation(SurfaceReturn, false, nullptr, ETeleportType::TeleportPhysics);
		InsideMine.Reset();
		H->AddMessage(TEXT("Tu remontes à la surface."), 3.f);
		return true;
	}
	for (const FTravel& T : TravelPoints)
	{
		if ((T.Region != TEXT("mines") && T.Region != TEXT("monts") && T.Region != TEXT("lave")) || FVector::Dist2D(T.At, P) > 400.f) continue;
		velorne::MineLevel& M = Mines.FindOrAdd(T.Region);
		velorne::Json Saved = M.Rooms.empty() ? velorne::Json::MakeObject() : M.ToJson();
		M.Build(std::string(TCHAR_TO_UTF8(*T.Region)), T.At.X / 100.0, T.At.Y / 100.0);
		M.FromJson(Saved);
		SurfaceReturn = P;
		BuildMineGeometry(M);
		const velorne::V3 C = M.At(0, 0, 0).Center;
		H->SetActorLocation(FVector((C.X + 3.0) * 100.0, C.Z * 100.0, (C.Y + 1.5) * 100.0), false, nullptr, ETeleportType::TeleportPhysics);
		InsideMine = T.Region;
		const velorne::MineDef* D = velorne::FindMine(std::string(TCHAR_TO_UTF8(*T.Region)));
		H->AddMessage(FString::Printf(TEXT("Tu entres dans %s. Reviens au centre du refuge pour sortir."), D ? UTF8_TO_TCHAR(D->Name.c_str()) : TEXT("la mine")), 4.f);
		return true;
	}
	return false;
}

void AVelorneMonde::UpdateMines(float Dt)
{
	if (InsideMine.IsEmpty()) return;
	velorne::MineLevel* M = Mines.Find(InsideMine);
	AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!M || !H) return;
	const FVector P = H->GetActorLocation();
	const double Dmg = M->Step(Dt, true, FVector::Dist(P, FVector(M->Fall.At.X * 100.0, M->Fall.At.Z * 100.0, M->Fall.At.Y * 100.0)) / 100.0);
	if (Dmg > 0.0) H->GetHeroStateMutable().Health.Damage(Dmg);
}
