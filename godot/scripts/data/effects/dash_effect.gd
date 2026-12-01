## Déplacement du lanceur (ruée, téléportation, bond).
class_name DashEffect
extends EffectData
@export var distance_m: float = 4.0
@export var duration_s: float = 0.2
@export var invulnerable_s: float = 0.0
@export var teleport: bool = false
func kind() -> String: return "dash"
func _validate_extra(e: PackedStringArray) -> void:
	if distance_m <= 0.0: e.append("distance_m doit être > 0")
	if duration_s < 0.0 or invulnerable_s < 0.0: e.append("durée négative")
