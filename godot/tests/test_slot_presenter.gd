extends GutTest
## Tests GUT 9 de M-02 (presentation). Non executes dans l'environnement de redaction.

var m: SummonSlotManager

func before_each() -> void:
	m = SummonSlotManager.new()

func test_free_slot_text() -> void:
	assert_eq(SlotPresenter.slot_text(m, 0), "Slot 1 : libre")

func test_active_slot_text() -> void:
	m.summon(&"Chasseur")
	assert_eq(SlotPresenter.slot_text(m, 0), "Slot 1 : Chasseur")

func test_cooldown_text_rounds_up() -> void:
	m.summon(&"a")
	m.kill(0)
	assert_eq(SlotPresenter.slot_text(m, 0), "Slot 1 : indisponible (60 s)")
	m.tick(0.5)
	assert_eq(SlotPresenter.slot_text(m, 0), "Slot 1 : indisponible (60 s)")
	m.tick(59.0)
	assert_eq(SlotPresenter.slot_text(m, 0), "Slot 1 : indisponible (1 s)")

func test_slot_free_again_after_delay() -> void:
	m.summon(&"a")
	m.kill(0)
	m.tick(60.0)
	assert_eq(SlotPresenter.slot_text(m, 0), "Slot 1 : libre")

func test_second_slot_text_independent() -> void:
	m.summon(&"a")
	m.summon(&"b")
	m.kill(1)
	assert_eq(SlotPresenter.slot_text(m, 0), "Slot 1 : a")
	assert_eq(SlotPresenter.slot_text(m, 1), "Slot 2 : indisponible (60 s)")
