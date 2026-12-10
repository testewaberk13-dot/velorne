#include "VelorneBossActor.h"
#include "VelorneCombatSubsystem.h"
#include "VelorneJsonFiles.h"
#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/DateTime.h"
#include "Misc/Paths.h"
#include "VelorneBoss.h"
#include "VelorneRandom.h"
#include "VelorneCharacter.h"

using namespace velorne;

namespace
{
	// Le noyau travaille en mètres dans le plan du sol, autour du centre de l'arène.
	Vec2 ToArena(const FVector& L, const FVector& O) { return Vec2{(L.X - O.X) / 100.0, (L.Y - O.Y) / 100.0}; }
	FVector ToWorld(const Vec2& P, const FVector& O, float Z) { return FVector(O.X + P.X * 100.0, O.Y + P.Y * 100.0, Z); }

	void DrawVolume(UWorld* W, const boss::VolumeActif& V, const FVector& O, float Z, bool bActive)
	{
		const FColor C = V.Source == "ombre" ? FColor(120, 60, 200) : (V.Source == "auxiliaire" ? FColor(20, 20, 20) : FColor::Red);
		const FColor Col = bActive ? C : FColor(C.R / 2, C.G / 2, C.B / 2);
		const Vec2 D = V.Direction.Normalized();
		const Vec2 Ctr = V.Origine + D * V.Def.Decalage;
		const FVector Center = ToWorld(Ctr, O, Z);
		const FVector Dir(D.X, D.Y, 0);
		switch (V.Def.Type)
		{
		case boss::Forme::Arc:
		case boss::Forme::Cone:
		{
			const float Half = FMath::DegreesToRadians(V.Def.Angle * 0.5f);
			DrawDebugCone(W, Center, Dir, V.Def.Longueur * 100.f, Half, 0.01f, 12, Col, false, -1.f, 0, 3.f);
			break;
		}
		case boss::Forme::Ligne:
		{
			const FVector Mid = Center + Dir * (V.Def.Longueur * 50.f);
			DrawDebugBox(W, Mid, FVector(V.Def.Longueur * 50.f, V.Def.Largeur * 50.f, 10.f), FRotationMatrix::MakeFromX(Dir).ToQuat(), Col, false, -1.f, 0, 3.f);
			break;
		}
		case boss::Forme::Cercle:
			DrawDebugCircle(W, Center, V.Def.Rayon * 100.f, 32, Col, false, -1.f, 0, 3.f, FVector(0, 1, 0), FVector(1, 0, 0), false);
			break;
		case boss::Forme::Anneau:
			DrawDebugCircle(W, Center, V.Def.Rayon * 100.f, 32, Col, false, -1.f, 0, 3.f, FVector(0, 1, 0), FVector(1, 0, 0), false);
			DrawDebugCircle(W, Center, V.Def.RayonInt * 100.f, 32, Col, false, -1.f, 0, 3.f, FVector(0, 1, 0), FVector(1, 0, 0), false);
			break;
		}
	}
}

AVelorneBoss::AVelorneBoss()
{
	EnemyId = TEXT("boss_ombres");   // ligne « ennemis » existante (Vaelor dans les données du jeu)
	Body->SetWorldScale3D(FVector(0.8, 0.8, 2.1));
}

AVelorneBoss::~AVelorneBoss() = default;

