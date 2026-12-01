## Projectile(s) : boule, lance, flèche, salve.
class_name ProjectileEffect
extends EffectData
@export var speed_mps: float = 10.0
@export var range_m: float = 10.0
@export var count: int = 1
@export var spread_deg: float = 0.0
## Nombre de cibles traversées (0 = s'arrête au premier impact, -1 = traverse tout).
@export var pierce: int = 0
@export var homing: bool = false
func kind() -> String: return "projectile"
func _validate_extra(e: PackedStringArray) -> void:
	if speed_mps <= 0.0: e.append("speed_mps doit être > 0")
	if range_m <= 0.0: e.append("range_m doit être > 0")
	if count < 1: e.append("count doit être ≥ 1")
	if pierce < -1: e.append("pierce invalide")
