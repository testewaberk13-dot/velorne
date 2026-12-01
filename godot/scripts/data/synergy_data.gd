## Synergie arme × magie (14 dans jeu3d : SYNERGIES), ex. « epee:feu » Lame ardente.
class_name SynergyData
extends Resource
const TRIGGERS := ["heavy", "charged", "hit", "parry", "combo3", "dodge", "kill", "crit", "block", "cast"]
@export var id: String = ""
@export var style: String = ""
@export var family: String = ""
@export var display_name: String = ""
@export var trigger: String = "hit"
@export var mana_cost: int = 0
@export var internal_cooldown_s: float = 0.0
@export_multiline var description: String = ""
@export var effects: Array[EffectData] = []
@export var extra: Dictionary = {}
func validate() -> PackedStringArray:
	var e := PackedStringArray()
	if id != style + ":" + family: e.append("id différent de style:famille")
	if not TRIGGERS.has(trigger): e.append("déclencheur inconnu : %s" % trigger)
	return e
