## Loup-garou de la zone vitrine (modèle Grab3D CC0, animé « walk » et « run »).
## Rôde → charge en courant → s'arrête et annonce son coup (cercle rouge au sol, 0,8 s) → bondit → récupère.
## On l'esquive (Espace) ou on s'écarte du cercle ; il recule sous les coups et tombe à 0 PV.
class_name VitrineLoupGarou
extends CharacterBody3D

signal mort_loup
signal frappe(degats: float)

enum E { DORT, ROAR, CHASSE, ANNONCE, BOND, REPRISE, MORT }
var etat := E.DORT
var pv := 160.0
var pv_max := 160.0
var cible: Node3D
var modele: Node3D
var anim: AnimationPlayer
var _t := 0.0
var _dir := Vector3.ZERO
var _cercle: MeshInstance3D
var _flash := 0.0
var _mats: Array[StandardMaterial3D] = []
var _a_frappe := false

func construire(scene: PackedScene, hauteur := 2.5) -> void:
	collision_layer = 4; collision_mask = 1
	var cs := CollisionShape3D.new(); var cap := CapsuleShape3D.new(); cap.radius = 0.55; cap.height = hauteur; cs.shape = cap; cs.position.y = hauteur * 0.5; add_child(cs)
	modele = scene.instantiate(); add_child(modele)
	var ab := AABB(); var first := true
	for mi in modele.find_children("*", "MeshInstance3D", true, false):
		var a: AABB = (mi as MeshInstance3D).get_aabb(); a = (mi as MeshInstance3D).transform * a
		ab = a if first else ab.merge(a); first = false
		# matériaux dupliqués pour le clignotement des coups
		var m := (mi as MeshInstance3D).get_active_material(0)
		if m is StandardMaterial3D:
			var d: StandardMaterial3D = m.duplicate(); (mi as MeshInstance3D).material_override = d; _mats.append(d)
	var k := hauteur / maxf(0.1, ab.size.y)
	modele.scale = Vector3.ONE * k; modele.position.y = -ab.position.y * k
	modele.rotation.y = PI   # le modèle regarde vers +Z ; le corps avance vers -Z
	var aps := modele.find_children("*", "AnimationPlayer", true, false)
	if not aps.is_empty():
		anim = aps[0]
		for n in anim.get_animation_list(): anim.get_animation(n).loop_mode = Animation.LOOP_LINEAR
	_cercle = MeshInstance3D.new(); var cm := CylinderMesh.new(); cm.top_radius = 2.6; cm.bottom_radius = 2.6; cm.height = 0.03; _cercle.mesh = cm
	var mm := StandardMaterial3D.new(); mm.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED; mm.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA
	mm.albedo_color = Color(1, 0.1, 0.05, 0.35); mm.emission_enabled = true; mm.emission = Color(1, 0.1, 0.05); _cercle.material_override = mm
	_cercle.visible = false; add_child(_cercle)
	_jouer("walk", 0.6)

func _jouer(n: String, vitesse := 1.0) -> void:
	if anim == null or not anim.has_animation(n): return
	if anim.current_animation != n: anim.play(n, 0.25)
	anim.speed_scale = vitesse

func reveiller() -> void:
	if etat == E.DORT: etat = E.ROAR; _t = 0.0

func blesser(d: float, depuis: Vector3) -> void:
	if etat == E.MORT or etat == E.DORT: return
	pv -= d; _flash = 0.15
	var recul := global_position - depuis; recul.y = 0
	velocity += recul.normalized() * 4.0
	if pv <= 0.0:
		etat = E.MORT; _t = 0.0; _cercle.visible = false; mort_loup.emit()
		if anim: anim.speed_scale = 0.0

func _physics_process(dt: float) -> void:
	_t += dt; _flash = maxf(0.0, _flash - dt)
	for m in _mats: m.emission_enabled = _flash > 0.0; m.emission = Color(1, 0.4, 0.3); m.emission_energy_multiplier = 1.5
	var to := (cible.global_position - global_position) if cible else Vector3.ZERO; to.y = 0
	var dist := to.length()
	var h := Vector3.ZERO
	match etat:
		E.DORT:
			_jouer("walk", 0.35)
		E.ROAR:
			_face(to, dt, 6.0); _jouer("walk", 0.0)
			if _t > 1.4: etat = E.CHASSE; _t = 0.0
		E.CHASSE:
			_face(to, dt, 6.0); _jouer("run", 1.1)
			h = to.normalized() * 6.2
			if dist < 3.2: etat = E.ANNONCE; _t = 0.0; _dir = to.normalized(); _cercle.visible = true
		E.ANNONCE:
			_jouer("walk", 0.0); _face(to, dt, 3.0)
			_cercle.global_position = global_position + _dir * 1.6 + Vector3(0, 0.05, 0)
			var k := clampf(_t / 0.8, 0.0, 1.0); _cercle.scale = Vector3(0.4 + 0.6 * k, 1, 0.4 + 0.6 * k)
			if _t > 0.8: etat = E.BOND; _t = 0.0; _a_frappe = false
		E.BOND:
			_jouer("run", 1.6); h = _dir * 9.0
			if not _a_frappe and cible and (cible.global_position - (global_position + _dir * 1.0)).length() < 2.0:
				_a_frappe = true; frappe.emit(22.0)
			if _t > 0.35: etat = E.REPRISE; _t = 0.0; _cercle.visible = false
		E.REPRISE:
			_jouer("walk", 0.5)
			if _t > 0.9: etat = E.CHASSE; _t = 0.0
		E.MORT:
			modele.rotation.z = lerpf(modele.rotation.z, PI * 0.5, minf(1.0, dt * 4.0))
			if _t > 2.5: modele.position.y -= dt * 0.4
			if _t > 5.0: queue_free()
	velocity.x = lerpf(velocity.x, h.x, minf(1.0, dt * 8.0)); velocity.z = lerpf(velocity.z, h.z, minf(1.0, dt * 8.0))
	velocity.y = velocity.y - 22.0 * dt if not is_on_floor() else -1.0
	move_and_slide()

func _face(to: Vector3, dt: float, k: float) -> void:
	if to.length() > 0.1: rotation.y = lerp_angle(rotation.y, atan2(-to.x, -to.z), minf(1.0, dt * k))
