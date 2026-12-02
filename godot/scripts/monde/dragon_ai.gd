## Les trois dragons légendaires (boss 022-024, difficulté ULTIME) — décision du créateur du 02/12/2026.
## Une seule IA, trois comportements radicalement différents (profil par dragon) :
##   Varkharys (soleil) : combat rapproché ; rayons qui laissent le sol brûlant ; « Zénith » : seules les ombres protègent ;
##                        piqué depuis le ciel en phase 3.
##   Néragor (abysses)  : plongée (il encaisse moins sous l'eau, jamais invincible) puis surgit sous le héros ;
##                        vagues en anneau à franchir ; tourbillon qui attire en phase 3.
##   Tharz ul (cieux)   : garde ses distances ; éclairs en chaîne ; la foudre tombée laisse des paratonnerres ;
##                        « Jugement » : seuls les paratonnerres protègent ; charge statique si l'on reste immobile ;
##                        vent tournant en phase 3.
## Équité (règle 6 du créateur) : toute attaque est annoncée au moins TELEGRAPH_MIN secondes à l'avance,
## les attaques de zone laissent toujours un abri atteignable à pied, les forces (courant, vent) restent
## plus faibles que la marche, et le dragon n'est jamais invincible. Les noms et attaques sont des PROPOSITIONS.
class_name DragonAI
extends Node

signal phase_changed(phase: int)
signal defeated

enum S { IDLE, CHASE, ATTACK, ROAR, DEAD }
const NAMES := ["attente", "poursuite", "attaque", "rugissement", "vaincu"]
const STUCK_MAX := 8.0
const TELEGRAPH_MIN := 0.9
const ARENA_R := 16.0
const SUBMERGED_RESIST := 0.7   # Néragor sous l'eau : −70 % de dégâts reçus, jamais 100 %
const MAX_PUSH := 2.2           # courant / vent : toujours plus faible que la marche du héros (4,5 m/s)

const PROFILES := {
	"varkharys": {"nom": "Varkharys", "keep": 2.8, "speed": 1.0,
		"patterns": {1: ["griffes", "rayon", "braises", "griffes", "rayon"],
			2: ["zenith", "griffes", "rayon", "braises", "griffes"],
			3: ["zenith", "pique", "rayon", "braises", "pique", "griffes"]}},
	"neragor": {"nom": "Néragor", "keep": 5.0, "speed": 0.8,
		"patterns": {1: ["morsure", "jet", "queue", "morsure", "jet"],
			2: ["plongee", "maree", "morsure", "jet", "queue"],
			3: ["tourbillon", "plongee", "maree", "jet", "tourbillon", "queue"]}},
	"tharzul": {"nom": "Tharz ul", "keep": 10.0, "speed": 1.2,
		"patterns": {1: ["eclairs", "souffle", "eclairs", "piqure", "souffle"],
			2: ["eclairs", "jugement", "souffle", "eclairs", "piqure"],
			3: ["eclairs", "jugement", "souffle", "eclairs", "jugement", "piqure"]}},
}

var kind := ""
var enemy: P1Enemy
var hero: PlayerController3D
var world: Node3D
var phase := 1
var state := S.IDLE
var _t := 0.0
var _cd := 2.0
var _attack := ""
var _done := false
var _dir := Vector3.ZERO
var _aim := Vector3.ZERO
var _tel: Node3D
var _pi := 0
var dmg := 100.0
## Journal pour les tests et le HUD.
var attacks_log: Array[String] = []
var telegraphs: Array[Dictionary] = []   # {attaque, delai}
var safe_spots: Array[Vector3] = []      # abris de la dernière attaque de zone (ombres ou paratonnerres)
var rods: Array[Dictionary] = []         # Tharz ul : paratonnerres {pos, t}
var submerged := false
var _res_backup := {}
var _still_t := 0.0
var _last_hero := Vector3.INF
var _wind_a := 0.0
var _pull := 0.0
var _pull_at := Vector3.ZERO
## Facultatif : ramène un point sur un sol atteignable (posé par la saga avec la région chargée).
var snap: Callable

