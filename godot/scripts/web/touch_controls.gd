class_name VelTouchControls
extends Control
## Build Web : commandes tactiles multitouch pour les arenes M-03 et M-04.
## Joystick virtuel a gauche (deplacement), boutons a droite (attaque, invocation, choix, x10, ennemi).
## Les commandes sont transmises a l'arene sous forme d'evenements clavier (memes touches qu'au clavier),
## ce qui permet de piloter M-03 et M-04 sans modifier leurs scripts.

const JOY_CENTER := Vector2(140.0, 500.0)
const JOY_R := 72.0
const JOY_ZONE := Rect2(0.0, 300.0, 560.0, 348.0)
const DEAD := 0.35
const BUTTONS := [
	{"label": "Attaque", "key": KEY_SPACE, "pos": Vector2(1066.0, 520.0), "r": 56.0},
	{"label": "Invoquer", "key": KEY_F, "pos": Vector2(950.0, 574.0), "r": 42.0},
	{"label": "Choix", "key": KEY_TAB, "pos": Vector2(956.0, 462.0), "r": 38.0},
	{"label": "x10", "key": KEY_T, "pos": Vector2(1082.0, 404.0), "r": 32.0},
	{"label": "Ennemi", "key": KEY_N, "pos": Vector2(850.0, 600.0), "r": 32.0},
]
const DIR_KEYS := {KEY_W: Vector2.UP, KEY_S: Vector2.DOWN, KEY_A: Vector2.LEFT, KEY_D: Vector2.RIGHT}

var joy_vec := Vector2.ZERO
var _joy_index := -1
var _held := {}
var _flash := {}

func _ready() -> void:
	set_anchors_preset(Control.PRESET_FULL_RECT)
	mouse_filter = Control.MOUSE_FILTER_IGNORE

func _input(event: InputEvent) -> void:
	if event is InputEventScreenTouch:
		var t := event as InputEventScreenTouch
		if t.pressed:
			var i := button_at(t.position)
			if i != -1:
				press_button(i)
				get_viewport().set_input_as_handled()
				return
			if _joy_index == -1 and JOY_ZONE.has_point(t.position):
				_joy_index = t.index
				set_joystick((t.position - JOY_CENTER) / JOY_R)
				get_viewport().set_input_as_handled()
		elif t.index == _joy_index:
			_joy_index = -1
			set_joystick(Vector2.ZERO)
	elif event is InputEventScreenDrag:
		var d := event as InputEventScreenDrag
		if d.index == _joy_index:
			set_joystick((d.position - JOY_CENTER) / JOY_R)
			get_viewport().set_input_as_handled()

func button_at(p: Vector2) -> int:
	for i in BUTTONS.size():
		if p.distance_to(BUTTONS[i]["pos"]) <= BUTTONS[i]["r"] * 1.15:
			return i
	return -1

func press_button(i: int) -> void:
	_send_key(BUTTONS[i]["key"], true)
	_send_key(BUTTONS[i]["key"], false)
	_flash[i] = 0.15
	queue_redraw()

## Vecteur du joystick (longueur <= 1) traduit en touches de direction maintenues.
func set_joystick(v: Vector2) -> void:
	joy_vec = v.limit_length(1.0)
	for k in DIR_KEYS:
		var want: bool = joy_vec.dot(DIR_KEYS[k]) > DEAD
		if want != _held.get(k, false):
			_held[k] = want
			_send_key(k, want)
	queue_redraw()

func release_all() -> void:
	set_joystick(Vector2.ZERO)

func _send_key(code: Key, down: bool) -> void:
	var ev := InputEventKey.new()
	ev.physical_keycode = code
	ev.keycode = code
	ev.pressed = down
	Input.parse_input_event(ev)

func _process(delta: float) -> void:
	var changed := false
	for i in _flash.keys():
		_flash[i] -= delta
		changed = true
		if _flash[i] <= 0.0:
			_flash.erase(i)
	if changed:
		queue_redraw()

func _draw() -> void:
	draw_circle(JOY_CENTER, JOY_R, Color(1, 1, 1, 0.10))
	draw_arc(JOY_CENTER, JOY_R, 0.0, TAU, 48, Color(1, 1, 1, 0.35), 2.0)
	draw_circle(JOY_CENTER + joy_vec * JOY_R, 30.0, Color(1, 1, 1, 0.35))
	for i in BUTTONS.size():
		var b: Dictionary = BUTTONS[i]
		var a := 0.55 if _flash.has(i) else 0.22
		draw_circle(b["pos"], b["r"], Color(1, 1, 1, a))
		draw_arc(b["pos"], b["r"], 0.0, TAU, 40, Color(1, 1, 1, 0.6), 2.0)
		draw_string(ThemeDB.fallback_font, b["pos"] + Vector2(-b["r"], 6.0), b["label"], HORIZONTAL_ALIGNMENT_CENTER, b["r"] * 2.0, 16, Color(1, 1, 1, 0.95))
