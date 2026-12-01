extends GutTest
## Tests GUT de M-05 : trois invocations, capacites, energie, messages, tactile.

var a: M05Arena

func before_each() -> void:
	a = M05Arena.new()
	a.auto_spawn = false
	a.build_ui = false
	add_child_autofree(a)
	a.set_process(false)
	a.set_process_unhandled_input(false)
	a.energy = a.ENERGY_MAX

func _kill_creature(slot: int) -> void:
	var c: M03Creature = a.creatures[slot]
	c.take_damage(c.max_hp + 100.0)

# --- trois classes ---
func test_three_types_selectable_including_mage() -> void:
	assert_eq(a.TYPES.size(), 3)
	a.select_next(1)
	a.select_next(1)
	assert_eq(a.TYPES[a.selected]["id"], &"Mage")
	a.select_next(1)
	assert_eq(a.selected, 0, "retour au Chasseur")

func test_mage_can_be_summoned() -> void:
	assert_eq(a.summon_type(2), 0)
	assert_eq(a.creatures[0].summon_id, &"Mage")
	assert_eq(a.creatures[0].shape, "losange")

func test_distinct_stats() -> void:
	var ch: Dictionary = a.TYPES[0]
	var bo: Dictionary = a.TYPES[1]
	var ma: Dictionary = a.TYPES[2]
	assert_gt(ch["move_speed"], bo["move_speed"], "Chasseur plus rapide que le Bouclier")
	assert_lt(ch["hp"], bo["hp"], "Chasseur moins de PV que le Bouclier")
	assert_gt(ch["attack_range"], 100.0, "Chasseur : distance")
	assert_lt(bo["attack_range"], 50.0, "Bouclier : courte portée")
	assert_lt(ma["hp"], ch["hp"], "Mage fragile")
	assert_gt(ma["damage"], ch["damage"], "Mage : dégâts élevés")
	assert_gt(ma["attack_interval"], ch["attack_interval"], "Mage : cadence lente")
	assert_true(ma.has("aoe_radius"), "Mage : zone")
	assert_true(bo.has("slow_on_hit"), "Bouclier : ralentit")

func test_max_two_active_with_three_types() -> void:
	assert_eq(a.summon_type(0), 0)
	assert_eq(a.summon_type(2), 1)
	assert_eq(a.summon_type(1), -1)
	assert_eq(a.active_creatures().size(), 2)

# --- energie ---
func test_summon_costs_energy() -> void:
	a.energy = 60.0
	a.summon_type(2)
	assert_almost_eq(a.energy, 20.0, 0.001)

func test_not_enough_energy_message() -> void:
	a.energy = 10.0
	assert_eq(a.summon_type(0), -1)
	assert_string_contains(a.last_message, "énergie insuffisante (10/25)")
	assert_false(a.manager.is_slot_active(0), "aucun slot consommé")
	assert_almost_eq(a.energy, 10.0, 0.001, "énergie non dépensée")

func test_no_free_slot_message() -> void:
	a.summon_type(0)
	a.summon_type(0)
	assert_eq(a.summon_type(0), -1)
	assert_string_contains(a.last_message, "aucun slot libre")
	assert_false(a.last_message.contains("énergie"))

func test_no_slot_and_no_energy_message() -> void:
	a.summon_type(0)
	a.summon_type(0)
	a.energy = 5.0
	a.summon_type(1)
	assert_string_contains(a.last_message, "aucun slot libre et énergie insuffisante")

func test_energy_regenerates_and_caps() -> void:
	a.energy = 0.0
	a.step_world(5.0)
	assert_almost_eq(a.energy, 5.0 * a.ENERGY_REGEN, 0.001)
	a.step_world(1000.0)
	assert_eq(a.energy, a.ENERGY_MAX)

func test_kill_gives_energy() -> void:
	a.energy = 10.0
	var e := a.spawn_enemy(Vector2(600, 350))
	e.take_damage(e.max_hp)
	assert_almost_eq(a.energy, 10.0 + a.ENERGY_PER_KILL, 0.001)

