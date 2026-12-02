## Pont entre le noyau de combat (CombatWorld, logique pure validée en G-04) et la scène 3D :
## positions sol (x, z) ↔ Vector2, pas de simulation, reculs, chiffres de dégâts, effets visuels, mana, ultime.
class_name P1CombatBridge
extends Node

signal damage_event(ev: Dictionary)
signal cast_result(skill_id: String, err: String)
signal enemy_killed(e: P1Enemy)   # N1 : étapes « vaincre » de la saga

## Régénération du mana : assurée par le ManaComponent du héros (P1-05). mp_regen est relayé pour les tests.
var mp_regen: float:
	get: return hero.mana.regen if hero and hero.get("mana") else 0.0
	set(v): if hero and hero.get("mana"): hero.mana.regen = v
const WALL_LAYER := 2
## Arrêt sur image d'un coup d'arme qui touche (P1-07).
const HITSTOP := 0.06

var world := CombatWorld.new()
var caster := CombatCaster.new()
var hero: Node3D
var enemies: Array[P1Enemy] = []
var fam_vfx: FamilyVfx
var fire_skills: Array[SkillData] = []
var vfx: P1FireVfx
var _log_i := 0
var _by_id := {}
var auto_step := true

func _ready() -> void:
	world.caster = caster
	caster.base_mag = 40; caster.base_atk = 30; caster.crit = 0.05; caster.crit_dmg = 1.6
	caster.max_mp = 200; caster.mp = 200
	var fam: FamilyData = load("res://data/res/familles/feu.tres")
	fire_skills.assign(fam.skills)
	FireSkills.set_state_skills(fire_skills[7], fire_skills[8])
	world.is_solid = _is_solid
	vfx = P1FireVfx.new(); vfx.name = "FireVfx"; add_child(vfx); vfx.bridge = self
	fam_vfx = FamilyVfx.new(); fam_vfx.name = "FamilleVfx"; add_child(fam_vfx); fam_vfx.bridge = self

## P7 : équipe les 10 compétences d'une famille (Feu : traduction exacte G-04 ; autres : archétypes FamilySpells).
var family := "feu"
func set_family(id: String) -> void:
	var sk := FamilySpells.loadout(id)
	if sk.size() < 10: return
	family = id; fire_skills.assign(sk.slice(0, 10))
	if id == "feu": FireSkills.set_state_skills(fire_skills[7], fire_skills[8])

func register_enemy(e: P1Enemy) -> void:
	var t := CombatTarget.from_enemy(e.data, _v2(e.global_position))
	e.target = world.add_target(t); _by_id[t.id] = e; enemies.append(e)
	e.died.connect(func(en):
		if hero and hero.has_method("reward"): hero.reward(en)
		enemy_killed.emit(en))

## P6 : retire un ennemi (région déchargée) ; sa cible est marquée morte sans récompense.
func unregister_enemy(e: P1Enemy) -> void:
	enemies.erase(e)
	if e.target: e.target.dead = true

static func _v2(p: Vector3) -> Vector2:
	return Vector2(p.x, p.z)

func to3(p: Vector2, y := 0.0) -> Vector3:
	return Vector3(p.x, y, p.y)

## Murs : point du sol (Vector2) à 0,6 m de hauteur dans une collision du calque « murs ».
func _is_solid(p: Vector2) -> bool:
	if not is_inside_tree(): return false
	var q := PhysicsPointQueryParameters3D.new(); q.position = Vector3(p.x, 0.6, p.y); q.collision_mask = 1 << (WALL_LAYER - 1)
	return hero.get_world_3d().direct_space_state.intersect_point(q, 1).size() > 0

func _physics_process(dt: float) -> void:
	if auto_step: physics_step(dt)

