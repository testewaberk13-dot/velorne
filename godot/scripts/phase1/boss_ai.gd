## Boss de test temporaire (P1-10) — SANS CANON : nom, apparence et attaques sont des paramètres de test.
## 3 phases selon les PV (100–66 %, 66–33 %, 33–0 %) ; tirs, zones au sol, charges, invocations, coup parable ;
## faiblesse au feu ; les contrôles (immobilisation, étourdissement) deviennent un bref ralentissement ;
## garde-fou : jamais bloqué plus de 6 s dans un même état, jamais invincible.
class_name BossAI
extends Node

signal phase_changed(phase: int)
signal defeated

enum S { IDLE, CHASE, ATTACK, ROAR, DEAD }
const NAMES := ["attente", "poursuite", "attaque", "rugissement", "vaincu"]
const STUCK_MAX := 6.0

var enemy: P1Enemy
var hero: PlayerController3D
var world: Phase1World
var phase := 1
var state := S.IDLE
var _t := 0.0
var _cd := 1.5
var _attack := ""
var _done := false
var _charge_dir := Vector3.ZERO
var _tel: Node3D
var attacks_log: Array[String] = []
var summons: Array[P1Enemy] = []

## Attaques possibles par phase (rotation) ; couleurs : rouge non gardable, jaune parable, bleu esquivable.
const PATTERNS := {
	1: ["coup", "salve", "coup", "charge"],
	2: ["zones", "salve", "invocation", "charge", "coup"],
	3: ["zones", "charge", "salve", "zones", "invocation", "coup"],
}
var _pi := 0

static func make_data() -> EnemyData:
	var d := EnemyData.new()
	d.id = "boss_essai"; d.display_name = "Gardien d'essai (test, non canon)"
	d.hp = 1200; d.damage = 16; d.speed = 60; d.xp = 300; d.gold_min = 200; d.gold_max = 300
	d.is_boss = true; d.scale = 2.0; d.radius = 30; d.attack_range = 48; d.attack_cooldown_s = 1.2; d.windup_s = 0.6
	d.resistances = {"feu": -0.2, "physique": 0.15}   # faiblesse au feu, légère résistance physique
	return d

func setup(e: P1Enemy, h: PlayerController3D, w: Phase1World) -> void:
	enemy = e; hero = h; world = w; e.ai = self
	e.poise_ratio = 1e9   # pas de déséquilibre par cumul de dégâts (la parade peut le déséquilibrer brièvement)

func set_state(st: S) -> void:
	if st == state: return
	if state == S.ATTACK: _clear()
	state = st; _t = 0.0

func on_damaged() -> void:
	if state == S.IDLE and not enemy.target.dead: set_state(S.CHASE)

func on_death() -> void:
	set_state(S.DEAD); _clear(); defeated.emit()
	for s in summons:
		if is_instance_valid(s) and s.is_alive(): s.target.hp = 0; s.target.dead = true

func interrupt() -> void:
	# une parade réussie (P1-07) déséquilibre le boss un court instant : on annule l'attaque en cours
	if state == S.ATTACK: _cd = 1.0; set_state(S.CHASE)

func hp_ratio() -> float:
	return enemy.target.hp / enemy.target.max_hp

func step(dt: float) -> Vector3:
	_t += dt; _cd = max(0.0, _cd - dt)
	var t := enemy.target
	if t.dead: return Vector3.ZERO
	# règle des boss : pas d'immobilisation automatique, les contrôles deviennent un bref ralentissement
	if t.root_t > 0.0 or t.stun > 0.0:
		t.slow_t = max(t.slow_t, 0.6); t.root_t = 0.0; t.stun = 0.0
	# garde-fou anti-blocage
	if _t > STUCK_MAX and state != S.IDLE: set_state(S.CHASE)
	# phases
	var want := 1 if hp_ratio() > 0.66 else (2 if hp_ratio() > 0.33 else 3)
	if want > phase:
		phase = want; _pi = 0; set_state(S.ROAR); phase_changed.emit(phase)
		hero.message.emit("Le Gardien entre en phase %d !" % phase)
		hero.cam.shake(0.5)
	var to := hero.global_position - enemy.global_position; to.y = 0
	var dist := to.length()
	var spd := enemy.data.speed / 32.0 * (0.5 if t.slow_t > 0.0 else 1.0) * (1.0 + 0.15 * (phase - 1))
	match state:
		S.IDLE:
			if dist < 10.0: set_state(S.CHASE)
			return Vector3.ZERO
		S.ROAR:
			if _t > 1.0: set_state(S.CHASE)   # 1 s de rugissement, toujours vulnérable
			return Vector3.ZERO
		S.CHASE:
			_face(to)
			if hero.health.is_dead(): return Vector3.ZERO
			if _cd <= 0.0:
				_attack = PATTERNS[phase][_pi % PATTERNS[phase].size()]; _pi += 1
				if _attack == "coup" and dist > 4.5: _attack = "salve"
				_begin(to); return Vector3.ZERO
			return to.normalized() * spd if dist > 2.5 else Vector3.ZERO
		S.ATTACK:
			return _attack_step(to, dist)
	return Vector3.ZERO

