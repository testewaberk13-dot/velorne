## IA de combat des ennemis de test (P1-09) : machine à états (patrouille, alerte, poursuite, attaque, repli,
## fuite, déséquilibre, mort), patrouille, aggro, choix et exécution d'attaques télégraphiées.
## Statistiques (PV, dégâts, vitesse, portée, recharge, armé) : fiches EnemyData de jeu3d. Comportements : test.
class_name EnemyAI
extends Node

enum S { PATROL, ALERT, CHASE, ATTACK, RETREAT, FLEE, STAGGER, DEAD }
const NAMES := ["patrouille", "alerte", "poursuite", "attaque", "repli", "fuite", "déséquilibre", "mort"]

## Patrouille : points autour du point d'apparition, pause à chaque point.
class PatrolComponent extends RefCounted:
	var points: Array[Vector3] = []
	var i := 0
	var wait := 0.0
	func _init(center: Vector3, radius: float) -> void:
		for k in 4: points.append(center + Vector3(cos(k * PI / 2.0), 0, sin(k * PI / 2.0)) * radius)
	func target(from: Vector3, dt: float) -> Vector3:
		if wait > 0.0: wait -= dt; return from
		var p := points[i]
		if Vector2(from.x - p.x, from.z - p.z).length() < 0.4: i = (i + 1) % points.size(); wait = 1.0
		return p

## Aggro : détection par distance (et dans le dos à courte portée), menace si l'ennemi est touché, laisse.
class AggroComponent extends RefCounted:
	var detect := 9.0
	var leash := 20.0
	var hurt_aggro := false
	var safe_zone: Callable          # P2-06 : zone sûre (Vector3 → bool) ; vide = aucune zone (Phase 1 inchangée)
	func _in_safe(hero: Node3D) -> bool:
		return safe_zone.is_valid() and safe_zone.call(hero.global_position)
	func detects(me: Node3D, hero: Node3D) -> bool:
		if _in_safe(hero): return false
		var d := me.global_position.distance_to(hero.global_position)
		return hurt_aggro or d <= detect
	func lost(me: Node3D, hero: Node3D, home: Vector3) -> bool:
		if _in_safe(hero): return true
		return hero.global_position.distance_to(home) > leash and not hurt_aggro

## Profil d'attaque : couleur du télégraphe, forme (mêlée, charge, tir, zone), portée, armé, recharge, dégâts.
class CombatAI extends RefCounted:
	var kind := "melee"           # melee | charge | shoot | slam
	var color := DamageSystem.YELLOW
	var range_m := 1.2
	var windup := 0.4
	var cooldown := 1.2
	var dmg := 10.0
	var keep_distance := 0.0      # archer : recule si le héros approche
	var flee_ratio := 0.0         # gobelin : fuit sous ce ratio de PV

var enemy: P1Enemy
var hero: PlayerController3D
var patrol: PatrolComponent
var aggro := AggroComponent.new()
var combat := CombatAI.new()
var state := S.PATROL
var _t := 0.0                    # temps dans l'état
var _cd := 0.0
var _telegraph: Node3D
var _charge_dir := Vector3.ZERO
var _charge_hit := false
var _fled := false
var attacks_done := 0
signal state_changed(state_name: String)

func setup(e: P1Enemy, h: PlayerController3D, profile: Dictionary) -> void:
	enemy = e; hero = h
	patrol = PatrolComponent.new(e.spawn_point, profile.get("patrol", 2.5))
	var d := e.data
	combat.kind = profile.get("kind", "melee"); combat.color = profile.get("color", DamageSystem.YELLOW)
	combat.range_m = max(1.0, d.attack_range / 32.0 + 0.6) if combat.kind != "shoot" else d.attack_range / 32.0
	combat.windup = max(0.35, d.windup_s * profile.get("windup_k", 1.6))
	combat.cooldown = max(0.8, d.attack_cooldown_s)
	combat.dmg = d.damage
	combat.keep_distance = profile.get("keep", 0.0)
	combat.flee_ratio = profile.get("flee", 0.0)
	aggro.detect = profile.get("detect", 9.0)
	e.ai = self

func set_state(st: S) -> void:
	if st == state: return
	if state == S.ATTACK: _clear_telegraph()
	state = st; _t = 0.0; state_changed.emit(NAMES[st])

func interrupt() -> void:
	if state == S.ATTACK: set_state(S.STAGGER)

func on_death() -> void:
	set_state(S.DEAD); aggro.hurt_aggro = false; _fled = false

func on_damaged() -> void:
	if enemy.target.dead: return
	aggro.hurt_aggro = true

