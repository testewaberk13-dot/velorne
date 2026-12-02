## Héros jouable de la Phase 1 : déplacement fluide (accélération, décélération, rotation), sprint, saut,
## esquive avec invulnérabilité, garde, coup d'arme, sorts de Feu, verrouillage et visée.
## Valeurs = paramètres de test (pas des décisions d'équilibrage).
class_name PlayerController3D
extends CharacterBody3D

signal message(text: String)

@export var walk_speed := 4.5
@export var sprint_speed := 7.5
@export var accel := 30.0
@export var decel := 26.0
@export var turn_speed := 12.0
@export var gravity := 22.0
@export var jump_velocity := 7.5
@export var dodge_speed := 11.0
@export var dodge_time := 0.3
@export var dodge_iframes := 0.35
@export var dodge_cooldown := 0.6

var bridge: P1CombatBridge
var im: InputManager
var cam: CameraController3D
var lock: TargetLockController
var selected_spell := 0
var facing := 0.0                  # angle (radians) autour de Y
var dodge_t := 0.0
var dodge_cd := 0.0
var iframes := 0.0
var dodge_dir := Vector3.ZERO
var guarding := false
var attack_cd := 0.0
var input_enabled := true
var terrain_speed := 1.0   # P11-M : vitesse selon le terrain (eau peu profonde, boue)
var buff_speed := 1.0      # P8 : hâte des compétences de renforcement (+20 %)
var swim := false          # P11-O : nage sous l'eau (pas de gravité, haut et bas, vitesse réduite, inertie douce)
var damage_taken_mult := 1.0   # P8 : bouclier des compétences de renforcement (0,7)
var env_push := Vector3.ZERO   # dragons légendaires : courant ou vent subi (toujours plus faible que la marche)
var spawn_point := Vector3(0, 0.1, 8)
var visual: Node3D
## Tactile : visée et garde maintenues par les boutons.
var touch_aim := false
var touch_guard := false
## Parade : fenêtre de 0,2 s après l'appui sur garde (utilisée par le système de dégâts, P1-07).
const PARRY_WINDOW := 0.2
var guard_pressed_at := -10.0
## Ralenti de visée : au plus 1,2 s par visée, puis recharge de 4 s (paramètres de test).
const AIM_SLOWMO_SCALE := 0.6
const AIM_SLOWMO_MAX := 1.2
const AIM_SLOWMO_COOLDOWN := 4.0
var _slowmo_left := 0.0
var _slowmo_cd := 0.0
var _was_aiming := false
var _trajectory: MeshInstance3D
var levitation  # LevitationComponent (P1-06), facultatif
var hurtbox: DamageSystem.Hurtbox
var weapons: WeaponStyleSystem
## Récompenses de test (P1-07) et réaction aux coups.
var xp := 0
var gold := 0
var kills := 0
var hitstop := 0.0
var _react_t := 0.0
var _react_dir := Vector3.ZERO
var last_hit_result := ""
signal hit_result(result: String, dmg: float, color: String)
var health: Gauges.HealthComponent
var mana: Gauges.ManaComponent
var stamina_c: Gauges.StaminaComponent
var status: Gauges.StatusEffectComponent
var state_name := "au sol"
## Accès simples pour le HUD et la sauvegarde.
var hp: float:
	get: return health.value if health else 0.0
	set(v): if health: health.value = v
var max_hp: float:
	get: return health.max_value if health else 100.0
var stamina: float:
	get: return stamina_c.value if stamina_c else 0.0
	set(v): if stamina_c: stamina_c.value = v
var max_stamina: float:
	get: return stamina_c.max_value if stamina_c else 100.0
## Jauge de lévitation : la lévitation consomme l'Endurance (P1-06) ; la jauge affichée est donc l'Endurance
## disponible pour voler, mise à zéro dans les zones interdites.
var lev: float:
	get: return (0.0 if (levitation and levitation.forbidden) else stamina)
var max_lev: float:
	get: return max_stamina

