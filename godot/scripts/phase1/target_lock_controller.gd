## Verrouillage de cible : ennemi vivant le plus proche du centre de l'écran dans 20 m ; changement de cible.
class_name TargetLockController
extends Node

@export var max_range := 20.0
var current: P1Enemy
var candidates: Callable  # () -> Array[P1Enemy]

func toggle(from: Vector3, forward: Vector3) -> P1Enemy:
	if current: current = null; return null
	current = best(from, forward, null)
	return current

func best(from: Vector3, forward: Vector3, exclude: P1Enemy) -> P1Enemy:
	var pick: P1Enemy = null; var score := 1e9
	for e in candidates.call():
		if e == exclude or not e.is_alive(): continue
		var to: Vector3 = e.global_position - from; to.y = 0
		var d := to.length()
		if d > max_range: continue
		var ang := forward.angle_to(to.normalized()) if d > 0.01 else 0.0
		var s := d + ang * 8.0
		if s < score: score = s; pick = e
	return pick

func validate() -> void:
	if current and not current.is_alive(): current = null
