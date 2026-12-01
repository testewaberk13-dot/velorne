class_name M04Arena
extends M03Arena
## Mission M-04 : combat plus lisible. Herite de M-03 ; les fichiers de M-03 ne sont pas modifies.
## Regles d'invocation inchangees : SummonSlotManager de M-01 tel quel (C-09 non tranche).
## Ajouts : formes et icones par type, barres de vie avec chiffres, elan + impact + degats flottants,
## fondu de mort avec particules, separation simple des unites, indicateur d'etat par slot,
## message « Slot N pret », compteurs, bouton « Recommencer » (touche R).

signal slot_ready_shown(slot_index: int)

const START_POS := Vector2(326.0, 349.0)
const READY_BANNER_SEC := 2.0
const SEPARATION_GAP := 2.0
## Apparence par type (forme, icone) : PROPOSITION de prototype.
const LOOKS := {
	&"Chasseur": {"shape": "triangle", "icon": "C"},
	&"Bouclier": {"shape": "bouclier", "icon": "B"},
	&"Lame": {"shape": "losange", "icon": "L"},
}
const STATE_COLORS := {"libre": Color(0.35, 0.85, 0.45), "occupe": Color(0.45, 0.7, 1.0), "indisponible": Color(0.95, 0.4, 0.35)}

var banner_text := ""
var _banner_t := 0.0
var _fx_nodes: Array = []
var _slot_states: Array[Label] = []
var _counters: Label
var _banner: Label

func _ready() -> void:
	for i in SummonSlotManager.MAX_SLOTS:
		creatures.append(null)
	player = M04Player.new()
	player.position = START_POS
	add_child(player)
	manager.slot_ready.connect(_on_slot_ready)
	if build_ui:
		_build_ui()
	if auto_spawn:
		spawn_enemy()
	log_event("Arène M-04 prête. Tab/1-3 choisir, F invoquer, Espace attaquer, R recommencer.")
	_refresh()

func _unhandled_input(event: InputEvent) -> void:
	var k := event as InputEventKey
	if k != null and k.pressed and not k.echo and k.physical_keycode == KEY_R:
		reset()
		return
	super(event)

func _process(delta: float) -> void:
	_banner_t = maxf(0.0, _banner_t - delta)
	if _banner_t <= 0.0:
		banner_text = ""
	super(delta)

## Pas de simulation : regles de M-03, puis separation des unites.
func step_world(dt: float, move_dir: Vector2 = Vector2.ZERO) -> void:
	super(dt, move_dir)
	if dt > 0.0:
		separate_units()

## Separation simple, sans moteur physique : deux corps qui se chevauchent sont ecartes a parts egales.
func separate_units(iterations: int = 2) -> void:
	var units: Array = [player]
	units.append_array(active_creatures())
	for e in enemies:
		if not e.dead:
			units.append(e)
	for _it in iterations:
		for i in units.size():
			for j in range(i + 1, units.size()):
				var a: Node2D = units[i]
				var b: Node2D = units[j]
				var d := b.position - a.position
				var min_d: float = a.body_radius() + b.body_radius() + SEPARATION_GAP
				var l := d.length()
				if l >= min_d:
					continue
				var n := d / l if l > 0.001 else Vector2.RIGHT.rotated(float(i * 7 + j))
				var push := (min_d - l) * 0.5
				a.position -= n * push
				b.position += n * push
	for u in units:
		u.position = u.position.clamp(BOUNDS.position, BOUNDS.end)

## Etat affiche d'un slot : "libre", "occupe" ou "indisponible".
func slot_state(i: int) -> String:
	if manager.is_slot_active(i):
		return "occupe"
	if manager.cooldown_left(i) > 0.0:
		return "indisponible"
	return "libre"

