## Actions d'entrée de la Phase 1, enregistrées à l'exécution (project.godot n'est pas modifié).
## Clavier/souris, manette (décisions D-004 : L2 viser, R3 verrouiller, L3 courir).
class_name P1Input
extends RefCounted

static func _key(code: Key) -> InputEventKey:
	var e := InputEventKey.new(); e.physical_keycode = code; return e
static func _mouse(b: MouseButton) -> InputEventMouseButton:
	var e := InputEventMouseButton.new(); e.button_index = b; return e
static func _pad(b: JoyButton) -> InputEventJoypadButton:
	var e := InputEventJoypadButton.new(); e.button_index = b; return e
static func _axis(a: JoyAxis, v: float) -> InputEventJoypadMotion:
	var e := InputEventJoypadMotion.new(); e.axis = a; e.axis_value = v; return e

static func setup() -> void:
	var map := {
		"p1_left": [_key(KEY_A), _key(KEY_Q), _axis(JOY_AXIS_LEFT_X, -1.0)],
		"p1_right": [_key(KEY_D), _axis(JOY_AXIS_LEFT_X, 1.0)],
		"p1_forward": [_key(KEY_W), _key(KEY_Z), _axis(JOY_AXIS_LEFT_Y, -1.0)],
		"p1_back": [_key(KEY_S), _axis(JOY_AXIS_LEFT_Y, 1.0)],
		"p1_cam_left": [_axis(JOY_AXIS_RIGHT_X, -1.0)],
		"p1_cam_right": [_axis(JOY_AXIS_RIGHT_X, 1.0)],
		"p1_cam_up": [_axis(JOY_AXIS_RIGHT_Y, -1.0)],
		"p1_cam_down": [_axis(JOY_AXIS_RIGHT_Y, 1.0)],
		"p1_jump": [_key(KEY_SPACE), _pad(JOY_BUTTON_A)],
		"p1_sprint": [_key(KEY_SHIFT), _pad(JOY_BUTTON_LEFT_STICK)],
		"p1_dodge": [_key(KEY_CTRL), _key(KEY_C), _pad(JOY_BUTTON_B)],
		"p1_guard": [_key(KEY_F), _pad(JOY_BUTTON_LEFT_SHOULDER)],
		"p1_attack": [_mouse(MOUSE_BUTTON_LEFT), _pad(JOY_BUTTON_X)],
		"p1_heavy": [_key(KEY_R), _pad(JOY_BUTTON_Y)],
		"p1_aim": [_mouse(MOUSE_BUTTON_RIGHT), _axis(JOY_AXIS_TRIGGER_LEFT, 1.0)],
		"p1_lock": [_key(KEY_TAB), _mouse(MOUSE_BUTTON_MIDDLE), _pad(JOY_BUTTON_RIGHT_STICK)],
		"p1_cast": [_key(KEY_E), _axis(JOY_AXIS_TRIGGER_RIGHT, 1.0)],
		"p1_spell_next": [_mouse(MOUSE_BUTTON_WHEEL_DOWN), _pad(JOY_BUTTON_DPAD_RIGHT)],
		"p1_spell_prev": [_mouse(MOUSE_BUTTON_WHEEL_UP), _pad(JOY_BUTTON_DPAD_LEFT)],
		"p1_levitate": [_key(KEY_V), _pad(JOY_BUTTON_DPAD_UP)],
		"p1_descend": [_key(KEY_X), _pad(JOY_BUTTON_DPAD_DOWN)],
		"p1_weapon_next": [_key(KEY_T), _pad(JOY_BUTTON_RIGHT_SHOULDER)],
		"p1_ult_fill": [_key(KEY_U)],
		"p1_pause": [_key(KEY_ESCAPE), _pad(JOY_BUTTON_START)],
		"p1_quality": [_key(KEY_F3)],
	}
	for i in 10:
		map["p1_spell_%d" % (i + 1)] = [_key([KEY_1, KEY_2, KEY_3, KEY_4, KEY_5, KEY_6, KEY_7, KEY_8, KEY_9, KEY_0][i])]
	for a in map:
		if not InputMap.has_action(a): InputMap.add_action(a, 0.25)
		InputMap.action_erase_events(a)
		for ev in map[a]: InputMap.action_add_event(a, ev)
