## Flèche de l'arc (logique dans le CombatWorld, comme les sorts) : vol droit, touche (rayon 6 px), perce en tir chargé.
class_name P1Arrow
extends SpellInstance

var vel := Vector2.ZERO
var pierce := false
var mult := 1.0
var _hit := {}

func update(w: CombatWorld, dt: float) -> void:
	pos += vel * dt
	if w.is_solid.call(pos): dead = true; return
	for e in w.targets:
		if _hit.has(e.id) or not w.in_circle(e, pos, 6.0 / 32.0): continue
		_hit[e.id] = true
		w.strike(e, mult, false, "physique", 260.0 if pierce else 110.0, 0.35 if pierce else 0.0)
		if not pierce: dead = true; return
