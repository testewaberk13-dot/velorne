## Héros de la zone vitrine : voyageur encapuchonné (aucun modèle humain réaliste n'est disponible en licence libre —
## silhouette construite en formes, cape et capuche animées), caméra à l'épaule, épée, esquive, course.
## Clavier : ZQSD/WASD (touches physiques), souris pour la caméra, clic gauche = attaque, Espace = esquive,
## Maj = course, E = parler. Manette : stick gauche/droit, X/Carré = attaque, B/Rond = esquive, A/Croix = parler.
class_name VitrineHeros
extends CharacterBody3D

signal attaque(centre: Vector3, rayon: float, degats: float)
signal touche(degats: float)

const VITESSE := 4.2
const COURSE := 7.2
const ESQUIVE := 11.0
var pv := 100.0
var pv_max := 100.0
var endurance := 100.0
var mort := false
var cam_yaw := 0.0
var cam_pitch := -0.22
var cam: Camera3D
var bras: SpringArm3D
var corps: Node3D
var cape: Node3D
var epee: Node3D
var humain: HumainReglable
var _t := 0.0
var _atk_t := -1.0
var _atk_anim := "attaque"
var _esq_t := -1.0
var _esq_dir := Vector3.ZERO
var invuln := 0.0
var bloque := false     # dialogue ouvert
var mobile_cam := true

func construire(mats: Dictionary) -> void:
	collision_layer = 2; collision_mask = 1
	var cs := CollisionShape3D.new(); var cap := CapsuleShape3D.new(); cap.radius = 0.35; cap.height = 1.8; cs.shape = cap; cs.position.y = 0.9; add_child(cs)
	corps = Node3D.new(); corps.name = "Corps"; add_child(corps)
	# vrai personnage humain (MakeHuman CC0, mouvements de motion capture CMU)
	humain = HumainReglable.new(); humain.name = "Humain"; humain.rotation.y = PI; corps.add_child(humain)
	if not HumainReglable.choisi.is_empty(): humain.importer.call_deferred(HumainReglable.choisi)
	if humain.is_node_ready(): _attacher_epee(mats)
	else: humain.ready.connect(_attacher_epee.bind(mats))
	cape = Node3D.new(); cape.name = "Cape"; corps.add_child(cape)   # gardé pour compatibilité (plus de cape en formes)
	# caméra
	bras = SpringArm3D.new(); bras.spring_length = 4.2; bras.position = Vector3(0, 1.65, 0); bras.collision_mask = 1; bras.margin = 0.2; add_child(bras)
	cam = Camera3D.new(); cam.fov = 62; cam.far = 600; cam.position = Vector3(0.55, 0.15, 0); bras.add_child(cam)
	bras.add_excluded_object(get_rid())

## Épée tenue dans la main droite (accrochée à l'os RightHand).
func _attacher_epee(mats: Dictionary) -> void:
	var sk := humain.squelette; if sk == null: return
	var ba := BoneAttachment3D.new(); ba.bone_name = "RightHand"; sk.add_child(ba)
	epee = Node3D.new(); epee.name = "Epee"; ba.add_child(epee)
	var lame := MeshInstance3D.new(); var lb := BoxMesh.new(); lb.size = Vector3(0.045, 0.9, 0.012); lame.mesh = lb; lame.material_override = mats.metal; lame.position = Vector3(0, -0.52, 0); epee.add_child(lame)
	var garde := MeshInstance3D.new(); var gb := BoxMesh.new(); gb.size = Vector3(0.2, 0.03, 0.05); garde.mesh = gb; garde.material_override = mats.cuir; garde.position.y = -0.06; epee.add_child(garde)
	var poignee := MeshInstance3D.new(); var pc := CylinderMesh.new(); pc.top_radius = 0.016; pc.bottom_radius = 0.016; pc.height = 0.14; poignee.mesh = pc; poignee.material_override = mats.cuir; epee.add_child(poignee)
	var rune := MeshInstance3D.new(); var rb := BoxMesh.new(); rb.size = Vector3(0.01, 0.55, 0.014); rune.mesh = rb
	var rm := StandardMaterial3D.new(); rm.emission_enabled = true; rm.emission = Color(0.4, 0.65, 1.0); rm.emission_energy_multiplier = 2.5; rm.albedo_color = Color(0.4, 0.6, 1.0); rune.material_override = rm; rune.position = Vector3(0, -0.5, -0.007); epee.add_child(rune)
	epee.position = Vector3(0, 0.08, 0.02); epee.rotation = Vector3(0, 0, PI)

func _cyl(top: float, bottom: float, h: float, m: Material) -> MeshInstance3D:
	var mi := MeshInstance3D.new(); var c := CylinderMesh.new(); c.top_radius = top; c.bottom_radius = bottom; c.height = h; c.radial_segments = 16; mi.mesh = c; mi.material_override = m; return mi

func _flat(c: Color) -> StandardMaterial3D:
	var m := StandardMaterial3D.new(); m.albedo_color = c; m.roughness = 0.85; return m

