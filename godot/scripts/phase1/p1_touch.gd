## Commandes tactiles de la Phase 1 : joystick de déplacement à gauche, zone de caméra à droite, boutons
## d'action (attaque, sort, esquive, saut, verrouillage, visée). Marges de sécurité pour les encoches.
class_name P1Touch
extends CanvasLayer

var im: InputManager
var hero: PlayerController3D
var _stick_id := -1
var _look_id := -1
var _stick_center := Vector2.ZERO
var _stick_knob: Panel
var _stick_base: Panel
const RADIUS := 70.0

func setup(input_manager: InputManager, h: PlayerController3D) -> void:
	im = input_manager; hero = h
	layer = 5
	var root := Control.new(); root.set_anchors_preset(Control.PRESET_FULL_RECT); root.mouse_filter = Control.MOUSE_FILTER_IGNORE; add_child(root)
	var safe := DisplayServer.get_display_safe_area()
	_stick_base = _round(Vector2(RADIUS * 2, RADIUS * 2), Color(1, 1, 1, 0.12)); root.add_child(_stick_base)
	_stick_knob = _round(Vector2(56, 56), Color(1, 1, 1, 0.35)); root.add_child(_stick_knob)
	_stick_base.visible = false; _stick_knob.visible = false
	var actions := [["Attaque", "attack"], ["Sort", "cast"], ["Esquive", "dodge"], ["Saut", "jump"], ["Cible", "lock"], ["Viser", "aim"], ["Garde", "guard"], ["Vol", "levitate"]]
	for i in actions.size():
		var b := Button.new(); b.text = actions[i][0]; b.custom_minimum_size = Vector2(92, 62); b.focus_mode = Control.FOCUS_NONE
		b.set_anchors_preset(Control.PRESET_BOTTOM_RIGHT)
		var col := i % 4; var row := i / 4
		b.position = Vector2(-110 - col * 100 - max(0, safe.position.x * 0.0), -150 - row * 72)
		b.modulate = Color(1, 1, 1, 0.8)
		var act: String = actions[i][1]
		b.button_down.connect(func(): _press(act, true))
		b.button_up.connect(func(): _press(act, false))
		root.add_child(b)
	visible = DisplayServer.is_touchscreen_available()

func _round(size: Vector2, col: Color) -> Panel:
	var p := Panel.new(); p.size = size; p.mouse_filter = Control.MOUSE_FILTER_IGNORE
	var sb := StyleBoxFlat.new(); sb.bg_color = col; sb.set_corner_radius_all(int(size.x / 2)); p.add_theme_stylebox_override("panel", sb)
	return p

func _press(act: String, down: bool) -> void:
	match act:
		"attack": if down: hero.attack()
		"cast": if down: hero.cast(hero.selected_spell)
		"dodge": if down: hero.dodge()
		"jump": if down: hero.jump()
		"lock": if down: hero.toggle_lock()
		"aim": hero.touch_aim = down
		"guard": hero.touch_guard = down
		"levitate": if down: hero.request_levitate()

func _input(ev: InputEvent) -> void:
	if not visible: return
	var half := get_viewport().get_visible_rect().size.x * 0.5
	if ev is InputEventScreenTouch:
		if ev.pressed and ev.position.x < half * 0.8 and _stick_id < 0:
			_stick_id = ev.index; _stick_center = ev.position; _show_stick(ev.position, Vector2.ZERO)
		elif ev.pressed and ev.position.x >= half and _look_id < 0 and ev.position.y < get_viewport().get_visible_rect().size.y - 260:
			_look_id = ev.index
		elif not ev.pressed and ev.index == _stick_id:
			_stick_id = -1; im.touch_move = Vector2.ZERO; _stick_base.visible = false; _stick_knob.visible = false
		elif not ev.pressed and ev.index == _look_id:
			_look_id = -1
	elif ev is InputEventScreenDrag:
		if ev.index == _stick_id:
			var v: Vector2 = (ev.position - _stick_center) / RADIUS
			im.touch_move = v.limit_length(1.0); _show_stick(_stick_center, im.touch_move)
		elif ev.index == _look_id:
			hero.cam.mouse_look(ev.relative * 1.6)

func _show_stick(c: Vector2, v: Vector2) -> void:
	_stick_base.visible = true; _stick_knob.visible = true
	_stick_base.position = c - _stick_base.size * 0.5
	_stick_knob.position = c + v * RADIUS - _stick_knob.size * 0.5