func physics_step(dt: float) -> void:
	if hero == null: return
	caster.pos = _v2(hero.global_position)
	for e in enemies:
		if not e.target.dead: e.target.pos = _v2(e.global_position)
	world.step(dt)
	if caster.has_buff("regen", world.time) and hero.get("health"): hero.health.heal(hero.health.max_value * 0.02 * dt)
	if hero.get("buff_speed") != null:
		hero.buff_speed = 1.2 if caster.has_buff("haste", world.time) else 1.0
		hero.damage_taken_mult = 0.7 if caster.has_buff("shield", world.time) else 1.0
	for e in enemies:
		if e.target.kb != Vector2.ZERO: e.add_knockback(e.target.kb); e.target.kb = Vector2.ZERO
		e.step(dt)
	while _log_i < world.log.size():
		var ev: Dictionary = world.log[_log_i]; _log_i += 1
		if not ev.has("dmg"): 
			if ev.has("reaction"): vfx.text(to3(world.targets[ev.e].pos, 2.9), ev.reaction.capitalize(), Color(1, 0.6, 0.35))
			continue
		var en: P1Enemy = _by_id.get(int(ev.e))
		if en == null: continue
		en.on_hit(ev.dmg, ev.src)
		if ev.src == "sort": caster.ult = min(100.0, caster.ult + 1.5)
		var col := Color(1, 0.55, 0.2) if ev.el == "feu" else (Color(1, 0.8, 0.5) if ev.src == "brulure" else Color(1, 1, 1))
		vfx.text(en.global_position + Vector3(randf_range(-0.3, 0.3), 2.0, 0), ("%d!" if ev.crit else "%d") % int(ev.dmg), col, 1.3 if ev.crit else 1.0)
		damage_event.emit(ev)
	vfx.sync(dt)

## Contexte de lancement (comme castInnate) : cible verrouillée ou visée assistée, sinon 80 px (2,5 m) devant.
func make_ctx(aim_angle: float, locked: P1Enemy) -> Dictionary:
	var t: CombatTarget = null
	if locked and locked.is_alive(): t = locked.target
	else:
		var best := 1e9
		for e in enemies:
			if not e.is_alive(): continue
			var d := e.target.pos - caster.pos
			var ang := absf(wrapf(atan2(d.y, d.x) - aim_angle, -PI, PI))
			if d.length() < 230.0 / 32.0 and ang < 0.65 and d.length() < best: best = d.length(); t = e.target
	var a := aim_angle
	if t: a = atan2(t.pos.y - caster.pos.y, t.pos.x - caster.pos.x)
	var tx := t.pos if t else caster.pos + Vector2(cos(a), sin(a)) * (80.0 / 32.0)
	return {"t": t, "tx": tx, "a": a}

func cast_fire(index: int, aim_angle: float, locked: P1Enemy = null) -> String:
	var sk := fire_skills[index]
	caster.pos = _v2(hero.global_position)
	var err := SkillCaster.try_cast(world, sk, make_ctx(aim_angle, locked), "feu_%d" % index)
	if err == "":
		if sk.family == "feu": vfx.on_cast(sk.id)
		elif fam_vfx: fam_vfx.on_cast(sk)
	cast_result.emit(sk.id, err)
	return err

## Coup d'arme de base (sera remplacé par les 7 styles en P1-08) : arc frontal.
func weapon_strike(aim_angle: float, reach_m: float, arc_rad: float, mult: float) -> int:
	caster.pos = _v2(hero.global_position)
	var n := 0
	for e in enemies:
		if not e.is_alive(): continue
		var d := e.target.pos - caster.pos
		if d.length() <= reach_m + e.target.radius_m and absf(wrapf(atan2(d.y, d.x) - aim_angle, -PI, PI)) <= arc_rad * 0.5:
			world.strike(e.target, mult, false, "physique"); n += 1
			e.freeze_t = HITSTOP
	if n > 0 and hero.get("hitstop") != null:
		hero.hitstop = HITSTOP; hero.cam.shake(0.12)
	return n
