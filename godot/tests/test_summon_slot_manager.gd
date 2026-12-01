extends GutTest
## Tests GUT 9 (Godot 4) de M-01. Non executes dans l'environnement de redaction.

var m: SummonSlotManager

func before_each() -> void:
	m = SummonSlotManager.new()

func test_starts_with_two_free_slots() -> void:
	assert_eq(m.active_count(), 0)
	assert_true(m.can_summon())

func test_fills_slots_in_order() -> void:
	assert_eq(m.summon(&"a"), 0)
	assert_eq(m.summon(&"b"), 1)
	assert_eq(m.active_count(), 2)

func test_third_summon_refused() -> void:
	m.summon(&"a")
	m.summon(&"b")
	assert_eq(m.summon(&"c"), -1)
	assert_eq(m.active_count(), 2)

func test_empty_id_refused() -> void:
	assert_eq(m.summon(&""), -1)

func test_dead_slot_blocked_until_60s() -> void:
	m.summon(&"a")
	m.summon(&"b")
	assert_true(m.kill(0))
	assert_false(m.can_summon())
	m.tick(59.9)
	assert_false(m.can_summon())
	m.tick(0.1)
	assert_true(m.can_summon())
	assert_eq(m.summon(&"c"), 0)

func test_other_summon_stays_active() -> void:
	m.summon(&"a")
	m.summon(&"b")
	m.kill(0)
	assert_true(m.is_slot_active(1))
	assert_eq(m.get_summon_id(1), &"b")

func test_slot_cooldowns_are_independent() -> void:
	m.summon(&"a")
	m.summon(&"b")
	m.kill(0)
	m.tick(30.0)
	m.kill(1)
	m.tick(30.0)
	assert_eq(m.first_available_slot(), 0)
	assert_almost_eq(m.cooldown_left(1), 30.0, 0.001)
	m.tick(30.0)
	assert_eq(m.cooldown_left(1), 0.0)

func test_free_slot_usable_during_other_cooldown() -> void:
	m.summon(&"a")
	m.kill(0)
	assert_eq(m.summon(&"b"), 1)

func test_kill_empty_or_invalid_slot() -> void:
	assert_false(m.kill(0))
	assert_false(m.kill(5))
	assert_false(m.kill(-1))

func test_non_positive_tick_ignored() -> void:
	m.summon(&"a")
	m.kill(0)
	m.tick(-5.0)
	m.tick(0.0)
	assert_almost_eq(m.cooldown_left(0), 60.0, 0.001)

func test_slot_ready_signal_emitted_once() -> void:
	watch_signals(m)
	m.summon(&"a")
	m.kill(0)
	m.tick(60.0)
	m.tick(1.0)
	assert_signal_emit_count(m, "slot_ready", 1)
