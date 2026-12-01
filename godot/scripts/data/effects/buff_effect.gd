## Renforcement ou affaiblissement temporaire d'une statistique (lanceur ou cibles).
class_name BuffEffect
extends EffectData
const STATS := ["atk", "mag", "def", "spd", "crit", "regen_hp", "regen_mp", "shield", "haste", "lifesteal"]
@export var stat: String = "atk"
## Valeur relative (0,2 = +20 %) sauf pour shield (points absorbés).
@export var amount: float = 0.2
@export var duration_s: float = 5.0
@export var on_self: bool = true
func kind() -> String: return "buff"
func _validate_extra(e: PackedStringArray) -> void:
	if not STATS.has(stat): e.append("statistique inconnue : %s" % stat)
	if duration_s <= 0.0: e.append("duration_s doit être > 0")