func _face(to: Vector3) -> void:
	if to.length() > 0.05: enemy.look_at(enemy.global_position + to, Vector3.UP)

func _begin(to: Vector3) -> void:
	set_state(S.ATTACK); _done = false; _charge_dir = to.normalized(); attacks_log.append(_attack)
	_tel = Node3D.new(); enemy.add_child(_tel)
	match _attack:
		"coup":
			_tel.add_child(P1Mats.cyl(4.5 / 1.6, 0.02, P1Mats.glow(DamageSystem.COLORS.jaune, 1.5, 0.35), Vector3(0, 0.04, 0)))
		"charge":
			_tel.add_child(P1Mats.box(Vector3(2.2, 0.02, 9.0), P1Mats.glow(DamageSystem.COLORS.bleu, 1.5, 0.35), Vector3(0, 0.04, -4.5)))
		"zones":
			var n := 3 + phase
			for i in n:
				var p := hero.global_position * Vector3(1, 0, 1) + Vector3(randf_range(-3.5, 3.5), 0, randf_range(-3.5, 3.5)) * (0.0 if i == 0 else 1.0)
				world.add_child(DamageSystem.AreaEffect.new(hero, p, 1.8, 1.1, {"dmg": 22.0, "color": DamageSystem.RED, "attacker": enemy}))
		"salve", "invocation":
			pass

func _clear() -> void:
	if _tel and is_instance_valid(_tel): _tel.queue_free()
	_tel = null

func _attack_step(to: Vector3, dist: float) -> Vector3:
	match _attack:
		"coup":
			if _t < 0.8: _face(to); return Vector3.ZERO
			if not _done:
				_done = true; _clear()
				if dist <= 4.8: DamageSystem.hit_hero(hero, {"dmg": 24.0, "color": DamageSystem.YELLOW, "attacker": enemy, "from": enemy.global_position})
		"charge":
			if _t < 0.9: return Vector3.ZERO
			_clear()
			if _t < 1.45:
				if not _done and dist < 1.8:
					_done = true; DamageSystem.hit_hero(hero, {"dmg": 26.0, "color": DamageSystem.BLUE, "attacker": enemy, "from": enemy.global_position})
				return _charge_dir * 14.0
		"salve":
			if _t >= 0.6 and not _done:
				_done = true
				var n := 3 + 2 * (phase - 1)
				for i in n:
					var a := (i - (n - 1) / 2.0) * 0.18
					var from := enemy.global_position + Vector3(0, 2.2, 0)
					var dir := (hero.global_position + Vector3(0, 0.9, 0) - from).normalized().rotated(Vector3.UP, a)
					world.add_child(DamageSystem.Projectile.new(hero, from, dir * 10.0, {"dmg": 12.0, "color": DamageSystem.BLUE, "attacker": enemy}))
		"invocation":
			if _t >= 0.7 and not _done:
				_done = true
				for i in 2:
					var m := world.spawn_minion(enemy.global_position + Vector3(2.5 * (1 if i == 0 else -1), 0.05, 1.5))
					summons.append(m)
		"zones":
			pass
	if _t >= 1.8:
		_cd = max(0.6, 1.6 - 0.35 * (phase - 1)); set_state(S.CHASE)
	return Vector3.ZERO
