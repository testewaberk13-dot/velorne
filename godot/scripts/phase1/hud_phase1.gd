## Interface de combat de la Phase 1 (P1-11) : reprend le HUD minimal et ajoute la barre des 7 armes,
## les recharges visuelles des sorts, une mini-carte et un journal de combat ; tient compte de la zone sûre
## de l'écran (encoches).
class_name HUDPhase1
extends P1Hud

var _weapons: Array[Label] = []
var _cd_overlays: Array[ColorRect] = []
var minimap: P1Minimap
var _combat_log: Label
var _combat_lines: PackedStringArray = []

func setup(world: Phase1World) -> void:
	super.setup(world)
	var root: Control = get_child(0)
	# recharges : voile sombre proportionnel au temps restant sur chaque sort
	for l in _spells:
		var r := ColorRect.new(); r.color = Color(0, 0, 0, 0.55); r.mouse_filter = Control.MOUSE_FILTER_IGNORE
		r.set_anchors_preset(Control.PRESET_BOTTOM_WIDE); l.add_child(r); _cd_overlays.append(r)
	# barre des 7 armes (T / RB pour changer)
	var wb := HBoxContainer.new(); wb.set_anchors_preset(Control.PRESET_CENTER_BOTTOM); wb.position = Vector2(-280, -128); root.add_child(wb)
	wb.add_theme_constant_override("separation", 4)
	for id in WeaponStyleSystem.ORDER:
		var l := Label.new(); l.custom_minimum_size = Vector2(76, 24); l.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
		l.add_theme_font_size_override("font_size", 11)
		var sb := StyleBoxFlat.new(); sb.bg_color = Color(0.08, 0.08, 0.12, 0.7); sb.set_corner_radius_all(5); l.add_theme_stylebox_override("normal", sb)
		var st: WeaponStyleData = load("res://data/res/styles/%s.tres" % id)
		l.text = st.display_name.split(" / ")[0]
		wb.add_child(l); _weapons.append(l)
	# mini-carte
	minimap = P1Minimap.new(); minimap.world = world; minimap.custom_minimum_size = Vector2(170, 170)
	minimap.set_anchors_preset(Control.PRESET_TOP_RIGHT); minimap.position = Vector2(-186, 74); root.add_child(minimap)
	# journal de combat (coups donnés et reçus)
	_combat_log = Label.new(); _combat_log.set_anchors_preset(Control.PRESET_BOTTOM_RIGHT); _combat_log.position = Vector2(-300, -260)
	_combat_log.custom_minimum_size.x = 290; _combat_log.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	_combat_log.add_theme_font_size_override("font_size", 11); _combat_log.modulate = Color(1, 1, 1, 0.85); root.add_child(_combat_log)
	world.bridge.damage_event.connect(_on_damage)
	world.hero.hit_result.connect(func(r, d, c): _combat_line("Reçu (%s) : %s %s" % [c, r, ("-%d" % int(d)) if d > 0 else ""]))
	_apply_safe_area(root)

func _apply_safe_area(root: Control) -> void:
	var safe := DisplayServer.get_display_safe_area()
	var full := DisplayServer.screen_get_size()
	if safe.size.x <= 0 or full.x <= 0: return
	var left := float(safe.position.x); var top := float(safe.position.y)
	var right := float(full.x - safe.end.x); var bottom := float(full.y - safe.end.y)
	root.offset_left = left; root.offset_top = top; root.offset_right = -right; root.offset_bottom = -bottom

func _on_damage(ev: Dictionary) -> void:
	if ev.src != "sort": return
	var en: P1Enemy = w.bridge._by_id.get(int(ev.e))
	if en: _combat_line("%s : %d %s%s" % [en.data.display_name, int(ev.dmg), ev.el, " !" if ev.crit else ""])

func _combat_line(s: String) -> void:
	_combat_lines.append(s)
	while _combat_lines.size() > 6: _combat_lines.remove_at(0)
	_combat_log.text = "\n".join(_combat_lines)

func _process(dt: float) -> void:
	super._process(dt)
	if w == null: return
	var c := w.bridge.caster
	for i in 10:
		var sk := w.bridge.fire_skills[i]
		var cd := float(c.cooldowns.get("feu_%d" % i, 0.0))
		var k: float = cd / max(0.01, sk.cooldown_s) if not sk.is_ultimate else (1.0 - c.ult / 100.0)
		var r := _cd_overlays[i]
		r.size = Vector2(_spells[i].size.x, _spells[i].size.y * clamp(k, 0.0, 1.0)); r.position = Vector2(0, _spells[i].size.y - r.size.y)
	if w.hero.weapons:
		for i in _weapons.size():
			_weapons[i].modulate = Color(1, 0.85, 0.4) if WeaponStyleSystem.ORDER[i] == w.hero.weapons.current else Color(0.75, 0.75, 0.75)
	minimap.queue_redraw()

## Mini-carte vue de dessus : murs, héros (avec direction), ennemis, boss, mannequins.
class P1Minimap extends Control:
	var world: Phase1World
	const SCALE := 2.3   # pixels par mètre
	func _draw() -> void:
		var s := size; var c := s / 2.0
		draw_rect(Rect2(Vector2.ZERO, s), Color(0.05, 0.08, 0.06, 0.65))
		draw_rect(Rect2(Vector2.ZERO, s), Color(1, 1, 1, 0.3), false, 1.0)
		if world == null: return
		var h := world.hero.global_position
		for e in world.bridge.enemies:
			if not e.is_alive(): continue
			var p := c + Vector2(e.global_position.x - h.x, e.global_position.z - h.z) * SCALE
			if not Rect2(Vector2.ZERO, s).has_point(p): continue
			var col := Color(0.9, 0.85, 0.6) if e.immovable else (Color(0.8, 0.3, 0.9) if e.target.is_boss else Color(1, 0.3, 0.25))
			draw_circle(p, 5.0 if e.target.is_boss else 3.0, col)
		var f := world.hero.aim_angle()
		draw_circle(c, 4.0, Color(0.4, 0.8, 1.0))
		draw_line(c, c + Vector2(cos(f), sin(f)) * 10.0, Color(0.4, 0.8, 1.0), 2.0)
