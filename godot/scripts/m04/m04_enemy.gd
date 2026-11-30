class_name M04Enemy
extends M03Enemy
## Mission M-04 : ennemi lisible. Herite de M-03 sans changer ses regles :
## barre de vie avec chiffres, elan visuel a chaque attaque.

signal hit_landed(target: Node2D, amount: float)

const LUNGE_TIME := 0.15

var _lunge := 0.0
var _lunge_dir := Vector2.ZERO

func body_radius() -> float:
	return HALF

func step(dt: float, creatures: Array) -> void:
	var before := _attack_timer
	var t := nearest(creatures)
	super(dt, creatures)
	_lunge = maxf(0.0, _lunge - dt)
	if t != null and _attack_timer > before:
		_lunge = LUNGE_TIME
		_lunge_dir = (t.position - position).normalized()
		hit_landed.emit(t, damage)

func _draw() -> void:
	var o := _lunge_dir * 9.0 * (_lunge / LUNGE_TIME)
	var c := Color.WHITE if _flash > 0.0 else Color(0.85, 0.25, 0.25)
	var r := Rect2(o.x - HALF, o.y - HALF, HALF * 2.0, HALF * 2.0)
	draw_rect(r, c)
	draw_rect(r, Color(0, 0, 0, 0.75), false, 2.0)
	# cornes : silhouette distincte des creatures
	draw_colored_polygon(PackedVector2Array([o + Vector2(-HALF, -HALF), o + Vector2(-HALF + 6, -HALF), o + Vector2(-HALF - 2, -HALF - 9)]), Color(0.4, 0.1, 0.1))
	draw_colored_polygon(PackedVector2Array([o + Vector2(HALF, -HALF), o + Vector2(HALF - 6, -HALF), o + Vector2(HALF + 2, -HALF - 9)]), Color(0.4, 0.1, 0.1))
	var w := 48.0
	var bar := Rect2(-w / 2.0, -HALF - 18.0, w, 6.0)
	draw_rect(bar.grow(1.0), Color(0, 0, 0, 0.8))
	draw_rect(bar, Color(0.25, 0.1, 0.1))
	draw_rect(Rect2(bar.position, Vector2(w * hp / max_hp, 6.0)), Color(0.95, 0.35, 0.3))
	draw_string(ThemeDB.fallback_font, Vector2(-75.0, -HALF - 22.0), "%d/%d" % [int(ceil(hp)), int(max_hp)], HORIZONTAL_ALIGNMENT_CENTER, 150.0, 10)
