## HUD minimal de la Phase 1 : PV, Mana, ultime, sort sélectionné, 10 sorts de Feu avec recharge, cible, journal.
class_name P1Hud
extends CanvasLayer

var w: Phase1World
var _bars := {}
var _spells: Array[Label] = []
var _log: Label
var _lines: PackedStringArray = []
var _target: Label
var _reticle: Label
var _debug: Label
var _boss_box: VBoxContainer
var _boss_name: Label
var _boss_bar: ProgressBar
var _sel: Label

func setup(world: Phase1World) -> void:
	w = world
	var root := Control.new(); root.set_anchors_preset(Control.PRESET_FULL_RECT); root.mouse_filter = Control.MOUSE_FILTER_IGNORE; add_child(root)
	var box := VBoxContainer.new(); box.position = Vector2(16, 14); root.add_child(box)
	for k in [["hp", "PV", Color(0.85, 0.2, 0.2)], ["mp", "Mana", Color(0.25, 0.5, 1.0)], ["sta", "Endurance", Color(0.35, 0.8, 0.35)], ["lev", "Lévitation", Color(0.6, 0.85, 1.0)], ["ult", "Ultime", Color(1.0, 0.75, 0.2)]]:
		var row := HBoxContainer.new(); box.add_child(row)
		var l := Label.new(); l.text = k[1]; l.custom_minimum_size.x = 90; row.add_child(l)
		var p := ProgressBar.new(); p.custom_minimum_size = Vector2(220, 16); p.show_percentage = false
		var sb := StyleBoxFlat.new(); sb.bg_color = k[2]; p.add_theme_stylebox_override("fill", sb)
		row.add_child(p); _bars[k[0]] = p
	var bar := HBoxContainer.new(); bar.set_anchors_preset(Control.PRESET_CENTER_BOTTOM); bar.position = Vector2(-470, -64); root.add_child(bar)
	bar.add_theme_constant_override("separation", 4)
	for i in 10:
		var l := Label.new(); l.custom_minimum_size = Vector2(90, 48); l.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
		l.vertical_alignment = VERTICAL_ALIGNMENT_CENTER; l.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART; l.add_theme_font_size_override("font_size", 11)
		var sb := StyleBoxFlat.new(); sb.bg_color = Color(0.1, 0.06, 0.04, 0.75); sb.set_corner_radius_all(6); l.add_theme_stylebox_override("normal", sb)
		bar.add_child(l); _spells.append(l)
	_debug = Label.new(); _debug.set_anchors_preset(Control.PRESET_TOP_RIGHT); _debug.position = Vector2(-330, 12); _debug.custom_minimum_size.x = 320
	_debug.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT; _debug.add_theme_font_size_override("font_size", 12); root.add_child(_debug)
	_sel = Label.new(); _sel.set_anchors_preset(Control.PRESET_CENTER_BOTTOM); _sel.position = Vector2(-200, -96); _sel.custom_minimum_size.x = 400
	_sel.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER; root.add_child(_sel)
	_log = Label.new(); _log.position = Vector2(16, 170); _log.add_theme_font_size_override("font_size", 13); root.add_child(_log)
	_target = Label.new(); _target.set_anchors_preset(Control.PRESET_CENTER_TOP); _target.position = Vector2(-150, 12); _target.custom_minimum_size.x = 300
	_target.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER; root.add_child(_target)
	_boss_box = VBoxContainer.new(); _boss_box.set_anchors_preset(Control.PRESET_CENTER_TOP); _boss_box.position = Vector2(-190, 40); _boss_box.custom_minimum_size.x = 520; root.add_child(_boss_box)
	_boss_name = Label.new(); _boss_name.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER; _boss_box.add_child(_boss_name)
	_boss_bar = ProgressBar.new(); _boss_bar.custom_minimum_size = Vector2(520, 18); _boss_bar.show_percentage = false
	var bsb := StyleBoxFlat.new(); bsb.bg_color = Color(0.6, 0.15, 0.55); _boss_bar.add_theme_stylebox_override("fill", bsb); _boss_box.add_child(_boss_bar)
	_boss_box.visible = false
	_reticle = Label.new(); _reticle.text = "+"; _reticle.set_anchors_preset(Control.PRESET_CENTER); _reticle.add_theme_font_size_override("font_size", 28)
	_reticle.position = Vector2(-8, -20); root.add_child(_reticle)
	log_line("Phase 1 — Feu : 1 à 0 = sorts, E = sort choisi, molette = choisir, Tab = verrouiller, clic droit = viser, U = ultime (test)")

func log_line(s: String) -> void:
	_lines.append(s)
	while _lines.size() > 7: _lines.remove_at(0)
	if _log: _log.text = "\n".join(_lines)

func _process(_dt: float) -> void:
	if w == null: return
	var c := w.bridge.caster
	_bars.hp.max_value = w.hero.max_hp; _bars.hp.value = w.hero.hp
	_bars.mp.max_value = c.max_mp; _bars.mp.value = c.mp
	_bars.ult.max_value = 100; _bars.ult.value = c.ult
	_bars.sta.max_value = w.hero.max_stamina; _bars.sta.value = w.hero.stamina
	_bars.lev.max_value = w.hero.max_lev; _bars.lev.value = w.hero.lev
	var sel := w.bridge.fire_skills[w.hero.selected_spell]
	var wtxt := ""
	if w.hero.weapons: wtxt = "Arme : %s (coup %d/%d)   ·   " % [w.hero.weapons.style().display_name, w.hero.weapons.combo + 1, w.hero.weapons.style().combos.size()]
	_sel.text = wtxt + "Sort choisi : %s — %s" % [sel.display_name, sel.role]
	var p := w.hero.global_position
	_debug.text = "%d IPS | %s\nposition %.1f ; %.1f ; %.1f\nsorts actifs %d | ennemis vivants %d" % [Engine.get_frames_per_second(), w.hero.state_name, p.x, p.y, p.z, w.bridge.world.spells.size(), w.bridge.enemies.filter(func(e): return e.is_alive()).size()]
	for i in 10:
		var sk := w.bridge.fire_skills[i]
		var cd := float(c.cooldowns.get("feu_%d" % i, 0.0))
		var key := "0" if i == 9 else str(i + 1)
		var extra := ("ULT %d%%" % int(c.ult)) if sk.is_ultimate else ("%.1f s" % cd if cd > 0.0 else "%d mana" % sk.mana_cost)
		_spells[i].text = "[%s] %s\n%s" % [key, sk.display_name, extra]
		_spells[i].modulate = Color(1, 0.85, 0.4) if i == w.hero.selected_spell else (Color(0.6, 0.6, 0.6) if cd > 0.0 else Color(1, 1, 1))
	if w.boss:
		var b := w.boss
		_boss_box.visible = b.is_alive() and b.global_position.distance_to(w.hero.global_position) < 30.0
		if _boss_box.visible:
			var ai: BossAI = b.ai
			_boss_name.text = "%s — phase %d / 3 — faiblesse : feu" % [b.data.display_name, ai.phase]
			_boss_bar.max_value = b.target.max_hp; _boss_bar.value = b.target.hp
	var t := w.lock.current
	_target.text = ("Cible : %s — %d PV" % [t.data.display_name, int(t.target.hp)]) if t else ""
	_reticle.modulate = Color(1, 0.5, 0.2) if w.hero.cam.aiming else Color(1, 1, 1, 0.5)
