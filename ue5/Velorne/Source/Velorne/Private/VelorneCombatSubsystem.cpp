#include "VelorneCombatSubsystem.h"
#include "VelorneCombat.h"
#include "VelorneRandom.h"
#include "VelorneSkills.h"
#include "VelorneWeapons.h"
#include "VelorneArsenal.h"
#include "VelorneHero.h"
#include "VelorneProgression.h"
#include "VelorneTrajectory.h"
#include "VelorneAirEnemy.h"
#include "VelorneAirBoss.h"
#include "VelorneJsonFiles.h"
#include "Misc/Paths.h"
#include "Misc/DateTime.h"

DEFINE_LOG_CATEGORY_STATIC(LogVelorneCombat, Log, All);

// 1 unité Unreal = 1 cm ; le noyau de combat travaille en mètres sur le plan du sol (x, y).
static velorne::Vec2 ToGround(const FVector& L) { return velorne::Vec2{L.X / 100.0, L.Y / 100.0}; }

struct FVelorneCombatState
{
	velorne::XorShiftRandom Rng{static_cast<uint64>(FDateTime::Now().GetTicks())};
	velorne::CombatWorld World;
	velorne::SkillLibrary Skills;
	velorne::WeaponSystem Weapons;
	velorne::Arsenal Arsenal;
	bool bArsenal = false;
	velorne::TrajectoryRules Trajectories;
	velorne::AirEnemyRules AirEnemies;
	velorne::AirBossRules AirBosses;
	velorne::AirCoordinator AirCoord;
	bool bAirEnemies = false, bAirBosses = false;
	TMap<int32, int32> LogRead;   // cible → nombre d'entrées de journal déjà lues
	FVelorneCombatState() { World.Rng = &Rng; }
};

void UVelorneCombatSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	State = MakeShared<FVelorneCombatState>();
	const FString Dir = FPaths::Combine(VelorneFiles::DataDir(), TEXT("fiches"));
	velorne::Json Comp, Fam, Styles, Objets, Depart, Syn;
	if (VelorneFiles::Read(FPaths::Combine(Dir, TEXT("competences.json")), Comp) && VelorneFiles::Read(FPaths::Combine(Dir, TEXT("familles.json")), Fam))
		State->Skills.LoadJson(Comp, Fam);
	if (VelorneFiles::Read(FPaths::Combine(Dir, TEXT("styles.json")), Styles) && VelorneFiles::Read(FPaths::Combine(Dir, TEXT("objets.json")), Objets) &&
		VelorneFiles::Read(FPaths::Combine(Dir, TEXT("armes_depart.json")), Depart) && VelorneFiles::Read(FPaths::Combine(Dir, TEXT("synergies.json")), Syn) &&
		State->Weapons.LoadJson(Styles, Objets, Depart, Syn))
		State->Weapons.Equip("epee", State->World.Caster);
	{
		velorne::Json Ars;
		std::string Err;
		if (VelorneFiles::Read(FPaths::Combine(Dir, TEXT("arsenal.json")), Ars) && State->Arsenal.LoadJson(Ars, &Err)) { State->bArsenal = true; State->Arsenal.Equip("epee"); }
		else UE_LOG(LogVelorneCombat, Warning, TEXT("Arsenal : arsenal.json illisible (%s) — règles d'armes d'avant"), UTF8_TO_TCHAR(Err.c_str()));
	}
	{
		// combat aérien V1.0 : fichiers absents ou illisibles → comportement d'avant (aucune trajectoire, volants au sol)
		velorne::Json Tj, Ae, Ab; std::string Err;
		if (VelorneFiles::Read(FPaths::Combine(Dir, TEXT("trajectoires.json")), Tj) && State->Trajectories.LoadJson(Tj, &Err)) State->World.Trajectories = &State->Trajectories;
		else UE_LOG(LogVelorneCombat, Warning, TEXT("Trajectoires : trajectoires.json illisible (%s) — sorts d'avant en vol"), UTF8_TO_TCHAR(Err.c_str()));
		Err.clear();
		if (VelorneFiles::Read(FPaths::Combine(Dir, TEXT("aerien_ennemis.json")), Ae) && State->AirEnemies.LoadJson(Ae, &Err)) { State->bAirEnemies = true; State->AirCoord.MaxAttackers = State->AirEnemies.MaxAttackers; }
		else UE_LOG(LogVelorneCombat, Warning, TEXT("Volants : aerien_ennemis.json illisible (%s)"), UTF8_TO_TCHAR(Err.c_str()));
		Err.clear();
		if (VelorneFiles::Read(FPaths::Combine(Dir, TEXT("boss_aerien.json")), Ab) && State->AirBosses.LoadJson(Ab, &Err)) State->bAirBosses = true;
		else UE_LOG(LogVelorneCombat, Warning, TEXT("Boss aériens : boss_aerien.json illisible (%s)"), UTF8_TO_TCHAR(Err.c_str()));
		UE_LOG(LogVelorneCombat, Log, TEXT("Combat aérien : %d trajectoires, %d rôles de volants, %d boss à phases aériennes"),
			static_cast<int32>(State->Trajectories.Specs.size()), static_cast<int32>(State->AirEnemies.Roles.size()), static_cast<int32>(State->AirBosses.Bosses.size()));
	}
	velorne::FireSkills::Install(State->World, State->Skills.Find("F8"), State->Skills.Find("F9"));
	UE_LOG(LogVelorneCombat, Log, TEXT("Combat : %d compétences, %d familles, %d styles d'armes, arsenal %s (%d familles)"),
		static_cast<int32>(State->Skills.Skills.size()), static_cast<int32>(State->Skills.Families.size()), static_cast<int32>(State->Weapons.Styles.size()),
		State->bArsenal ? TEXT("chargé") : TEXT("absent"), static_cast<int32>(State->Arsenal.Families.size()));
}

