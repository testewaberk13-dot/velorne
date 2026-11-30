class_name M05Arena
extends M04Arena
## Mission M-05 : trois invocations (Chasseur, Bouclier, Mage), capacites speciales avec recharge,
## jauge d'energie, fiches rapides, messages d'impossibilite, degats regroupes en melee,
## arene retrecie en mode tactile pour que les commandes ne la recouvrent pas.
## Regles d'invocation inchangees (SummonSlotManager de M-01, C-09 non tranche).
## Toutes les valeurs numeriques sont des PROPOSITIONS de prototype.

const ARENA_DESKTOP := Rect2(40.0, 214.0, 1072.0, 304.0)
const ARENA_TOUCH := Rect2(212.0, 214.0, 728.0, 290.0)
const ENERGY_MAX := 100.0
const ENERGY_START := 60.0
const ENERGY_REGEN := 4.0       # par seconde de temps de jeu
const ENERGY_PER_KILL := 15.0
const PIERCE_LENGTH := 450.0
const PIERCE_WIDTH := 22.0
const PIERCE_DAMAGE := 25.0
const TAUNT_TIME := 5.0
const TAUNT_SHIELD := 30.0
const EXPLOSION_RADIUS := 110.0
const EXPLOSION_DAMAGE := 40.0
const EXPLOSION_REACH := 320.0
const TEXT_MERGE_SEC := 0.45
const TYPES: Array[Dictionary] = [
	{"id": &"Chasseur", "hp": 35.0, "damage": 8.0, "attack_interval": 0.7, "move_speed": 160.0, "attack_range": 150.0,
	 "ranged": true, "cost": 25.0, "speed_label": "rapide", "shape": "triangle", "icon": "C", "color": Color(0.45, 0.75, 1.0),
	 "ability": "Tir perforant", "ability_desc": "traverse tous les ennemis alignés (25 dégâts)", "ability_cost": 20.0, "ability_cooldown": 8.0},
	{"id": &"Bouclier", "hp": 80.0, "damage": 5.0, "attack_interval": 1.0, "move_speed": 90.0, "attack_range": 36.0,
	 "slow_on_hit": 1.5, "cost": 35.0, "speed_label": "lent", "shape": "bouclier", "icon": "B", "color": Color(0.55, 0.9, 0.6),
	 "ability": "Provocation", "ability_desc": "attire les ennemis + bouclier de 30 PV pendant 5 s", "ability_cost": 25.0, "ability_cooldown": 12.0},
	{"id": &"Mage", "hp": 28.0, "damage": 18.0, "attack_interval": 2.0, "move_speed": 110.0, "attack_range": 120.0,
	 "ranged": true, "aoe_radius": 60.0, "cost": 40.0, "speed_label": "moyen", "shape": "losange", "icon": "M", "color": Color(0.85, 0.6, 1.0),
	 "ability": "Explosion", "ability_desc": "zone de 110 px autour de l'ennemi le plus proche (40 dégâts)", "ability_cost": 30.0, "ability_cooldown": 10.0},
]

signal ability_result(slot_index: int, result: String)

var touch_mode := false
var arena_rect := ARENA_DESKTOP
var energy := ENERGY_START
var last_message := ""
var _msg_t := 0.0
var _dmg_texts := {}
var _energy_bar: ProgressBar
var _energy_label: Label
var _ability_labels: Array[Label] = []
var _cards: Array[Label] = []
var _message_label: Label

func _ready() -> void:
	arena_rect = ARENA_TOUCH if touch_mode else ARENA_DESKTOP
	for i in SummonSlotManager.MAX_SLOTS:
		creatures.append(null)
	player = M04Player.new()
	player.position = start_pos()
	add_child(player)
	manager.slot_ready.connect(_on_slot_ready)
	if build_ui:
		_build_ui()
	if auto_spawn:
		spawn_enemy()
	log_event("Arène M-05 prête : 3 invocations, énergie, capacités (C / V).")
	_refresh()

func start_pos() -> Vector2:
	return arena_rect.position + Vector2(arena_rect.size.x * 0.25, arena_rect.size.y * 0.5)

func _unhandled_input(event: InputEvent) -> void:
	var k := event as InputEventKey
	if k != null and k.pressed and not k.echo:
		if k.physical_keycode == KEY_C:
			use_ability(0)
			return
		if k.physical_keycode == KEY_V:
			use_ability(1)
			return
	super(event)

func _process(delta: float) -> void:
	_msg_t = maxf(0.0, _msg_t - delta)
	super(delta)