static func kind_of(d: EnemyData) -> String:
	return str(d.extra.get("dragon", ""))

func setup(e: P1Enemy, h: PlayerController3D, w: Node3D) -> void:
	enemy = e; hero = h; world = w; e.ai = self
	kind = kind_of(e.data); assert(PROFILES.has(kind), "dragon inconnu : " + kind)
	dmg = float(e.data.damage)
	e.poise_ratio = 1e9

func profile() -> Dictionary:
	return PROFILES[kind]

func set_state(st: S) -> void:
	if st == state: return
	if state == S.ATTACK: _clear()
	state = st; _t = 0.0

func on_damaged() -> void:
	if state == S.IDLE and not enemy.target.dead: set_state(S.CHASE)

func on_death() -> void:
	_surface(); set_state(S.DEAD); _clear(); _release_hero(); defeated.emit()

func interrupt() -> void:
	if state == S.ATTACK and _attack in ["griffes", "morsure"]: _cd = 1.2; set_state(S.CHASE)

func hp_ratio() -> float:
	return enemy.target.hp / enemy.target.max_hp

func _release_hero() -> void:
	if hero: hero.env_push = Vector3.ZERO

func step(dt: float) -> Vector3:
	_t += dt; _cd = max(0.0, _cd - dt)
	var t := enemy.target
	if t.dead: return Vector3.ZERO
	if t.root_t > 0.0 or t.stun > 0.0:
		t.slow_t = max(t.slow_t, 0.6); t.root_t = 0.0; t.stun = 0.0
	if _t > STUCK_MAX and state != S.IDLE: _surface(); set_state(S.CHASE)
	var want := 1 if hp_ratio() > 0.66 else (2 if hp_ratio() > 0.33 else 3)
	if want > phase:
		phase = want; _pi = 0; _surface(); set_state(S.ROAR); phase_changed.emit(phase)
		hero.message.emit("%s entre en phase %d !" % [profile().nom, phase])
		if hero.cam: hero.cam.shake(0.6)
	_passives(dt)
	var to := hero.global_position - enemy.global_position; to.y = 0
	var dist := to.length()
	var spd := enemy.data.speed / 32.0 * float(profile().speed) * (0.5 if t.slow_t > 0.0 else 1.0)
	match state:
		S.IDLE:
			if dist < 14.0: set_state(S.CHASE)
			return Vector3.ZERO
		S.ROAR:
			if _t > 1.2: set_state(S.CHASE)
			return Vector3.ZERO
		S.CHASE:
			_face(to)
			if hero.health.is_dead(): return Vector3.ZERO
			if _cd <= 0.0:
				var pat: Array = profile().patterns[phase]
				_attack = pat[_pi % pat.size()]; _pi += 1
				if _attack in ["griffes", "morsure"] and dist > 5.0: _attack = "rayon" if kind == "varkharys" else "jet"
				_begin(to); return Vector3.ZERO
			var keep: float = profile().keep
			if dist > keep + 1.0: return to.normalized() * spd
			if dist < keep - 2.0 and kind == "tharzul": return -to.normalized() * spd   # garde ses distances
			return Vector3.ZERO
		S.ATTACK:
			return _attack_step(to, dist, dt)
	return Vector3.ZERO

## Mécaniques permanentes : paratonnerres qui s'éteignent, charge statique, vent, tourbillon.
func _passives(dt: float) -> void:
	for r in rods: r.t -= dt
	rods = rods.filter(func(r): return r.t > 0.0)
	var hp := hero.global_position
	var push := Vector3.ZERO
	if kind == "tharzul" and phase >= 2 and state != S.DEAD:
		# charge statique : rester immobile plus de 2 s attire un éclair annoncé
		_still_t = _still_t + dt if _last_hero != Vector3.INF and hp.distance_to(_last_hero) < 0.6 * dt + 0.01 else 0.0
		if _still_t > 2.0:
			_still_t = 0.0; _zone(hp * Vector3(1, 0, 1) + Vector3(0, hp.y, 0), 1.8, 1.1, DamageSystem.RED, 0.6, "charge_statique")
			hero.message.emit("La charge statique s'accumule : bouge !")
		if phase >= 3:
			_wind_a += dt * 0.35
			push += Vector3(cos(_wind_a), 0, sin(_wind_a)) * 1.6
	if _pull > 0.0:
		_pull -= dt
		var d := _pull_at - hp; d.y = 0
		if d.length() > 0.5: push += d.normalized() * minf(MAX_PUSH, 2.0)
	hero.env_push = push.limit_length(MAX_PUSH)
	_last_hero = hp