void UVelorneCombatSubsystem::Deinitialize()
{
	State.Reset();
	Super::Deinitialize();
}

int32 UVelorneCombatSubsystem::AddTarget(const FVector& Location, double Hp, const TMap<FString, double>& Resistances, bool bBoss, bool bHeavy)
{
	velorne::CombatTarget T;
	T.Pos = ToGround(Location);
	T.Z = Location.Z / 100.0;   // hauteur : portée verticale des coups en vol
	T.Hp = Hp; T.MaxHp = Hp; T.IsBoss = bBoss; T.IsHeavy = bHeavy; T.RadiusM = 0.5;
	for (const TPair<FString, double>& R : Resistances) T.Resistances[TCHAR_TO_UTF8(*R.Key)] = R.Value;
	return State->World.AddTarget(T);
}

double UVelorneCombatSubsystem::Strike(int32 Target, const FVector& From, double Mult, bool bMagic, const FString& Element)
{
	if (Target < 0 || Target >= static_cast<int32>(State->World.Targets.size())) return 0.0;
	State->World.Caster.Pos = ToGround(From);
	return State->World.Strike(State->World.Targets[Target], Mult, bMagic, TCHAR_TO_UTF8(*Element));
}

void UVelorneCombatSubsystem::InnateHit(int32 Target, const FVector& From, double Mult, const FString& Status, int32 FamilyTier, const FString& Element)
{
	if (Target < 0 || Target >= static_cast<int32>(State->World.Targets.size())) return;
	State->World.Caster.Pos = ToGround(From);
	State->World.InnateHit(State->World.Targets[Target], Mult, TCHAR_TO_UTF8(*Status), FamilyTier, TCHAR_TO_UTF8(*Element), 120.0);
}

void UVelorneCombatSubsystem::Step(float DeltaSeconds)
{
	if (!State) return;
	State->World.Step(DeltaSeconds);
	State->Weapons.Physics(DeltaSeconds);
	velorne::CombatCaster& C = State->World.Caster;
	C.Mp = FMath::Min(C.MaxMp, C.Mp + 4.0 * DeltaSeconds);   // régénération du mana (ManaComponent de Godot : 4 par seconde)
}

double UVelorneCombatSubsystem::GetHp(int32 Target) const
{
	return (Target >= 0 && Target < static_cast<int32>(State->World.Targets.size())) ? State->World.Targets[Target].Hp : 0.0;
}

double UVelorneCombatSubsystem::GetMaxHp(int32 Target) const
{
	return (Target >= 0 && Target < static_cast<int32>(State->World.Targets.size())) ? State->World.Targets[Target].MaxHp : 0.0;
}

bool UVelorneCombatSubsystem::IsDead(int32 Target) const
{
	return (Target >= 0 && Target < static_cast<int32>(State->World.Targets.size())) ? State->World.Targets[Target].Dead : true;
}

