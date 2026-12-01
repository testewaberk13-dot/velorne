extends GutTest
## Tests GUT de M-04 (combat lisible). Les regles M-01/M-03 restent celles de SummonSlotManager.

var a: M04Arena

func before_each() -> void:
	a = M04Arena.new()
	a.auto_spawn = false
	a.build_ui = false
	add_child_autofree(a)
	a.set_process(false)
	a.set_process_unhandled_input(false)

func _kill_creature(slot: int) -> void:
	var c: M03Creature = a.creatures[slot]
	c.take_damage(c.max_hp + 1.0)

# --- degats, mort, effets ---
func test_creature_damage_reduces_hp() -> void:
	a.summon_type(0)
	var c: M04Creature = a.creatures[0]
	c.take_damage(10.0)
	assert_almost_eq(c.hp, c.max_hp - 10.0, 0.001)
	assert_false(c.dead)

func test_creature_death_spawns_death_effect() -> void:
	a.summon_type(0)
	_kill_creature(0)
	var fx := a._fx_nodes.filter(func(f): return f.kind == "mort")
	assert_eq(fx.size(), 1, "un effet de mort est cree")
	assert_eq(a.creature_deaths, 1)

func test_enemy_death_effect_and_disappearance() -> void:
	var e := a.spawn_enemy(Vector2(500, 300))
	e.take_damage(e.max_hp)
	assert_true(e.is_queued_for_deletion())
	assert_false(a.enemies.has(e))
	assert_eq(a._fx_nodes.filter(func(f): return f.kind == "mort").size(), 1)

func test_attack_emits_hit_and_impact_effects() -> void:
	a.summon_type(2)
	var c: M04Creature = a.creatures[0]
	var e := a.spawn_enemy(c.position + Vector2(33, 0))
	e._attack_timer = 10.0  # l'ennemi ne riposte pas pendant ce pas : on isole l'attaque de la creature
	watch_signals(c)
	a.step_world(0.05)
	assert_signal_emitted(c, "hit_landed")
	assert_almost_eq(e.hp, e.max_hp - c.damage, 0.001)
	assert_eq(a._fx_nodes.filter(func(f): return f.kind == "impact").size(), 1)
	assert_eq(a._fx_nodes.filter(func(f): return f.kind == "texte").size(), 1)

func test_death_effect_frees_itself() -> void:
	var f := M04Fx.make("mort", Vector2.ZERO, Color.RED)
	add_child_autofree(f)
	f._process(1.0)
	assert_true(f.is_queued_for_deletion())

# --- apparence par type ---
func test_types_have_distinct_shapes() -> void:
	a.summon_type(0)
	a.summon_type(1)
	assert_eq(a.creatures[0].shape, "triangle")
	assert_eq(a.creatures[1].shape, "bouclier")
	assert_ne(a.creatures[0].icon, a.creatures[1].icon)

# --- reapparition de l'ennemi ---
func test_enemy_respawns_after_delay() -> void:
	a.auto_spawn = true
	var e := a.spawn_enemy(Vector2(500, 300))
	e.take_damage(e.max_hp)
	assert_eq(a.enemies.size(), 0)
	a.step_world(3.9)
	assert_eq(a.enemies.size(), 0, "pas encore reapparu")
	a.step_world(0.2)
	assert_eq(a.enemies.size(), 1, "reapparu apres 4 s de temps de jeu")

# --- separation des unites ---
func test_overlapping_units_are_separated() -> void:
	a.summon_type(0)
	a.summon_type(1)
	var c0: Node2D = a.creatures[0]
	var c1: Node2D = a.creatures[1]
	c1.position = c0.position
	a.separate_units()
	var min_d: float = c0.body_radius() + c1.body_radius()
	assert_gt(c0.position.distance_to(c1.position), min_d * 0.9)