void AVelorneBoss::BeginPlay()
{
	// la fiche du boss donne l'ennemi de la table (PV d'affichage, dégâts, récompenses) avant l'enregistrement au combat
	ArenaOrigin = GetActorLocation();
	Def = MakeUnique<boss::BossDef>();
	Json J; std::string Err;
	const FString Path = FPaths::Combine(VelorneFiles::DataDir(), TEXT("boss"), BossFile);
	const bool bRead = VelorneFiles::Read(Path, J);
	if (bRead && J.Has("ennemi")) EnemyId = UTF8_TO_TCHAR(J.Get("ennemi").Str().c_str());
	Super::BeginPlay();   // s'enregistre comme cible du combat : les armes et les sorts du héros le touchent
	RespawnSeconds = -1.f;
	if (!bRead || !Def->Load(J, &Err))
	{
		UE_LOG(LogTemp, Error, TEXT("Vélorne : boss %s non chargé : %s"), *BossFile, UTF8_TO_TCHAR(Err.c_str()));
		Def.Reset();
		return;
	}
	Random = MakeUnique<XorShiftRandom>(static_cast<uint64>(FDateTime::Now().GetTicks()));
	Arena.K = velorne::DragonArena::KindOf(TCHAR_TO_UTF8(*BossFile));
	Arena.Seed = static_cast<unsigned>(FDateTime::Now().GetTicks() & 0xffffffu) | 1u;
	Brain = MakeUnique<boss::Cerveau>(*Def, *Random);
	// Arène provisoire : point fixe de l'ombre par phase, et quatre bornes à 8 m.
	Brain->PlacerArene(Vec2{0, 0}, {Vec2{-4, 4}, Vec2{-4, -4}}, {Vec2{8, 0}, Vec2{-8, 0}, Vec2{0, 8}, Vec2{0, -8}});
	if (UVelorneCombatSubsystem* Cs = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>())
		if (const velorne::AirBossRules* AB = Cs->GetAirBossRules())
			if (const velorne::AirBossDef* AD = AB->Find(TCHAR_TO_UTF8(*BossFile))) { AirLayer.Setup(*AD); bAirLayer = true; }
	Brain->SurToucheJoueur = [this](const boss::VolumeActif& V) {
		// boss à phases aériennes : un volume au sol n'atteint pas un héros haut (le souffle depuis le ciel, si)
		if (bAirLayer && !AirLayer.VolumesReach(HeroAltitude())) return;
		++HitsOnHero; LastHit = UTF8_TO_TCHAR(V.Pattern.c_str());
		// dégâts réels sur le héros : dégâts de la fiche × multiplicateur du temps, règle des couleurs (esquive, parade, garde)
		if (AVelorneCharacter* Hero = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0)))
			LastHit += TEXT(" : ") + Hero->ReceiveHit(BaseDamage * V.Degats, UTF8_TO_TCHAR(V.Couleur.c_str()), UTF8_TO_TCHAR(Def->Nom.c_str()));
		if (V.Source == "ombre") LastHit += TEXT(" (ombre)");
		LastHitTime = GetWorld()->GetTimeSeconds();
	};
}