func slot_indicator_text(i: int) -> String:
	match slot_state(i):
		"occupe":
			var c = creatures[i]
			return "Slot %d - OCCUPÉ : %s %d/%d PV" % [i + 1, String(manager.get_summon_id(i)), int(ceil(c.hp)) if c else 0, int(c.max_hp) if c else 0]
		"indisponible":
			return "Slot %d - INDISPONIBLE : %d s" % [i + 1, int(ceil(manager.cooldown_left(i)))]
		_:
			return "Slot %d - LIBRE" % (i + 1)

func summon_type(type_index: int) -> int:
	var t: Dictionary = SUMMON_TYPES[type_index].duplicate()
	t.merge(LOOKS.get(t["id"], {}), true)
	var slot := manager.summon(t["id"])
	if slot == -1:
		log_event("Invocation refusee : aucun slot disponible.")
		_refresh()
		return -1
	var c := M04Creature.new()
	c.setup(t["id"], t, slot)
	c.position = (player.position + Vector2(-40.0 if slot == 0 else 40.0, 34.0)).clamp(BOUNDS.position, BOUNDS.end)
	c.died.connect(_on_creature_died)
	c.hit_landed.connect(_on_hit)
	add_child(c)
	creatures[slot] = c
	log_event("%s invoque dans le slot %d." % [String(t["id"]), slot + 1])
	_refresh()
	return slot

func spawn_enemy(at: Vector2 = Vector2.INF) -> M03Enemy:
	var e := M04Enemy.new()
	e.position = BOUNDS.get_center() + Vector2(260.0, randf_range(-80.0, 80.0)) if at == Vector2.INF else at
	e.died.connect(_on_enemy_died)
	e.hit_landed.connect(_on_hit)
	add_child(e)
	enemies.append(e)
	log_event("Un ennemi apparait.")
	return e

func player_attack() -> void:
	var hit := player.try_attack(enemies)
	if hit != null:
		_on_hit(hit, player.damage)
		log_event("Le joueur frappe l'ennemi (%d PV restants)." % int(ceil(hit.hp)))

## Remet la scene dans son etat initial.
func reset() -> void:
	for c in creatures:
		if c != null and is_instance_valid(c):
			c.queue_free()
	for e in enemies:
		if is_instance_valid(e):
			e.queue_free()
	for f in _fx_nodes:
		if is_instance_valid(f):
			f.queue_free()
	creatures.clear()
	for i in SummonSlotManager.MAX_SLOTS:
		creatures.append(null)
	enemies.clear()
	_fx_nodes.clear()
	manager = SummonSlotManager.new()
	manager.slot_ready.connect(_on_slot_ready)
	kills = 0
	creature_deaths = 0
	selected = 0
	speed_index = 0
	_respawn_timer = 0.0
	banner_text = ""
	_banner_t = 0.0
	player.position = START_POS
	_log_lines.clear()
	if auto_spawn:
		spawn_enemy()
	log_event("Partie recommencée.")
	_refresh()

func _add_fx(f: M04Fx) -> void:
	add_child(f)
	_fx_nodes.append(f)
	_fx_nodes = _fx_nodes.filter(func(n): return is_instance_valid(n))

func _on_hit(target: Node2D, amount: float) -> void:
	if not is_instance_valid(target):
		return
	_add_fx(M04Fx.make("impact", target.position, Color(1.0, 0.95, 0.6)))
	_add_fx(M04Fx.make("texte", target.position, Color(1.0, 0.9, 0.4), "-%d" % int(amount)))

func _on_creature_died(c: M03Creature) -> void:
	_add_fx(M04Fx.make("mort", c.position, c.color, "", "cercle", M03Creature.RADIUS))
	super(c)

func _on_enemy_died(e: M03Enemy) -> void:
	_add_fx(M04Fx.make("mort", e.position, Color(0.85, 0.25, 0.25), "", "carre", M03Enemy.HALF))
	super(e)

func _on_slot_ready(slot_index: int) -> void:
	banner_text = "Slot %d prêt" % (slot_index + 1)
	_banner_t = READY_BANNER_SEC
	log_event(banner_text + " : invocation de nouveau possible.")
	slot_ready_shown.emit(slot_index)

