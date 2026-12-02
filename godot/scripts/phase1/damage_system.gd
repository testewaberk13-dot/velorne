## Système de dégâts de la Phase 1 (P1-07) : coups reçus par le héros (garde, parade, esquive, brise-garde,
## télégraphes de couleur), boîtes de touche (Hitbox/Hurtbox), projectiles et zones au sol des ennemis.
## Les dégâts infligés par le héros passent par le noyau de combat (CombatWorld) : physiques, magiques,
## critiques, faiblesses et résistances, recul.
class_name DamageSystem
extends RefCounted

## Télégraphes (consigne Phase 1) : rouge = non gardable, jaune = parable, bleu = esquivable.
const RED := "rouge"
const YELLOW := "jaune"
const BLUE := "bleu"
const COLORS := {"rouge": Color(1, 0.15, 0.1), "jaune": Color(1, 0.85, 0.15), "bleu": Color(0.25, 0.55, 1.0)}
const GUARD_MULT := 0.3          # dégâts subis en garde (jaune)
const GUARD_MULT_BLUE := 0.6     # le bleu se garde mal : il faut l'esquiver
const GUARD_STAMINA := 0.8       # endurance perdue par point de dégât bloqué
const GUARD_BREAK_STUN := 0.8
const PARRY_STAGGER := 1.2       # l'attaquant est déséquilibré après une parade

## Résout un coup reçu par le héros. attack = { dmg, color, el, attacker (P1Enemy ou null) }.
## Renvoie { result: "esquive" | "parade" | "garde" | "garde_brisee" | "touche", dmg: dégâts subis }.
static func hit_hero(hero: PlayerController3D, attack: Dictionary) -> Dictionary:
	var dmg: float = attack.get("dmg", 10.0)
	var color: String = attack.get("color", YELLOW)
	var attacker = attack.get("attacker")
	var out := {"result": "touche", "dmg": 0.0}
	if hero.health.is_dead(): return out
	if hero.iframes > 0.0:
		out.result = "esquive"
	elif hero.guarding and color != RED:
		if color == YELLOW and hero.in_parry_window():
			out.result = "parade"
			if attacker and attacker.has_method("stagger"): attacker.stagger(PARRY_STAGGER)
		else:
			var gm := hero.guard_mult()
			var taken: float = dmg * (gm if color == YELLOW else max(gm, GUARD_MULT_BLUE))
			if hero.stamina_c.spend(dmg * GUARD_STAMINA):
				out.result = "garde"; out.dmg = taken
			else:
				out.result = "garde_brisee"; out.dmg = dmg * 0.8
				hero.stamina_c.value = 0.0; hero.stamina_c.exhausted_state = true
				hero.status.apply("stun", GUARD_BREAK_STUN)
	else:
		out.dmg = dmg
		if attack.has("status"): hero.status.apply(attack.status, attack.get("status_s", 2.0))
	if out.dmg > 0.0:
		out.dmg *= hero.damage_taken_mult   # P8 : bouclier des compétences de renforcement (−30 %)
		hero.health.damage(out.dmg)
		hero.hit_react(attack.get("from", hero.global_position))
	hero.on_hit_result(out, color)
	return out

## Boîte de touche d'une attaque ennemie (Area3D) : active pendant sa fenêtre, touche une seule fois.
class Hitbox extends Area3D:
	var attack: Dictionary
	var _done := false
	func _init(size: Vector3, atk: Dictionary) -> void:
		attack = atk; collision_layer = 0; collision_mask = 8; monitoring = true
		var cs := CollisionShape3D.new(); var b := BoxShape3D.new(); b.size = size; cs.shape = b; add_child(cs)
	func check() -> bool:
		if _done: return false
		for a in get_overlapping_areas():
			if a is Hurtbox:
				_done = true; DamageSystem.hit_hero(a.owner_hero, attack); return true
		return false

## Zone de réception des coups du héros (calque 8).
class Hurtbox extends Area3D:
	var owner_hero: PlayerController3D
	func _init(h: PlayerController3D) -> void:
		owner_hero = h; collision_layer = 8; collision_mask = 0; monitorable = true
		var cs := CollisionShape3D.new(); var c := CapsuleShape3D.new(); c.radius = 0.4; c.height = 1.8; cs.shape = c; cs.position.y = 0.9; add_child(cs)

## Projectile ennemi : vole en ligne droite, touche le héros (distance à sa capsule), s'arrête aux murs.
class Projectile extends Node3D:
	var vel := Vector3.ZERO
	var attack: Dictionary
	var life := 3.0
	var hero: PlayerController3D
	var radius := 0.35
	func _init(h: PlayerController3D, from: Vector3, v: Vector3, atk: Dictionary) -> void:
		hero = h; position = from; vel = v; attack = atk
		var col: Color = DamageSystem.COLORS.get(atk.get("color", DamageSystem.YELLOW), Color.WHITE)
		add_child(P1Mats.sphere(0.15, P1Mats.glow(col, 3.0)))
	func _physics_process(dt: float) -> void:
		life -= dt; position += vel * dt
		if life <= 0.0: queue_free(); return
		var q := PhysicsPointQueryParameters3D.new(); q.position = global_position; q.collision_mask = 2
		if get_world_3d().direct_space_state.intersect_point(q, 1).size() > 0: queue_free(); return
		var hp := hero.global_position + Vector3(0, 0.9, 0)
		var d := global_position - hp; d.y = max(0.0, absf(d.y) - 0.6)
		if d.length() < radius + 0.35:
			attack["from"] = global_position - vel.normalized()
			DamageSystem.hit_hero(hero, attack); queue_free()

## Zone au sol télégraphiée : disque coloré qui grandit pendant l'annonce puis frappe une fois.
class AreaEffect extends Node3D:
	var radius := 2.0
	var delay := 1.0
	var attack: Dictionary
	var hero: PlayerController3D
	var _t := 0.0
	var _disc: MeshInstance3D
	var _fill: MeshInstance3D
	func _init(h: PlayerController3D, at: Vector3, r: float, d: float, atk: Dictionary) -> void:
		hero = h; position = at; radius = r; delay = d; attack = atk
		var col: Color = DamageSystem.COLORS.get(atk.get("color", DamageSystem.RED), Color.RED)
		_disc = P1Mats.cyl(r, 0.02, P1Mats.glow(col, 1.0, 0.25), Vector3(0, 0.03, 0)); add_child(_disc)
		_fill = P1Mats.cyl(r, 0.03, P1Mats.glow(col, 2.0, 0.5), Vector3(0, 0.04, 0)); _fill.scale = Vector3(0.01, 1, 0.01); add_child(_fill)
	func _physics_process(dt: float) -> void:
		_t += dt
		var k: float = clamp(_t / delay, 0.0, 1.0)
		_fill.scale = Vector3(k, 1, k)
		if _t >= delay:
			var d := hero.global_position - global_position; d.y = 0
			if d.length() <= radius + 0.35 and hero.global_position.y - global_position.y < 1.5:
				attack["from"] = global_position; DamageSystem.hit_hero(hero, attack)
			queue_free()
