class_name M03Enemy
extends Node2D
## Mission M-03 : ennemi simple. Se deplace vers la creature vivante la plus proche,
## l'attaque au contact, recoit des degats, disparait a 0 PV.
## Valeurs de prototype : PROPOSITIONS, non validees.

signal died(enemy: M03Enemy)

const HALF := 15.0

var max_hp := 120.0
var hp := 120.0
var damage := 14.0
var attack_range := 34.0
var attack_interval := 1.0
var move_speed := 55.0
var dead := false
var _attack_timer := 0.0
var _flash := 0.0

func take_damage(amount: float) -> void:
	if dead or amount <= 0.0:
		return
	hp = maxf(0.0, hp - amount)
	_flash = 0.12
	queue_redraw()
	if hp <= 0.0:
		dead = true
		died.emit(self)

## Creature vivante la plus proche, ou null.
func nearest(creatures: Array) -> M03Creature:
	var best: M03Creature = null
	var bd := INF
	for c in creatures:
		if c == null or c.dead:
			continue
		var d := position.distance_to(c.position)
		if d < bd:
			bd = d
			best = c
	return best

func step(dt: float, creatures: Array) -> void:
	if dead:
		return
	_flash = maxf(0.0, _flash - dt)
	_attack_timer = maxf(0.0, _attack_timer - dt)
	var t := nearest(creatures)
	if t != null:
		var to := t.position - position
		var dist := to.length()
		if dist > attack_range:
			position += to / dist * minf(move_speed * dt, dist - attack_range * 0.9)
		elif _attack_timer <= 0.0:
			t.take_damage(damage)
			_attack_timer = attack_interval
	queue_redraw()

func _draw() -> void:
	var c := Color.WHITE if _flash > 0.0 else Color(0.85, 0.25, 0.25)
	draw_rect(Rect2(-HALF, -HALF, HALF * 2.0, HALF * 2.0), c)
	draw_rect(Rect2(-HALF, -HALF, HALF * 2.0, HALF * 2.0), Color(0, 0, 0, 0.6), false, 2.0)
	var w := 40.0
	draw_rect(Rect2(-w / 2.0, -HALF - 10.0, w, 5.0), Color(0.15, 0.15, 0.15))
	draw_rect(Rect2(-w / 2.0, -HALF - 10.0, w * hp / max_hp, 5.0), Color(0.95, 0.35, 0.3))
	draw_string(ThemeDB.fallback_font, Vector2(-75.0, -HALF - 14.0), "Ennemi %d/%d" % [int(ceil(hp)), int(max_hp)], HORIZONTAL_ALIGNMENT_CENTER, 150.0, 11)
