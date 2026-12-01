class_name M03Player
extends Node2D
## Mission M-03 : avatar du joueur. Deplacement basique et attaque simple au corps a corps.
## Valeurs de prototype : PROPOSITIONS, non validees.

var move_speed := 170.0
var damage := 10.0
var attack_range := 55.0
var attack_interval := 0.4
var _attack_timer := 0.0
var _swing := 0.0

func step(dt: float, dir: Vector2, bounds: Rect2) -> void:
	_attack_timer = maxf(0.0, _attack_timer - dt)
	_swing = maxf(0.0, _swing - dt)
	if dir != Vector2.ZERO:
		position += dir.limit_length(1.0) * move_speed * dt
	position = position.clamp(bounds.position, bounds.end)
	queue_redraw()

## Frappe l'ennemi vivant le plus proche dans la portee. Retourne l'ennemi touche ou null.
func try_attack(enemies: Array) -> M03Enemy:
	if _attack_timer > 0.0:
		return null
	_attack_timer = attack_interval
	_swing = 0.15
	queue_redraw()
	var best: M03Enemy = null
	var bd := attack_range
	for e in enemies:
		if e == null or e.dead:
			continue
		var d := position.distance_to(e.position)
		if d <= bd:
			bd = d
			best = e
	if best != null:
		best.take_damage(damage)
	return best

func _draw() -> void:
	var pts := PackedVector2Array([Vector2(0, -16), Vector2(13, 0), Vector2(0, 16), Vector2(-13, 0)])
	draw_colored_polygon(pts, Color(1.0, 0.85, 0.3))
	draw_polyline(pts + PackedVector2Array([pts[0]]), Color(0, 0, 0, 0.7), 2.0)
	if _swing > 0.0:
		draw_arc(Vector2.ZERO, attack_range, 0.0, TAU, 40, Color(1, 1, 1, 0.5), 2.0)
	draw_string(ThemeDB.fallback_font, Vector2(-30.0, -22.0), "Joueur", HORIZONTAL_ALIGNMENT_CENTER, 60.0, 11)
