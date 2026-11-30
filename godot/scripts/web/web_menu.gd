extends Control
## Build Web : menu d'accueil. Choix de l'arene M-03 ou M-04, commandes tactiles activables,
## bouton « Menu » pour revenir. Les scenes M-03 et M-04 sont chargees telles quelles.

const SCENES := {
	"M-03 — Arène d'invocation": "res://scenes/m03/m03_arena.tscn",
	"M-04 — Combat lisible": "res://scenes/m04/m04_arena.tscn",
	"M-05 — Trois invocations et capacités": "res://scenes/m05/m05_arena.tscn",
}

var touch_enabled := DisplayServer.is_touchscreen_available()
var arena: Node = null
var touch: VelTouchControls = null
var _box: VBoxContainer
var _touch_button: Button

func _ready() -> void:
	set_anchors_preset(Control.PRESET_FULL_RECT)
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	var bg := ColorRect.new()
	bg.color = Color(0.1, 0.1, 0.12)
	bg.set_anchors_preset(Control.PRESET_FULL_RECT)
	add_child(bg)
	_box = VBoxContainer.new()
	_box.position = Vector2(376.0, 90.0)
	_box.custom_minimum_size = Vector2(400.0, 0.0)
	_box.add_theme_constant_override("separation", 18)
	add_child(_box)
	var title := Label.new()
	title.text = "Vélorne — prototypes Godot (Dix Ombres)"
	title.add_theme_font_size_override("font_size", 24)
	title.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	_box.add_child(title)
	for name in SCENES:
		var b := Button.new()
		b.text = name
		b.custom_minimum_size = Vector2(400.0, 64.0)
		b.add_theme_font_size_override("font_size", 22)
		b.pressed.connect(open_scene.bind(SCENES[name]))
		_box.add_child(b)
	_touch_button = Button.new()
	_touch_button.custom_minimum_size = Vector2(400.0, 48.0)
	_touch_button.pressed.connect(func():
		touch_enabled = not touch_enabled
		_update_touch_label())
	_box.add_child(_touch_button)
	var info := Label.new()
	info.text = "Clavier : ZQSD/flèches, Espace, Tab, F, T, N ; C/V : capacités (M-05) ; R : recommencer.\nTactile : joystick à gauche, boutons à droite."
	info.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	info.add_theme_font_size_override("font_size", 14)
	_box.add_child(info)
	_update_touch_label()

func _update_touch_label() -> void:
	_touch_button.text = "Commandes tactiles : %s" % ("activées" if touch_enabled else "désactivées")

func open_scene(path: String) -> void:
	for c in get_children():
		if c is CanvasItem:
			c.visible = false
	arena = load(path).instantiate()
	if "touch_mode" in arena:
		arena.touch_mode = touch_enabled  # M-05+ : arene retrecie, commandes sur les cotes
	add_child(arena)
	var layer := CanvasLayer.new()
	layer.layer = 10
	add_child(layer)
	if touch_enabled:
		touch = VelTouchControls.new()
		layer.add_child(touch)
		if arena.has_method("touch_layout"):
			touch.apply_layout(arena.touch_layout())
	var back := Button.new()
	back.text = "Menu"
	back.focus_mode = Control.FOCUS_NONE
	back.position = Vector2(1070.0, 6.0)
	back.custom_minimum_size = Vector2(72.0, 36.0)
	back.pressed.connect(func(): get_tree().reload_current_scene())
	layer.add_child(back)
