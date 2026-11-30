class_name M03Arena
extends Node2D
## Mission M-03 : petite arene 2D jouable. Le systeme d'invocations de M-01
## (SummonSlotManager, non modifie) est branche sur une boucle de jeu :
## le joueur choisit une invocation, invoque jusqu'a 2 creatures, qui combattent un ennemi.
## Quand une creature meurt, son slot est indisponible 60 s de temps de jeu (regle M-01).
## C-09 non tranche : le comportement de M-01 (delai attache au slot libere) est repris tel quel.
##
## Commandes (touches physiques : ZQSD sur AZERTY = WASD sur QWERTY) : deplacer = ZQSD/WASD ou fleches ;
## Espace ou J = attaquer ; Tab ou 1-3 = choisir l'invocation ; F = invoquer ; T = vitesse x1/x10 ; N = nouvel ennemi.
## Tous les boutons sont aussi cliquables a la souris.

signal logged(text: String)

const BOUNDS := Rect2(40.0, 166.0, 1072.0, 366.0)
const SPEEDS: Array[float] = [1.0, 10.0]  # x10 : uniquement pour tester les delais plus vite
const ENEMY_RESPAWN_SEC := 4.0
## Types d'invocation de la demo : noms repris de la transmission, valeurs = PROPOSITIONS non validees.
const SUMMON_TYPES: Array[Dictionary] = [
	{"id": &"Chasseur", "hp": 35.0, "damage": 9.0, "attack_interval": 0.8, "move_speed": 150.0, "attack_range": 36.0, "color": Color(0.45, 0.75, 1.0)},
	{"id": &"Bouclier", "hp": 70.0, "damage": 5.0, "attack_interval": 1.0, "move_speed": 100.0, "attack_range": 36.0, "color": Color(0.55, 0.9, 0.6)},
	{"id": &"Lame", "hp": 45.0, "damage": 12.0, "attack_interval": 1.2, "move_speed": 125.0, "attack_range": 38.0, "color": Color(0.8, 0.6, 1.0)},
]

## false dans les tests : pas d'ennemi automatique ni d'interface.
var auto_spawn := true
var build_ui := true

var manager := SummonSlotManager.new()
var creatures: Array = []  # une entree par slot : M03Creature ou null
var enemies: Array = []    # M03Enemy vivants
var player: M03Player
var selected := 0
var speed_index := 0
var kills := 0
var creature_deaths := 0
var _respawn_timer := 0.0
var _log_lines: Array[String] = []

var _slot_labels: Array[Label] = []
var _bars: Array[ProgressBar] = []
var _info: Label
var _log_label: Label
var _summon_button: Button
var _speed_button: Button

func _ready() -> void:
	for i in SummonSlotManager.MAX_SLOTS:
		creatures.append(null)
	player = M03Player.new()
	player.position = BOUNDS.get_center() + Vector2(-250.0, 0.0)
	add_child(player)
	if build_ui:
		_build_ui()
	if auto_spawn:
		spawn_enemy()
	log_event("Arene M-03 prete. Choisis une invocation (Tab ou 1-3), invoque (F), attaque (Espace).")
	_refresh()

func _process(delta: float) -> void:
	var dir := Vector2.ZERO
	if Input.is_physical_key_pressed(KEY_W) or Input.is_physical_key_pressed(KEY_UP):
		dir.y -= 1.0
	if Input.is_physical_key_pressed(KEY_S) or Input.is_physical_key_pressed(KEY_DOWN):
		dir.y += 1.0
	if Input.is_physical_key_pressed(KEY_A) or Input.is_physical_key_pressed(KEY_LEFT):
		dir.x -= 1.0
	if Input.is_physical_key_pressed(KEY_D) or Input.is_physical_key_pressed(KEY_RIGHT):
		dir.x += 1.0
	step_world(delta * SPEEDS[speed_index], dir)
	_refresh()

