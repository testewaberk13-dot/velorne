// Arsenal V1 : les sept familles d'armes des dossiers du créateur (09/12/2026), indépendant d'Unreal.
// Katana, épée classique, épée lourde, dagues, lance, faux, bouclier. Données : Content/Data/fiches/arsenal.json
// (générées par ue5/outils_dev/generer_arsenal.py). L'arc garde ses règles d'avant (WeaponSystem).
//
// Ce que fait ce module :
// - attaques en quatre étapes (préparation, frappe active, récupération, transition) ; coût d'endurance débité une seule fois ;
// - combos par jetons (L, H, C, R, A, J et contextes D, P, V, B, G) avec mémoire tampon d'une entrée ;
// - multiplicateurs de la Partie XII du dossier Katana (légère 0,80, combo 0,90, finale 1,10, lourde 1,50, chargée 1,90,
//   riposte 1,35, aérienne 1,20) ; la Force est appliquée une seule fois, par CombatCaster::PhysMult ;
// - mécaniques signature : dégainage et deux prises (katana), rythme croisé (dagues), ligne de contrôle et interception (lance),
//   inertie circulaire (faux), inertie et engagement (épée lourde), défense active et catégories de bouclier ;
// - pression sur la garde des ennemis (déséquilibre ; un boss n'est jamais renversé automatiquement) ;
// - maîtrise par arme (5 rangs, anti-abus), arbres de techniques (3 branches × 6), technique spéciale équipée.
#pragma once
#include "VelorneCombat.h"
#include "VelorneJson.h"
#include <deque>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace velorne {

struct HeroState;
struct Progression;

enum class ArsType { Leger, Lourd, Charge, Course, Esquive, Aerien, Riposte, Degainage, Special };
enum class ArsShape { Arc, Line, Circle };

struct ArsAttack {
	std::string Id, Name, Hand, Config = "*", Stance = "neutre";
	ArsType Type = ArsType::Leger;
	ArsShape Shape = ArsShape::Arc;
	std::vector<std::string> Tags;
	double Startup = 0.12, Active = 0.08, Recovery = 0.26, Window = 0.23, Mult = 0.8, Reach = 1.4, HalfArc = 1.0, Width = 0.7;
	double Knockback = 110, Stun = 0, Pressure = 10, Lunge = 0;
	int Hits = 1, Sens = 0;
	bool Has(const std::string& Tag) const;
	static const char* TypeName(ArsType T);
};

struct ArsCombo {
	std::string Id, Name, Category, Node, Config = "*";
	int Rank = 1;
	std::vector<std::string> Tokens, Attacks;   // Attacks[i] vide pour un jeton de contexte
};

struct ArsTechnique {
	std::string Id, Name, Text, Attack, Buff;
	int Rank = 2;
	double Cost = 20, Cooldown = 8, BuffTime = 0;
	bool RiposteOnly = false;
};

struct ArsNode {
	std::string Id, Name, Text, Branch, Requires;
	int Rank = 1, Cost = 1;
	std::vector<std::string> Effects;
};

struct ArsShield { std::string Id, Name; double BlockTaken = 0.3, Stability = 90, Perfect = 0.13, Normal = 0.26, GuardMove = 0.65; };

struct ArsFamily {
	std::string Id, Name, Identity, Signature, Strengths, Weaknesses, Secondary;
	double ForceAffinity = 0.7, Length = 1.4;
	double Perfect = 0.12, Normal = 0.25, ParryRecovery = 0.45, GuardMult = 0.35, GuardMove = 0.45;
	std::map<std::string, double> Costs;
	std::vector<std::string> Ranks, Branches, Configs;
	std::vector<ArsAttack> Attacks;
	std::vector<ArsCombo> Combos;
	std::vector<ArsTechnique> Techniques;
	std::vector<ArsNode> Nodes;
	std::map<std::string, ArsShield> Shields;
	std::map<std::string, std::string> ShieldItems;   // objet -> catégorie
	const ArsAttack* Attack(const std::string& Key) const;
	const ArsTechnique* Technique(const std::string& Key) const;
	const ArsNode* Node(const std::string& Key) const;
};