func _ready() -> void:
	collision_layer = 1; collision_mask = 1 | 2 | 4
	var sh := CollisionShape3D.new(); var cap := CapsuleShape3D.new(); cap.radius = 0.35; cap.height = 1.75
	sh.shape = cap; sh.position.y = 0.875; add_child(sh)
	visual = _build_visual(); add_child(visual)
	health = Gauges.HealthComponent.new(); health.name = "Health"; add_child(health)
	stamina_c = Gauges.StaminaComponent.new(); stamina_c.name = "Stamina"; add_child(stamina_c)
	status = Gauges.StatusEffectComponent.new(); status.name = "Status"; status.health = health; add_child(status)
	mana = Gauges.ManaComponent.new(); mana.name = "Mana"; add_child(mana)
	hurtbox = DamageSystem.Hurtbox.new(self); hurtbox.name = "Hurtbox"; add_child(hurtbox)
	health.died.connect(_on_died)
	stamina_c.exhausted.connect(func(): message.emit("Épuisé : plus d'endurance"))
	mana.shortage.connect(func(c): message.emit("Pas assez de mana (%d)" % int(c)))
	_trajectory = P1Mats.box(Vector3(0.05, 0.05, 1.0), P1Mats.glow(Color(1, 0.7, 0.3), 2.0, 0.6))
	_trajectory.visible = false; add_child(_trajectory)

## Héros provisoire « stylisé 3D HD » : silhouette lisible, cape, arme ; à remplacer par le vrai modèle riggé.
func _build_visual() -> Node3D:
	var v := Node3D.new(); v.name = "Visual"
	var cloth := P1Mats.flat(Color(0.18, 0.32, 0.55), 0.7, 0.35)
	var skin := P1Mats.flat(Color(0.93, 0.76, 0.62), 0.6, 0.3)
	var leather := P1Mats.flat(Color(0.35, 0.22, 0.14), 0.8, 0.2)
	var c := CapsuleMesh.new(); c.radius = 0.32; c.height = 1.1
	v.add_child(P1Mats.mesh(c, cloth, Vector3(0, 0.95, 0)))
	v.add_child(P1Mats.sphere(0.24, skin, Vector3(0, 1.68, 0)))
	v.add_child(P1Mats.sphere(0.26, P1Mats.flat(Color(0.95, 0.85, 0.55), 0.5, 0.4), Vector3(0, 1.76, 0.04)))
	v.add_child(P1Mats.box(Vector3(0.62, 0.9, 0.06), P1Mats.flat(Color(0.6, 0.12, 0.12), 0.7, 0.3), Vector3(0, 1.05, 0.3)))
	v.add_child(P1Mats.box(Vector3(0.5, 0.12, 0.5), leather, Vector3(0, 0.62, 0)))
	for s in [-1, 1]:
		v.add_child(P1Mats.cyl(0.1, 0.55, leather, Vector3(0.14 * s, 0.28, 0)))
		v.add_child(P1Mats.cyl(0.08, 0.6, cloth, Vector3(0.4 * s, 1.0, 0)))
	var blade := P1Mats.box(Vector3(0.06, 0.06, 1.0), P1Mats.flat(Color(0.85, 0.88, 0.95), 0.2, 0.6), Vector3(0.45, 0.85, -0.5))
	blade.name = "Weapon"; v.add_child(blade)
	v.add_child(P1Mats.sphere(0.04, P1Mats.glow(Color(0.2, 0.15, 0.1), 0.3), Vector3(-0.08, 1.7, -0.22)))
	v.add_child(P1Mats.sphere(0.04, P1Mats.glow(Color(0.2, 0.15, 0.1), 0.3), Vector3(0.08, 1.7, -0.22)))
	return v

