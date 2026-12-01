# P1-03 : scène de test du noyau — elle se lance, le héros apparaît, la caméra le suit, il ne traverse pas
# les murs, le HUD affiche PV, Mana, Endurance, Lévitation, le sort choisi et le journal de débogage.
extends GutTest

var W: Phase1World

func before_each():
	W = load("res://scenes/phase1/phase1_core.tscn").instantiate()
	add_child_autofree(W)
	await wait_physics_frames(3)
	for m in W.mobs: m.chase = false

func test_elements_de_la_scene():
	assert_not_null(W.find_children("*", "DirectionalLight3D", true, false)[0], "soleil")
	var env: WorldEnvironment = W.find_children("*", "WorldEnvironment", true, false)[0]
	assert_true(env.environment.fog_enabled, "brouillard léger")
	assert_true((W.find_children("*", "DirectionalLight3D", true, false)[0] as DirectionalLight3D).shadow_enabled, "ombres")
	assert_gt(W.find_children("*", "StaticBody3D", true, false).size(), 10, "sol, murs, rochers, pente, plateformes")
	assert_eq(W.dummies.size(), 3); assert_eq(W.mobs.size(), 3)

func test_le_heros_tient_sur_le_sol_et_la_camera_le_suit():
	await wait_physics_frames(30)
	assert_true(W.hero.is_on_floor(), "au sol")
	assert_almost_eq(W.hero.global_position.y, 0.0, 0.05)
	var d := W.cam.global_position.distance_to(W.hero.global_position + Vector3(0, 1.55, 0))
	assert_lt(d, 0.5, "le pivot de la caméra suit le héros")

func test_le_heros_ne_traverse_pas_les_murs():
	# mur de test x 9,6..10,4 ; le héros marche vers +x pendant 2 s
	W.hero.global_position = Vector3(7, 0.05, -2)
	await wait_physics_frames(5)
	Input.action_press("p1_right"); W.cam.yaw = 0.0
	await wait_physics_frames(120)
	Input.action_release("p1_right")
	assert_lt(W.hero.global_position.x, 9.6 - 0.3, "arrêté par le mur (x = %.2f)" % W.hero.global_position.x)
	assert_gt(W.hero.global_position.x, 8.0, "il a bien avancé jusqu'au mur")

func test_hud_minimal():
	await wait_frames(3)
	for k in ["hp", "mp", "sta", "lev", "ult"]: assert_true(W.hud._bars.has(k), "barre %s" % k)
	assert_eq(W.hud._bars.sta.value, W.hero.stamina)
	assert_true(W.hud._sel.text.contains("Sort choisi : Brasier initial"), "sort choisi affiché")
	assert_true(W.hud._debug.text.contains("IPS"), "journal de débogage")
	assert_eq(W.hud._spells.size(), 10)