struct ArsMastery {
	double Xp = 0;
	std::set<std::string> Nodes;
	std::string Technique;
	std::deque<std::string> RecentAttacks, RecentCombos;   // anti-abus (non sauvegardé)
};

struct ArsEvent {
	enum class K { Start, Hit, Combo, Message, Rank };
	K Kind = K::Message;
	std::string Text, Id;
	double Duration = 0, Lunge = 0, LungeTime = 0;
	int Count = 0;
	bool Heavy = false;
};

struct ArsContext { Vec2 Pos; double Aim = 0; bool Airborne = false, Sprinting = false; double Z = 0; double VerticalReach = 2.5; };

class Arsenal {
public:
	// ---- données
	std::map<std::string, ArsFamily> Families;
	std::vector<std::string> Order;
	std::vector<double> Thresholds{0, 300, 900, 2000, 4500};
	std::map<std::string, double> CommonCosts;
	double RiposteWindow = 0.30, ChainTimeout = 0.60, ChargeMin = 0.30, ChargeFull = 1.10;
	double DrawConcentrated = 0.35, DrawPerfectFrom = 0.90, DrawPerfectTo = 1.05;
	static constexpr double DodgeTokenTime = 0.5, BlockTokenTime = 0.6, ContextFromStart = 0.5;

	bool LoadJson(const Json& J, std::string* Error = nullptr);
	bool Load(const std::string& Path, std::string* Error = nullptr);

	// ---- état
	std::string Current;                         // famille équipée ("" : arc ou style sans dossier)
	std::map<std::string, ArsMastery> Mastery;
	bool TwoHanded = true;                       // katana : prise à deux mains (V2.1 : les deux configurations)
	bool DrawStance = false;                     // katana : posture de dégainage libre (V2.1)
	std::string ShieldCategory = "rond";
	int SkillPointsSpent = 0;
	std::map<std::string, double> Buffs;         // rempart, forteresse, mur, gardien : secondes restantes
	std::map<std::string, double> Cooldowns;     // techniques

	bool Equipped() const { return Families.count(Current) > 0; }
	const ArsFamily* Family() const;
	void Equip(const std::string& StyleId);
	bool SetShieldItem(const std::string& ItemId);

	// ---- maîtrise et arbres
	int Rank(const std::string& Fam) const;                 // 1 à 5
	double RankProgress(const std::string& Fam) const;      // 0 à 1 vers le rang suivant
	std::string RankName(const std::string& Fam) const;
	bool Owns(const std::string& Fam, const std::string& Node) const;
	/** Points de compétence disponibles : points du personnage + rythme provisoire (1 par niveau gagné) − dépensés. */
	int SkillPointsAvailable(const Progression& P) const;
	/** Achète un nœud ; renvoie "" ou la raison du refus. */
	std::string BuyNode(const std::string& Fam, const std::string& Node, const Progression& P);
	std::string NodeStatus(const std::string& Fam, const ArsNode& N, const Progression& P) const;
	bool ComboAvailable(const ArsFamily& F, const ArsCombo& C) const;
	std::vector<const ArsTechnique*> Techniques(const std::string& Fam) const;   // disponibles (rang atteint)
	const ArsTechnique* EquippedTechnique() const;
	bool EquipTechnique(const std::string& Id);

	// ---- commandes (renvoient "" si acceptées, sinon la raison)
	std::string Light(HeroState& H, const ArsContext& C);
	void HeavyDown(const ArsContext& C);
	std::string HeavyUp(HeroState& H, const ArsContext& C);
	std::string Special(HeroState& H, const ArsContext& C);
	std::string ToggleGrip();
	std::string ToggleDraw();
	bool Charging() const { return bCharging; }
	double ChargeTime() const { return ChargeT; }

	bool CanDodge() const;
	void OnDodge();
	bool CanGuard() const;
	bool CanAttackFromGuard() const { return RiposteT > 0.0; }
	/** Résultat d'un coup reçu par le héros : parade, parade_normale, deviation, garde, garde_brisee, touche. */
	void OnDefense(const std::string& Result);
	bool Busy() const { return Phase != Ph::Idle; }
	bool Pending() const { return !Buffered.empty() || SwitchT > 0.0; }   // entrée en attente ou changement de prise/posture

