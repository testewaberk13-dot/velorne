// Magies de Vélorne, indépendantes d'Unreal :
//  - famille Feu : les 10 compétences traduites exactement de jeu3d (godot/scripts/combat/families/fire_skills.gd) ;
//  - 38 autres familles : archétypes tirés du rôle de chaque compétence (family_spells.gd) ;
//  - lancement : mana, recharge, ultime (skill_caster.gd).
// Les nombres viennent des fiches de données (Content/Data/fiches/competences.json, familles.json).
#pragma once
#include "VelorneCombat.h"
#include "VelorneJson.h"
#include <map>
#include <string>
#include <vector>

namespace velorne {

struct SkillDef {
	std::string Id, Family, Role, Description, Mechanic;
	int ManaCost = 0;
	double CooldownS = 0;
	bool IsUltimate = false;
	Json Effects;   // tableau des effets typés (champs + extra.role)
	// Paramètre d'un effet (comme FireSkills.prm) : champ de l'effet, sinon extra[key], sinon défaut.
	Json Prm(const std::string& role, const std::string& key, const Json& def = Json()) const;
	double P(const std::string& role, const std::string& key) const { return Prm(role, key, 0.0).ToFloat(); }
};

struct FamilyDef { std::string Id, Element, DisplayName, Description; int Tier = 1; std::vector<std::string> Skills; };

class SkillLibrary {
public:
	std::map<std::string, SkillDef> Skills;
	std::map<std::string, FamilyDef> Families;
	bool Load(const std::string& fichesDir, std::string* error = nullptr);   // competences.json + familles.json
	void LoadJson(const Json& competences, const Json& familles);
	const SkillDef* Find(const std::string& id) const;
	std::string ElementOf(const std::string& family) const;
	int TierOf(const std::string& family) const;
	std::vector<const SkillDef*> Loadout(const std::string& family) const;   // 9 compétences + l'ultime en 10e
};

struct CastContext {
	int Target = -1;          // indice de la cible visée, ou -1
	bool HasTx = false; Vec2 Tx;   // point visé au sol
	double A = 0;             // angle de visée (radians, plan du sol)
};

namespace FireSkills {
	constexpr int Tier = 1;
	double Base(CombatWorld& w, double pw, double k);
	void FireHit(CombatWorld& w, CombatTarget& e, double mult, double kb, double stun = 0, bool noBurn = false, bool noProc = false);
	int FireArea(CombatWorld& w, Vec2 p, double r, double mult, double kb, double stun = 0, bool noProc = false);
	SpellInstance* Cast(CombatWorld& w, const SkillDef& skill, const CastContext& ctx);
	// Branche les effets « au coup » de Fourreau solaire (F8) et Cœur du volcan (F9) sur le monde de combat.
	void Install(CombatWorld& w, const SkillDef* f8, const SkillDef* f9);
	void OnDodge(CombatWorld& w);
	bool LineClear(CombatWorld& w, Vec2 a, Vec2 b);
}

namespace FamilySpells {
	std::string Archetype(const SkillDef& sk);
	std::string StatusOf(const SkillDef& sk, const std::string& element);
	double Power(const SkillDef& sk);
	SpellInstance* Cast(CombatWorld& w, const SkillLibrary& lib, const SkillDef& sk, const CastContext& ctx);
	/** Combat aérien : trajectoire d'énergie si le lanceur vole ou vise une cible en hauteur ; sinon nullptr. */
	SpellInstance* CastAerial(CombatWorld& w, const SkillLibrary& lib, const SkillDef& sk, const CastContext& ctx);
}

// Lance une compétence : "" si lancée, sinon la raison du refus (comme SkillCaster.try_cast).
std::string TryCast(CombatWorld& w, const SkillLibrary& lib, const SkillDef& skill, const CastContext& ctx, const std::string& slotKey = "");

std::string LowerUtf8(const std::string& s);   // minuscules, lettres accentuées françaises comprises

} // namespace velorne