func _face(to: Vector3) -> void:
	if to.length() > 0.05: enemy.look_at(enemy.global_position + to, Vector3.UP)

func _flat(p: Vector3) -> Vector3:
	return Vector3(p.x, p.y, p.z)

## Zone au sol annoncée : enregistrée pour vérifier l'équité.
func _zone(at: Vector3, r: float, delay: float, color: String, k: float, name := "") -> void:
	delay = maxf(delay, TELEGRAPH_MIN)
	telegraphs.append({"attaque": name if name != "" else _attack, "delai": delay})
	world.add_child(DamageSystem.AreaEffect.new(hero, at, r, delay, {"dmg": dmg * k, "color": color, "attacker": enemy, "el": _el()}))

func _el() -> String:
	return {"varkharys": "feu", "neragor": "eau", "tharzul": "foudre"}[kind]

func _begin(to: Vector3) -> void:
	set_state(S.ATTACK); _done = false; _dir = to.normalized(); _aim = hero.global_position; attacks_log.append(_attack)
	_tel = Node3D.new(); enemy.add_child(_tel)
	var hp := hero.global_position
	match _attack:
		"griffes", "morsure":
			telegraphs.append({"attaque": _attack, "delai": 1.0})
			_tel.add_child(P1Mats.cyl(4.5 / maxf(0.5, enemy.scale.x), 0.02, P1Mats.glow(DamageSystem.COLORS.jaune, 1.5, 0.35), Vector3(0, 0.04, 0)))
		"rayon", "souffle":
			telegraphs.append({"attaque": _attack, "delai": 1.2})
			_tel.add_child(P1Mats.box(Vector3(2.4, 0.02, 14.0), P1Mats.glow(DamageSystem.COLORS.bleu, 1.5, 0.35), Vector3(0, 0.04, -7.0)))
		"braises":
			for i in 3 + phase:
				var off := Vector3(randf_range(-4, 4), 0, randf_range(-4, 4)) if i > 0 else Vector3.ZERO
				_zone(hp + off, 1.8, 1.3, DamageSystem.RED, 0.5)
		"zenith":
			# le soleil au zénith : 3 ombres apparaissent près du héros (atteignables à pied), tout le reste brûle
			safe_spots.clear()
			for i in 3:
				var a := randf() * TAU
				var sp := hp + Vector3(cos(a), 0, sin(a)) * randf_range(3.0, 6.5)
				safe_spots.append(snap.call(sp) if snap.is_valid() else sp)
			_area_except(2.6, 2.8, 1.1, "zenith")
			hero.message.emit("Varkharys appelle le soleil au zénith : abrite-toi dans une ombre !")
		"pique":
			telegraphs.append({"attaque": "pique", "delai": 1.4})
			_zone(hp, 3.0, 1.4, DamageSystem.RED, 0.9)
		"plongee":
			# il plonge : moins vulnérable, puis surgit sous la position annoncée
			_dive(); telegraphs.append({"attaque": "plongee", "delai": 1.4})
			_zone(hp, 2.6, 1.4, DamageSystem.BLUE, 0.8)
		"maree":
			for i in 3:
				var r_in := 3.0 + i * 3.5
				_ring(enemy.global_position, r_in, r_in + 2.0, 1.2 + i * 0.7, 0.55)
		"tourbillon":
			_pull_at = hp + (enemy.global_position - hp).normalized() * 2.0; _pull = 4.0
			_zone(_pull_at, 2.2, 1.6, DamageSystem.RED, 0.7)
			_zone(_pull_at, 2.2, 3.2, DamageSystem.RED, 0.7)
			hero.message.emit("Le tourbillon de Néragor t'attire : cours à contre-courant !")
		"jet":
			pass
		"eclairs":
			var n := 3 + phase
			var v := hero.velocity * Vector3(1, 0, 1)
			for i in n:
				var p := hp + v * (0.5 * i)   # vise là où le héros va
				_zone(p, 1.6, 1.0 + 0.35 * i, DamageSystem.RED, 0.5, "eclairs")
				if phase >= 2: rods.append({"pos": p, "t": 14.0})   # la foudre tombée reste en paratonnerre
		"jugement":
			# seuls les paratonnerres atteignables pendant l'annonce comptent ; sinon la foudre en plante un près du héros
			safe_spots.clear()
			var reach := hero.walk_speed * 3.0 * 0.8
			for r in rods:
				if Vector2(r.pos.x - hp.x, r.pos.z - hp.z).length() <= reach: safe_spots.append(r.pos)
			if safe_spots.is_empty():
				var a := randf() * TAU; var p := hp + Vector3(cos(a), 0, sin(a)) * 5.0
				if snap.is_valid(): p = snap.call(p)
				rods.append({"pos": p, "t": 14.0}); safe_spots.append(p)
			_area_except(2.8, 3.0, 1.2, "jugement")
			hero.message.emit("Le Jugement de Tharz ul : rejoins un paratonnerre !")
		"piqure":
			telegraphs.append({"attaque": "piqure", "delai": 1.0})

