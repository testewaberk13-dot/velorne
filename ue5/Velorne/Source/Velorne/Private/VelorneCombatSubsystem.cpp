#include "VelorneCombatSubsystem.h"
#include "VelorneCombat.h"
#include "VelorneRandom.h"

// 1 unité Unreal = 1 cm ; le noyau de combat travaille en mètres sur le plan du sol (x, y).
static velorne::Vec2 ToGround(const FVector& L) { return velorne::Vec2{L.X / 100.0, L.Y / 100.0}; }

struct FVelorneCombatState
{
	velorne::XorShiftRandom Rng{static_cast<uint64>(FDateTime::Now().GetTicks())};
	velorne::CombatWorld World;
	TMap<int32, int32> LogRead;   // cible → nombre d'entrées de journal déjà lues
	size_t LogCursor = 0;
	FVelorneCombatState() { World.Rng = &Rng; }
};

void UVelorneCombatSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	State = MakeShared<FVelorneCombatState>();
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

void UVelorneCombatSubsystem::Step(float DeltaSeconds) { if (State) State->World.Step(DeltaSeconds); }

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
