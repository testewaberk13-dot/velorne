## Fenêtre de dialogue (P2-04) : nom, texte, choix ; touches 1 à 4, clic ou tactile ; le héros ne bouge pas pendant
## la conversation. Convertit le balisage HTML des textes de jeu3d (<b>, <br>, <small>) en BBCode.
class_name P2DialogueUI
extends CanvasLayer

signal closed
var hero: PlayerController3D
var panel: PanelContainer
var title: Label
var body: RichTextLabel
var buttons: VBoxContainer
var _opts: Array = []
var is_open := false
var last_text := ""

func _ready() -> void:
	layer = 10
	panel = PanelContainer.new(); panel.set_anchors_preset(Control.PRESET_CENTER_BOTTOM)
	panel.custom_minimum_size = Vector2(680, 0); panel.position = Vector2(-340, -390)
	var sb := StyleBoxFlat.new(); sb.bg_color = Color(0.08, 0.07, 0.1, 0.92); sb.set_corner_radius_all(10); sb.border_color = Color(0.9, 0.75, 0.4); sb.set_border_width_all(2)
	sb.content_margin_left = 18; sb.content_margin_right = 18; sb.content_margin_top = 12; sb.content_margin_bottom = 12
	panel.add_theme_stylebox_override("panel", sb); add_child(panel)
	var v := VBoxContainer.new(); panel.add_child(v)
	title = Label.new(); title.add_theme_font_size_override("font_size", 20); title.modulate = Color(1, 0.85, 0.45); v.add_child(title)
	body = RichTextLabel.new(); body.bbcode_enabled = true; body.fit_content = true; body.custom_minimum_size = Vector2(640, 60); v.add_child(body)
	buttons = VBoxContainer.new(); v.add_child(buttons)
	panel.visible = false

static func to_bbcode(html: String) -> String:
	var s := html.replace("<br>", "\n").replace("<b>", "[b]").replace("</b>", "[/b]")
	s = s.replace("<small>", "[font_size=13]").replace("</small>", "[/font_size]")
	var re := RegEx.create_from_string("<[^>]+>")
	return re.sub(s, "", true)

## opts : [[libellé, Callable ou null], …] ; un Callable null ferme la fenêtre.
func show_dialog(who: String, html: String, opts: Array) -> void:
	is_open = true; panel.visible = true
	title.text = who; last_text = to_bbcode(html); body.text = last_text
	for c in buttons.get_children(): c.queue_free()
	_opts = opts
	for i in opts.size():
		var b := Button.new(); b.text = "%d. %s" % [i + 1, opts[i][0]]; b.focus_mode = Control.FOCUS_NONE
		b.pressed.connect(choose.bind(i)); buttons.add_child(b)
	if hero: hero.input_enabled = false; hero.velocity = Vector3.ZERO

func choose(i: int) -> void:
	if i < 0 or i >= _opts.size(): return
	var fn = _opts[i][1]
	close()
	if fn is Callable and fn.is_valid(): fn.call()

func close() -> void:
	if not is_open: return
	is_open = false; panel.visible = false
	if hero: hero.input_enabled = true
	closed.emit()

func _input(ev: InputEvent) -> void:
	if not is_open: return
	if ev is InputEventKey and ev.pressed and not ev.echo:
		var k: int = ev.physical_keycode
		if k >= KEY_1 and k <= KEY_4: choose(k - KEY_1); get_viewport().set_input_as_handled()
		elif k == KEY_ESCAPE: close(); get_viewport().set_input_as_handled()