func test_creature_and_enemy_do_not_fully_overlap_in_combat() -> void:
	a.summon_type(1)
	var c: Node2D = a.creatures[0]
	var e := a.spawn_enemy(c.position)
	for i in 30:
		a.step_world(0.05)
	if is_instance_valid(c) and not c.dead and not e.dead:
		assert_gt(c.position.distance_to(e.position), c.body_radius() + e.body_radius() - 1.0)
	else:
		pass_test("une unite est morte avant la fin (cas accepte)")

func test_separation_keeps_attack_possible() -> void:
	a.summon_type(1)
	var c: M04Creature = a.creatures[0]
	var e := a.spawn_enemy(c.position + Vector2(5, 0))
	a.step_world(0.05)
	a.step_world(1.05)
	assert_lt(e.hp, e.max_hp, "la creature peut encore frapper apres separation")

# --- indicateurs de slot ---
func test_slot_indicator_states() -> void:
	assert_eq(a.slot_state(0), "libre")
	assert_eq(a.slot_indicator_text(0), "Slot 1 - LIBRE")
	a.summon_type(0)
	assert_eq(a.slot_state(0), "occupe")
	assert_eq(a.slot_indicator_text(0), "Slot 1 - OCCUPÉ : Chasseur 35/35 PV")
	_kill_creature(0)
	assert_eq(a.slot_state(0), "indisponible")
	assert_eq(a.slot_indicator_text(0), "Slot 1 - INDISPONIBLE : 60 s")
	a.step_world(20.5)
	assert_eq(a.slot_indicator_text(0), "Slot 1 - INDISPONIBLE : 40 s")

func test_ready_message_when_slot_available() -> void:
	a.summon_type(0)
	_kill_creature(0)
	watch_signals(a)
	a.step_world(59.0)
	assert_eq(a.banner_text, "")
	a.step_world(1.0)
	assert_signal_emitted_with_parameters(a, "slot_ready_shown", [0])
	assert_eq(a.banner_text, "Slot 1 prêt")

# --- compteurs ---
func test_counters_kills_and_lost_summons() -> void:
	for i in 2:
		var e := a.spawn_enemy(Vector2(500, 200 + 60 * i))
		e.take_damage(e.max_hp)
	a.summon_type(0)
	_kill_creature(0)
	assert_eq(a.kills, 2)
	assert_eq(a.creature_deaths, 1)

# --- remise a zero ---
func test_reset_restores_initial_state() -> void:
	a.summon_type(0)
	a.summon_type(1)
	_kill_creature(0)
	var e := a.spawn_enemy(Vector2(500, 300))
	e.take_damage(e.max_hp)
	a.spawn_enemy(Vector2(600, 300))
	a.select_next(1)
	a.toggle_speed()
	a.player.position = Vector2(900, 400)
	a.reset()
	assert_eq(a.kills, 0)
	assert_eq(a.creature_deaths, 0)
	assert_eq(a.active_creatures().size(), 0)
	assert_eq(a.enemies.size(), 0)
	assert_eq(a.selected, 0)
	assert_eq(a.speed_index, 0)
	assert_eq(a.player.position, M04Arena.START_POS)
	for i in 2:
		assert_eq(a.slot_state(i), "libre")
		assert_eq(a.manager.cooldown_left(i), 0.0)
	assert_eq(a.summon_type(0), 0, "invocation possible apres remise a zero")

func test_reset_spawns_one_enemy_when_auto_spawn() -> void:
	a.auto_spawn = true
	a.spawn_enemy()
	a.spawn_enemy()
	a.reset()
	assert_eq(a.enemies.size(), 1)

func test_ready_signal_still_works_after_reset() -> void:
	a.reset()
	a.summon_type(0)
	_kill_creature(0)
	a.step_world(60.0)
	assert_eq(a.banner_text, "Slot 1 prêt")

# --- regles M-01 conservees dans M-04 ---
func test_m01_rules_unchanged_in_m04() -> void:
	a.summon_type(0)
	a.summon_type(1)
	assert_eq(a.summon_type(2), -1)
	_kill_creature(0)
	assert_true(a.manager.is_slot_active(1))
	assert_almost_eq(a.manager.cooldown_left(0), SummonSlotManager.RESPAWN_DELAY_SEC, 0.001)
