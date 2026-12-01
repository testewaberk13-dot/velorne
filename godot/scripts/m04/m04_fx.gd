class_name M04Fx
extends Node2D
## Mission M-04 : effets visuels purement decoratifs (aucun effet sur les regles).
## kind : "impact" (anneau a l'impact), "texte" (degats flottants), "mort" (fondu + particules).

var kind := "impact"
var color := Color.WHITE
var text := ""
var duration := 0.4
var shape := "cercle"
var size := 14.0
var t := 0.0
var _parts: Array[Vector2] = []

static func make(p_kind: String, pos: Vector2, p_color: Color, p_text: String = "", p_shape: String = "cercle", p_size: float = 14.0) -> M04Fx:
	var f := M04Fx.new()
	f.kind = p_kind
	f.position = pos
	f.color = p_color
	f.text = p_text
	f.shape = p_shape
	f.size = p_size
	f.duration = {"impact": 0.25, "texte": 0.7, "mort": 0.7}.get(p_kind, 0.4)
	f.z_index = 10
	if p_kind == "mort":
		for i in 12:
			f._parts.append(Vector2.RIGHT.rotated(TAU * i / 12.0 + randf() * 0.4) * randf_range(40.0, 90.0))
	return f

func _process(delta: float) -> void:
	t += delta
	if t >= duration:
		queue_free()
		return
	queue_redraw()

func _draw() -> void:
	var k := clampf(t / duration, 0.0, 1.0)
	match kind:
		"impact":
			draw_arc(Vector2.ZERO, 6.0 + 18.0 * k, 0.0, TAU, 20, Color(color, 1.0 - k), 3.0)
		"texte":
			draw_string(ThemeDB.fallback_font, Vector2(-30.0, -30.0 - 26.0 * k), text, HORIZONTAL_ALIGNMENT_CENTER, 60.0, 16, Color(color, 1.0 - k * k))
		"mort":
			var s := size * (1.0 - k)
			var c := Color(color, 1.0 - k)
			if shape == "carre":
				draw_rect(Rect2(-s, -s, s * 2.0, s * 2.0), c)
			else:
				draw_circle(Vector2.ZERO, s, c)
			for p in _parts:
				draw_circle(p * k, 3.0 * (1.0 - k) + 1.0, c)