## Pas de simulation (temps de jeu) : regles M-03, energie, separation, arene variable.
func step_world(dt: float, move_dir: Vector2 = Vector2.ZERO) -> void:
	if dt <= 0.0:
		return
	manager.tick(dt)
	energy = minf(ENERGY_MAX, energy + ENERGY_REGEN * dt)
	player.step(dt, move_dir, arena_rect)
	for c in creatures.duplicate():
		if c != null and not c.dead:
			c.step(dt, _nearest_enemy(c.position), player.position)
			c.position = c.position.clamp(arena_rect.position, arena_rect.end)
	for e in enemies.duplicate():
		if not e.dead:
			e.step(dt, creatures)
			e.position = e.position.clamp(arena_rect.position, arena_rect.end)
	if auto_spawn and enemies.is_empty():
		_respawn_timer -= dt
		if _respawn_timer <= 0.0:
			spawn_enemy()
	separate_units()

func separate_units(iterations: int = 2) -> void:
	super(iterations)
	player.position = player.position.clamp(arena_rect.position, arena_rect.end)
	for c in active_creatures():
		c.position = c.position.clamp(arena_rect.position, arena_rect.end)
	for e in enemies:
		e.position = e.position.clamp(arena_rect.position, arena_rect.end)

func select_next(d: int) -> void:
	selected = posmod(selected + d, TYPES.size())
	_refresh()

func type_info(i: int) -> Dictionary:
	return TYPES[i]

## Fiche rapide d'un type d'invocation.
func card_text(i: int) -> String:
	var t: Dictionary = TYPES[i]
	return "%s — %d PV · %d dégâts · vitesse %s · portée %d%s · coût %d\nCapacité : %s (%d énergie, %d s) : %s" % [
		String(t["id"]), int(t["hp"]), int(t["damage"]), t["speed_label"], int(t["attack_range"]),
		" (zone %d)" % int(t["aoe_radius"]) if t.has("aoe_radius") else "", int(t["cost"]),
		t["ability"], int(t["ability_cost"]), int(t["ability_cooldown"]), t["ability_desc"]]

func summon_type(type_index: int) -> int:
	var t: Dictionary = TYPES[type_index]
	var no_slot := not manager.can_summon()
	var no_energy := energy < float(t["cost"])
	if no_slot or no_energy:
		var why := ""
		if no_slot and no_energy:
			why = "aucun slot libre et énergie insuffisante (%d/%d)" % [int(energy), int(t["cost"])]
		elif no_slot:
			why = "aucun slot libre"
		else:
			why = "énergie insuffisante (%d/%d)" % [int(energy), int(t["cost"])]
		show_message("Invocation impossible : " + why + ".")
		_refresh()
		return -1
	energy -= float(t["cost"])
	var slot := manager.summon(t["id"])
	var c := M05Creature.new()
	c.setup(t["id"], t, slot)
	c.arena = self
	c.position = (player.position + Vector2(-40.0 if slot == 0 else 40.0, 34.0)).clamp(arena_rect.position, arena_rect.end)
	c.died.connect(_on_creature_died)
	c.hit_landed.connect(_on_hit_from.bind(c))
	add_child(c)
	creatures[slot] = c
	log_event("%s invoqué dans le slot %d (-%d énergie)." % [String(t["id"]), slot + 1, int(t["cost"])])
	_refresh()
	return slot

func spawn_enemy(at: Vector2 = Vector2.INF) -> M03Enemy:
	var e := M05Enemy.new()
	e.position = arena_rect.get_center() + Vector2(arena_rect.size.x * 0.3, randf_range(-60.0, 60.0)) if at == Vector2.INF else at
	e.died.connect(_on_enemy_died)
	e.hit_landed.connect(_on_hit)
	add_child(e)
	enemies.append(e)
	log_event("Un ennemi apparaît.")
	return e

## Capacite speciale de la creature du slot. Retourne "ok", "vide", "recharge", "energie" ou "cible".
func use_ability(slot: int) -> String:
	var res := _try_ability(slot)
	ability_result.emit(slot, res)
	_refresh()
	return res

