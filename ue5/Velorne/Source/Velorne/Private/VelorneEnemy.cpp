#include "VelorneEnemy.h"
#include "VelorneCharacter.h"
#include "VelorneCombatSubsystem.h"
#include "VelorneDataSubsystem.h"
#include "VelorneHeroHit.h"
#include "VelorneAirEnemy.h"
#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

using namespace velorne;

namespace
{
	Vec2 G(const FVector& V) { return Vec2{V.X / 100.0, V.Y / 100.0}; }
	Vec3 G3(const FVector& V) { return Vec3{V.X / 100.0, V.Y / 100.0, V.Z / 100.0}; }
	FVector U3(const Vec3& V) { return FVector(V.X * 100.0, V.Y * 100.0, V.Z * 100.0); }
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
			FString AiS; if (Row->TryGetStringField(TEXT("ai"), AiS)) St.Ai = TCHAR_TO_UTF8(*AiS);
			double Scale = 1.0;
			if (Row->TryGetNumberField(TEXT("scale"), Scale) && Scale > 0.0) { SetActorScale3D(FVector(0.6 * Scale, 0.6 * Scale, 1.8 * Scale)); HalfHeight = 90.f * Scale; }
		}
	if (St.Boss) RespawnSeconds = -1.f;
	EnemyProfile Profile = EnemyProfile::ForKind(TCHAR_TO_UTF8(*(ProfileKind.IsEmpty() ? EnemyId : ProfileKind)), St.Boss);
	// fiche de pattern (patterns_creatures.json) : forme d'attaque, télégraphie et nom du coup signature ; géométrie proposée « à valider »
	if (!St.Boss)
		if (UVelorneDataSubsystem* PatData = GetGameInstance() ? GetGameInstance()->GetSubsystem<UVelorneDataSubsystem>() : nullptr)
			if (TSharedPtr<FJsonObject> PRow = PatData->FindRow(TEXT("patterns_creatures"), EnemyId))
			{
				CreaturePattern Pat; FString Tmp;
				Pat.Id = St.Id;
				if (PRow->TryGetStringField(TEXT("attaque"), Tmp)) Pat.Attack = TCHAR_TO_UTF8(*Tmp);
				if (PRow->TryGetStringField(TEXT("forme"), Tmp)) Pat.Forme = TCHAR_TO_UTF8(*Tmp);
				if (PRow->TryGetStringField(TEXT("rang"), Tmp)) Pat.Rank = TCHAR_TO_UTF8(*Tmp);
				bool PatFly = false; if (PRow->TryGetBoolField(TEXT("volant"), PatFly)) Pat.Flying = PatFly;
				Profile = ApplyPattern(Profile, Pat, St);
			}
	Brain.Setup(St, Profile, G(Home));
	Brain.SafeZone = [this](const Vec2& P) { return SafeZone && SafeZone(FVector(P.X * 100.0, P.Y * 100.0, 0.0)); };
	Brain.OnStrike = [this](const EnemyStrike& S) {
		if (AVelorneCharacter* Hero = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0)))
		{
			// combat aérien : un coup au corps à corps ne peut pas atteindre un héros nettement plus haut (les tirs, eux, l'atteignent)
			if (Hero->GetActorLocation().Z - GetActorLocation().Z > 250.f) return;
			// parade parfaite : l'attaquant est déséquilibré (ouverture de riposte) ; parade normale et déviation : petit déséquilibre
			ApplyParry(Hero->ReceiveHit(S.Dmg, UTF8_TO_TCHAR(S.Color.c_str()), DisplayNameText()));
		}
	};
	Brain.OnShoot = [this](Vec2 From, Vec2 Dir) {
		// combat aérien : contre un héros en vol, le tireur au sol vise en 3D (le tir peut passer sous lui s'il bouge)
		AVelorneCharacter* Hero = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
		if (Hero && Hero->GetActorLocation().Z - GroundZ(Hero->GetActorLocation()) > 250.f)
		{
			const Vec3 F = G3(GetActorLocation() + FVector(0, 0, 60));
			Shots3D.Shoot(F, G3(Hero->GetActorLocation()) - F, 9.0, Brain.Stats.Damage, Brain.Prof.Color);
			return;
		}
		Hazards.Shoot(From, Dir, Brain.Stats.Damage, Brain.Prof.Color);
	};
	Brain.OnSlam = [this](Vec2 At, double R, double Delay) { Hazards.Area(At, R, Delay, Brain.Stats.Damage * 1.4, Brain.Prof.Color); };
	SetActorLocation(FVector(Home.X, Home.Y, GroundZ(Home) + HalfHeight));
	// combat aérien V1.0 : les fiches « flyer » et « swooper » volent avec un des six rôles d'aerien_ennemis.json
	UVelorneCombatSubsystem* CombatAir = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (const velorne::AirEnemyRules* AR = CombatAir ? CombatAir->GetAirEnemyRules() : nullptr)
		if (!St.Boss && AR->IsFlyer(St.Id, St.Ai))
		{
			bAir = true;
			static int32 NextAirId = 1;
			Air.Id = NextAirId++;
			Air.Slot = Air.Id % 6; Air.SlotCount = 6;
			Air.Coord = CombatAir->GetAirCoordinator();
			const AirEnemyProfile Prof = AR->For(St.Id, St.Ai);
			const float Gz = GroundZ(Home);
			const FVector Start(Home.X, Home.Y, Gz + Prof.Altitude * 100.f);
			SetActorLocation(Start);
			SetActorScale3D(FVector(0.8, 0.8, 0.45));   // corps provisoire : forme aplatie (ailes) en attendant les modèles
			HalfHeight = 40.f;
			Air.Setup(Prof, G3(Start), St.Damage, CombatAir->GetMaxHp(CombatIndex) > 0.0 ? CombatAir->GetMaxHp(CombatIndex) : St.Hp, false);
			Air.Guard = G3(FVector(Home.X, Home.Y, Gz));
			Air.OnStrike = [this](const AirStrike& S) {
				if (AVelorneCharacter* Hero = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0)))
					ApplyParry(Hero->ReceiveHit(S.Dmg, UTF8_TO_TCHAR(S.Color.c_str()), DisplayNameText()));
			};
			Air.OnShoot = [this](Vec3 From, Vec3 Dir, double Speed) { Shots3D.Shoot(From, Dir, Speed, Air.Damage, Air.P.Color); };
		}
	if (HpMult != 1.f)
		if (UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>())
			Combat->SetTargetHp(CombatIndex, Combat->GetMaxHp(CombatIndex) * HpMult, Combat->GetMaxHp(CombatIndex) * HpMult);
	if (!NameOverride.IsEmpty()) SetDisplayName(NameOverride);
}

