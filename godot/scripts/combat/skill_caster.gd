## Lancement d'une compétence : recharge, coût en mana (castInnate) ou jauge d'ultime (castGrimUlt), puis
## exécution par la famille. Seules les familles traduites sont lançables (Feu en G-04).
class_name SkillCaster
extends RefCounted

const TRANSLATED := {"feu": true}

## Renvoie "" si le sort est lancé, sinon la raison du refus.
static func try_cast(w: CombatWorld, skill: SkillData, ctx: Dictionary, slot_key: String = "") -> String:
	var c := w.caster
	if not TRANSLATED.has(skill.family) and not ResourceLoader.exists("res://data/res/familles/%s.tres" % skill.family): return "famille inconnue : " + skill.family
	if skill.is_ultimate:
		if c.ult < 100.0: return "ultime pas encore chargé"
		c.ult = 0.0
	else:
		var key := slot_key if slot_key != "" else skill.id
		if float(c.cooldowns.get(key, 0.0)) > 0.0: return "en recharge"
		var cost := roundf(skill.mana_cost * (0.85 if c.mana_thrift else 1.0))
		if c.mp < cost: return "pas assez de mana"
		c.mp -= cost
		c.cooldowns[key] = skill.cooldown_s * (0.5 if c.has_buff("cdr", w.time) else 1.0)
	match skill.family:
		"feu": FireSkills.cast(w, skill, ctx)
		_: FamilySpells.cast(w, skill, ctx)   # P7 : archétypes par rôle pour les autres familles
	return ""
