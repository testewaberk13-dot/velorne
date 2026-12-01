# P2-03 : village de Brumeval — place, auberge, forge, maisons, pont, chemins, points d'intérêt ; collisions des
# bâtiments ; portes et zones d'accès.
# Depuis B-01 (Brumeval v4), le jeu utilise le village pilote ; ces tests vérifient la version legacy_2d conservée.
extends GutTest

var W: BrumevalWorld

func before_each():
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	W.legacy_2d = true   # B-01 : ces tests portent sur l'ancienne version (couche 2D), conservée en mode legacy_2d
	add_child_autofree(W)
	await wait_physics_frames(20)

func after_each():
	Input.action_release("p1_forward")

func test_batiments_et_points_d_interet():
	assert_eq(W.buildings.size(), 4, "4 bâtiments de jeu3d")
	var roles := []
	for k in W.buildings: roles.append(W.buildings[k].role)
	assert_true(roles.has("auberge") and roles.has("forge") and roles.count("maison") == 2)
	for k in ["Fontaine (place du village)", "Forge de Borin (enclume)", "Cercle des Arcanes", "Pont du ruisseau", "Sanctuaire des lames", "Autel de l'Exception"]:
		assert_true(W.pois.has(k), "point d'intérêt : %s" % k)
		assert_true(W.zone.has_point(Vector2(W.pois[k].x, W.pois[k].z)))

func test_les_murs_des_batiments_bloquent():
	var b: Dictionary = W.buildings["Forge de Borin"]
	var body: StaticBody3D = b.body
	# on marche vers la façade depuis la rue, à côté de la porte (pas dans l'axe de la zone d'accès)
	W.hero.global_position = b.door + Vector3(1.8, 0.3, 2.5); W.cam.yaw = 0.0
	await wait_physics_frames(10)
	Input.action_press("p1_forward"); await wait_physics_frames(150); Input.action_release("p1_forward")
	var front_z: float = body.global_position.z + 2.5
	assert_gt(W.hero.global_position.z, front_z, "arrêté par le mur (z %.2f, façade %.2f)" % [W.hero.global_position.z, front_z])

func test_porte_de_l_auberge_restaure():
	var b: Dictionary = W.buildings["Auberge du Brouillard (PROPOSITION)"]
	W.hero.health.value = 40; W.bridge.caster.mp = 10
	W.hero.global_position = b.door + Vector3(0, 0.3, 2.0); W.cam.yaw = 0.0
	await wait_physics_frames(10)
	Input.action_press("p1_forward"); await wait_physics_frames(60); Input.action_release("p1_forward")
	assert_eq(W.last_door, "Auberge du Brouillard (PROPOSITION)", "zone d'accès atteinte")
	assert_eq(W.hero.hp, W.hero.max_hp, "repos : PV restaurés"); assert_eq(W.bridge.caster.mp, W.bridge.caster.max_mp)

func test_on_entre_au_village_par_le_pont_et_on_rejoint_la_place():
	W.hero.global_position = Vector3(47.5, 0.3, 37.0); W.cam.yaw = PI   # au nord du ruisseau, face au sud
	await wait_physics_frames(10)
	Input.action_press("p1_forward"); await wait_physics_frames(300); Input.action_release("p1_forward")
	assert_gt(W.hero.global_position.z, 52.0, "entré dans le village par le pont (z = %.2f)" % W.hero.global_position.z)
	assert_true(W.village.has_point(Vector2(W.hero.global_position.x, W.hero.global_position.z)))