void AVelorneEnemy::OnTookDamage(double Damage)
{
	LastDamageTime = GetWorld()->GetTimeSeconds();
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	if (!Combat) return;
	if (bAir) { Air.MaxHp = FMath::Max(1.0, Combat->GetMaxHp(CombatIndex)); Air.OnDamaged(Damage); }
	else Brain.OnDamaged(Damage, Combat->GetMaxHp(CombatIndex), Brain.Stats.Boss);
}

void AVelorneEnemy::ApplyParry(const FString& R)
{
	// parade parfaite : l'attaquant est déséquilibré (ouverture de riposte) ; parade normale et déviation : petit déséquilibre
	const double S = R == TEXT("parade") ? velorne::ParryStagger : (R == TEXT("deviation") ? velorne::DeviationStagger : (R == TEXT("parade_normale") ? velorne::NormalParryStagger : 0.0));
	if (S <= 0.0) return;
	if (bAir) Air.Stagger(S); else Brain.Stagger(S, Brain.Stats.Boss);
}

void AVelorneEnemy::OnRespawned()
{
	Brain.Pos = G(Home); Brain.HurtAggro = false; Brain.St = EnemyBrain::S::Patrol;
	if (bAir)
	{
		const FVector Start(Home.X, Home.Y, GroundZ(Home) + Air.P.Altitude * 100.f);
		SetActorLocation(Start);
		Air.Setup(Air.P, G3(Start), Air.Damage / FMath::Max(0.1, Air.P.DamageMult), Air.MaxHp, false);
		Shots3D.Items.clear();
		return;
	}
	SetActorLocation(FVector(Home.X, Home.Y, GroundZ(Home) + HalfHeight));
}