TArray<double> UVelorneCombatSubsystem::TakeNewDamage(int32 Target)
{
	TArray<double> Out;
	int32& Read = State->LogRead.FindOrAdd(Target);
	int32 Seen = 0;
	for (const velorne::CombatLogEntry& L : State->World.Log)
	{
		if (L.Target != Target || L.Dmg <= 0.0) continue;
		if (Seen++ >= Read) Out.Add(L.Dmg);
	}
	Read = Seen;
	return Out;
}

void UVelorneCombatSubsystem::SetCasterStats(double Atk, double Mag, double Crit, double CritDmg)
{
	State->World.Caster.BaseAtk = Atk; State->World.Caster.BaseMag = Mag; State->World.Caster.Crit = Crit; State->World.Caster.CritDmg = CritDmg;
}

void UVelorneCombatSubsystem::ApplyProgression(double PhysBonus, double MagBonus, double MaxMana)
{
	velorne::CombatCaster& Cs = State->World.Caster;
	Cs.PhysMult = 1.0 + PhysBonus * velorne::Progression::ForceAffinity(State->Weapons.Current);
	Cs.MagMult = 1.0 + MagBonus;
	Cs.MaxMp = MaxMana; Cs.Mp = FMath::Min(Cs.Mp, Cs.MaxMp);
}

FString UVelorneCombatSubsystem::CastSkill(const FString& SkillId, const FVector& From, int32 Target, const FVector& AimPoint, float AimYawRad)
{
	const velorne::SkillDef* Sk = State->Skills.Find(TCHAR_TO_UTF8(*SkillId));
	if (!Sk) return TEXT("compétence inconnue");
	State->World.Caster.Pos = ToGround(From);
	velorne::CastContext Ctx;
	Ctx.Target = (Target >= 0 && Target < static_cast<int32>(State->World.Targets.size())) ? Target : -1;
	Ctx.HasTx = true; Ctx.Tx = ToGround(AimPoint); Ctx.A = AimYawRad;
	return FString(UTF8_TO_TCHAR(velorne::TryCast(State->World, State->Skills, *Sk, Ctx).c_str()));
}

int32 UVelorneCombatSubsystem::WeaponAttack(const FVector& From, float AimYawRad, bool bHeavy)
{
	velorne::WeaponSystem& W = State->Weapons;
	if (W.Styles.empty() || W.StartAttack(bHeavy) < 0) return -1;
	if (W.Style().Ranged) { W.Shoot(State->World, ToGround(From), AimYawRad, bHeavy); return 0; }   // arc : flèche (P1Arrow)
	if (W.Current == "katana" && bHeavy) return W.Iai(State->World, ToGround(From), AimYawRad);
	return W.MeleeHit(State->World, ToGround(From), AimYawRad, bHeavy, bHeavy ? W.HeavyMult() : 1.0);
}

void UVelorneCombatSubsystem::EquipStyle(const FString& StyleId)
{
	if (!State->Weapons.Styles.count(TCHAR_TO_UTF8(*StyleId))) return;
	State->Weapons.Equip(TCHAR_TO_UTF8(*StyleId), State->World.Caster);
	if (State->bArsenal) State->Arsenal.Equip(State->Weapons.Current);
}
void UVelorneCombatSubsystem::NextStyle()
{
	if (State->Weapons.Styles.empty()) return;
	State->Weapons.NextStyle(State->World.Caster);
	if (State->bArsenal) State->Arsenal.Equip(State->Weapons.Current);
}