## Renvoie la vitesse horizontale souhaitée (m/s) pour ce pas.
func step(dt: float) -> Vector3:
	_t += dt; _cd = max(0.0, _cd - dt)
	var t := enemy.target
	if t.dead: set_state(S.DEAD); return Vector3.ZERO
	if state == S.DEAD: set_state(S.PATROL)
	if enemy.stagger_t > 0.0: set_state(S.STAGGER)
	if t.stun > 0.0 or t.root_t > 0.0:
		if state == S.ATTACK and t.stun > 0.0: set_state(S.STAGGER)
		return Vector3.ZERO
	var spd := enemy.data.speed / 32.0 * (0.4 if t.slow_t > 0.0 else 1.0)
	var to := hero.global_position - enemy.global_position; to.y = 0
	var dist := to.length()
	var hero_alive := not hero.health.is_dead()
	match state:
		S.PATROL:
			if hero_alive and aggro.detects(enemy, hero): set_state(S.ALERT); return Vector3.ZERO
			var p := patrol.target(enemy.global_position, dt) - enemy.global_position; p.y = 0
			return p.normalized() * spd * 0.5 if p.length() > 0.1 else Vector3.ZERO
		S.ALERT:
			_face(to)
			if _t >= 0.35: set_state(S.CHASE)
			return Vector3.ZERO
		S.CHASE:
			if not hero_alive or aggro.lost(enemy, hero, enemy.spawn_point): set_state(S.PATROL); return Vector3.ZERO
			if combat.flee_ratio > 0.0 and not _fled and t.hp < t.max_hp * combat.flee_ratio: _fled = true; set_state(S.FLEE); return Vector3.ZERO
			if combat.keep_distance > 0.0 and dist < combat.keep_distance: set_state(S.RETREAT); return Vector3.ZERO
			_face(to)
			if dist <= combat.range_m and _cd <= 0.0: _begin_attack(to); return Vector3.ZERO
			if dist > combat.range_m * 0.85: return to.normalized() * spd
			return Vector3.ZERO
		S.ATTACK:
			return _attack_step(dt, to, dist)
		S.RETREAT:
			_face(to)
			if dist >= combat.keep_distance + 1.0 or _t > 1.5: set_state(S.CHASE)
			return -to.normalized() * spd
		S.FLEE:
			if _t > 3.0: set_state(S.CHASE)
			return -to.normalized() * spd * 1.2
		S.STAGGER:
			if enemy.stagger_t <= 0.0 and t.stun <= 0.0 and _t > 0.2: set_state(S.CHASE)
			return Vector3.ZERO
	return Vector3.ZERO

func _face(to: Vector3) -> void:
	if to.length() > 0.05: enemy.look_at(enemy.global_position + to, Vector3.UP)

func _begin_attack(to: Vector3) -> void:
	set_state(S.ATTACK); _charge_hit = false
	_charge_dir = to.normalized()
	_telegraph = Node3D.new()
	var col: Color = DamageSystem.COLORS[combat.color]
	match combat.kind:
		"melee":
			var m := P1Mats.cyl(combat.range_m, 0.02, P1Mats.glow(col, 1.5, 0.35), Vector3(0, 0.04, 0)); _telegraph.add_child(m)
		"charge":
			var b := P1Mats.box(Vector3(0.9, 0.02, 4.0), P1Mats.glow(col, 1.5, 0.35), Vector3(0, 0.04, -2.0)); _telegraph.add_child(b)
		"shoot":
			var b := P1Mats.box(Vector3(0.15, 0.02, combat.range_m), P1Mats.glow(col, 2.0, 0.5), Vector3(0, 0.04, -combat.range_m / 2.0)); _telegraph.add_child(b)
		"slam":
			enemy.get_parent().add_child(DamageSystem.AreaEffect.new(hero, hero.global_position * Vector3(1, 0, 1), 2.0, combat.windup + 0.15, {"dmg": combat.dmg * 1.4, "color": combat.color, "attacker": enemy}))
	enemy.add_child(_telegraph)

func _clear_telegraph() -> void:
	if _telegraph and is_instance_valid(_telegraph): _telegraph.queue_free()
	_telegraph = null

func _attack_step(dt: float, to: Vector3, dist: float) -> Vector3:
	if _t < combat.windup:
		if combat.kind != "charge": _face(to)
		return Vector3.ZERO
	match combat.kind:
		"melee":
			if not _charge_hit:
				_charge_hit = true; _clear_telegraph()
				var fwd := -enemy.global_transform.basis.z; fwd.y = 0
				if dist <= combat.range_m + 0.4 and fwd.normalized().dot(to.normalized()) > 0.3:
					DamageSystem.hit_hero(hero, {"dmg": combat.dmg, "color": combat.color, "attacker": enemy, "from": enemy.global_position})
				attacks_done += 1
		"charge":
			_clear_telegraph()
			if _t < combat.windup + 0.4:
				if not _charge_hit and dist < 1.0:
					_charge_hit = true
					DamageSystem.hit_hero(hero, {"dmg": combat.dmg, "color": combat.color, "attacker": enemy, "from": enemy.global_position})
				return _charge_dir * 9.0
			attacks_done += 1
		"shoot":
			if not _charge_hit:
				_charge_hit = true; _clear_telegraph(); attacks_done += 1
				var from := enemy.global_position + Vector3(0, 1.2, 0)
				var aim := (hero.global_position + Vector3(0, 0.9, 0) - from).normalized()
				enemy.get_parent().add_child(DamageSystem.Projectile.new(hero, from, aim * 9.0, {"dmg": combat.dmg, "color": combat.color, "attacker": enemy}))
		"slam":
			if not _charge_hit: _charge_hit = true; _clear_telegraph(); attacks_done += 1
	if _t >= combat.windup + 0.45:
		_cd = combat.cooldown; set_state(S.CHASE)
	return Vector3.ZERO
