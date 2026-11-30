class_name M05Enemy
extends M04Enemy
## Mission M-05 : ennemi sensible au ralentissement et a la provocation du Bouclier.

const SLOW_FACTOR := 0.5
const TAUNT_RANGE := 220.0

var slow_t := 0.0

func apply_slow(duration: float) -> void:
	slow_t = maxf(slow_t, duration)
	queue_redraw()

## Une creature qui provoque a portee est prioritaire ; sinon la plus proche (M-03).
func nearest(creatures: Array) -> M03Creature:
	for c in creatures:
		if c != null and not c.dead and c.get("taunt_t") != null and c.taunt_t > 0.0 and position.distance_to(c.position) <= TAUNT_RANGE:
			return c
	return super(creatures)

func step(dt: float, creatures: Array) -> void:
	slow_t = maxf(0.0, slow_t - dt)
	var base := move_speed
	if slow_t > 0.0:
		move_speed = base * SLOW_FACTOR
	super(dt, creatures)
	move_speed = base

func _draw() -> void:
	super()
	if slow_t > 0.0:
		draw_arc(Vector2.ZERO, HALF + 8.0, 0.0, TAU, 32, Color(0.4, 0.7, 1.0, 0.9), 2.0)
		draw_string(ThemeDB.fallback_font, Vector2(-30.0, HALF + 16.0), "ralenti", HORIZONTAL_ALIGNMENT_CENTER, 60.0, 10, Color(0.6, 0.85, 1.0))