func _input(ev: InputEvent) -> void:
	if not input_enabled: return
	if ev is InputEventMouseMotion and Input.mouse_mode == Input.MOUSE_MODE_CAPTURED:
		cam.mouse_look(ev.relative)
	elif ev is InputEventMouseButton and ev.pressed and Input.mouse_mode != Input.MOUSE_MODE_CAPTURED and DisplayServer.get_name() != "headless":
		Input.mouse_mode = Input.MOUSE_MODE_CAPTURED
	if ev.is_action_pressed("p1_pause"): Input.mouse_mode = Input.MOUSE_MODE_VISIBLE
	if ev.is_action_pressed("p1_lock"): toggle_lock()
	if ev.is_action_pressed("p1_spell_next"): selected_spell = (selected_spell + 1) % 10
	if ev.is_action_pressed("p1_spell_prev"): selected_spell = (selected_spell + 9) % 10
	if ev.is_action_pressed("p1_cast"): cast(selected_spell)
	for i in 10:
		if ev.is_action_pressed("p1_spell_%d" % (i + 1)): selected_spell = i; cast(i)
	if ev.is_action_pressed("p1_attack"): attack()
	if ev.is_action_pressed("p1_heavy") and weapons: weapons.attack(true)
	if ev.is_action_pressed("p1_weapon_next") and weapons: weapons.next_style()
	if ev.is_action_pressed("p1_dodge"): dodge()
	if ev.is_action_pressed("p1_jump") and not (levitation and levitation.active()): jump()
	if ev.is_action_pressed("p1_guard"): guard_pressed_at = Time.get_ticks_msec() / 1000.0
	if ev.is_action_pressed("p1_levitate"): request_levitate()
	if ev.is_action_pressed("p1_ult_fill"): bridge.caster.ult = 100.0; message.emit("Jauge d'ultime remplie (touche de test)")

func jump() -> bool:
	if not is_on_floor(): return false
	if not stamina_c.spend(Gauges.StaminaComponent.COST_JUMP): message.emit("Pas assez d'endurance pour sauter"); return false
	velocity.y = jump_velocity
	return true

func request_levitate() -> void:
	if levitation: levitation.toggle()

## Vrai si un coup reçu maintenant tomberait dans la fenêtre de parade.
func in_parry_window() -> bool:
	var win := weapons.parry_window() if weapons else PARRY_WINDOW
	return guarding and win > 0.0 and Time.get_ticks_msec() / 1000.0 - guard_pressed_at <= win

## Part des dégâts subis en garde contre un coup jaune (dépend du style : bouclier 0,15, épée 0,3…).
func guard_mult() -> float:
	return weapons.guard_mult() if weapons else DamageSystem.GUARD_MULT

## Réaction visible à un coup subi : petit recul, clignotement, secousse de caméra.
func hit_react(from: Vector3) -> void:
	var d := global_position - from; d.y = 0
	_react_dir = d.normalized() if d.length() > 0.01 else -cam.flat_forward()
	_react_t = 0.18
	cam.shake(0.25)

func on_hit_result(out: Dictionary, color: String) -> void:
	last_hit_result = out.result
	var names := {"esquive": "Esquivé !", "parade": "PARADE !", "garde": "Gardé", "garde_brisee": "Garde brisée !", "touche": "-%d" % int(out.dmg)}
	if bridge and bridge.vfx: bridge.vfx.text(global_position + Vector3(0, 2.2, 0), names[out.result], DamageSystem.COLORS.get(color, Color.WHITE) if out.result != "touche" else Color(1, 0.3, 0.3), 1.2)
	hit_result.emit(out.result, out.dmg, color)

func _on_died() -> void:
	message.emit("Le héros est à terre — retour au point de départ dans 3 s")
	input_enabled = false
	get_tree().create_timer(3.0).timeout.connect(respawn)

func respawn() -> void:
	health.value = health.max_value; stamina_c.value = stamina_c.max_value; status.effects.clear()
	global_position = spawn_point; velocity = Vector3.ZERO; input_enabled = true
	message.emit("Le héros se relève")