func _try_ability(slot: int) -> String:
	var c = creatures[slot] if slot >= 0 and slot < creatures.size() else null
	if c == null:
		show_message("Capacité impossible : le slot %d est vide." % (slot + 1))
		return "vide"
	if c.ability_cd_left > 0.0:
		show_message("%s : %s en recharge (%d s)." % [String(c.summon_id), c.ability_name, int(ceil(c.ability_cd_left))])
		return "recharge"
	if energy < c.ability_cost:
		show_message("%s : énergie insuffisante (%d/%d)." % [c.ability_name, int(energy), int(c.ability_cost)])
		return "energie"
	if not _do_ability(c):
		show_message("%s : aucune cible à portée." % c.ability_name)
		return "cible"
	energy -= c.ability_cost
	c.ability_cd_left = c.ability_cooldown
	log_event("%s utilise %s (-%d énergie)." % [String(c.summon_id), c.ability_name, int(c.ability_cost)])
	return "ok"

func _do_ability(c: M05Creature) -> bool:
	match c.ability_name:
		"Tir perforant":
			var t := _nearest_enemy(c.position)
			if t == null:
				return false
			var dir := (t.position - c.position).normalized()
			var end := c.position + dir * PIERCE_LENGTH
			for e in enemies.duplicate():
				if not e.dead and Geometry2D.get_closest_point_to_segment(e.position, c.position, end).distance_to(e.position) <= PIERCE_WIDTH:
					e.take_damage(PIERCE_DAMAGE)
					_on_hit(e, PIERCE_DAMAGE)
			_add_fx(M05Fx.trait_fx(c.position, end, Color(0.6, 0.9, 1.0), 6.0))
			return true
		"Provocation":
			c.taunt_t = TAUNT_TIME
			c.shield_hp = TAUNT_SHIELD
			_add_fx(M05Fx.zone_fx(c.position, M05Enemy.TAUNT_RANGE, Color(0.6, 0.9, 1.0)))
			return true
		"Explosion":
			var t := _nearest_enemy(c.position)
			if t == null or t.position.distance_to(c.position) > EXPLOSION_REACH:
				return false
			var center := t.position
			damage_area(center, EXPLOSION_RADIUS, EXPLOSION_DAMAGE)
			_add_fx(M05Fx.zone_fx(center, EXPLOSION_RADIUS, Color(0.9, 0.5, 1.0)))
			return true
	return false

## Degats de zone. Retourne le nombre d'ennemis touches.
func damage_area(center: Vector2, r: float, dmg: float, exclude: Node2D = null) -> int:
	var n := 0
	for e in enemies.duplicate():
		if not e.dead and e != exclude and e.position.distance_to(center) <= r:
			e.take_damage(dmg)
			_on_hit(e, dmg)
			n += 1
	if exclude != null:
		_add_fx(M05Fx.zone_fx(center, r, Color(0.85, 0.6, 1.0)))
	return n

func show_message(text: String) -> void:
	last_message = text
	_msg_t = 3.0
	log_event(text)

func _on_enemy_died(e: M03Enemy) -> void:
	energy = minf(ENERGY_MAX, energy + ENERGY_PER_KILL)
	super(e)

func _on_hit_from(target: Node2D, amount: float, c: M05Creature) -> void:
	if c.ranged and is_instance_valid(target):
		_add_fx(M05Fx.trait_fx(c.position, target.position, c.color, 3.0))
	_on_hit(target, amount)

## Degats regroupes : un seul chiffre par cible, cumule pendant 0,45 s ; un seul anneau d'impact.
func _on_hit(target: Node2D, amount: float) -> void:
	if not is_instance_valid(target):
		return
	var key := target.get_instance_id()
	var f = _dmg_texts.get(key)
	if f != null and is_instance_valid(f) and f.t < TEXT_MERGE_SEC:
		f.add_amount(amount)
		f.position = target.position
		return
	var col := Color(1.0, 0.9, 0.4) if target is M03Enemy else Color(1.0, 0.45, 0.4)
	var nf := M05Fx.damage_text(target.position, amount, col)
	_add_fx(nf)
	_dmg_texts[key] = nf
	_add_fx(M04Fx.make("impact", target.position, Color(1.0, 0.95, 0.6)))

func reset() -> void:
	super()
	energy = ENERGY_START
	last_message = ""
	_msg_t = 0.0
	_dmg_texts.clear()
	player.position = start_pos()
	_refresh()