## Frappe toute l'arène sauf les abris : découpée en zones annoncées (aucune ne recouvre un abri).
func _area_except(safe_r: float, delay: float, k: float, name: String) -> void:
	delay = maxf(delay, TELEGRAPH_MIN)
	telegraphs.append({"attaque": name, "delai": delay})
	var c := hero.global_position
	for s in safe_spots:
		world.add_child(_marker(s, safe_r))
	var step := 3.0
	var x := -ARENA_R
	while x <= ARENA_R:
		var z := -ARENA_R
		while z <= ARENA_R:
			var p := c + Vector3(x, 0, z)
			var ok := Vector2(x, z).length() <= ARENA_R
			for s in safe_spots:
				if Vector2(p.x - s.x, p.z - s.z).length() < safe_r + 2.0: ok = false
			if ok: world.add_child(DamageSystem.AreaEffect.new(hero, p, 2.0, delay, {"dmg": dmg * k, "color": DamageSystem.RED, "attacker": enemy, "el": _el()}))
			z += step
		x += step

func is_safe(p: Vector3, safe_r := 2.6) -> bool:
	for s in safe_spots:
		if Vector2(p.x - s.x, p.z - s.z).length() <= safe_r: return true
	return false

func _marker(at: Vector3, r: float) -> Node3D:
	var n := Node3D.new(); n.position = at
	var col := Color(0.15, 0.15, 0.3) if kind == "varkharys" else Color(0.6, 0.8, 1.0)
	n.add_child(P1Mats.cyl(r, 0.03, P1Mats.glow(col, 1.2, 0.45), Vector3(0, 0.05, 0)))
	var tm := Timer.new(); tm.wait_time = 4.0; tm.one_shot = true; tm.autostart = true; tm.timeout.connect(n.queue_free); n.add_child(tm)
	return n

func _ring(at: Vector3, r_in: float, r_out: float, delay: float, k: float) -> void:
	delay = maxf(delay, TELEGRAPH_MIN)
	telegraphs.append({"attaque": "maree", "delai": delay})
	var n := maxi(8, int(TAU * (r_in + r_out) * 0.5 / 2.0))
	for i in n:
		var a := TAU * i / n
		var p := at + Vector3(cos(a), 0, sin(a)) * (r_in + r_out) * 0.5
		world.add_child(DamageSystem.AreaEffect.new(hero, p, (r_out - r_in) * 0.5 + 0.4, delay, {"dmg": dmg * k, "color": DamageSystem.BLUE, "attacker": enemy, "el": "eau"}))