	// ---- paramètres défensifs de la famille équipée (bonus des nœuds compris)
	double PerfectWindow() const;
	double NormalWindow() const;
	double ParryRecovery() const;
	double GuardMult() const;
	double GuardMove() const;
	double ParryCostMult() const;
	double GuardCostMult() const;
	double DodgeCostMult() const;
	bool ShieldMode() const { return Current == "bouclier"; }
	const ArsShield* Shield() const;
	double StabilityMax() const;
	double StabilityRegenMult() const;
	double MoveMult() const;     // déplacement pendant une attaque ou en posture
	double HeroDamageTakenMult() const;   // coup de protection du bouclier

	// ---- boucle
	void Step(double Dt, CombatWorld& W, HeroState& H, const ArsContext& C);
	std::vector<ArsEvent> TakeEvents();
	const ArsAttack* CurrentAttack() const { return Cur; }
	std::string HudLine() const;
	double Momentum = 0;          // faux : élan (0 à 1)
	int Alternations = 0;         // dagues : alternances successives des mains
	std::string LastCombo;        // dernier combo accompli (affichage)

	Json Save() const;
	void LoadSave(const Json& J);

	// ---- calculs exposés aux tests
	enum class Ph { Idle, Startup, Active, Recovery };
	Ph Phase = Ph::Idle;
	std::vector<std::string> History;
	double EffectiveMult(const ArsAttack& A, const CombatTarget* T, const ArsContext& C) const;
	double LanceZoneMult(const ArsAttack& A, double DistM) const;
	int DrawLevel = 0;            // dernier dégainage chargé : 1 rapide, 2 concentré, 3 parfait
	double NodeSum(const std::string& Kind, const ArsAttack* A) const;   // somme des effets « kind:tag:valeur » applicables
	double NodeValue(const std::string& Kind) const;                     // somme des effets « kind:valeur »
	bool NodeFlag(const std::string& Kind) const;
	double NodeSumTag(const std::string& Kind, const std::string& Tag) const;   // effets « kind:tag:valeur » de cette étiquette exacte

private:
	std::string Press(const std::string& Token, HeroState& H, const ArsContext& C, double Charge);
	std::string Start(const ArsAttack& A, HeroState& H, const ArsContext& C, bool ComboEnd, const std::string& ComboName, double ChargeK, bool FromTechnique);
	const ArsAttack* Resolve(const ArsFamily& F, const std::string& Token, bool& ComboEnd, std::string& ComboName, std::vector<std::string>& NewHistory) const;
	const ArsAttack* Fallback(const ArsFamily& F, const std::string& Token) const;
	void ResolveHit(CombatWorld& W, HeroState& H, const ArsContext& C);
	void Gain(const std::string& Fam, double Xp, bool Harmless);
	void PushContext(const std::string& Token, double Time);
	double Cost(const ArsAttack& A) const;
	void Event(ArsEvent::K K, const std::string& Text, const std::string& Id = "");
	void EndChain();

	const ArsAttack* Cur = nullptr;
	ArsAttack Scratch;            // attaque modifiée (prise, dégainage, nœuds)
	const CombatWorld* LastWorld = nullptr;
	double TechCostOverride = -1.0, SwitchT = 0;
	double PhaseT = 0, ChainT = 0, ContextT = 0, RiposteT = 0, ChargeT = 0, MsgCd = 0;
	int HitsDone = 0, Rafale = 0, LastSens = 0;
	char LastHand = 0;
	bool bCharging = false, bComboEnd = false, bRiposte = false, bConnected = false, bFromTechnique = false;
	std::string CurCombo, Buffered;
	double BufferedCharge = 0;
	std::map<int, double> Pressure, PressureT;
	std::vector<ArsEvent> Events;
	std::string PrevAttackId;
	bool PrevCircleHeavy = false;
};

} // namespace velorne