# --- capacites ---
func test_ability_costs_energy_and_starts_cooldown() -> void:
	a.summon_type(1)
	a.energy = 50.0
	assert_eq(a.use_ability(0), "ok")
	assert_almost_eq(a.energy, 25.0, 0.001)
	assert_almost_eq(a.creatures[0].ability_cd_left, 12.0, 0.001)
	assert_eq(a.use_ability(0), "recharge")
	a.step_world(12.0)
	assert_eq(a.creatures[0].ability_cd_left, 0.0)
	assert_eq(a.use_ability(0), "ok")

func test_ability_refused_without_energy_or_creature() -> void:
	assert_eq(a.use_ability(0), "vide")
	a.summon_type(1)
	a.energy = 5.0
	assert_eq(a.use_ability(0), "energie")
	assert_eq(a.creatures[0].ability_cd_left, 0.0, "pas de recharge si refusé")

func test_piercing_shot_hits_aligned_enemies() -> void:
	a.summon_type(0)
	var c: M05Creature = a.creatures[0]
	c.position = Vector2(300, 360)
	var e1 := a.spawn_enemy(Vector2(400, 360))
	var e2 := a.spawn_enemy(Vector2(520, 362))
	var off := a.spawn_enemy(Vector2(450, 470))
	assert_eq(a.use_ability(0), "ok")
	assert_almost_eq(e1.hp, e1.max_hp - a.PIERCE_DAMAGE, 0.001)
	assert_almost_eq(e2.hp, e2.max_hp - a.PIERCE_DAMAGE, 0.001)
	assert_eq(off.hp, off.max_hp, "hors de la ligne : intact")

func test_explosion_hits_zone_only() -> void:
	a.summon_type(2)
	var c: M05Creature = a.creatures[0]
	c.position = Vector2(300, 360)
	var near1 := a.spawn_enemy(Vector2(420, 360))
	var near2 := a.spawn_enemy(Vector2(480, 380))
	var far := a.spawn_enemy(Vector2(700, 360))
	assert_eq(a.use_ability(0), "ok")
	assert_almost_eq(near1.hp, near1.max_hp - a.EXPLOSION_DAMAGE, 0.001)
	assert_almost_eq(near2.hp, near2.max_hp - a.EXPLOSION_DAMAGE, 0.001)
	assert_eq(far.hp, far.max_hp)

func test_explosion_without_target_refused() -> void:
	a.summon_type(2)
	assert_eq(a.use_ability(0), "cible")
	assert_eq(a.energy, a.ENERGY_MAX - 40.0, "énergie non dépensée par la capacité")

func test_taunt_redirects_enemy_and_shield_absorbs() -> void:
	a.summon_type(0)
	a.summon_type(1)
	var ch: M05Creature = a.creatures[0]
	var bo: M05Creature = a.creatures[1]
	ch.position = Vector2(400, 360)
	bo.position = Vector2(560, 360)
	var e := a.spawn_enemy(Vector2(430, 360))
	assert_eq(e.nearest(a.creatures), ch, "sans provocation : le plus proche")
	a.use_ability(1)
	assert_eq(e.nearest(a.creatures), bo, "provocation : le Bouclier est visé")
	bo.take_damage(20.0)
	assert_eq(bo.hp, bo.max_hp, "le bouclier absorbe")
	bo.take_damage(20.0)
	assert_almost_eq(bo.hp, bo.max_hp - 10.0, 0.001)

# --- attaques ---
func test_hunter_attacks_from_distance() -> void:
	a.summon_type(0)
	var c: M05Creature = a.creatures[0]
	c.position = Vector2(300, 360)
	var e := a.spawn_enemy(Vector2(440, 360))
	e._attack_timer = 99.0
	a.step_world(0.05)
	assert_almost_eq(e.hp, e.max_hp - c.damage, 0.001)
	assert_gt(c.position.distance_to(e.position), 100.0, "frappe sans aller au contact")

func test_mage_basic_attack_hits_area() -> void:
	a.summon_type(2)
	var c: M05Creature = a.creatures[0]
	c.position = Vector2(300, 360)
	var t := a.spawn_enemy(Vector2(410, 360))
	var side := a.spawn_enemy(Vector2(440, 400))
	t._attack_timer = 99.0
	side._attack_timer = 99.0
	a.step_world(0.05)
	assert_almost_eq(t.hp, t.max_hp - c.damage, 0.001)
	assert_almost_eq(side.hp, side.max_hp - c.damage, 0.001, "ennemi voisin touché par la zone")