velorne::Arsenal* UVelorneCombatSubsystem::GetArsenal() const { return (State && State->bArsenal) ? &State->Arsenal : nullptr; }
bool UVelorneCombatSubsystem::ArsenalEquipped() const { return State && State->bArsenal && State->Arsenal.Equipped(); }
void UVelorneCombatSubsystem::StepArsenal(velorne::HeroState& Hero, const velorne::ArsContext& Ctx, float DeltaSeconds)
{
	if (State && State->bArsenal) State->Arsenal.Step(DeltaSeconds, State->World, Hero, Ctx);
}
void UVelorneCombatSubsystem::SetTargetHarmless(int32 Target, bool bHarmless)
{
	if (Target >= 0 && Target < static_cast<int32>(State->World.Targets.size())) State->World.Targets[Target].Harmless = bHarmless;
}
void UVelorneCombatSubsystem::SetTargetWinding(int32 Target, bool bWinding)
{
	if (Target >= 0 && Target < static_cast<int32>(State->World.Targets.size())) State->World.Targets[Target].Winding = bWinding;
}
FString UVelorneCombatSubsystem::CurrentStyleId() const { return UTF8_TO_TCHAR(State->Weapons.Current.c_str()); }
TArray<FString> UVelorneCombatSubsystem::FamiliesOfTier(int32 Tier) const
{
	TArray<FString> Out;
	for (const auto& KV : State->Skills.Families) if (KV.second.Tier == Tier) Out.Add(UTF8_TO_TCHAR(KV.first.c_str()));
	return Out;
}
FString UVelorneCombatSubsystem::FamilyName(const FString& Family) const
{
	auto It = State->Skills.Families.find(TCHAR_TO_UTF8(*Family));
	return It == State->Skills.Families.end() ? Family : FString(UTF8_TO_TCHAR(It->second.DisplayName.c_str()));
}
FString UVelorneCombatSubsystem::FamilyDescription(const FString& Family) const
{
	auto It = State->Skills.Families.find(TCHAR_TO_UTF8(*Family));
	return It == State->Skills.Families.end() ? FString() : FString(UTF8_TO_TCHAR(It->second.Description.c_str()));
}
TArray<FString> UVelorneCombatSubsystem::LoadoutIds(const FString& Family) const
{
	TArray<FString> Out;
	for (const velorne::SkillDef* S : State->Skills.Loadout(TCHAR_TO_UTF8(*Family))) if (S) Out.Add(UTF8_TO_TCHAR(S->Id.c_str()));
	return Out;
}
FString UVelorneCombatSubsystem::CurrentStyleName() const { return State->Weapons.Styles.empty() ? FString() : FString(UTF8_TO_TCHAR(State->Weapons.Style().DisplayName.c_str())); }
TArray<FVector> UVelorneCombatSubsystem::GetProjectiles(float Z) const
{
	TArray<FVector> Out;
	for (const auto& S : State->World.Spells)
		if (S && !S->Dead && !S->IsTrajectory()) Out.Add(FVector(S->Pos.X * 100.0, S->Pos.Y * 100.0, Z));   // trajectoires : traînées 3D à part
	return Out;
}

void UVelorneCombatSubsystem::SetTargetLocation(int32 Target, const FVector& Location)
{
	if (Target >= 0 && Target < static_cast<int32>(State->World.Targets.size())) { State->World.Targets[Target].Pos = ToGround(Location); State->World.Targets[Target].Z = Location.Z / 100.0; }
}

void UVelorneCombatSubsystem::SetTargetHp(int32 Target, double Hp, double MaxHp)
{
	if (Target < 0 || Target >= static_cast<int32>(State->World.Targets.size())) return;
	velorne::CombatTarget& T = State->World.Targets[Target];
	T.MaxHp = MaxHp; T.Hp = Hp; T.Dead = Hp <= 0.0;
}

void UVelorneCombatSubsystem::GetTargetStatus(int32 Target, double& Stun, double& Root, double& Slow) const
{
	Stun = Root = Slow = 0.0;
	if (Target < 0 || Target >= static_cast<int32>(State->World.Targets.size())) return;
	const velorne::CombatTarget& T = State->World.Targets[Target];
	Stun = T.Stun; Root = T.RootT; Slow = T.SlowT;
}

void UVelorneCombatSubsystem::DamageFromAlly(int32 Target, double Damage, float SlowSeconds)
{
	if (Target < 0 || Target >= static_cast<int32>(State->World.Targets.size())) return;
	velorne::CombatTarget& T = State->World.Targets[Target];
	if (T.Dead) return;
	State->World.Damage(T, Damage, false, velorne::Vec2{0, 0}, 0.0, 0.0, "physique");
	if (SlowSeconds > 0.f) T.SlowT = FMath::Max<double>(T.SlowT, SlowSeconds);
}

int32 UVelorneCombatSubsystem::TargetCount() const { return static_cast<int32>(State->World.Targets.size()); }

FVector UVelorneCombatSubsystem::TargetLocation(int32 Target) const
{
	if (Target < 0 || Target >= static_cast<int32>(State->World.Targets.size())) return FVector::ZeroVector;
	const velorne::Vec2 P = State->World.Targets[Target].Pos;
	return FVector(P.X * 100.0, P.Y * 100.0, 0.0);
}

