## Frappe en ligne ou en cône (rayon, souffle, perforation).
class_name LineEffect
extends EffectData
@export var length_m: float = 6.0
@export var width_m: float = 1.0
## Angle d'ouverture en degrés (0 = ligne droite, sinon cône).
@export var cone_deg: float = 0.0
func kind() -> String: return "line"
func _validate_extra(e: PackedStringArray) -> void:
	if length_m <= 0.0: e.append("length_m doit être > 0")
	if width_m <= 0.0 and cone_deg <= 0.0: e.append("ni largeur ni cône")
