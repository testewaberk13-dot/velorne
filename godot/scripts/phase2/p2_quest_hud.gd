## Journal de quête et invite d'interaction (P2-04 / P2-05) : objectif en cours en haut à droite,
## journal complet avec la touche J, invite « [G] Parler à … » près d'un PNJ, flèche vers l'objectif.
class_name P2QuestHud
extends CanvasLayer

var w: BrumevalWorld
var tracker: Label
var prompt: Label
var journal: PanelContainer
var journal_text: RichTextLabel
var talk_btn: Button

func setup(world: BrumevalWorld) -> void:
	w = world; layer = 5; name = "QuestHUD"
	tracker = Label.new(); tracker.set_anchors_preset(Control.PRESET_TOP_RIGHT); tracker.position = Vector2(-430, 255)
	tracker.custom_minimum_size = Vector2(410, 0); tracker.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	tracker.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART; tracker.add_theme_font_size_override("font_size", 16)
	tracker.add_theme_color_override("font_outline_color", Color.BLACK); tracker.add_theme_constant_override("outline_size", 6); add_child(tracker)
	prompt = Label.new(); prompt.set_anchors_preset(Control.PRESET_CENTER); prompt.position = Vector2(-160, 90); prompt.custom_minimum_size = Vector2(320, 0)
	prompt.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER; prompt.add_theme_font_size_override("font_size", 18)
	prompt.add_theme_color_override("font_outline_color", Color.BLACK); prompt.add_theme_constant_override("outline_size", 6); add_child(prompt)
	talk_btn = Button.new(); talk_btn.text = "Parler"; talk_btn.set_anchors_preset(Control.PRESET_BOTTOM_RIGHT); talk_btn.position = Vector2(-330, -250)
	talk_btn.custom_minimum_size = Vector2(110, 60); talk_btn.focus_mode = Control.FOCUS_NONE; talk_btn.pressed.connect(func(): w.interact())
	talk_btn.visible = false; add_child(talk_btn)
	journal = PanelContainer.new(); journal.set_anchors_preset(Control.PRESET_CENTER); journal.position = Vector2(-260, -200); journal.custom_minimum_size = Vector2(520, 300)
	var sb := StyleBoxFlat.new(); sb.bg_color = Color(0.1, 0.08, 0.06, 0.93); sb.set_corner_radius_all(8); sb.border_color = Color(0.8, 0.65, 0.35); sb.set_border_width_all(2)
	sb.content_margin_left = 16; sb.content_margin_right = 16; sb.content_margin_top = 12; sb.content_margin_bottom = 12
	journal.add_theme_stylebox_override("panel", sb)
	journal_text = RichTextLabel.new(); journal_text.bbcode_enabled = true; journal_text.fit_content = true; journal.add_child(journal_text)
	journal.visible = false; add_child(journal)

func journal_bbcode() -> String:
	var q := w.quest
	var s := "[b][font_size=20]Journal de quête[/font_size][/b]\n\n[b]%s[/b]%s\n" % [P2IntroQuest.TITLE, "  [color=#9be27a](terminée)[/color]" if q.is_done() else ("" if q.accepted else "  [color=#aaa](à découvrir)[/color]")]
	for i in P2IntroQuest.STEPS.size():
		var mark := "☐"
		if q.step > i or q.is_done(): mark = "☑"
		elif q.accepted and q.step == i: mark = "▶"
		var txt: String = P2IntroQuest.STEPS[i]
		if i == 4 and q.step == 4: txt += " (%d/3)" % (3 - q.trial_left)
		s += "%s %s\n" % [mark, txt]
	s += "\n[font_size=13]Récompense (paramètre de test) : +%d XP, +%d or.[/font_size]" % [P2IntroQuest.REWARD_XP, P2IntroQuest.REWARD_GOLD]
	if w.main_quest_accepted: s += "\n\n[b]Le chef de guerre[/b]\n▶ Vaincre Grakhul au nord de la forêt (phase suivante)"
	if w.saga: s += "\n\n" + w.saga.journal_bbcode()   # N1
	if w.narr: s += "\n\n" + w.narr.journal_bbcode()
	if w.bru_life: s += "\n\n" + w.bru_life.journal_bbcode()
	return s

func toggle_journal() -> void:
	journal.visible = not journal.visible
	if journal.visible: journal_text.text = journal_bbcode()

func _process(_dt: float) -> void:
	if w == null or w.quest == null: return
	var q := w.quest
	var t := "◆ %s\n%s" % [P2IntroQuest.TITLE, q.objective()]
	var tgt := w.quest_target_pos()
	if tgt != Vector3.INF:
		t += "  (%d m)" % int(w.hero.global_position.distance_to(tgt))
	if w.day: t = "Heure : %s\n" % w.day.clock() + t
	tracker.text = t
	var n: P2Npc = w.nearest_npc()
	var free := n != null and not w.ui.is_open
	prompt.text = ("[G] Parler à %s" % n.short_name) if free else ""
	if w.bru_life and not w.ui.is_open:
		var a := w.bru_life.nearest_action()
		if w.narr:
			var b := w.narr.nearest_action(Vector2(w.hero.global_position.x - w.v4.OX, w.hero.global_position.z - w.v4.OZ))
			if not b.is_empty() and (a.is_empty() or float(b.d) < float(a.d)): a = b
		if not a.is_empty() and (n == null or float(a.d) < n.global_position.distance_to(w.hero.global_position)): prompt.text = "[G] " + str(a.label)
	if prompt.text == "" and not w.ui.is_open and w.v4 and not w.near_closed_door().is_empty(): prompt.text = "[G] Porte"
	talk_btn.visible = free and w.touch != null and w.touch.visible
	if journal.visible: journal_text.text = journal_bbcode()
