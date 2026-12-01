## Transformation (Orochi, Phénix, Titan, Kitsune, Dragon, Léviathan…). C-08 : 4 minutes pour les ultimes transformationnelles.
class_name TransformEffect
extends EffectData
const ULT_TRANSFORM_DURATION_S := 240.0
@export var form_id: String = ""
@export var duration_s: float = ULT_TRANSFORM_DURATION_S
## Le modèle de la forme remplace le corps du joueur (Titan, Dragon) ou s'y attache (cous, ailes, queues).
@export var replaces_body: bool = false
func kind() -> String: return "transform"
func _validate_extra(e: PackedStringArray) -> void:
	if form_id == "": e.append("form_id vide")
	if duration_s <= 0.0: e.append("duration_s doit être > 0")
