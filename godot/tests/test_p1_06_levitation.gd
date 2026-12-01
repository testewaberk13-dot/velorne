# P1-06 : lévitation limitée — décollage depuis le sol, vol stationnaire, montée, descente, déplacement aérien,
# consommation d'Endurance, descente planée à vide, plafond, zone interdite, franchissement de la tour (6 m).
extends GutTest

var W: Phase1World
var L: LevitationComponent

func before_each():
	W = load("res://scenes/phase1/phase1_core.tscn").instantiate()
	add_child_autofree(W)
	for m in W.mobs: m.chase = false
	L = W.hero.levitation
	await wait_physics_frames(25)
	W.cam.yaw = 0.0

func after_each():
	for a in ["p1_jump", "p1_descend", "p1_forward", "p1_right"]: Input.action_release(a)

func test_decollage_vol_stationnaire_et_consommation():
	assert_true(L.try_takeoff())
	await wait_physics_frames(40)
	assert_eq(L.state, LevitationComponent.State.HOVER)
	assert_gt(W.hero.global_position.y, 1.5, "en l'air (~2 m)")
	var s0 := W.hero.stamina
	await wait_physics_frames(60)
	assert_almost_eq(s0 - W.hero.stamina, 15.0, 1.5, "15 d'endurance par seconde de vol")
	var y := W.hero.global_position.y
	await wait_physics_frames(30)
	assert_almost_eq(W.hero.global_position.y, y, 0.3, "vol stationnaire")

func test_monter_descendre_et_plafond():
	L.try_takeoff(); await wait_physics_frames(30)
	W.hero.stamina_c.max_value = 1000; W.hero.stamina = 1000
	Input.action_press("p1_jump"); await wait_seconds(3.0); Input.action_release("p1_jump")
	assert_lt(W.hero.global_position.y, L.ceiling + 0.4, "plafond à 7 m au-dessus du sol")
	assert_gt(W.hero.global_position.y, 6.0)
	Input.action_press("p1_descend"); await wait_physics_frames(60); Input.action_release("p1_descend")
	assert_lt(W.hero.global_position.y, 5.0, "descend")

func test_pas_de_decollage_en_l_air_ni_sans_endurance():
	W.hero.jump(); await wait_physics_frames(8)
	assert_false(L.try_takeoff(), "il faut partir du sol")
	await wait_physics_frames(60)
	W.hero.stamina = 10.0
	assert_false(L.try_takeoff(), "il faut au moins 25 % d'endurance")

func test_jauge_vide_descente_planee_puis_atterrissage():
	L.try_takeoff(); await wait_physics_frames(40)
	W.hero.stamina = 2.0
	await wait_physics_frames(20)
	assert_eq(L.state, LevitationComponent.State.GLIDE, "descente planée")
	var y0 := W.hero.global_position.y
	await wait_physics_frames(30)
	var vy := (W.hero.global_position.y - y0) / 0.5
	assert_almost_eq(vy, -L.glide_fall, 0.5, "chute amortie (2 m/s), pas une chute libre")
	for i in 240:
		if L.state == LevitationComponent.State.GROUND: break
		await wait_physics_frames(1)
	assert_eq(L.state, LevitationComponent.State.GROUND, "atterrit")
	assert_false(L.try_takeoff(), "pas de nouveau décollage à l'atterrissage : endurance épuisée")
	await wait_seconds(2.6)
	assert_true(L.try_takeoff(), "nouveau décollage seulement après récupération (≥ 25 %)")

func test_franchir_la_tour_puis_redescendre():
	# tour de 6 m en x 20..24, z 18..22 ; départ au sud de la tour, cap au nord (vers -z)
	W.hero.global_position = Vector3(22, 0.05, 26); await wait_physics_frames(20)
	W.hero.stamina_c.max_value = 200; W.hero.stamina = 200
	assert_true(L.try_takeoff()); await wait_physics_frames(30)
	Input.action_press("p1_jump"); await wait_seconds(2.0); Input.action_release("p1_jump")
	assert_gt(W.hero.global_position.y, 6.0, "au-dessus de la tour")
	Input.action_press("p1_forward"); await wait_seconds(2.4); Input.action_release("p1_forward")
	assert_lt(W.hero.global_position.z, 18.0, "la tour est franchie (z = %.1f)" % W.hero.global_position.z)
	L.toggle()  # fin du vol : descente planée
	await wait_seconds(4.5)
	assert_true(W.hero.is_on_floor(), "redescendu au sol"); assert_eq(L.state, LevitationComponent.State.GROUND)

func test_zone_interdite():
	W.hero.global_position = Vector3(-24, 0.05, 14); await wait_physics_frames(20)
	assert_true(L.forbidden, "dans la zone sans vol")
	assert_false(L.try_takeoff(), "décollage refusé")
	W.hero.global_position = Vector3(-24, 0.05, 24); await wait_physics_frames(20)
	assert_false(L.forbidden)
	assert_true(L.try_takeoff()); await wait_physics_frames(40)
	Input.action_press("p1_back")  # vers +z ? non : la zone est au nord (z 9..19) → avancer vers -z
	Input.action_release("p1_back")
	Input.action_press("p1_forward"); await wait_seconds(1.6); Input.action_release("p1_forward")
	await wait_physics_frames(5)
	assert_true(L.forbidden or L.state == LevitationComponent.State.GLIDE or L.state == LevitationComponent.State.GROUND, "entrée en zone interdite : descente forcée")
	assert_ne(L.state, LevitationComponent.State.HOVER)