## Disposition des commandes tactiles : sur les cotes, hors de l'arene tactile (212..940).
static func touch_layout() -> Dictionary:
	return {
		"joy_center": Vector2(104.0, 448.0), "joy_r": 64.0, "joy_zone": Rect2(0.0, 214.0, 208.0, 434.0),
		"buttons": [
			{"label": "Attaque", "key": KEY_SPACE, "pos": Vector2(1092.0, 566.0), "r": 50.0},
			{"label": "Invoquer", "key": KEY_F, "pos": Vector2(1000.0, 608.0), "r": 34.0},
			{"label": "Cap. 1", "key": KEY_C, "pos": Vector2(1000.0, 494.0), "r": 34.0},
			{"label": "Cap. 2", "key": KEY_V, "pos": Vector2(1100.0, 448.0), "r": 34.0},
			{"label": "Choix", "key": KEY_TAB, "pos": Vector2(1000.0, 398.0), "r": 30.0},
			{"label": "x10", "key": KEY_T, "pos": Vector2(1100.0, 354.0), "r": 28.0},
			{"label": "Ennemi", "key": KEY_N, "pos": Vector2(1000.0, 306.0), "r": 26.0},
		],
	}

func _draw() -> void:
	draw_rect(arena_rect.grow(16.0), Color(0.16, 0.2, 0.17))
	draw_rect(arena_rect.grow(16.0), Color(0.55, 0.5, 0.35), false, 3.0)

# ---------------- interface ----------------
func _build_ui() -> void:
	var layer := CanvasLayer.new()
	add_child(layer)
	var top := VBoxContainer.new()
	top.position = Vector2(12.0, 4.0)
	top.custom_minimum_size = Vector2(1128.0, 0.0)
	top.add_theme_constant_override("separation", 3)
	layer.add_child(top)
	var row0 := HBoxContainer.new()
	top.add_child(row0)
	var title := Label.new()
	title.text = "Dix Ombres - arène d'invocation (M-05)"
	title.custom_minimum_size = Vector2(430.0, 0.0)
	row0.add_child(title)
	_energy_label = Label.new()
	_energy_label.custom_minimum_size = Vector2(170.0, 0.0)
	_energy_label.add_theme_color_override("font_color", Color(1.0, 0.85, 0.35))
	row0.add_child(_energy_label)
	_energy_bar = ProgressBar.new()
	_energy_bar.max_value = ENERGY_MAX
	_energy_bar.show_percentage = false
	_energy_bar.custom_minimum_size = Vector2(300.0, 14.0)
	_energy_bar.size_flags_vertical = Control.SIZE_SHRINK_CENTER
	var sb := StyleBoxFlat.new()
	sb.bg_color = Color(1.0, 0.8, 0.25)
	_energy_bar.add_theme_stylebox_override("fill", sb)
	row0.add_child(_energy_bar)
	var slots := HBoxContainer.new()
	slots.add_theme_constant_override("separation", 16)
	top.add_child(slots)
	for i in SummonSlotManager.MAX_SLOTS:
		var col := VBoxContainer.new()
		col.custom_minimum_size = Vector2(330.0, 0.0)
		col.add_theme_constant_override("separation", 0)
		slots.add_child(col)
		var st := Label.new()
		st.add_theme_font_size_override("font_size", 16)
		col.add_child(st)
		_slot_states.append(st)
		var bar := ProgressBar.new()
		bar.max_value = SummonSlotManager.RESPAWN_DELAY_SEC
		bar.show_percentage = false
		bar.custom_minimum_size = Vector2(310.0, 8.0)
		col.add_child(bar)
		_bars.append(bar)
		var ab := Label.new()
		ab.add_theme_font_size_override("font_size", 13)
		col.add_child(ab)
		_ability_labels.append(ab)
	var right := VBoxContainer.new()
	slots.add_child(right)
	_counters = Label.new()
	_counters.add_theme_font_size_override("font_size", 16)
	right.add_child(_counters)
	_message_label = Label.new()
	_message_label.add_theme_color_override("font_color", Color(1.0, 0.6, 0.3))
	_message_label.add_theme_font_size_override("font_size", 13)
	_message_label.custom_minimum_size = Vector2(420.0, 0.0)
	_message_label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	right.add_child(_message_label)
	_info = Label.new()
	_info.visible = false
	right.add_child(_info)
	var row := HBoxContainer.new()
	row.add_theme_constant_override("separation", 4)
	top.add_child(row)
	_add_button(row, "< Invocation", select_next.bind(-1))
	_add_button(row, "Invocation >", select_next.bind(1))
	_summon_button = _add_button(row, "Invoquer (F)", summon_selected)
	_add_button(row, "Attaquer (Espace)", player_attack)
	_add_button(row, "Capacité 1 (C)", use_ability.bind(0))
	_add_button(row, "Capacité 2 (V)", use_ability.bind(1))
	_speed_button = _add_button(row, "Vitesse", toggle_speed)
	_add_button(row, "Ennemi (N)", spawn_enemy.bind(Vector2.INF))
	_add_button(row, "Recommencer (R)", reset)
	for b in row.get_children():
		b.add_theme_font_size_override("font_size", 14)
	var cards := HBoxContainer.new()
	cards.add_theme_constant_override("separation", 8)
	top.add_child(cards)
	for i in TYPES.size():
		var l := Label.new()
		l.custom_minimum_size = Vector2(370.0, 0.0)
		l.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
		l.size_flags_vertical = Control.SIZE_SHRINK_BEGIN
		l.add_theme_font_size_override("font_size", 11)
		cards.add_child(l)
		_cards.append(l)
	_banner = Label.new()
	_banner.add_theme_font_size_override("font_size", 32)
	_banner.add_theme_color_override("font_color", Color(0.5, 1.0, 0.6))
	_banner.add_theme_color_override("font_outline_color", Color.BLACK)
	_banner.add_theme_constant_override("outline_size", 6)
	_banner.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	_banner.position = Vector2(arena_rect.position.x, arena_rect.position.y + 6.0)
	_banner.size = Vector2(arena_rect.size.x, 46.0)
	layer.add_child(_banner)
	_log_label = Label.new()
	_log_label.position = Vector2(arena_rect.position.x - 20.0, arena_rect.end.y + 18.0)
	_log_label.add_theme_font_size_override("font_size", 13)
	layer.add_child(_log_label)
	if not touch_mode:
		var help := Label.new()
		help.text = "Déplacer : ZQSD / WASD / flèches  ·  Attaquer : Espace  ·  Choisir : Tab ou 1-3  ·  Invoquer : F  ·  Capacités : C (slot 1), V (slot 2)  ·  Vitesse : T  ·  Ennemi : N  ·  Recommencer : R"
		help.add_theme_font_size_override("font_size", 11)
		help.position = Vector2(12.0, 630.0)
		layer.add_child(help)

