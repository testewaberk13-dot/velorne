#include "VelorneEnemy.h"
#include "VelorneCharacter.h"
#include "VelorneCombatSubsystem.h"
#include "VelorneDataSubsystem.h"
#include "VelorneHeroHit.h"
#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

using namespace velorne;

namespace
{
	Vec2 G(const FVector& V) { return Vec2{V.X / 100.0, V.Y / 100.0}; }
	FColor TelegraphColor(const std::string& C) { return C == "rouge" ? FColor(230, 40, 30) : (C == "bleu" ? FColor(60, 140, 255) : FColor(255, 210, 40)); }
}

AVelorneEnemy::AVelorneEnemy()
{
	RespawnSeconds = 30.f;   // créatures sauvages (Godot : 30 s ; boss de région : jamais)
}

float AVelorneEnemy::GroundZ(const FVector& At) const
{
	FHitResult Hit; FCollisionQueryParams Q; Q.AddIgnoredActor(this);
	if (APawn* P = UGameplayStatics::GetPlayerPawn(this, 0)) Q.AddIgnoredActor(P);
	if (GetWorld()->LineTraceSingleByChannel(Hit, At + FVector(0, 0, 300), At - FVector(0, 0, 3000), ECC_Visibility, Q)) return Hit.Location.Z;
	return At.Z - HalfHeight;
}

void AVelorneEnemy::BeginPlay()
{
	Super::BeginPlay();
	Home = GetActorLocation();
	EnemyStats St;
	if (UVelorneDataSubsystem* Data = GetGameInstance() ? GetGameInstance()->GetSubsystem<UVelorneDataSubsystem>() : nullptr)
		if (TSharedPtr<FJsonObject> Row = Data->FindRow(TEXT("ennemis"), EnemyId))
		{
			double V = 0;
			St.Id = TCHAR_TO_UTF8(*EnemyId); St.Name = TCHAR_TO_UTF8(*DisplayNameText());
			if (Row->TryGetNumberField(TEXT("hp"), V)) St.Hp = V;
			St.Damage = BaseDamage;
			if (Row->TryGetNumberField(TEXT("speed"), V)) St.Speed = V;
			if (Row->TryGetNumberField(TEXT("attack_range"), V)) St.AttackRange = V;
			if (Row->TryGetNumberField(TEXT("attack_cooldown_s"), V)) St.AttackCooldown = V;
			if (Row->TryGetNumberField(TEXT("windup_s"), V)) St.Windup = V;
			if (Row->TryGetNumberField(TEXT("radius"), V)) St.Radius = V;
			bool B = false; if (Row->TryGetBoolField(TEXT("is_boss"), B)) St.Boss = B;
			double Scale = 1.0;
			if (Row->TryGetNumberField(TEXT("scale"), Scale) && Scale > 0.0) { SetActorScale3D(FVector(0.6 * Scale, 0.6 * Scale, 1.8 * Scale)); HalfHeight = 90.f * Scale; }
		}
	if (St.Boss) RespawnSeconds = -1.f;
	Brain.Setup(St, EnemyProfile::ForKind(TCHAR_TO_UTF8(*(ProfileKind.IsEmpty() ? EnemyId : ProfileKind)), St.Boss), G(Home));
	Brain.SafeZone = [this](const Vec2& P) { return SafeZone && SafeZone(FVector(P.X * 100.0, P.Y * 100.0, 0.0)); };
	Brain.OnStrike = [this](const EnemyStrike& S) {
		if (AVelorneCharacter* Hero = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0)))
		{
			// combat aérien : un coup au corps à corps ne peut pas atteindre un héros nettement plus haut (les tirs, eux, l'atteignent)
			if (Hero->GetActorLocation().Z - GetActorLocation().Z > 250.f) return;
			// parade parfaite : l'attaquant est déséquilibré (ouverture de riposte) ; parade normale et déviation : petit déséquilibre
			const FString R = Hero->ReceiveHit(S.Dmg, UTF8_TO_TCHAR(S.Color.c_str()), DisplayNameText());
			if (R == TEXT("parade")) Brain.Stagger(velorne::ParryStagger, Brain.Stats.Boss);
			else if (R == TEXT("deviation")) Brain.Stagger(velorne::DeviationStagger, Brain.Stats.Boss);
			else if (R == TEXT("parade_normale")) Brain.Stagger(velorne::NormalParryStagger, Brain.Stats.Boss);
		}
	};
	Brain.OnShoot = [this](Vec2 From, Vec2 Dir) { Hazards.Shoot(From, Dir, Brain.Stats.Damage, Brain.Prof.Color); };
	Brain.OnSlam = [this](Vec2 At, double R, double Delay) { Hazards.Area(At, R, Delay, Brain.Stats.Damage * 1.4, Brain.Prof.Color); };
	SetActorLocation(FVector(Home.X, Home.Y, GroundZ(Home) + HalfHeight));
	if (HpMult != 1.f)
		if (UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>())
			Combat->SetTargetHp(CombatIndex, Combat->GetMaxHp(CombatIndex) * HpMult, Combat->GetMaxHp(CombatIndex) * HpMult);
	if (!NameOverride.IsEmpty()) SetDisplayName(NameOverride);
}

