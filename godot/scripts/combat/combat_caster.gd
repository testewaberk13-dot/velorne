## Lanceur (joueur) : statistiques utiles au combat magique, mana, recharges, jauge d'ultime, renforcements.
class_name CombatCaster
extends RefCounted

var pos: Vector2 = Vector2.ZERO
var aim: float = 0.0
## Statistiques de base (avant renforcements) ; mag() et atk() appliquent Cœur du volcan (systems.js : atk × 1,25, mag × 1,2).
var base_mag: float = 10.0
var base_atk: float = 10.0
var crit: float = 0.0
var crit_dmg: float = 1.5
var mp: float = 100.0
var max_mp: float = 100.0
var ult: float = 0.0
var mana_thrift: bool = false
## Renforcements : nom → instant de fin (temps du monde).
var buffs: Dictionary = {}
var cooldowns: Dictionary = {}
## Vitesse d'esquive (pour les flammes de Cœur du volcan), en m/s.
var dodge_vel: Vector2 = Vector2.ZERO
var volcan_icd_until: float = -1.0

func has_buff(name: String, now: float) -> bool:
	return float(buffs.get(name, -1.0)) > now

func mag(now: float) -> float:
	return base_mag * (1.2 if has_buff("volcan", now) else 1.0)

func atk(now: float) -> float:
	return base_atk * (1.25 if has_buff("volcan", now) else 1.0)

func tick_cooldowns(dt: float) -> void:
	for k in cooldowns.keys():
		cooldowns[k] = max(0.0, float(cooldowns[k]) - dt)