# ---------------- interface ----------------
func _build_ui() -> void:
	var layer := CanvasLayer.new()
	add_child(layer)
	var top := VBoxContainer.new()
	top.position = Vector2(12.0, 6.0)
	top.custom_minimum_size = Vector2(1128.0, 0.0)
	layer.add_child(top)
	var title := Label.new()
	title.text = "Dix Ombres - arène d'invocation (M-04)"
	top.add_child(title)
	var slots := HBoxContainer.new()
	slots.add_theme_constant_override("separation", 16)
	top.add_child(slots)
	for i in SummonSlotManager.MAX_SLOTS:
		var col := VBoxContainer.new()
		col.custom_minimum_size = Vector2(320.0, 0.0)
		slots.add_child(col)
		var st := Label.new()
		st.add_theme_font_size_override("font_size", 17)
		col.add_child(st)
		_slot_states.append(st)
		var bar := ProgressBar.new()
		bar.max_value = SummonSlotManager.RESPAWN_DELAY_SEC
		bar.show_percentage = false
		bar.custom_minimum_size = Vector2(300.0, 10.0)
		col.add_child(bar)
		_bars.append(bar)
	var right := VBoxContainer.new()
	slots.add_child(right)
	_counters = Label.new()
	_counters.add_theme_font_size_override("font_size", 17)
	right.add_child(_counters)
	_info = Label.new()
	right.add_child(_info)
	var row := HBoxContainer.new()
	top.add_child(row)
	_add_button(row, "< Invocation", select_next.bind(-1))
	_add_button(row, "Invocation >", select_next.bind(1))
	_summon_button = _add_button(row, "Invoquer (F)", summon_selected)
	_add_button(row, "Attaquer (Espace)", player_attack)
	_speed_button = _add_button(row, "Vitesse", toggle_speed)
	_add_button(row, "Nouvel ennemi (N)", spawn_enemy.bind(Vector2.INF))
	_add_button(row, "Recommencer (R)", reset)
	var help := Label.new()
	help.text = "Deplacer : ZQSD / WASD / fleches  ·  Attaquer : Espace  ·  Choisir : Tab ou 1-3  ·  Invoquer : F  ·  Vitesse : T  ·  Nouvel ennemi : N  ·  Recommencer : R"
	help.add_theme_font_size_override("font_size", 12)
	top.add_child(help)
	_banner = Label.new()
	_banner.add_theme_font_size_override("font_size", 34)
	_banner.add_theme_color_override("font_color", Color(0.5, 1.0, 0.6))
	_banner.add_theme_color_override("font_outline_color", Color.BLACK)
	_banner.add_theme_constant_override("outline_size", 6)
	_banner.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	_banner.position = Vector2(0.0, 172.0)
	_banner.size = Vector2(1152.0, 50.0)
	layer.add_child(_banner)
	_log_label = Label.new()
	_log_label.position = Vector2(12.0, 556.0)
	_log_label.add_theme_font_size_override("font_size", 14)
	layer.add_child(_log_label)

func _refresh() -> void:
	if not build_ui or _info == null:
		return
	for i in SummonSlotManager.MAX_SLOTS:
		_slot_states[i].text = slot_indicator_text(i)
		_slot_states[i].add_theme_color_override("font_color", STATE_COLORS[slot_state(i)])
		_bars[i].value = manager.cooldown_left(i)
	var t: Dictionary = SUMMON_TYPES[selected]
	_counters.text = "Ennemis tués : %d   ·   Invocations perdues : %d" % [kills, creature_deaths]
	_info.text = "Invocation choisie : %s (%s)  PV %d, dégâts %d" % [String(t["id"]), LOOKS[t["id"]]["shape"], int(t["hp"]), int(t["damage"])]
	_summon_button.disabled = not manager.can_summon()
	_speed_button.text = "Vitesse du temps : x%d (T)" % int(SPEEDS[speed_index])
	_log_label.text = "\n".join(_log_lines)
	_banner.text = banner_text
	queue_redraw()