func reward(enemy: P1Enemy) -> void:
	kills += 1; xp += enemy.data.xp; gold += int((enemy.data.gold_min + enemy.data.gold_max) / 2.0)
	if bridge and bridge.vfx: bridge.vfx.text(enemy.global_position + Vector3(0, 2.4, 0), "+%d XP  +%d or" % [enemy.data.xp, int((enemy.data.gold_min + enemy.data.gold_max) / 2.0)], Color(1, 0.9, 0.4))
	message.emit("%s vaincu : +%d XP" % [enemy.data.display_name, enemy.data.xp])

func toggle_lock() -> void:
	if lock.current: lock.current.locked = false
	var t := lock.toggle(global_position, cam.flat_forward())
	if t: t.locked = true
	cam.lock_target = t
	message.emit("Cible verrouillée : %s" % t.data.display_name if t else "Verrouillage annulé")

## Angle de visée sur le plan du sol (convention du noyau : atan2(z, x)).
func aim_angle() -> float:
	if lock.current and lock.current.is_alive():
		var to := lock.current.global_position - global_position
		return atan2(to.z, to.x)
	var f := cam.flat_forward()
	return atan2(f.z, f.x)

func cast(i: int) -> String:
	var err := bridge.cast_fire(i, aim_angle(), lock.current)
	var sk := bridge.fire_skills[i]
	if err == "":
		facing = -aim_angle() - PI / 2.0
		message.emit("%s lancé" % sk.display_name)
	else:
		message.emit("%s : %s" % [sk.display_name, err])
	return err

func attack() -> int:
	if weapons: return weapons.attack(false)
	if attack_cd > 0.0: return 0
	attack_cd = 0.45
	facing = -aim_angle() - PI / 2.0
	var n := bridge.weapon_strike(aim_angle(), 2.0, deg_to_rad(110.0), 1.0)
	var w := visual.get_node("Weapon") as Node3D
	var tw := create_tween(); tw.tween_property(w, "rotation:y", -1.4, 0.08); tw.tween_property(w, "rotation:y", 0.0, 0.18)
	return n

func dodge() -> bool:
	if dodge_cd > 0.0: return false
	if not stamina_c.spend(Gauges.StaminaComponent.COST_DODGE * (weapons.dodge_cost_mult() if weapons else 1.0)): message.emit("Pas assez d'endurance pour esquiver"); return false
	var dir := _move_input()
	if dir == Vector3.ZERO: dir = -cam.flat_forward()
	dodge_dir = dir.normalized(); dodge_t = dodge_time; iframes = dodge_iframes; dodge_cd = dodge_cooldown
	bridge.caster.dodge_vel = Vector2(dodge_dir.x, dodge_dir.z)
	FireSkills.on_dodge(bridge.world)
	return true

func _move_input() -> Vector3:
	if not input_enabled: return Vector3.ZERO
	var v := im.move_vector() if im else Input.get_vector("p1_left", "p1_right", "p1_forward", "p1_back")
	return cam.flat_right() * v.x - cam.flat_forward() * v.y