func _refresh() -> void:
	if not build_ui or _cards.is_empty():
		return
	for i in SummonSlotManager.MAX_SLOTS:
		_slot_states[i].text = slot_indicator_text(i)
		_slot_states[i].add_theme_color_override("font_color", STATE_COLORS[slot_state(i)])
		_bars[i].value = manager.cooldown_left(i)
		var c = creatures[i]
		if c == null:
			_ability_labels[i].text = "Capacité (%s) : —" % ("C" if i == 0 else "V")
			_ability_labels[i].add_theme_color_override("font_color", Color(0.6, 0.6, 0.6))
		elif c.ability_cd_left > 0.0:
			_ability_labels[i].text = "%s (%s) : recharge %d s" % [c.ability_name, "C" if i == 0 else "V", int(ceil(c.ability_cd_left))]
			_ability_labels[i].add_theme_color_override("font_color", Color(0.9, 0.6, 0.4))
		else:
			_ability_labels[i].text = "%s (%s) : prête — %d énergie" % [c.ability_name, "C" if i == 0 else "V", int(c.ability_cost)]
			_ability_labels[i].add_theme_color_override("font_color", Color(0.5, 1.0, 0.6) if energy >= c.ability_cost else Color(1.0, 0.85, 0.35))
	_energy_label.text = "Énergie : %d / %d" % [int(energy), int(ENERGY_MAX)]
	_energy_bar.value = energy
	_counters.text = "Ennemis tués : %d   ·   Invocations perdues : %d" % [kills, creature_deaths]
	_message_label.text = last_message if _msg_t > 0.0 else ""
	for i in TYPES.size():
		_cards[i].text = ("> " if i == selected else "") + card_text(i)
		_cards[i].add_theme_color_override("font_color", Color(1.0, 1.0, 0.75) if i == selected else Color(0.72, 0.72, 0.72))
	# bouton toujours cliquable : en cas d'impossibilite, un message explique pourquoi
	var possible := manager.can_summon() and energy >= float(TYPES[selected]["cost"])
	_summon_button.text = "Invoquer %s (F)%s" % [String(TYPES[selected]["id"]), "" if possible else " ×"]
	_summon_button.modulate = Color.WHITE if possible else Color(1, 1, 1, 0.55)
	_speed_button.text = "x%d (T)" % int(SPEEDS[speed_index])
	_log_label.text = "\n".join(_log_lines)
	_banner.text = banner_text
	queue_redraw()
