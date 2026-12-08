#include "VelorneAlphaPack.h"
#include "VelorneMonde.h"
#include "VelorneEnemy.h"
#include "VelorneRegionActor.h"
#include "VelorneCharacter.h"
#include "VelorneNarrativeSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"

AVelorneAlphaPack::AVelorneAlphaPack()
{
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Racine"));
}

void AVelorneAlphaPack::Setup(AVelorneMonde* InMonde, const FString& AlphaId, const FVector& InLair, float TerritorySize)
{
	Monde = InMonde; Lair = InLair;
	State = velorne::PackState(velorne::FindAlpha(TCHAR_TO_UTF8(*AlphaId)));
	const FVector2D C(Lair.X, Lair.Y);
	Territory = FBox2D(C - FVector2D(TerritorySize, TerritorySize) * 0.5f, C + FVector2D(TerritorySize, TerritorySize) * 0.5f);
	SetActorLocation(Lair);
}

void AVelorneAlphaPack::AddMember(float K)
{
	if (!State.D || !Monde) return;
	const float A = Rng.Next01() * 2.f * PI, R = 300.f + Rng.Next01() * 300.f;
	FVector P = Lair + FVector(FMath::Cos(A), FMath::Sin(A), 0.f) * R;
	P.X = FMath::Clamp(P.X, Territory.Min.X + 100.f, Territory.Max.X - 100.f);
	P.Y = FMath::Clamp(P.Y, Territory.Min.Y + 100.f, Territory.Max.Y - 100.f);
	AVelorneEnemy* E = Monde->SpawnFoe(UTF8_TO_TCHAR(State.D->Member.c_str()), P);
	if (!E) return;
	E->HpMult = K;
	E->SafeZone = [](const FVector& Q) { return AVelorneRegionActor::InSafeZone(Q.X / 100.0, Q.Y / 100.0); };
	Members.Add(E);
	if (AVelorneRegionActor* RA = Monde->RegionActorAt(Lair)) RA->Adopt(E);
}

void AVelorneAlphaPack::SpawnPack()
{
	if (!State.D || !Monde) return;
	const FString Id = UTF8_TO_TCHAR(State.D->Id.c_str());
	if (Monde->AlphasDead.Contains(Id))
	{   // alpha déjà vaincu : meute reconstituée, plus faible, sans chef
		State.Die(); State.Disorganized = false; bDeadHandled = true;
		for (int32 i = 0; i < FMath::Max(1, State.D->N / 2); ++i) AddMember(0.7f);
		return;
	}
	Alpha = Monde->SpawnFoe(UTF8_TO_TCHAR(State.D->Boss.c_str()), Lair, UTF8_TO_TCHAR(State.D->Name.c_str()), 8.f);
	if (Alpha) Alpha->SafeZone = [](const FVector& Q) { return AVelorneRegionActor::InSafeZone(Q.X / 100.0, Q.Y / 100.0); };
	for (int32 i = 0; i < State.D->N; ++i) AddMember(1.f);
}

TArray<AActor*> AVelorneAlphaPack::Everything() const
{
	TArray<AActor*> Out; if (Alpha) Out.Add(Alpha);
	for (AVelorneEnemy* M : Members) if (M) Out.Add(M);
	return Out;
}

static bool IsDown(const AVelorneEnemy* E) { return !E || !IsValid(E) || E->DeadTime >= 0.f; }

void AVelorneAlphaPack::OnAlphaDied()
{
	bDeadHandled = true; State.Die();
	for (AVelorneEnemy* M : Members) if (!IsDown(M)) M->SetDetect(2.0);   // désorganisés : ne coordonnent plus
	if (!Monde || !State.D) return;
	const FString Id = UTF8_TO_TCHAR(State.D->Id.c_str());
	Monde->AlphasDead.Add(Id);
	AVelorneCharacter* H = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (H) H->AddMessage(FString::Printf(TEXT("%s est vaincu ! La meute se disperse."), UTF8_TO_TCHAR(State.D->Name.c_str())), 4.f);
	if (UVelorneNarrativeSubsystem* N = Monde->GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>())
	{
		N->Give(UTF8_TO_TCHAR(State.D->Reward.c_str()));
		N->SetFlag(TEXT("alpha_") + Id);
		if (!State.D->Hidden.empty()) N->SetFlag(TEXT("acces_") + FString(UTF8_TO_TCHAR(State.D->Hidden.c_str())));
	}
}

void AVelorneAlphaPack::Tick(float Dt)
{
	Super::Tick(Dt);
	if (!State.D || !Monde) return;
	APawn* Hero = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!Hero) return;
	if (Alpha && !bDeadHandled && IsDown(Alpha)) { OnAlphaDied(); return; }
	if (!State.Alive || !Alpha || !IsValid(Alpha)) return;

	// territoire : l'alpha n'en sort jamais
	FVector P = Alpha->GetActorLocation();
	if (!Territory.IsInside(FVector2D(P.X, P.Y)))
	{
		P.X = FMath::Clamp(P.X, Territory.Min.X, Territory.Max.X); P.Y = FMath::Clamp(P.Y, Territory.Min.Y, Territory.Max.Y);
		Alpha->SetActorLocation(P);
	}
	int32 AliveN = 0; for (AVelorneEnemy* M : Members) if (!IsDown(M)) ++AliveN;
	const FVector HP = Hero->GetActorLocation();
	const double Dist = FVector::Dist2D(HP, P) / 100.0;
	const bool Safe = AVelorneRegionActor::InSafeZone(HP.X / 100.0, HP.Y / 100.0);
	AVelorneCharacter* HC = Cast<AVelorneCharacter>(Hero);
	const bool Under = HC && Dist < 20.0 && HC->GetHeroState().Health.Value < HC->GetHeroState().Health.Max * 0.5;

	// signal : l'alpha convoque la meute quand elle est entamée (phase 2 ou membres perdus) ; interruptible par le héros qui le frappe
	SignalCooldown -= Dt;
	if (State.SignalT <= 0.0 && SignalCooldown <= 0.f && Alpha->IsAlerted() && State.Reinforcements > 0 && AliveN < State.D->N)
	{
		State.StartSignal(); SignalCooldown = 12.f;
		if (HC) HC->AddMessage(FString::Printf(TEXT("%s pousse un %s : la meute répond !"), UTF8_TO_TCHAR(State.D->Name.c_str()), UTF8_TO_TCHAR(State.D->Signal.c_str())), 3.f);
	}
	if (State.SignalT > 0.0 && Alpha->RecentlyHit() && State.InterruptSignal() && HC) HC->AddMessage(TEXT("Signal interrompu !"), 2.f);

	const auto O = State.Step(Dt, Dist, Safe, AliveN, State.D->N - AliveN, Under);
	if (O.Phase2 && HC) HC->AddMessage(FString::Printf(TEXT("%s se déchaîne !"), UTF8_TO_TCHAR(State.D->Name.c_str())), 3.f);
	for (int32 i = 0; i < O.Spawn; ++i) AddMember(1.f);
	// aura : les membres proches de l'alpha détectent plus loin ; ordre de retraite : la meute lâche prise
	for (AVelorneEnemy* M : Members)
		if (!IsDown(M)) M->SetDetect(O.Order == "RETRAITE" ? 2.0 : 9.0 * (1.0 + State.AuraBonus(FVector::Dist2D(M->GetActorLocation(), P) / 100.0)));
}