void AVelorneBoss::Tick(float DeltaSeconds)
{
	AActor::Tick(DeltaSeconds);   // pas l'affichage du mannequin : le boss a le sien
	if (!Brain) return;
	UVelorneCombatSubsystem* Combat = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	APawn* Hero = UGameplayStatics::GetPlayerPawn(this, 0);
	const Vec2 HeroPos = Hero ? ToArena(Hero->GetActorLocation(), ArenaOrigin) : Vec2{};
	// coups du héros : la garde frontale (Grakhul) peut les bloquer selon d'où ils viennent
	if (Combat && CombatIndex != INDEX_NONE)
		for (double D : Combat->TakeNewDamage(CombatIndex)) Brain->InfligerAuBossDepuis(D * Arena.DamageTakenMult(), HeroPos);   // plongée de Néragor : 30 %
	if (Combat && CombatIndex != INDEX_NONE) Combat->SetTargetHp(CombatIndex, Brain->Pv(), Def->PvMax);   // une seule source de PV : le cerveau

	boss::VueJoueur View;
	if (Hero) View.Pos = HeroPos;
	Brain->Avancer(DeltaSeconds, View);

	float Z = ArenaOrigin.Z;
	Vec2 BodyPos = Brain->Position();
	if (bAirLayer)
	{
		AVelorneCharacter* HC = Cast<AVelorneCharacter>(Hero);
		const velorne::AirBossLayer::Out AO = AirLayer.Step(DeltaSeconds, Brain->Phase(), Brain->EtatCourant(), Brain->Position(), HeroPos, HeroAltitude());
		if (AO.HasPos) AirOffset = FVector2D(AO.Pos.X - BodyPos.X, AO.Pos.Y - BodyPos.Y);
		else AirOffset *= FMath::Exp(-3.f * DeltaSeconds);   // après la plongée, le corps rejoint le cerveau en douceur
		BodyPos = BodyPos + Vec2{AirOffset.X, AirOffset.Y};
		Z += static_cast<float>(AO.Altitude * 100.0);
		if (HC)
		{
			for (const auto& H : AO.Hits)
			{
				// plongée : parable (une parade parfaite cloue le boss au sol) ; colonne ascendante : esquivable
				const bool bDive = H.second == "Plongée";
				const FString R = HC->ReceiveHit(BaseDamage * H.first, bDive ? TEXT("jaune") : TEXT("bleu"), UTF8_TO_TCHAR(Def->Nom.c_str()));
				if (bDive && R == TEXT("parade") && AirLayer.OnParry()) HC->AddMessage(TEXT("Contre ! Le dragon est cloué au sol."), 2.5f);
				++HitsOnHero; LastHit = UTF8_TO_TCHAR(H.second.c_str()); LastHit += TEXT(" : ") + R; LastHitTime = GetWorld()->GetTimeSeconds();
			}
			for (const std::string& M : AO.Messages) HC->AddMessage(FString(UTF8_TO_TCHAR(Def->Nom.c_str())) + TEXT(" ") + UTF8_TO_TCHAR(M.c_str()), 2.f);
		}
		if (AO.Telegraph)   // annonce sans cercle : trait vertical vers le point d'impact et croix au sol
		{
			const FVector At = ToWorld(AO.TelegraphAt, ArenaOrigin, static_cast<float>(ArenaOrigin.Z) - 80.f);
			const float R = static_cast<float>(AO.TelegraphR * 100.0);
			const FColor C = AirLayer.M == velorne::AirBossLayer::Mode::DiveWindup ? FColor(255, 210, 40) : FColor(60, 140, 255);
			DrawDebugLine(GetWorld(), At - FVector(R, 0, 0), At + FVector(R, 0, 0), C, false, -1.f, 0, 4.f);
			DrawDebugLine(GetWorld(), At - FVector(0, R, 0), At + FVector(0, R, 0), C, false, -1.f, 0, 4.f);
			DrawDebugLine(GetWorld(), At, At + FVector(0, 0, AirLayer.M == velorne::AirBossLayer::Mode::DiveWindup ? (Z - At.Z) : 900.f), C, false, -1.f, 0, 3.f);
		}
	}
	SetActorLocation(ToWorld(BodyPos, ArenaOrigin, Z));
	if (Combat && CombatIndex != INDEX_NONE) Combat->SetTargetLocation(CombatIndex, GetActorLocation());   // les coups du héros visent le boss là où il est
	if (Combat && CombatIndex != INDEX_NONE) Combat->SetTargetAltitude(CombatIndex, bAirLayer ? static_cast<float>(AirLayer.Alt * 100.0) : 0.f);   // en vol : hors d'atteinte des effets au sol
	const Vec2 Dir = Brain->Direction();
	SetActorRotation(FRotator(0.f, FMath::RadiansToDegrees(FMath::Atan2(Dir.Y, Dir.X)), 0.f));

	UWorld* W = GetWorld();
	// mécaniques d'arène des dragons : déclenchées au début de chaque pattern
	if (Arena.K != velorne::DragonArena::Kind::None && Hero && Brain->EtatCourant() != boss::Etat::Mort)
	{
		const void* Cur = Brain->PatternCourant();
		if (Cur != LastPattern)
		{
			LastPattern = Cur;
			if (Brain->PatternCourant()) Arena.OnPattern(Brain->PatternCourant()->Nom, Brain->Phase(), HeroPos, Brain->Position(), Brain->Direction());
			else Arena.OnPatternEnd();
		}
		const velorne::DragonArena::Out AO = Arena.Step(DeltaSeconds, Brain->Phase(), HeroPos);
		AVelorneCharacter* HC = Cast<AVelorneCharacter>(Hero);
		if (HC)
		{
			for (const auto& Hit : AO.Hits) HC->GetHeroStateMutable().Health.Damage(BaseDamage * Hit.first);
			for (const std::string& M : AO.Messages) HC->AddMessage(UTF8_TO_TCHAR(M.c_str()), 2.f);
			if (AO.Push.Length() > 0.01) HC->AddActorWorldOffset(FVector(AO.Push.X, AO.Push.Y, 0.0) * 100.0 * DeltaSeconds, true);
		}
		for (const auto& S : Arena.Safe) DrawDebugCircle(W, ToWorld(S.At, ArenaOrigin, static_cast<float>(ArenaOrigin.Z) + 6.f), S.R * 100.f, 24, S.Name == "ombre" ? FColor(40, 40, 90) : FColor(150, 200, 255), false, -1.f, 0, 4.f, FVector(0, 1, 0), FVector(1, 0, 0), false);
		for (const auto& F : Arena.Fire) DrawDebugCircle(W, ToWorld(F.At, ArenaOrigin, static_cast<float>(ArenaOrigin.Z) + 6.f), F.R * 100.f, 20, FColor(255, 90, 20), false, -1.f, 0, 4.f, FVector(0, 1, 0), FVector(1, 0, 0), false);
		for (const auto& Zn : Arena.Zones) if (!Zn.Everywhere) DrawDebugCircle(W, ToWorld(Zn.At, ArenaOrigin, static_cast<float>(ArenaOrigin.Z) + 6.f), Zn.R * 100.f, 20, FColor::Red, false, -1.f, 0, 3.f, FVector(0, 1, 0), FVector(1, 0, 0), false);
	}
	const double T = Brain->Temps();
	for (const boss::VolumeActif& V : Brain->Volumes()) DrawVolume(W, V, ArenaOrigin, Z + 5.f, T >= V.Debut && T <= V.Fin);

	const FString Pattern = Brain->PatternCourant() ? UTF8_TO_TCHAR(Brain->PatternCourant()->Nom.c_str()) : TEXT("—");
	FString Label = FString::Printf(TEXT("%s  %.0f / %.0f PV  ·  phase %d  ·  %s  ·  %s"),
		UTF8_TO_TCHAR(Def->Nom.c_str()), Brain->Pv(), Def->PvMax, Brain->Phase(), UTF8_TO_TCHAR(boss::NomEtat(Brain->EtatCourant())), *Pattern);
	if (bAirLayer && AirLayer.M != velorne::AirBossLayer::Mode::Ground) Label += FString::Printf(TEXT("  ·  %s"), UTF8_TO_TCHAR(velorne::AirBossLayer::ModeName(AirLayer.M)));
	if (W->GetTimeSeconds() - LastHitTime < 1.5f) Label += FString::Printf(TEXT("\nTouché par %s  (coups reçus : %d)"), *LastHit, HitsOnHero);
	DrawDebugString(W, GetActorLocation() + FVector(0, 0, 240 + LabelOffset), Label, nullptr, FColor::White, 0.f, true);
	if (Brain->EtatCourant() == boss::Etat::Mort && !bBossRewarded)
	{
		bBossRewarded = true; Body->SetVisibility(false); Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		if (AVelorneCharacter* HeroChar = Cast<AVelorneCharacter>(UGameplayStatics::GetPlayerPawn(this, 0)))
			HeroChar->Reward(XpReward, FMath::RandRange(GoldMin, FMath::Max(GoldMin, GoldMax)));
		NotifyKill();
	}
}

double AVelorneBoss::HeroAltitude() const
{
	// hauteur du héros au-dessus du sol de l'arène (m) : centre du héros moins centre du boss posé au sol
	const APawn* Hero = UGameplayStatics::GetPlayerPawn(this, 0);
	return Hero ? FMath::Max(0.0, (Hero->GetActorLocation().Z - ArenaOrigin.Z) / 100.0) : 0.0;
}

int32 AVelorneBoss::CurrentPhase() const { return Brain ? Brain->Phase() : 0; }
