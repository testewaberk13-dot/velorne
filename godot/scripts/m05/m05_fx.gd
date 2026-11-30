class_name M05Fx
extends M04Fx
## Mission M-05 : effets visuels supplementaires (purement decoratifs).
## "trait" : projectile ou tir (segment qui s'estompe) ; "zone" : cercle d'explosion ou de provocation.

var end_offset := Vector2.ZERO
var radius := 0.0
var amount := 0.0

static func trait_fx(from: Vector2, to: Vector2, p_color: Color, width: float = 3.0) -> M05Fx:
	var f := M05Fx.new()
	f.kind = "trait"
	f.position = from
	f.end_offset = to - from
	f.color = p_color
	f.size = width
	f.duration = 0.18
	f.z_index = 9
	return f

static func zone_fx(center: Vector2, r: float, p_color: Color) -> M05Fx:
	var f := M05Fx.new()
	f.kind = "zone"
	f.position = center
	f.radius = r
	f.color = p_color
	f.duration = 0.45
	f.z_index = 9
	return f

static func damage_text(pos: Vector2, value: float, p_color: Color) -> M05Fx:
	var f := M05Fx.new()
	f.kind = "texte"
	f.position = pos
	f.amount = value
	f.text = "-%d" % int(value)
	f.color = p_color
	f.duration = 0.8
	f.z_index = 10
	return f

## Cumule des degats dans le meme chiffre (mêlee lisible) et relance l'affichage.
func add_amount(value: float) -> void:
	amount += value
	text = "-%d" % int(amount)
	t = minf(t, 0.15)
	queue_redraw()

func _draw() -> void:
	var k := clampf(t / duration, 0.0, 1.0)
	match kind:
		"trait":
			draw_line(Vector2.ZERO, end_offset, Color(color, 1.0 - k), size * (1.0 - 0.6 * k))
			draw_circle(end_offset, 4.0 * (1.0 - k) + 1.0, Color(color, 1.0 - k))
		"zone":
			draw_circle(Vector2.ZERO, radius * (0.6 + 0.4 * k), Color(color, 0.25 * (1.0 - k)))
			draw_arc(Vector2.ZERO, radius * (0.6 + 0.4 * k), 0.0, TAU, 48, Color(color, 1.0 - k), 3.0)
		_:
			super()
