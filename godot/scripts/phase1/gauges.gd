## Composants de jauges de la Phase 1 (valeurs = paramètres de test).
## HealthComponent, ManaComponent, StaminaComponent, StatusEffectComponent : nœuds enfants du héros.
class_name Gauges
extends RefCounted

class HealthComponent extends Node:
	signal changed(v: float, m: float)
	signal died
	var max_value := 100.0
	var value := 100.0
	var regen := 2.0            # PV/s hors combat
	var regen_delay := 5.0      # secondes sans dégâts avant la régénération
	var _since_hit := 99.0
	func damage(d: float) -> float:
		if value <= 0.0: return 0.0
		value = max(0.0, value - d); _since_hit = 0.0; changed.emit(value, max_value)
		if value <= 0.0: died.emit()
		return d
	func heal(h: float) -> void:
		value = min(max_value, value + h); changed.emit(value, max_value)
	func is_dead() -> bool:
		return value <= 0.0
	func _physics_process(dt: float) -> void:
		_since_hit += dt
		if value > 0.0 and value < max_value and _since_hit >= regen_delay: heal(regen * dt)
	func to_dict() -> Dictionary:
		return {"hp": value, "maxhp": max_value}

## Le mana vit dans CombatCaster (source unique pour le noyau de combat) ; ce composant le régénère et signale la pénurie.
class ManaComponent extends Node:
	signal shortage(cost: float)
	var caster: CombatCaster
	var regen := 4.0
	func _physics_process(dt: float) -> void:
		if caster: caster.mp = min(caster.max_mp, caster.mp + regen * dt)
	func can_pay(cost: float) -> bool:
		if caster.mp >= cost: return true
		shortage.emit(cost); return false
	func to_dict() -> Dictionary:
		return {"mp": caster.mp, "maxmp": caster.max_mp}

## Endurance : sprint, saut, esquive et vol la consomment ; régénération après un court délai ;
## pénurie (« épuisé ») à 0 jusqu'à remonter à 25 %.
class StaminaComponent extends Node:
	signal exhausted
	signal recovered
	var max_value := 100.0
	var value := 100.0
	var regen := 18.0
	var regen_delay := 0.8
	var recover_ratio := 0.25
	var exhausted_state := false
	var _since_use := 99.0
	var _draining := false
	const COST_SPRINT := 12.0   # par seconde
	const COST_JUMP := 10.0
	const COST_DODGE := 20.0
	const COST_FLIGHT := 15.0   # par seconde (P1-06)
	## Dépense ponctuelle : refusée si épuisé ou insuffisant.
	func spend(c: float) -> bool:
		if exhausted_state or value < c: return false
		value -= c; _since_use = 0.0; _check(); return true
	## Dépense continue (sprint, vol) : renvoie faux quand il n'y a plus rien.
	func drain(per_s: float, dt: float) -> bool:
		if exhausted_state or value <= 0.0: return false
		value = max(0.0, value - per_s * dt); _since_use = 0.0; _draining = true; _check()
		return not exhausted_state
	func _check() -> void:
		if value <= 0.0 and not exhausted_state: exhausted_state = true; exhausted.emit()
	func _physics_process(dt: float) -> void:
		if not _draining: _since_use += dt
		_draining = false
		if _since_use >= regen_delay and value < max_value:
			value = min(max_value, value + regen * dt)
		if exhausted_state and value >= max_value * recover_ratio: exhausted_state = false; recovered.emit()
	func to_dict() -> Dictionary:
		return {"sta": value, "maxsta": max_value}

## États du héros (brûlure, ralentissement, étourdissement) — les ennemis utilisent CombatTarget.
class StatusEffectComponent extends Node:
	var effects := {}   # nom → secondes restantes
	var health: HealthComponent
	var burn_dps := 4.0
	func apply(name: String, duration: float) -> void:
		effects[name] = max(float(effects.get(name, 0.0)), duration)
	func has(name: String) -> bool:
		return float(effects.get(name, 0.0)) > 0.0
	func speed_mult() -> float:
		if has("stun") or has("root"): return 0.0
		var m := 0.5 if has("slow") else 1.0
		return m * (0.6 if has("eau") else 1.0)
	func _physics_process(dt: float) -> void:
		for k in effects.keys():
			effects[k] = float(effects[k]) - dt
			if k == "burn" and health and effects[k] > 0.0: health.damage(burn_dps * dt)
			if effects[k] <= 0.0: effects.erase(k)