func _unhandled_input(event: InputEvent) -> void:
	var k := event as InputEventKey
	if k == null or not k.pressed or k.echo:
		return
	match k.physical_keycode:
		KEY_SPACE, KEY_J:
			player_attack()
		KEY_F:
			summon_selected()
		KEY_T:
			toggle_speed()
		KEY_N:
			spawn_enemy()
		KEY_TAB:
			select_next(1)
		KEY_1, KEY_2, KEY_3:
			selected = k.physical_keycode - KEY_1
			_refresh()

## Un pas de simulation en temps de jeu (dt deja multiplie par la vitesse).
func step_world(dt: float, move_dir: Vector2 = Vector2.ZERO) -> void:
	if dt <= 0.0:
		return
	manager.tick(dt)
	player.step(dt, move_dir, BOUNDS)
	for c in creatures.duplicate():
		if c != null and not c.dead:
			c.step(dt, _nearest_enemy(c.position), player.position)
			c.position = c.position.clamp(BOUNDS.position, BOUNDS.end)
	for e in enemies.duplicate():
		if not e.dead:
			e.step(dt, creatures)
			e.position = e.position.clamp(BOUNDS.position, BOUNDS.end)
	if auto_spawn and enemies.is_empty():
		_respawn_timer -= dt
		if _respawn_timer <= 0.0:
			spawn_enemy()

func select_next(d: int) -> void:
	selected = posmod(selected + d, SUMMON_TYPES.size())
	_refresh()

## Invoque le type selectionne. Retourne le slot utilise, ou -1 si refuse.
func summon_selected() -> int:
	return summon_type(selected)

func summon_type(type_index: int) -> int:
	var t: Dictionary = SUMMON_TYPES[type_index]
	var slot := manager.summon(t["id"])
	if slot == -1:
		log_event("Invocation refusee : aucun slot disponible.")
		_refresh()
		return -1
	var c := M03Creature.new()
	c.setup(t["id"], t, slot)
	c.position = (player.position + Vector2(-40.0 if slot == 0 else 40.0, 34.0)).clamp(BOUNDS.position, BOUNDS.end)
	c.died.connect(_on_creature_died)
	add_child(c)
	creatures[slot] = c
	log_event("%s invoque dans le slot %d." % [String(t["id"]), slot + 1])
	_refresh()
	return slot

func spawn_enemy(at: Vector2 = Vector2.INF) -> M03Enemy:
	var e := M03Enemy.new()
	e.position = BOUNDS.get_center() + Vector2(260.0, randf_range(-80.0, 80.0)) if at == Vector2.INF else at
	e.died.connect(_on_enemy_died)
	add_child(e)
	enemies.append(e)
	log_event("Un ennemi apparait.")
	return e

func player_attack() -> void:
	var hit := player.try_attack(enemies)
	if hit != null:
		log_event("Le joueur frappe l'ennemi (%d PV restants)." % int(ceil(hit.hp)))

func toggle_speed() -> void:
	speed_index = (speed_index + 1) % SPEEDS.size()
	log_event("Vitesse du temps : x%d" % int(SPEEDS[speed_index]))
	_refresh()

func active_creatures() -> Array:
	var out := []
	for c in creatures:
		if c != null and not c.dead:
			out.append(c)
	return out

func log_event(text: String) -> void:
	print("[M03] ", text)
	_log_lines.append(text)
	if _log_lines.size() > 3:
		_log_lines.remove_at(0)
	logged.emit(text)

func _nearest_enemy(from: Vector2) -> M03Enemy:
	var best: M03Enemy = null
	var bd := INF
	for e in enemies:
		if e.dead:
			continue
		var d := from.distance_to(e.position)
		if d < bd:
			bd = d
			best = e
	return best

func _on_creature_died(c: M03Creature) -> void:
	creature_deaths += 1
	manager.kill(c.slot_index)
	creatures[c.slot_index] = null
	log_event("%s (slot %d) est mort : slot indisponible %d s." % [String(c.summon_id), c.slot_index + 1, int(SummonSlotManager.RESPAWN_DELAY_SEC)])
	c.queue_free()