void AVelorneEnemy::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);   // étiquette, dégâts affichés, mort, récompense, réapparition
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	AVelorneCharacter* Hero = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!Combat || CombatIndex == INDEX_NONE || !Hero) return;
	if (bAir) { TickAir(DeltaSeconds, Combat, Hero); return; }
	Combat->SetTargetAltitude(CombatIndex, 0.f);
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
			const FVector Up(0, 0, 1);
			if (Brain.Prof.Kind == "melee")
			{
				const float ArcLen = Brain.RangeM * 100.f;
				if (Brain.Prof.Centered || Brain.Prof.ArcDeg <= 0.f)
					DrawDebugCircle(GetWorld(), Base, ArcLen, 24, C, false, -1.f, 0, 3.f, FVector(0, 1, 0), FVector(1, 0, 0), false);
				else
				{
					// secteur orienté devant la créature (arc de la fiche) : deux bords et l'arc extérieur
					const float Half = FMath::DegreesToRadians(Brain.Prof.ArcDeg * 0.5f);
					const FVector EdgeL = Fwd.RotateAngleAxis(-FMath::RadiansToDegrees(Half), Up), EdgeR = Fwd.RotateAngleAxis(FMath::RadiansToDegrees(Half), Up);
					DrawDebugLine(GetWorld(), Base, Base + EdgeL * ArcLen, C, false, -1.f, 0, 3.f);
					DrawDebugLine(GetWorld(), Base, Base + EdgeR * ArcLen, C, false, -1.f, 0, 3.f);
					FVector ArcPrev = Base + EdgeL * ArcLen;
					for (int32 K = 1; K <= 8; ++K)
					{
						const FVector ArcPt = Base + Fwd.RotateAngleAxis(FMath::Lerp(-FMath::RadiansToDegrees(Half), FMath::RadiansToDegrees(Half), K / 8.f), Up) * ArcLen;
						DrawDebugLine(GetWorld(), ArcPrev, ArcPt, C, false, -1.f, 0, 3.f); ArcPrev = ArcPt;
					}
				}
			}
			else if (Brain.Prof.Kind == "charge") { const float Len = (Brain.Prof.Reach > 0.f ? Brain.Prof.Reach : 4.f) * 100.f, Wid = (Brain.Prof.Width > 0.f ? Brain.Prof.Width : 0.9f) * 50.f; DrawDebugBox(GetWorld(), Base + Fwd * Len * 0.5f, FVector(Len * 0.5f, Wid, 2.f), FRotationMatrix::MakeFromX(Fwd).ToQuat(), C, false, -1.f, 0, 3.f); }
			else if (Brain.Prof.Kind == "shoot") DrawDebugLine(GetWorld(), Base, Base + Fwd * Brain.RangeM * 100.f, C, false, -1.f, 0, 3.f);
		}
		if (Brain.St != EnemyBrain::S::Patrol)
			DrawDebugString(GetWorld(), GetActorLocation() + FVector(0, 0, 175 + LabelOffset), UTF8_TO_TCHAR(Brain.Telegraphing() && !Brain.Prof.AttackName.empty() ? Brain.Prof.AttackName.c_str() : EnemyBrain::Name(Brain.St)), nullptr, FColor(200, 200, 200), 0.f, true);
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
	StepAirShots(DeltaSeconds, Hero);
}

