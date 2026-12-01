class_name SummonSlotManager
extends RefCounted
## Mission M-01 : regles de slots d'invocation (Dix Ombres).
## Decisions du createur : 2 invocations simultanees maximum ; apres la mort
## d'une invocation, son slot ne peut etre reutilise qu'apres 60 secondes.
## Non specifie (information indisponible) : doublons d'invocation, effets de
## progression, ordre de choix du slot. Rien n'est invente ici.
## Conflit C-09 : l'interpretation "delai attache au slot libere" reste a valider.

signal summoned(slot_index: int, summon_id: StringName)
signal slot_freed(slot_index: int)
signal slot_ready(slot_index: int)

const MAX_SLOTS := 2
const RESPAWN_DELAY_SEC := 60.0
const EPSILON := 0.000001  # residus de virgule flottante (60.0 - 59.9 - 0.1)

var _ids: Array[StringName] = []
var _cooldowns: Array[float] = []

func _init() -> void:
	for i in MAX_SLOTS:
		_ids.append(&"")
		_cooldowns.append(0.0)

func is_slot_active(slot_index: int) -> bool:
	return _valid(slot_index) and _ids[slot_index] != &""

func get_summon_id(slot_index: int) -> StringName:
	return _ids[slot_index] if _valid(slot_index) else &""

func cooldown_left(slot_index: int) -> float:
	return _cooldowns[slot_index] if _valid(slot_index) else 0.0

func active_count() -> int:
	var n := 0
	for id in _ids:
		if id != &"":
			n += 1
	return n

func first_available_slot() -> int:
	for i in MAX_SLOTS:
		if _ids[i] == &"" and _cooldowns[i] <= 0.0:
			return i
	return -1

func can_summon() -> bool:
	return first_available_slot() != -1

## Retourne l'index du slot utilise, ou -1 si refuse.
func summon(summon_id: StringName) -> int:
	if summon_id == &"":
		return -1
	var slot := first_available_slot()
	if slot == -1:
		return -1
	_ids[slot] = summon_id
	summoned.emit(slot, summon_id)
	return slot

## Libere le slot (mort de l'invocation) et lance le delai. false si slot vide ou invalide.
func kill(slot_index: int) -> bool:
	if not is_slot_active(slot_index):
		return false
	_ids[slot_index] = &""
	_cooldowns[slot_index] = RESPAWN_DELAY_SEC
	slot_freed.emit(slot_index)
	return true

func tick(delta: float) -> void:
	if delta <= 0.0:
		return
	for i in MAX_SLOTS:
		if _cooldowns[i] > 0.0:
			_cooldowns[i] = _cooldowns[i] - delta
			if _cooldowns[i] <= EPSILON:
				_cooldowns[i] = 0.0
				slot_ready.emit(i)

func _valid(slot_index: int) -> bool:
	return slot_index >= 0 and slot_index < MAX_SLOTS