void AVelorneEnemy::OnTookDamage(double Damage)
{
	LastDamageTime = GetWorld()->GetTimeSeconds();
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (Combat) Brain.OnDamaged(Damage, Combat->GetMaxHp(CombatIndex), Brain.Stats.Boss);
}

void AVelorneEnemy::OnRespawned()
{
	Brain.Pos = G(Home); Brain.HurtAggro = false; Brain.St = EnemyBrain::S::Patrol;
	SetActorLocation(FVector(Home.X, Home.Y, GroundZ(Home) + HalfHeight));
}

void AVelorneEnemy::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);   // étiquette, dégâts affichés, mort, récompense, réapparition
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	AVelorneCharacter* Hero = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!Combat || CombatIndex == INDEX_NONE || !Hero) return;
	const bool bAlive = !Hero->GetHeroState().Dead();
	CombatTarget T; T.Hp = Combat->GetHp(CombatIndex); T.MaxHp = Combat->GetMaxHp(CombatIndex); T.Dead = Combat->IsDead(CombatIndex);
	Combat->GetTargetStatus(CombatIndex, T.Stun, T.RootT, T.SlowT);
	Brain.Pos = G(GetActorLocation());
	const Vec2 V = Brain.Step(DeltaSeconds, T, G(Hero->GetActorLocation()), bAlive);
	Combat->SetTargetWinding(CombatIndex, Brain.Telegraphing());   // lance : interception d'une attaque en train de s'armer
	if (!T.Dead)
	{
		FVector Next = GetActorLocation() + FVector(V.X, V.Y, 0.0) * 100.0 * DeltaSeconds;
		Next.Z = GroundZ(Next) + HalfHeight;
		SetActorLocation(Next, true);
		SetActorRotation(FRotator(0.f, FMath::RadiansToDegrees(FMath::Atan2(Brain.Facing.Y, Brain.Facing.X)), 0.f));
		Combat->SetTargetLocation(CombatIndex, GetActorLocation());
		// télégraphe pendant l'armé (couleur : rouge non gardable, jaune parable, bleu esquivable)
		if (Brain.Telegraphing())
		{
			const FColor C = TelegraphColor(Brain.Prof.Color);
			const FVector Base(GetActorLocation().X, GetActorLocation().Y, GroundZ(GetActorLocation()) + 4.f);
			const FVector Fwd(Brain.Facing.X, Brain.Facing.Y, 0.f);
			if (Brain.Prof.Kind == "melee") DrawDebugCircle(GetWorld(), Base, Brain.RangeM * 100.f, 24, C, false, -1.f, 0, 3.f, FVector(0, 1, 0), FVector(1, 0, 0), false);
			else if (Brain.Prof.Kind == "charge") DrawDebugBox(GetWorld(), Base + Fwd * 200.f, FVector(200.f, 45.f, 2.f), FRotationMatrix::MakeFromX(Fwd).ToQuat(), C, false, -1.f, 0, 3.f);
			else if (Brain.Prof.Kind == "shoot") DrawDebugLine(GetWorld(), Base, Base + Fwd * Brain.RangeM * 100.f, C, false, -1.f, 0, 3.f);
		}
		if (Brain.St != EnemyBrain::S::Patrol)
			DrawDebugString(GetWorld(), GetActorLocation() + FVector(0, 0, 175 + LabelOffset), UTF8_TO_TCHAR(EnemyBrain::Name(Brain.St)), nullptr, FColor(200, 200, 200), 0.f, true);
	}
	// projectiles et zones
	const float Z = GetActorLocation().Z;
	Hazards.Step(DeltaSeconds, G(Hero->GetActorLocation()), 0.4, [this, Hero](const EnemyHazard& H) {
		// zone au sol : sans effet sur un héros en vol au-dessus (les projectiles, eux, le touchent)
		if (H.Kind != EnemyHazard::K::Projectile && Hero->GetActorLocation().Z - GroundZ(Hero->GetActorLocation()) > 350.f) return;
		Hero->ReceiveHit(H.Dmg, UTF8_TO_TCHAR(H.Color.c_str()), DisplayNameText());
	});
	for (const EnemyHazard& H : Hazards.Items)
	{
		const FVector P(H.Pos.X * 100.0, H.Pos.Y * 100.0, Z);
		const FColor C = TelegraphColor(H.Color);
		if (H.Kind == EnemyHazard::K::Projectile) DrawDebugSphere(GetWorld(), P, 18.f, 8, C, false, -1.f, 0, 2.f);
		else DrawDebugCircle(GetWorld(), FVector(P.X, P.Y, GroundZ(P) + 4.f), H.R * 100.f, 32, C, false, -1.f, 0, 3.f, FVector(0, 1, 0), FVector(1, 0, 0), false);
	}
}