FString UVelorneCombatSubsystem::GetStyleId() const { return UTF8_TO_TCHAR(State->Weapons.Current.c_str()); }
float UVelorneCombatSubsystem::GetUlt() const { return static_cast<float>(State->World.Caster.Ult); }
float UVelorneCombatSubsystem::DodgeCostMult() const
{
	const double Legacy = State->Weapons.Styles.empty() ? 1.0 : State->Weapons.DodgeCostMult();   // dagues économes, bouclier plus lourd…
	return static_cast<float>(Legacy * (ArsenalEquipped() ? State->Arsenal.DodgeCostMult() : 1.0));
}
void UVelorneCombatSubsystem::SetMana(float Mp) { State->World.Caster.Mp = FMath::Clamp<double>(Mp, 0.0, State->World.Caster.MaxMp); }

float UVelorneCombatSubsystem::GetMana() const { return static_cast<float>(State->World.Caster.Mp); }
float UVelorneCombatSubsystem::GetMaxMana() const { return static_cast<float>(State->World.Caster.MaxMp); }

float UVelorneCombatSubsystem::GetCooldown(const FString& SkillId) const
{
	auto It = State->World.Caster.Cooldowns.find(TCHAR_TO_UTF8(*SkillId));
	return It == State->World.Caster.Cooldowns.end() ? 0.f : static_cast<float>(It->second);
}

void UVelorneCombatSubsystem::OnDodge(const FVector& From, const FVector& DodgeVelocity)
{
	State->World.Caster.Pos = ToGround(From);
	State->World.Caster.DodgeVel = velorne::Vec2{DodgeVelocity.X / 100.0, DodgeVelocity.Y / 100.0};
	velorne::FireSkills::OnDodge(State->World);
}

float UVelorneCombatSubsystem::GuardMult() const
{
	if (ArsenalEquipped()) return static_cast<float>(State->Arsenal.GuardMult());
	return State->Weapons.Styles.empty() ? 0.3f : static_cast<float>(State->Weapons.GuardMult());
}
float UVelorneCombatSubsystem::ParryWindow() const
{
	if (ArsenalEquipped()) return static_cast<float>(State->Arsenal.PerfectWindow());
	return State->Weapons.Styles.empty() ? 0.2f : static_cast<float>(State->Weapons.ParryWindow());
}

void UVelorneCombatSubsystem::SetCasterAir(bool bAirborne, float CenterZ, float FloorZ)
{
	if (!State) return;
	velorne::CombatCaster& C = State->World.Caster;
	C.Airborne = bAirborne; C.Z = CenterZ / 100.0; C.FloorZ = FloorZ / 100.0;
}

void UVelorneCombatSubsystem::SetTargetAltitude(int32 Target, float AltitudeCm)
{
	if (State && Target >= 0 && Target < static_cast<int32>(State->World.Targets.size())) State->World.Targets[Target].Alt = AltitudeCm / 100.0;
}

void UVelorneCombatSubsystem::GetTrajectoryTrails(TArray<FVector>& Heads, TArray<FVector>& Tails) const
{
	Heads.Reset(); Tails.Reset();
	if (!State) return;
	for (const auto& S : State->World.Spells)
		if (S && S->IsTrajectory())
			for (const velorne::TrajShot& Sh : static_cast<const velorne::TrajSpell*>(S.get())->Shots)
				if (!Sh.Done)
				{
					Heads.Add(FVector(Sh.Pos.X, Sh.Pos.Y, Sh.Pos.Z) * 100.0);
					const velorne::Vec3 Back = Sh.Pos - Sh.Vel.Normalized() * 0.9;   // traînée de 90 cm derrière la tête
					Tails.Add(FVector(Back.X, Back.Y, Back.Z) * 100.0);
				}
}

const velorne::AirEnemyRules* UVelorneCombatSubsystem::GetAirEnemyRules() const { return (State && State->bAirEnemies) ? &State->AirEnemies : nullptr; }
const velorne::AirBossRules* UVelorneCombatSubsystem::GetAirBossRules() const { return (State && State->bAirBosses) ? &State->AirBosses : nullptr; }
velorne::AirCoordinator* UVelorneCombatSubsystem::GetAirCoordinator() const { return State ? &State->AirCoord : nullptr; }
