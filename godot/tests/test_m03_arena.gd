extends GutTest
## Tests GUT de M-03 (arene jouable). Les regles M-01 sont verifiees a travers la boucle de jeu.

var a: M03Arena

func before_each() -> void:
	a = M03Arena.new()
	a.auto_spawn = false
	a.build_ui = false
	add_child_autofree(a)
	a.set_process(false)
	a.set_process_unhandled_input(false)

func _kill_creature(slot: int) -> void:
	var c: M03Creature = a.creatures[slot]
	c.take_damage(c.max_hp + 1.0)

func test_summon_one_occupies_slot() -> void:
	assert_eq(a.summon_selected(), 0)
	assert_true(a.manager.is_slot_active(0))
	assert_eq(a.active_creatures().size(), 1)
	assert_eq(a.creatures[0].summon_id, a.SUMMON_TYPES[0]["id"])

func test_selection_changes_summoned_type() -> void:
	a.select_next(1)
	a.summon_selected()
	assert_eq(a.creatures[0].summon_id, &"Bouclier")
	assert_eq(a.creatures[0].max_hp, 70.0)

func test_two_summons_then_third_refused() -> void:
	assert_eq(a.summon_type(0), 0)
	assert_eq(a.summon_type(1), 1)
	assert_eq(a.summon_type(2), -1)
	assert_eq(a.active_creatures().size(), 2)

func test_creature_death_makes_slot_unavailable() -> void:
	a.summon_type(0)
	a.summon_type(1)
	_kill_creature(0)
	assert_null(a.creatures[0])
	assert_false(a.manager.is_slot_active(0))
	assert_almost_eq(a.manager.cooldown_left(0), 60.0, 0.001)
	assert_true(a.manager.is_slot_active(1), "l'autre creature reste active")
	assert_eq(a.summon_type(2), -1, "aucun slot disponible pendant le delai")

func test_slot_available_again_after_60s_game_time() -> void:
	a.summon_type(0)
	_kill_creature(0)
	a.step_world(59.9)
	assert_eq(a.summon_type(0), 1, "slot 2 libre utilise, slot 1 encore en delai")
	_kill_creature(1)
	a.step_world(0.1)
	assert_eq(a.summon_type(0), 0, "slot 1 a nouveau disponible apres 60 s")

func test_free_slot_reused_during_other_cooldown() -> void:
	a.summon_type(0)
	_kill_creature(0)
	assert_eq(a.summon_type(1), 1)
	assert_true(a.manager.cooldown_left(0) > 0.0)

func test_slot_cooldowns_are_independent() -> void:
	a.summon_type(0)
	a.summon_type(1)
	_kill_creature(0)
	a.step_world(30.0)
	_kill_creature(1)
	a.step_world(30.0)
	assert_eq(a.manager.cooldown_left(0), 0.0)
	assert_almost_eq(a.manager.cooldown_left(1), 30.0, 0.001)

func test_speed_x10_counts_game_time() -> void:
	a.summon_type(0)
	_kill_creature(0)
	a.toggle_speed()
	assert_eq(a.SPEEDS[a.speed_index], 10.0)
	for i in 60:  # 60 pas de 0,1 s reelle a x10 = 60 s de temps de jeu
		a.step_world(0.1 * a.SPEEDS[a.speed_index])
	assert_eq(a.manager.cooldown_left(0), 0.0)
	assert_true(a.manager.can_summon())

func test_enemy_takes_damage_dies_and_disappears() -> void:
	var e := a.spawn_enemy(Vector2(400, 300))
	e.take_damage(30.0)
	assert_almost_eq(e.hp, e.max_hp - 30.0, 0.001)
	watch_signals(e)
	e.take_damage(e.max_hp)
	assert_eq(e.hp, 0.0)
	assert_true(e.dead)
	assert_signal_emitted(e, "died")
	assert_false(a.enemies.has(e), "retire de l'arene")
	assert_true(e.is_queued_for_deletion(), "disparait de la scene")
	assert_eq(a.kills, 1)

func test_creature_attacks_enemy_in_range() -> void:
	a.summon_type(2)
	var c: M03Creature = a.creatures[0]
	var e := a.spawn_enemy(c.position + Vector2(30, 0))
	a.step_world(0.05)
	assert_almost_eq(e.hp, e.max_hp - c.damage, 0.001)

func test_enemy_moves_toward_nearest_creature() -> void:
	a.summon_type(0)
	var c: M03Creature = a.creatures[0]
	var e := a.spawn_enemy(c.position + Vector2(300, 0))
	var d0 := e.position.distance_to(c.position)
	a.step_world(0.5)
	assert_lt(e.position.distance_to(a.creatures[0].position), d0)

func test_enemy_can_kill_creature() -> void:
	a.summon_type(0)
	var c: M03Creature = a.creatures[0]
	var e := a.spawn_enemy(c.position + Vector2(20, 0))
	e.damage = c.max_hp
	a.step_world(0.05)
	assert_null(a.creatures[0])
	assert_almost_eq(a.manager.cooldown_left(0), 60.0, 0.05)

func test_player_attack_hits_enemy_in_range() -> void:
	var e := a.spawn_enemy(a.player.position + Vector2(40, 0))
	a.player_attack()
	assert_almost_eq(e.hp, e.max_hp - a.player.damage, 0.001)
	var far := a.spawn_enemy(a.player.position + Vector2(400, 0))
	a.step_world(1.0)
	a.player_attack()
	assert_eq(far.hp, far.max_hp, "hors de portee : pas de degats")
