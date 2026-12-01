# P2-02 : terrain de Brumeval — données de jeu3d, sol marchable, collines, eau, ruisseau et pont, décors
# avec collisions, limites de zone et passages.
# Depuis B-01 (Brumeval v4), le jeu utilise le village pilote ; ces tests vérifient la version legacy_2d conservée.
extends GutTest

var W: BrumevalWorld

func before_each():
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	W.legacy_2d = true   # B-01 : ces tests portent sur l'ancienne version (couche 2D), conservée en mode legacy_2d
	add_child_autofree(W)
	await wait_physics_frames(20)

func after_each():
	for a in ["p1_forward", "p1_back", "p1_left", "p1_right"]: Input.action_release(a)

func _walk(action: String, frames: int) -> void:
	Input.action_press(action); await wait_physics_frames(frames); Input.action_release(action)

func test_donnees_de_jeu3d_chargees():
	assert_eq(W.D.source_commit, "08c7b12")
	assert_eq(W.D.v.size(), 54); assert_eq(W.D.v[0].size(), 69)
	assert_gt(W.D.props.size(), 400, "décors de Brumeval")
	assert_true(W.zone.has_point(Vector2(48, 60)) and W.village.has_point(Vector2(48, 60)))
	assert_eq(W.ground_code(17, 41), 2, "l'étang de jeu3d est de l'eau")
	assert_eq(W.ground_code(48, 59), 0, "la place du village est en terre")

func test_le_heros_marche_sur_le_terrain():
	assert_true(W.hero.is_on_floor(), "posé sur le sol")
	W.hero.global_position = Vector3(52, 0.3, 67); await wait_physics_frames(10)
	var p0 := W.hero.global_position
	W.cam.yaw = 0.0
	await _walk("p1_forward", 60)
	assert_gt(p0.distance_to(W.hero.global_position), 3.0, "il se déplace")
	assert_true(W.hero.is_on_floor())

func test_collines_et_sol_plat_au_village():
	assert_almost_eq(W.height_at(48.5, 59.5), 0.0, 0.001, "place plate")
	assert_gt(W.height_at(70, 26), 2.0, "colline au nord-est")
	assert_lt(W.height_at(17, 41), -0.5, "lit de l'étang")

func test_le_ruisseau_bloque_sauf_au_pont():
	# à l'ouest du pont : on ne traverse pas
	W.hero.global_position = Vector3(40, 0.3, 44.5); W.cam.yaw = 0.0
	await wait_physics_frames(10)
	await _walk("p1_forward", 150)
	assert_gt(W.hero.global_position.z, 42.2, "bloqué par le ruisseau (z = %.2f)" % W.hero.global_position.z)
	# sur l'axe du pont : on passe
	W.hero.global_position = Vector3(47.5, 0.3, 45.0)
	await wait_physics_frames(10)
	await _walk("p1_forward", 150)
	assert_lt(W.hero.global_position.z, 40.0, "le pont permet de traverser (z = %.2f)" % W.hero.global_position.z)

func test_limites_de_zone():
	W.quest.step = P2IntroQuest.DONE   # hors du village : le garde laisse passer après la formation (P2-04)
	W.hero.global_position = Vector3(78, 0.5, 50); W.cam.yaw = -PI / 2
	await wait_physics_frames(10)
	await _walk("p1_forward", 200)
	assert_lt(W.hero.global_position.x, 82.0, "ne sort pas de la zone à l'est")
	assert_gt(W.hero.global_position.x, 80.0)
	assert_eq(W.PASSAGES.size(), 3, "3 points de passage (nord, est, sud)")
	for k in W.pois:
		if k.begins_with("Passage"): assert_true(W.zone.has_point(Vector2(W.pois[k].x, W.pois[k].z)))

func test_les_arbres_bloquent():
	var tree: Dictionary
	for p in W.D.props:
		if String(p.type).begins_with("oak") and p.y / 32.0 > 50 and p.y / 32.0 < 70:
			tree = p; break
	assert_false(tree.is_empty(), "un chêne dans le village")
	var t := Vector3(tree.x / 32.0, 0, tree.y / 32.0)
	W.hero.global_position = t + Vector3(0, 0.3, 2.5); W.cam.yaw = 0.0
	await wait_physics_frames(10)
	await _walk("p1_forward", 120)
	var d := Vector2(W.hero.global_position.x - t.x, W.hero.global_position.z - t.z).length()
	assert_gt(d, 0.5, "arrêté par le tronc ou le contourne (d = %.2f)" % d)