void AVelorneEnemy::StepAirShots(float DeltaSeconds, AVelorneCharacter* Hero)
{
	if (Shots3D.Items.empty()) return;
	Shots3D.Step(DeltaSeconds, G3(Hero->GetActorLocation()), 0.4, 0.9, [this, Hero](const AirShot& S) {
		ApplyParry(Hero->ReceiveHit(S.Dmg, UTF8_TO_TCHAR(S.Color.c_str()), DisplayNameText()));
	});
	for (const AirShot& S : Shots3D.Items)   // tir lisible : un trait lumineux dans le sens du vol (aucun cercle)
	{
		const FVector Head = U3(S.Pos), Tail = U3(S.Pos - S.Vel.Normalized() * 0.7);
		DrawDebugLine(GetWorld(), Tail, Head, TelegraphColor(S.Color), false, -1.f, 0, 5.f);
	}
}

void AVelorneEnemy::TickAir(float DeltaSeconds, UVelorneCombatSubsystem* Combat, AVelorneCharacter* Hero)
{
	// zone sûre (village) : comme les ennemis au sol, les volants n'y poursuivent pas le héros
	const bool bAlive = !Hero->GetHeroState().Dead() && !(SafeZone && SafeZone(Hero->GetActorLocation()));
	double Stun = 0, Root = 0, Slow = 0;
	Combat->GetTargetStatus(CombatIndex, Stun, Root, Slow);
	const bool bDead = Combat->IsDead(CombatIndex);
	const FVector Loc = GetActorLocation();
	const float Gz = GroundZ(Loc);
	Air.Pos = G3(Loc);
	const FVector HeroV = Hero->GetVelocity();
	const Vec3 Next = Air.Step(DeltaSeconds * (Slow > 0.0 ? 0.6f : 1.f), G3(Hero->GetActorLocation()), Vec3{HeroV.X / 100.0, HeroV.Y / 100.0, HeroV.Z / 100.0}, bAlive, Gz / 100.0, Root > 0.0 ? FMath::Max(Stun, 0.05) : Stun, bDead);
	SetActorLocation(U3(Next), true);
	Air.Pos = G3(GetActorLocation());
	const float Pitch = (Air.St == AirBrain::S::Strike) ? static_cast<float>(FMath::RadiansToDegrees(FMath::Asin(FMath::Clamp(Air.StrikeDir.Z, -1.0, 1.0)))) : 0.f;
	SetActorRotation(FRotator(Pitch, static_cast<float>(FMath::RadiansToDegrees(FMath::Atan2(Air.Facing.Y, Air.Facing.X))), 0.f));
	Combat->SetTargetLocation(CombatIndex, GetActorLocation());
	Combat->SetTargetAltitude(CombatIndex, static_cast<float>(GetActorLocation().Z) - Gz);
	Combat->SetTargetWinding(CombatIndex, Air.Telegraphing());
	if (!bDead)
	{
		if (Air.Telegraphing())   // annonce : trait vers le point visé (aucun cercle)
		{
			const FColor C = TelegraphColor(Air.P.Color);
			const FVector From = GetActorLocation(), To = U3(Air.StrikeAim);
			DrawDebugLine(GetWorld(), From, From + (To - From).GetClampedToMaxSize(Air.P.Role == AirRole::Shooter ? 900.f : 500.f), C, false, -1.f, 0, 3.f);
		}
		if (Air.St != AirBrain::S::Hover)
			DrawDebugString(GetWorld(), GetActorLocation() + FVector(0, 0, 90 + LabelOffset), UTF8_TO_TCHAR(AirBrain::Name(Air.St)), nullptr, FColor(200, 200, 200), 0.f, true);
	}
	StepAirShots(DeltaSeconds, Hero);
}
