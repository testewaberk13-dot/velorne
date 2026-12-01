class_name M04Creature
extends M03Creature
## Mission M-04 : creature lisible. Herite de M-03 sans en changer les regles :
## forme et icone par type, barre de vie avec chiffres, elan visuel a chaque attaque.

signal hit_landed(target: Node2D, amount: float)

const LUNGE_TIME := 0.15

var shape := "cercle"
var icon := "?"
var _lunge := 0.0
var _lunge_dir := Vector2.ZERO

func setup(id: StringName, stats: Dictionary, slot: int) -> void:
	super(id, stats, slot)
	shape = stats.get("shape", shape)
	icon = stats.get("icon", String(id).left(1))

func body_radius() -> float:
	return RADIUS

func step(dt: float, target: Node2D, leader_pos: Vector2) -> void:
	var before := _attack_timer
	super(dt, target, leader_pos)
	_lunge = maxf(0.0, _lunge - dt)
	if target != null and _attack_timer > before:  # le minuteur vient d'etre rearme : attaque portee
		_lunge = LUNGE_TIME
		_lunge_dir = (target.position - position).normalized()
		hit_landed.emit(target, damage)

func _draw() -> void:
	var o := _lunge_dir * 9.0 * (_lunge / LUNGE_TIME)
	var c := Color.WHITE if _flash > 0.0 else color
	var r := RADIUS
	var outline := Color(0, 0, 0, 0.75)
	match shape:
		"triangle":
			var p := PackedVector2Array([o + Vector2(0, -r - 3), o + Vector2(r + 2, r), o + Vector2(-r - 2, r)])
			draw_colored_polygon(p, c)
			draw_polyline(p + PackedVector2Array([p[0]]), outline, 2.0)
		"bouclier":
			var p := PackedVector2Array([o + Vector2(-r, -r), o + Vector2(r, -r), o + Vector2(r, 2), o + Vector2(0, r + 4), o + Vector2(-r, 2)])
			draw_colored_polygon(p, c)
			draw_polyline(p + PackedVector2Array([p[0]]), outline, 2.0)
		"losange":
			var p := PackedVector2Array([o + Vector2(0, -r - 3), o + Vector2(r + 3, 0), o + Vector2(0, r + 3), o + Vector2(-r - 3, 0)])
			draw_colored_polygon(p, c)
			draw_polyline(p + PackedVector2Array([p[0]]), outline, 2.0)
		_:
			draw_circle(o, r, c)
	draw_string(ThemeDB.fallback_font, o + Vector2(-10.0, 5.0), icon, HORIZONTAL_ALIGNMENT_CENTER, 20.0, 14, Color(0.05, 0.05, 0.1))
	_draw_hp_bar(Vector2(0.0, -r - 12.0), 44.0, Color(0.3, 0.9, 0.4))
	# libelle court (PV) : l'icone et la forme identifient deja le type ; evite les chevauchements de texte
	draw_string(ThemeDB.fallback_font, Vector2(-30.0, -r - 16.0), "%d/%d" % [int(ceil(hp)), int(max_hp)], HORIZONTAL_ALIGNMENT_CENTER, 60.0, 10)

func _draw_hp_bar(center: Vector2, w: float, fill: Color) -> void:
	var rect := Rect2(center.x - w / 2.0, center.y, w, 6.0)
	draw_rect(rect.grow(1.0), Color(0, 0, 0, 0.8))
	draw_rect(rect, Color(0.25, 0.1, 0.1))
	draw_rect(Rect2(rect.position, Vector2(w * hp / max_hp, 6.0)), fill)
