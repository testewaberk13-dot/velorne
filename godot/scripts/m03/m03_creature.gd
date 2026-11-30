class_name M03Creature
extends Node2D
## Mission M-03 : creature invoquee dans l'arene.
## Points de vie, attaque basique au contact, mort. Les valeurs (PV, degats, vitesse)
## sont des PROPOSITIONS de prototype, non validees par le createur.

signal died(creature: M03Creature)

const RADIUS := 14.0

var summon_id: StringName = &""
var slot_index := -1
var max_hp := 40.0
var hp := 40.0
var damage := 8.0
var attack_range := 38.0
var attack_interval := 1.0
var move_speed := 120.0
var color := Color(0.45, 0.75, 1.0)
var dead := false
var _attack_timer := 0.0
var _flash := 0.0

func setup(id: StringName, stats: Dictionary, slot: int) -> void:
	summon_id = id
	slot_index = slot
	max_hp = float(stats.get("hp", max_hp))
	hp = max_hp
	damage = float(stats.get("damage", damage))
	attack_range = float(stats.get("attack_range", attack_range))
	attack_interval = float(stats.get("attack_interval", attack_interval))
	move_speed = float(stats.get("move_speed", move_speed))
	color = stats.get("color", color)

func take_damage(amount: float) -> void:
	if dead or amount <= 0.0:
		return
	hp = maxf(0.0, hp - amount)
	_flash = 0.12
	queue_redraw()
	if hp <= 0.0:
		dead = true
		died.emit(self)

## Un pas de simulation (temps de jeu). target : ennemi vise ou null ; leader_pos : position du joueur.
func step(dt: float, target: Node2D, leader_pos: Vector2) -> void:
	if dead:
		return
	_flash = maxf(0.0, _flash - dt)
	_attack_timer = maxf(0.0, _attack_timer - dt)
	if target != null:
		var to := target.position - position
		var dist := to.length()
		if dist > attack_range:
			position += to / dist * minf(move_speed * dt, dist - attack_range * 0.9)
		elif _attack_timer <= 0.0:
			target.take_damage(damage)
			_attack_timer = attack_interval
	else:
		var off := Vector2(-40.0 if slot_index == 0 else 40.0, 34.0)
		var to_leader := leader_pos + off - position
		if to_leader.length() > 4.0:
			position += to_leader.limit_length(move_speed * dt)
	queue_redraw()

func _draw() -> void:
	var c := Color.WHITE if _flash > 0.0 else color
	draw_circle(Vector2.ZERO, RADIUS, c)
	draw_arc(Vector2.ZERO, RADIUS, 0.0, TAU, 24, Color(0, 0, 0, 0.6), 2.0)
	var w := 34.0
	draw_rect(Rect2(-w / 2.0, -RADIUS - 10.0, w, 5.0), Color(0.15, 0.15, 0.15))
	draw_rect(Rect2(-w / 2.0, -RADIUS - 10.0, w * hp / max_hp, 5.0), Color(0.3, 0.9, 0.4))
	draw_string(ThemeDB.fallback_font, Vector2(-75.0, -RADIUS - 14.0), "%s (slot %d)" % [String(summon_id), slot_index + 1], HORIZONTAL_ALIGNMENT_CENTER, 150.0, 11)
