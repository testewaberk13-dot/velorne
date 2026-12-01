## Instance active d'un sort (équivalent d'un objet mfx du jeu web) : avance à chaque pas de simulation.
class_name SpellInstance
extends RefCounted

var skill_id: String = ""
var t: float = 0.0
var life: float = 1.0
var dead: bool = false
## Position du centre (pour le rendu 3D et le débogage).
var pos: Vector2 = Vector2.ZERO

## À surcharger : logique d'un pas (t a déjà été augmenté de dt).
func update(_w: CombatWorld, _dt: float) -> void:
	pass
