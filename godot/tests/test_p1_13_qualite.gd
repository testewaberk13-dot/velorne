# P1-13 : niveaux de qualité graphique (performance / standard / qualité) et plafond des effets.
extends GutTest

var W: Phase1World

func before_each():
	W = load("res://scenes/phase1/phase1_core.tscn").instantiate()
	add_child_autofree(W)
	await wait_physics_frames(5)

func test_niveaux_de_qualite():
	var sun: DirectionalLight3D = W.find_children("*", "DirectionalLight3D", true, false)[0]
	var env: WorldEnvironment = W.find_children("*", "WorldEnvironment", true, false)[0]
	P1Quality.apply(W, "performance")
	assert_false(sun.shadow_enabled, "mode performance : pas d'ombres"); assert_false(env.environment.fog_enabled)
	assert_eq(W.get_viewport().scaling_3d_scale, 0.75, "rendu 3D à 75 %")
	assert_eq(W.bridge.vfx.max_lights, 2)
	P1Quality.apply(W, "qualite")
	assert_true(sun.shadow_enabled); assert_eq(sun.directional_shadow_max_distance, 80.0)
	assert_eq(W.get_viewport().msaa_3d, Viewport.MSAA_2X)
	P1Quality.apply(W, "standard")
	assert_eq(W.quality, "standard")

func test_plafond_des_lumieres_d_effets():
	P1Quality.apply(W, "performance")
	W.hero.global_position = Vector3(0, 0.05, 6); W.lock.current = W.dummies[1]
	W.bridge.caster.mp = 999; W.bridge.caster.ult = 100
	for i in [0, 1, 3, 4, 6, 9]: W.bridge.caster.cooldowns.clear(); W.hero.cast(i)
	await wait_physics_frames(30)
	assert_lte(get_tree().get_nodes_in_group("p1_fx_light").size(), 2, "au plus 2 lumières d'effets en mode performance")
