## Filon minable (P10, prompt V2 §10.3, squelette repris) : outil de niveau suffisant, plusieurs coups, réapparition
## en jours de jeu (0 = ne réapparaît pas).
class_name MiningNode
extends Node3D

signal mined(node_id: String, drops: Array)

@export var node_id: String = ""
@export var required_tool_level: int = 1
@export var hits_to_mine: int = 3
@export var drops: Array[String] = []
@export var respawn_days: int = 3

var _hits: int = 0
var _depleted: bool = false
var depleted_day := -1

func hit(tool_level: int, day: int = 0) -> void:
	if _depleted or tool_level < required_tool_level:
		return
	_hits += 1
	if _hits >= hits_to_mine:
		_depleted = true; depleted_day = day; visible = false
		mined.emit(node_id, drops)

func is_depleted() -> bool: return _depleted

## Réapparition : appelée chaque jour de jeu.
func on_day(day: int) -> void:
	if _depleted and respawn_days > 0 and day - depleted_day >= respawn_days:
		_depleted = false; _hits = 0; visible = true