func _physics_process(dt: float) -> void:
	lock.validate()
	if lock.current == null: cam.lock_target = null
	cam.aiming = input_enabled and (Input.is_action_pressed("p1_aim") or touch_aim)
	var g := input_enabled and (Input.is_action_pressed("p1_guard") or touch_guard)
	if g and not guarding and touch_guard: guard_pressed_at = Time.get_ticks_msec() / 1000.0
	guarding = g
	_aim_update(dt)
	attack_cd = max(0.0, attack_cd - dt); dodge_cd = max(0.0, dodge_cd - dt); iframes = max(0.0, iframes - dt)
	hitstop = max(0.0, hitstop - dt)
	if weapons: weapons.physics(dt)
	_react_t = max(0.0, _react_t - dt)
	var dir := _move_input()
	var sprint := input_enabled and Input.is_action_pressed("p1_sprint") and not guarding and dir != Vector3.ZERO and is_on_floor()
	if sprint: sprint = stamina_c.drain(Gauges.StaminaComponent.COST_SPRINT, dt)
	var spd := (sprint_speed if sprint else walk_speed) * (0.45 if guarding or cam.aiming else 1.0) * status.speed_mult() * terrain_speed * buff_speed
	if levitation and levitation.active():
		var m := status.speed_mult()
		if status.has("eau"): m /= 0.6   # on survole l'eau sans être ralenti
		spd = levitation.air_speed * m
	state_name = levitation.NAMES[levitation.state] if levitation and levitation.active() else "esquive" if dodge_t > 0.0 else ("en l'air" if not is_on_floor() else ("sprint" if sprint else ("garde" if guarding else "au sol")))
	var hv := Vector3(velocity.x, 0, velocity.z)
	if dodge_t > 0.0:
		dodge_t -= dt; hv = dodge_dir * dodge_speed
	elif dir != Vector3.ZERO:
		hv = hv.move_toward(dir * spd, accel * dt)
	else:
		hv = hv.move_toward(Vector3.ZERO, decel * dt)
	if _react_t > 0.0: hv = _react_dir * 4.0
	if hitstop > 0.0: hv = Vector3.ZERO
	velocity.x = hv.x; velocity.z = hv.z
	if swim:
		var su := input_enabled and Input.is_action_pressed("p1_jump"); var sd := input_enabled and Input.is_action_pressed("p1_descend")
		velocity.x *= 0.6; velocity.z *= 0.6
		velocity.y = move_toward(velocity.y, 2.5 if su else (-2.5 if sd else -0.2), 6.0 * dt)
	elif levitation and levitation.active():
		var up := input_enabled and Input.is_action_pressed("p1_jump")
		var down := input_enabled and Input.is_action_pressed("p1_descend")
		velocity.y = levitation.vertical_velocity(dt, up, down)
	elif not is_on_floor(): velocity.y -= gravity * dt
	velocity.x += env_push.x; velocity.z += env_push.z
	move_and_slide()
	velocity.x -= env_push.x; velocity.z -= env_push.z
	if levitation: levitation.physics_update()
	# orientation : vers la cible verrouillée ou la visée, sinon vers le déplacement
	if lock.current or cam.aiming:
		facing = -aim_angle() - PI / 2.0
	elif hv.length() > 0.3:
		facing = atan2(-hv.x, -hv.z)
	visual.rotation.y = lerp_angle(visual.rotation.y, facing, min(1.0, dt * turn_speed))
	cam.follow(global_position, dt)

## Visée : trajectoire affichée devant le héros, ralenti limité (budget + recharge).
func _aim_update(dt: float) -> void:
	var real_dt: float = dt / max(0.05, Engine.time_scale)
	_slowmo_cd = max(0.0, _slowmo_cd - real_dt)
	if cam.aiming and not _was_aiming and _slowmo_cd <= 0.0: _slowmo_left = AIM_SLOWMO_MAX
	if cam.aiming and _slowmo_left > 0.0:
		_slowmo_left -= real_dt; Engine.time_scale = AIM_SLOWMO_SCALE
		if _slowmo_left <= 0.0: _slowmo_cd = AIM_SLOWMO_COOLDOWN; Engine.time_scale = 1.0
	elif Engine.time_scale != 1.0:
		Engine.time_scale = 1.0
		if _was_aiming and _slowmo_left > 0.0: _slowmo_cd = AIM_SLOWMO_COOLDOWN; _slowmo_left = 0.0
	_was_aiming = cam.aiming
	_trajectory.visible = cam.aiming
	if cam.aiming:
		var a := aim_angle(); var L := 10.0
		_trajectory.scale = Vector3(1, 1, L)
		_trajectory.global_position = global_position + Vector3(cos(a), 0, sin(a)) * L * 0.5 + Vector3(0, 0.9, 0)
		_trajectory.global_rotation = Vector3(0, -a - PI / 2.0, 0)

func _exit_tree() -> void:
	Engine.time_scale = 1.0
