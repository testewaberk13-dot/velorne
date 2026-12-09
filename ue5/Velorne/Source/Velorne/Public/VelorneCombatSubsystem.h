// Pont entre Unreal et le noyau de combat de Vélorne (Core/VelorneCombat.h, testé contre Godot).
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "VelorneCombatSubsystem.generated.h"

struct FVelorneCombatState;   // contient velorne::CombatWorld (défini dans le .cpp)
namespace velorne { class Arsenal; struct HeroState; struct ArsContext; struct AirEnemyRules; struct AirBossRules; struct AirCoordinator; struct TrajShot; }

UCLASS()
class VELORNE_API UVelorneCombatSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	/** Enregistre une cible (PV, résistances par élément) ; renvoie son indice. */
	int32 AddTarget(const FVector& Location, double Hp, const TMap<FString, double>& Resistances, bool bBoss, bool bHeavy);
	/** Coup du héros sur une cible (formule du jeu : atk ou mag × multiplicateur × hasard 0,9–1,1, critique, résistances). */
	double Strike(int32 Target, const FVector& From, double Mult, bool bMagic, const FString& Element);
	/** Frappe innée d'une famille (rareté) + effet d'état (burn, slow, root, stun). */
	void InnateHit(int32 Target, const FVector& From, double Mult, const FString& Status, int32 FamilyTier, const FString& Element);
	/** Avance le temps du combat (brûlures, états). */
	void Step(float DeltaSeconds);

	double GetHp(int32 Target) const;
	double GetMaxHp(int32 Target) const;
	bool IsDead(int32 Target) const;
	/** Derniers dégâts infligés à la cible depuis l'appel précédent (pour l'affichage). */
	TArray<double> TakeNewDamage(int32 Target);

	/** Statistiques du héros (à terme : attributs du Gameplay Ability System). */
	void SetCasterStats(double Atk, double Mag, double Crit, double CritDmg);
	/** Progression V1.0 : bonus de Force (selon l'affinité de l'arme équipée), bonus de Magie, mana maximum. */
	void ApplyProgression(double PhysBonus, double MagBonus, double MaxMana);

	// ---- magies (39 familles, 402 compétences) et armes (7 styles), règles testées contre Godot
	/** Lance une compétence (mana, recharge, ultime). Renvoie "" si lancée, sinon la raison du refus. */
	FString CastSkill(const FString& SkillId, const FVector& From, int32 Target, const FVector& AimPoint, float AimYawRad);
	/** Coup d'arme (léger ou lourd) depuis « From » vers l'angle donné. Renvoie le nombre de cibles touchées, -1 si refusé. */
	int32 WeaponAttack(const FVector& From, float AimYawRad, bool bHeavy);
	void EquipStyle(const FString& StyleId);
	void NextStyle();
	FString CurrentStyleName() const;
	FString CurrentStyleId() const;
	/** Familles de magie d'une rareté (1 à 5), nom affiché, description, et les 10 compétences équipables (9 + ultime). */
	TArray<FString> FamiliesOfTier(int32 Tier) const;
	FString FamilyName(const FString& Family) const;
	FString FamilyDescription(const FString& Family) const;
	TArray<FString> LoadoutIds(const FString& Family) const;
	float GetMana() const;
	float GetMaxMana() const;
	float GetCooldown(const FString& SkillId) const;
	/** Esquive (flammes de Cœur du volcan) : direction de l'esquive au sol. */
	void OnDodge(const FVector& From, const FVector& DodgeVelocity);
	float GuardMult() const;
	/** Projectiles actifs (flèches, sorts) en coordonnées du monde, à la hauteur donnée. */
	TArray<FVector> GetProjectiles(float Z) const;
	/** Une cible qui se déplace (ennemi, boss) met à jour sa position dans le combat. */
	void SetTargetLocation(int32 Target, const FVector& Location);
	/** Fixe les PV d'une cible (boss : ses PV viennent de son cerveau). */
	void SetTargetHp(int32 Target, double Hp, double MaxHp);
	/** Dégâts directs d'un allié (créature invoquée) sur une cible ; ralentissement facultatif (s). */
	void DamageFromAlly(int32 Target, double Damage, float SlowSeconds = 0.f);
	int32 TargetCount() const;
	FVector TargetLocation(int32 Target) const;
	/** États d'une cible (étourdie, enracinée, ralentie : secondes restantes). */
	void GetTargetStatus(int32 Target, double& Stun, double& Root, double& Slow) const;
	FString GetStyleId() const;
	float GetUlt() const;
	float DodgeCostMult() const;
	void SetMana(float Mp);
	float ParryWindow() const;

	// ---- Arsenal V1 : 7 familles d'armes des dossiers du créateur (katana, épée, épée lourde, dagues, lance, faux, bouclier)
	/** Arsenal (combos, maîtrise, arbres) ; null si les données n'ont pas pu être chargées. */
	velorne::Arsenal* GetArsenal() const;
	/** Vrai si l'arme équipée suit les dossiers (l'arc garde ses règles d'avant). */
	bool ArsenalEquipped() const;
	/** Avance l'arsenal (préparation, frappe, récupération, combos) avec la position et la visée du héros. */
	void StepArsenal(velorne::HeroState& Hero, const velorne::ArsContext& Ctx, float DeltaSeconds);
	/** Mannequin d'entraînement (maîtrise réduite) ; ennemi qui arme une attaque (interception). */
	void SetTargetHarmless(int32 Target, bool bHarmless);
	void SetTargetWinding(int32 Target, bool bWinding);

	// ---- Combat aérien V1.0 (deuxième partie) : trajectoires d'énergie, ennemis volants, phases aériennes des boss
	/** Le héros vole (trajectoires aériennes, effets centrés sur lui en 3D) ; hauteur de son centre et du sol (cm). */
	void SetCasterAir(bool bAirborne, float CenterZ, float FloorZ);
	/** Hauteur d'une cible au-dessus du sol (cm) : les effets posés au sol n'atteignent pas une cible volant haut. */
	void SetTargetAltitude(int32 Target, float AltitudeCm);
	/** Projectiles des sorts à trajectoire : position actuelle et position précédente (cm), pour dessiner les traînées. */
	void GetTrajectoryTrails(TArray<FVector>& Heads, TArray<FVector>& Tails) const;
	const velorne::AirEnemyRules* GetAirEnemyRules() const;
	const velorne::AirBossRules* GetAirBossRules() const;
	/** Jetons d'assaut partagés par les volants de ce monde (essaim : assauts simultanés limités). */
	velorne::AirCoordinator* GetAirCoordinator() const;

private:
	TSharedPtr<FVelorneCombatState> State;
};
