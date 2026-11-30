extends Control
## Mission M-02 : scene de demonstration des slots d'invocation. Interface construite par code.
## Les dix noms viennent de la transmission (roles PROPOSES, non valides) : ils ne servent
## qu'a identifier les invocations dans la demo. Aucune IA, aucun combat, aucune valeur d'equilibrage.

const DEMO_SUMMONS: Array[StringName] = [
	&"Chasseur", &"Bouclier", &"Lame", &"Gardien", &"Miroir",
	&"Fleau", &"Serpent", &"Roi", &"Vide", &"Reine",
]
const SPEEDS: Array[float] = [1.0, 10.0]  # x10 : uniquement pour tester le delai plus vite

var manager := SummonSlotManager.new()
var _next_summon := 0
var _speed_index := 0
var _slot_labels: Array[Label] = []
var _bars: Array[ProgressBar] = []
var _kill_buttons: Array[Button] = []
var _summon_button: Button
var _speed_button: Button
var _status: Label

func _ready() -> void:
	var box := VBoxContainer.new()
	box.set_anchors_preset(Control.PRESET_FULL_RECT)
	add_child(box)
	var title := Label.new()
	title.text = "Dix Ombres - slots d'invocation (demo M-02)"
	box.add_child(title)
	for i in SummonSlotManager.MAX_SLOTS:
		var label := Label.new()
		box.add_child(label)
		_slot_labels.append(label)
		var bar := ProgressBar.new()
		bar.min_value = 0.0
		bar.max_value = SummonSlotManager.RESPAWN_DELAY_SEC
		bar.show_percentage = false
		bar.custom_minimum_size = Vector2(300, 12)
		box.add_child(bar)
		_bars.append(bar)
		var kill_button := Button.new()
		kill_button.text = "Perdre l'invocation du slot %d" % (i + 1)
		kill_button.pressed.connect(_on_kill_pressed.bind(i))
		box.add_child(kill_button)
		_kill_buttons.append(kill_button)
	_summon_button = Button.new()
	_summon_button.pressed.connect(_on_summon_pressed)
	box.add_child(_summon_button)
	_speed_button = Button.new()
	_speed_button.pressed.connect(_on_speed_pressed)
	box.add_child(_speed_button)
	_status = Label.new()
	box.add_child(_status)
	_refresh()

func _process(delta: float) -> void:
	manager.tick(delta * SPEEDS[_speed_index])
	_refresh()

func _on_summon_pressed() -> void:
	var id := DEMO_SUMMONS[_next_summon % DEMO_SUMMONS.size()]
	var slot := manager.summon(id)
	if slot == -1:
		_status.text = "Invocation refusee : aucun slot disponible."
	else:
		_next_summon += 1
		_status.text = "%s invoque dans le slot %d." % [String(id), slot + 1]
	_refresh()

func _on_kill_pressed(slot_index: int) -> void:
	if manager.kill(slot_index):
		_status.text = "Slot %d libere : delai de %d s." % [slot_index + 1, int(SummonSlotManager.RESPAWN_DELAY_SEC)]
	_refresh()

func _on_speed_pressed() -> void:
	_speed_index = (_speed_index + 1) % SPEEDS.size()
	_refresh()

func _refresh() -> void:
	for i in SummonSlotManager.MAX_SLOTS:
		_slot_labels[i].text = SlotPresenter.slot_text(manager, i)
		_bars[i].value = manager.cooldown_left(i)
		_kill_buttons[i].disabled = not manager.is_slot_active(i)
	_summon_button.text = "Invoquer (suivante : %s)" % String(DEMO_SUMMONS[_next_summon % DEMO_SUMMONS.size()])
	_summon_button.disabled = not manager.can_summon()
	_speed_button.text = "Vitesse du temps (test) : x%d" % int(SPEEDS[_speed_index])
