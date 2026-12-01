## Frappe en chaîne (éclair qui rebondit, chaînes qui relient plusieurs cibles).
class_name ChainEffect
extends EffectData
@export var jumps: int = 3
@export var jump_range_m: float = 4.0
## Part des dégâts conservée à chaque rebond (0..1).
@export var falloff: float = 0.8
func kind() -> String: return "chain"
func _validate_extra(e: PackedStringArray) -> void:
	if jumps < 1: e.append("jumps doit être ≥ 1")
	if jump_range_m <= 0.0: e.append("jump_range_m doit être > 0")
	if falloff < 0.0 or falloff > 1.0: e.append("falloff hors de 0..1")