func _unhandled_input(e: InputEvent) -> void:
	if e is InputEventMouseMotion and Input.mouse_mode == Input.MOUSE_MODE_CAPTURED and mobile_cam:
		cam_yaw -= e.relative.x * 0.0035; cam_pitch = clampf(cam_pitch - e.relative.y * 0.0028, -1.1, 0.35)
	if e is InputEventMouseButton and e.pressed:
		if Input.mouse_mode != Input.MOUSE_MODE_CAPTURED: Input.mouse_mode = Input.MOUSE_MODE_CAPTURED
		elif e.button_index == MOUSE_BUTTON_LEFT and not bloque: frapper()
		elif e.button_index == MOUSE_BUTTON_WHEEL_UP: bras.spring_length = maxf(2.2, bras.spring_length - 0.3)
		elif e.button_index == MOUSE_BUTTON_WHEEL_DOWN: bras.spring_length = minf(7.0, bras.spring_length + 0.3)
	if e is InputEventKey and e.pressed and not e.echo:
		if e.physical_keycode == KEY_SPACE and not bloque: esquiver()
		if e.physical_keycode == KEY_ESCAPE: Input.mouse_mode = Input.MOUSE_MODE_VISIBLE
	if e is InputEventJoypadButton and e.pressed and not bloque:
		if e.button_index == JOY_BUTTON_X: frapper()
		if e.button_index == JOY_BUTTON_B: esquiver()

func entree_deplacement() -> Vector2:
	var v := Vector2.ZERO
	if Input.is_physical_key_pressed(KEY_W): v.y -= 1
	if Input.is_physical_key_pressed(KEY_S): v.y += 1
	if Input.is_physical_key_pressed(KEY_A): v.x -= 1
	if Input.is_physical_key_pressed(KEY_D): v.x += 1
	var j := Vector2(Input.get_joy_axis(0, JOY_AXIS_LEFT_X), Input.get_joy_axis(0, JOY_AXIS_LEFT_Y))
	if j.length() > 0.2: v += j
	return v.limit_length(1.0)

var entree_test := Vector2.ZERO   # pour les tests automatiques
func frapper() -> void:
	if _atk_t >= 0.0 or mort or endurance < 12.0: return
	_atk_t = 0.0; endurance -= 12.0

func esquiver() -> void:
	if _esq_t >= 0.0 or mort or endurance < 20.0: return
	var v := entree_deplacement() + entree_test
	var fwd := -global_transform.basis.z
	_esq_dir = (Vector3(v.x, 0, v.y).rotated(Vector3.UP, cam_yaw)).normalized() if v.length() > 0.1 else -fwd
	_esq_t = 0.0; invuln = 0.45; endurance -= 20.0

func blesser(d: float) -> void:
	if mort or invuln > 0.0: return
	pv = maxf(0.0, pv - d); touche.emit(d); invuln = 0.5
	if pv <= 0.0: mort = true

func _physics_process(dt: float) -> void:
	_t += dt; invuln = maxf(0.0, invuln - dt)
	var j := Vector2(Input.get_joy_axis(0, JOY_AXIS_RIGHT_X), Input.get_joy_axis(0, JOY_AXIS_RIGHT_Y))
	if j.length() > 0.2 and mobile_cam: cam_yaw -= j.x * dt * 2.6; cam_pitch = clampf(cam_pitch - j.y * dt * 1.8, -1.1, 0.35)
	bras.rotation = Vector3(cam_pitch, cam_yaw, 0)
	var v := (entree_deplacement() + entree_test).limit_length(1.0)
	if bloque or mort: v = Vector2.ZERO
	var course := Input.is_physical_key_pressed(KEY_SHIFT) or Input.is_joy_button_pressed(0, JOY_BUTTON_LEFT_STICK)
	if course and v.length() > 0.1 and endurance > 1.0: endurance -= 18.0 * dt
	else: course = false; endurance = minf(100.0, endurance + 22.0 * dt)
	var dir := Vector3(v.x, 0, v.y).rotated(Vector3.UP, cam_yaw)
	var vit := (COURSE if course else VITESSE) * (0.35 if _atk_t >= 0.0 else 1.0)
	var h := dir * vit
	if _esq_t >= 0.0:
		_esq_t += dt; h = _esq_dir * ESQUIVE * (1.0 - _esq_t / 0.4)
		if _esq_t > 0.4: _esq_t = -1.0
	velocity.x = lerpf(velocity.x, h.x, minf(1.0, dt * 12.0)); velocity.z = lerpf(velocity.z, h.z, minf(1.0, dt * 12.0))
	velocity.y = velocity.y - 22.0 * dt if not is_on_floor() else -1.0
	move_and_slide()
	# orientation et animation procédurale
	var hv := Vector2(velocity.x, velocity.z)
	if hv.length() > 0.4 and _atk_t < 0.0: corps.rotation.y = lerp_angle(corps.rotation.y, atan2(-hv.x, -hv.y), minf(1.0, dt * 10.0))
	elif _atk_t >= 0.0: corps.rotation.y = lerp_angle(corps.rotation.y, cam_yaw, minf(1.0, dt * 14.0))
	var pas := hv.length() / VITESSE
	if _atk_t >= 0.0:
		_atk_t += dt
		if _atk_t < 0.05: humain.jouer(_atk_anim, 1.6, 0.08)
		var k := _atk_t / 0.55
		if k >= 0.45 and k - dt / 0.55 < 0.45:
			var fwd := Vector3(0, 0, -1).rotated(Vector3.UP, corps.rotation.y)
			attaque.emit(global_position + fwd * 1.3 + Vector3(0, 1.0, 0), 1.6, 26.0)
		if _atk_t > 0.55: _atk_t = -1.0; _atk_anim = "attaque2" if _atk_anim == "attaque" else "attaque"
	elif _esq_t >= 0.0: humain.jouer("course", 1.8, 0.1)
	elif pas > 1.2: humain.jouer("course", clampf(hv.length() / 6.5, 0.7, 1.3))
	elif pas > 0.15: humain.jouer("marche", clampf(hv.length() / 1.4, 0.6, 1.8))
	else: humain.jouer("repos", 1.0, 0.3)
	if corps.visible != (invuln <= 0.0 or fmod(_t, 0.12) < 0.08): corps.visible = invuln <= 0.0 or fmod(_t, 0.12) < 0.08
