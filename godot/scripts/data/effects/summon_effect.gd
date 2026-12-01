## Invocation (créature alliée, ombre, construction). uses_slot = passe par SummonSlotManager (règle M-01 / C-09 : 60 s par emplacement libéré).
class_name SummonEffect
extends EffectData
@export var summon_id: String = ""
@export var count: int = 1
@export var lifetime_s: float = 0.0
@export var uses_slot: bool = false
func kind() -> String: return "summon"
func _validate_extra(e: PackedStringArray) -> void:
	if summon_id == "": e.append("summon_id vide")
	if count < 1: e.append("count doit être ≥ 1")
	if lifetime_s < 0.0: e.append("lifetime_s négatif")
