## Zone au sol ou explosion : instantanée (duration_s = 0) ou persistante avec des ticks.
class_name ZoneEffect
extends EffectData
@export var radius_m: float = 2.0
@export var duration_s: float = 0.0
@export var tick_s: float = 0.0
## Distance du centre devant le lanceur (0 = centré sur lui).
@export var offset_m: float = 0.0
func kind() -> String: return "zone"
func _validate_extra(e: PackedStringArray) -> void:
	if radius_m <= 0.0: e.append("radius_m doit être > 0")
	if duration_s < 0.0: e.append("duration_s négatif")
	if duration_s > 0.0 and tick_s <= 0.0: e.append("zone persistante sans tick_s")