func _on_enemy_died(e: M03Enemy) -> void:
	kills += 1
	enemies.erase(e)
	_respawn_timer = ENEMY_RESPAWN_SEC
	log_event.call_deferred("Ennemi vaincu (total : %d)." % kills)  # apres le message du coup porte
	e.queue_free()

func _draw() -> void:
	draw_rect(BOUNDS.grow(16.0), Color(0.16, 0.2, 0.17))
	draw_rect(BOUNDS.grow(16.0), Color(0.55, 0.5, 0.35), false, 3.0)

# ---------------- interface ----------------
func _build_ui() -> void:
	var layer := CanvasLayer.new()
	add_child(layer)
	var top := VBoxContainer.new()
	top.position = Vector2(12.0, 8.0)
	top.custom_minimum_size = Vector2(1128.0, 0.0)
	layer.add_child(top)
	var title := Label.new()
	title.text = "Dix Ombres - arene d'invocation (M-03)"
	top.add_child(title)
	var slots := HBoxContainer.new()
	top.add_child(slots)
	for i in SummonSlotManager.MAX_SLOTS:
		var col := VBoxContainer.new()
		col.custom_minimum_size = Vector2(300.0, 0.0)
		slots.add_child(col)
		var l := Label.new()
		col.add_child(l)
		_slot_labels.append(l)
		var bar := ProgressBar.new()
		bar.max_value = SummonSlotManager.RESPAWN_DELAY_SEC
		bar.show_percentage = false
		bar.custom_minimum_size = Vector2(280.0, 10.0)
		col.add_child(bar)
		_bars.append(bar)
	_info = Label.new()
	slots.add_child(_info)
	var row := HBoxContainer.new()
	top.add_child(row)
	_add_button(row, "< Invocation", select_next.bind(-1))
	_add_button(row, "Invocation >", select_next.bind(1))
	_summon_button = _add_button(row, "Invoquer (F)", summon_selected)
	_add_button(row, "Attaquer (Espace)", player_attack)
	_speed_button = _add_button(row, "Vitesse", toggle_speed)
	_add_button(row, "Nouvel ennemi (N)", spawn_enemy.bind(Vector2.INF))
	var help := Label.new()
	help.text = "Deplacer : ZQSD / WASD / fleches  ·  Attaquer : Espace  ·  Choisir : Tab ou 1-3  ·  Invoquer : F  ·  Vitesse : T  ·  Nouvel ennemi : N"
	help.add_theme_font_size_override("font_size", 12)
	top.add_child(help)
	_log_label = Label.new()
	_log_label.position = Vector2(12.0, 556.0)
	_log_label.add_theme_font_size_override("font_size", 14)
	layer.add_child(_log_label)

func _add_button(parent: Control, text: String, cb: Callable) -> Button:
	var b := Button.new()
	b.text = text
	b.focus_mode = Control.FOCUS_NONE
	b.pressed.connect(func(): cb.call())
	parent.add_child(b)
	return b

func _refresh() -> void:
	if not build_ui or _info == null:
		return
	for i in SummonSlotManager.MAX_SLOTS:
		var txt := SlotPresenter.slot_text(manager, i)
		var c = creatures[i]
		if c != null:
			txt += "  (%d/%d PV)" % [int(ceil(c.hp)), int(c.max_hp)]
		_slot_labels[i].text = txt
		_bars[i].value = manager.cooldown_left(i)
	var t: Dictionary = SUMMON_TYPES[selected]
	_info.text = "Invocation choisie : %s  (PV %d, degats %d)\nEnnemis vaincus : %d  ·  Creatures mortes : %d" % [String(t["id"]), int(t["hp"]), int(t["damage"]), kills, creature_deaths]
	_summon_button.disabled = not manager.can_summon()
	_speed_button.text = "Vitesse du temps : x%d (T)" % int(SPEEDS[speed_index])
	_log_label.text = "\n".join(_log_lines)
	queue_redraw()
