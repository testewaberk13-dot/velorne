## Statut appliqué aux cibles touchées (reprend les statuts du jeu web : burn, freeze, slowT, rootT, curse, poison, stun…).
class_name StatusEffect
extends EffectData
const STATUSES := ["burn", "freeze", "slow", "root", "curse", "poison", "stun", "shock", "blind", "mark", "fear", "knockback"]
@export var status: String = "burn"
@export var duration_s: float = 3.0
## Intensité (cumuls de poison, force du ralentissement 0..1, force du recul…).
@export var power: float = 1.0
@export var chance: float = 1.0
func kind() -> String: return "status"
func _validate_extra(e: PackedStringArray) -> void:
	if not STATUSES.has(status): e.append("statut inconnu : %s" % status)
	if duration_s < 0.0: e.append("duration_s négatif")
	if chance < 0.0 or chance > 1.0: e.append("chance hors de 0..1")