func test_shield_basic_attack_slows_enemy() -> void:
	a.summon_type(1)
	var c: M05Creature = a.creatures[0]
	var e := a.spawn_enemy(c.position + Vector2(33, 0))
	e._attack_timer = 99.0
	a.step_world(0.05)
	assert_gt(e.slow_t, 0.0, "ennemi ralenti")
	var e2 := a.spawn_enemy(Vector2(800, 300))
	e2.apply_slow(5.0)
	var e3 := a.spawn_enemy(Vector2(800, 420))
	var p2 := e2.position
	var p3 := e3.position
	e2.step(0.5, a.creatures)
	e3.step(0.5, a.creatures)
	assert_almost_eq(e2.position.distance_to(p2), e3.position.distance_to(p3) * M05Enemy.SLOW_FACTOR, 0.5)

# --- affichage ---
func test_damage_texts_merge_in_melee() -> void:
	var e := a.spawn_enemy(Vector2(600, 350))
	for i in 4:
		e.take_damage(5.0)
		a._on_hit(e, 5.0)
	var texts := a._fx_nodes.filter(func(f): return is_instance_valid(f) and f.kind == "texte")
	assert_eq(texts.size(), 1, "un seul chiffre cumulé")
	assert_eq(texts[0].text, "-20")

func test_card_text_contains_all_fields() -> void:
	for i in 3:
		var txt := a.card_text(i)
		for w in ["PV", "dégâts", "vitesse", "portée", "coût", "Capacité"]:
			assert_string_contains(txt, w)

# --- tactile ---
func test_touch_layout_outside_touch_arena() -> void:
	var l := M05Arena.touch_layout()
	var r: Rect2 = M05Arena.ARENA_TOUCH.grow(16.0)
	for b in l["buttons"]:
		var circle := Rect2(b["pos"] - Vector2(b["r"], b["r"]), Vector2(b["r"], b["r"]) * 2.0)
		assert_false(r.intersects(circle), "le bouton %s ne recouvre pas l'arène" % b["label"])
	var jc: Vector2 = l["joy_center"]
	var jr: float = l["joy_r"]
	assert_false(r.intersects(Rect2(jc - Vector2(jr, jr), Vector2(jr, jr) * 2.0)), "joystick hors de l'arène")

func test_touch_ability_buttons_trigger_abilities() -> void:
	var b := M05Arena.new()
	b.auto_spawn = false
	b.build_ui = false
	add_child_autofree(b)
	b.set_process(false)
	b.energy = 100.0
	b.summon_type(1)
	var t := VelTouchControls.new()
	add_child_autofree(t)
	t.apply_layout(M05Arena.touch_layout())
	var i := t.button_at(Vector2(1000.0, 494.0))
	assert_eq(t.buttons[i]["label"], "Cap. 1")
	t.press_button(i)
	await wait_process_frames(2)
	assert_gt(b.creatures[0].ability_cd_left, 0.0, "capacité du slot 1 déclenchée au toucher")

func test_touch_mode_uses_narrow_arena() -> void:
	var b := M05Arena.new()
	b.touch_mode = true
	b.auto_spawn = false
	b.build_ui = false
	add_child_autofree(b)
	assert_eq(b.arena_rect, M05Arena.ARENA_TOUCH)
	assert_true(M05Arena.ARENA_TOUCH.has_point(b.player.position))

# --- regles M-01 ---
func test_m01_rules_unchanged() -> void:
	a.summon_type(0)
	a.summon_type(1)
	_kill_creature(0)
	assert_true(a.manager.is_slot_active(1))
	assert_almost_eq(a.manager.cooldown_left(0), 60.0, 0.001)
	a.step_world(60.0)
	assert_eq(a.summon_type(2), 0)

func test_reset_restores_energy() -> void:
	a.energy = 3.0
	a.summon_type(0)
	a.reset()
	assert_eq(a.energy, a.ENERGY_START)
	assert_eq(a.active_creatures().size(), 0)

func test_ranged_unit_backs_off_when_enemy_close() -> void:
	a.summon_type(0)
	var c: M05Creature = a.creatures[0]
	c.position = Vector2(400, 360)
	var e := a.spawn_enemy(Vector2(440, 360))
	e._attack_timer = 99.0
	var d0 := c.position.distance_to(e.position)
	a.step_world(0.2)
	assert_gt(c.position.distance_to(e.position), d0, "le Chasseur recule")