func _dive() -> void:
	if submerged: return
	submerged = true; _res_backup = enemy.target.resistances.duplicate()
	for el in ["physique", "feu", "glace", "foudre", "eau", "terre", "vent", "lumiere", "ombre", "poison", "arcane"]:
		enemy.target.resistances[el] = maxf(float(_res_backup.get(el, 0.0)), SUBMERGED_RESIST)

func _surface() -> void:
	if not submerged: return
	submerged = false; enemy.target.resistances = _res_backup.duplicate()

func _clear() -> void:
	if _tel and is_instance_valid(_tel): _tel.queue_free()
	_tel = null

func _attack_step(to: Vector3, dist: float, _dt: float) -> Vector3:
	var end := 1.9
	match _attack:
		"griffes", "morsure":
			if _t < 1.0: _face(to); return Vector3.ZERO
			if not _done:
				_done = true; _clear()
				if dist <= 4.8: DamageSystem.hit_hero(hero, {"dmg": dmg * 0.6, "color": DamageSystem.YELLOW, "attacker": enemy, "from": enemy.global_position, "el": _el()})
		"rayon", "souffle":
			if _t < 1.2: return Vector3.ZERO
			if not _done:
				_done = true; _clear()
				var rel := hero.global_position - enemy.global_position; rel.y = 0
				var along := rel.dot(_dir); var side := absf(rel.dot(_dir.cross(Vector3.UP)))
				if along > 0.0 and along < 14.0 and side < 1.2 + 0.35:
					DamageSystem.hit_hero(hero, {"dmg": dmg * 0.7, "color": DamageSystem.BLUE, "attacker": enemy, "from": enemy.global_position, "el": _el()})
				if kind == "varkharys" and phase >= 2:
					# Varkharys : le rayon laisse le sol brûlant (visible, à contourner)
					for i in 4:
						_zone(enemy.global_position + _dir * (3.0 + 3.0 * i), 1.3, 1.0, DamageSystem.RED, 0.25, "sol_brulant")
		"jet":
			if _t >= 0.9 and not _done:
				_done = true
				telegraphs.append({"attaque": "jet", "delai": 0.9})
				var n := 3 + 2 * (phase - 1)
				for i in n:
					var a := (i - (n - 1) / 2.0) * 0.16
					var from := enemy.global_position + Vector3(0, 1.8, 0)
					var dir := (hero.global_position + Vector3(0, 0.9, 0) - from).normalized().rotated(Vector3.UP, a)
					world.add_child(DamageSystem.Projectile.new(hero, from, dir * 9.0, {"dmg": dmg * 0.35, "color": DamageSystem.BLUE, "attacker": enemy, "el": "eau"}))
		"queue":
			if _t < 1.1: return Vector3.ZERO
			if not _done:
				_done = true; telegraphs.append({"attaque": "queue", "delai": 1.1})
				var rel := hero.global_position - enemy.global_position; rel.y = 0
				if rel.length() < 6.0 and rel.dot(_dir) < 0.5:   # balayage derrière et sur les flancs
					DamageSystem.hit_hero(hero, {"dmg": dmg * 0.55, "color": DamageSystem.BLUE, "attacker": enemy, "from": enemy.global_position, "el": "eau"})
		"plongee":
			if _t >= 1.4 and not _done:
				_done = true
				enemy.global_position = Vector3(_aim.x, enemy.global_position.y, _aim.z) - _dir * 2.5
			if _t >= 2.6: _surface()
			end = 2.8
		"piqure":
			# Tharz ul plonge sur le héros puis reprend de l'altitude
			if _t < 1.0: return Vector3.ZERO
			if _t < 1.5:
				if not _done and dist < 2.0:
					_done = true; DamageSystem.hit_hero(hero, {"dmg": dmg * 0.6, "color": DamageSystem.BLUE, "attacker": enemy, "from": enemy.global_position, "el": "foudre"})
				return _dir * 16.0
		"zenith", "jugement":
			end = 3.4
		"tourbillon":
			end = 3.6
		"maree":
			end = 3.0
	if _t >= end:
		_cd = max(0.7, 1.7 - 0.3 * (phase - 1)); set_state(S.CHASE)
	return Vector3.ZERO
