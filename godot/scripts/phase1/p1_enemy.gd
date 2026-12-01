## Ennemi de test 3D : corps provisoire stylisé, barre de vie, teintes d'état, recul, poursuite simple.
## Les dégâts et états viennent du CombatWorld (CombatTarget lié), via P1CombatBridge.
class_name P1Enemy
extends CharacterBody3D

signal died(enemy: P1Enemy)

var data: EnemyData
var target: CombatTarget
var chase := false
## Mannequin d'entraînement : fixé au sol, ignore le recul.
var immovable := false
var hero: Node3D
var ai  # EnemyAI (P1-09), facultatif
var kb_vel := Vector3.ZERO
var spawn_point := Vector3.ZERO
var respawn_s := 6.0
var _dead_t := -1.0
var _flash := 0.0
var _body: MeshInstance3D
var _hp_label  # Label3D (ou Node3D vide en mode sans rendu)
var _state_label
var _base_col := Color(0.55, 0.42, 0.32)
var _contact_cd := 0.0
var _shown := 0.0
## Vrai quand le héros verrouille cet ennemi (barre de vie toujours visible).
var locked := false
## Équilibre (P1-07) : les dégâts cumulés sur 2 s au-delà d'un seuil déséquilibrent (interrompt l'attaque).
var poise_ratio := 0.2
var stagger_t := 0.0
var freeze_t := 0.0
var _poise_acc := 0.0
var _poise_t := 0.0
signal staggered(enemy: P1Enemy)

func setup(enemy: EnemyData, at: Vector3, col: Color, chases: bool) -> void:
	data = enemy; spawn_point = at; position = at; _base_col = col; chase = chases
	collision_layer = 4; collision_mask = 1 | 2 | 4
	var r: float = max(0.3, data.radius / 32.0)
	var sh := CollisionShape3D.new(); var cap := CapsuleShape3D.new(); cap.radius = r; cap.height = 1.5
	sh.shape = cap; sh.position.y = 0.75; add_child(sh)
	_body = P1Mats.mesh(_capsule(r, 1.5), P1Mats.flat(col).duplicate(), Vector3(0, 0.75, 0)); add_child(_body)
	add_child(P1Mats.sphere(r * 0.75, P1Mats.flat(col.lightened(0.15)), Vector3(0, 1.65, 0)))
	add_child(P1Mats.sphere(0.07, P1Mats.glow(Color(1, 0.9, 0.5), 3.0), Vector3(-0.12, 1.7, -r * 0.65)))
	add_child(P1Mats.sphere(0.07, P1Mats.glow(Color(1, 0.9, 0.5), 3.0), Vector3(0.12, 1.7, -r * 0.65)))
	_hp_label = _label(Vector3(0, 2.3, 0), 40); add_child(_hp_label)
	_state_label = _label(Vector3(0, 2.6, 0), 32); add_child(_state_label)

func _capsule(r: float, h: float) -> CapsuleMesh:
	var c := CapsuleMesh.new(); c.radius = r; c.height = h; return c

func _label(at: Vector3, size: int) -> Node3D:
	if P1Mats.headless(): return Node3D.new()
	var l := Label3D.new(); l.position = at; l.billboard = BaseMaterial3D.BILLBOARD_ENABLED; l.font_size = size
	l.outline_size = 8; l.no_depth_test = true; l.fixed_size = true; l.pixel_size = 0.0011
	return l

func is_alive() -> bool:
	return target != null and not target.dead

func stagger(seconds: float) -> void:
	if target == null or target.dead: return
	var s := seconds * (0.4 if target.is_boss else 1.0)
	stagger_t = max(stagger_t, s); staggered.emit(self)
	if has_method("interrupt"): call("interrupt")

func on_hit(dmg: float, src: String) -> void:
	_shown = 3.0
	if ai: ai.on_damaged()
	if src == "sort" or src == "arme":
		_poise_acc += dmg; _poise_t = 2.0
		if _poise_acc >= target.max_hp * poise_ratio and stagger_t <= 0.0 and not target.is_boss:
			_poise_acc = 0.0; stagger(0.6)
	_flash = 0.12 if src == "sort" else 0.06

