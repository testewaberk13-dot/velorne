## Effets des reliques laissés en attente en P5 : grappin (Harpon des Abysses Côtières), brise-paroi (Broyeroche du
## Scorie Noir), bulle d'air (Fiole de Poix, voir OceanSystem.use_air_item), sous réserve de posséder la relique.
class_name RelicEffects
extends Node

const GRAPPLE_RANGE := 12.0
var w

func setup(world) -> void: w = world; name = "Reliques"

func has(id: String) -> bool: return int(w.inventory.get(id, 0)) > 0

## Grappin : attire une cible légère vers le héros (les boss et les cibles lourdes ne bougent pas : c'est le héros
## qui est tiré vers elles).
func grapple(e: P1Enemy) -> bool:
	if not has("rel_harpon_abysses") or e == null or not e.is_alive(): return false
	var d := e.global_position.distance_to(w.hero.global_position)
	if d > GRAPPLE_RANGE: return false
	var dir: Vector3 = (w.hero.global_position - e.global_position).normalized()
	if e.target.is_boss or e.target.is_heavy:
		w.hero.global_position = e.global_position + dir * 1.5
	else:
		e.global_position = w.hero.global_position - dir * 1.5
		e.stagger(0.5)
	w.hero.message.emit("Grappin !")
	return true

## Brise-paroi : brise une paroi fissurée de mine (comme une masse).
func break_wall(mine: MineLevel, wall_id: String) -> bool:
	if not has("rel_broyeroche"): return false
	return mine.break_wall(wall_id, "brise_paroi")