func step(dt: float) -> void:
	if target == null: return
	if target.dead:
		if _dead_t < 0.0:
			_dead_t = 0.0; died.emit(self); collision_layer = 0
			if ai: ai.on_death()
		_dead_t += dt
		scale = Vector3.ONE * max(0.05, 1.0 - _dead_t * 2.0)
		if _dead_t > respawn_s: _respawn()
		return
	_flash = max(0.0, _flash - dt)
	stagger_t = max(0.0, stagger_t - dt); freeze_t = max(0.0, freeze_t - dt)
	_poise_t -= dt
	if _poise_t <= 0.0: _poise_acc = 0.0
	# couleurs d'état : brûlure orange, ralentissement bleu, immobilisation rouge sombre, étourdissement jaune
	var c := _base_col
	if target.burn > 0.0: c = c.lerp(Color(1.0, 0.45, 0.1), 0.55)
	if target.slow_t > 0.0: c = c.lerp(Color(0.45, 0.7, 1.0), 0.5)
	if target.root_t > 0.0: c = c.lerp(Color(0.7, 0.15, 0.1), 0.6)
	if target.stun > 0.0: c = c.lerp(Color(1.0, 0.95, 0.3), 0.6)
	if _flash > 0.0: c = Color(1, 1, 1)
	(_body.material_override as StandardMaterial3D).albedo_color = c
	_shown = max(0.0, _shown - dt)
	_hp_label.visible = _shown > 0.0 or locked; _state_label.visible = _hp_label.visible
	if _hp_label is Label3D:
		_hp_label.text = "%s  %d / %d" % [data.display_name, int(max(0.0, target.hp)), int(target.max_hp)]
	var st := PackedStringArray()
	if target.burn > 0.0: st.append("Brûlure")
	if target.slow_t > 0.0: st.append("Ralenti")
	if target.root_t > 0.0: st.append("Immobilisé")
	if target.stun > 0.0: st.append("Étourdi")
	if stagger_t > 0.0: st.append("Déséquilibré")
	if ai: st.append(ai.NAMES[ai.state])
	if _state_label is Label3D: _state_label.text = " · ".join(st)
	# déplacement : recul + IA (P1-09) ou poursuite simple (vitesse du jeu web : px/s ÷ 32)
	var move := Vector3.ZERO
	if ai and freeze_t <= 0.0:
		move = ai.step(dt) + (_separation() if not target.is_boss else Vector3.ZERO)
	elif chase and hero and target.root_t <= 0.0 and target.stun <= 0.0 and stagger_t <= 0.0 and freeze_t <= 0.0:
		var to := hero.global_position - global_position; to.y = 0
		if to.length() > 1.4:
			var spd: float = data.speed / 32.0 * (0.4 if target.slow_t > 0.0 else 1.0)
			move = to.normalized() * spd
			look_at(global_position + to, Vector3.UP)
	velocity = (move + kb_vel) if freeze_t <= 0.0 else Vector3.ZERO
	velocity.y = -4.0 if not is_on_floor() else 0.0
	move_and_slide()
	kb_vel = kb_vel.lerp(Vector3.ZERO, min(1.0, dt * 8.0))

## Séparation douce entre ennemis pour éviter qu'ils se superposent.
func _separation() -> Vector3:
	var push := Vector3.ZERO
	for o in get_parent().get_children():
		if o == self or not (o is P1Enemy) or not o.is_alive(): continue
		var d: Vector3 = global_position - o.global_position; d.y = 0
		var l := d.length()
		if l > 0.01 and l < 1.2: push += d / l * (1.2 - l) * 3.0
	return push

func add_knockback(kb2d: Vector2) -> void:
	if not immovable: kb_vel += Vector3(kb2d.x, 0, kb2d.y)

func _respawn() -> void:
	_dead_t = -1.0; scale = Vector3.ONE; position = spawn_point; collision_layer = 4
	target.dead = false; target.hp = target.max_hp; target.burn = 0; target.slow_t = 0; target.root_t = 0; target.stun = 0
