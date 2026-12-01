# P1-04 : contrôleur du héros — déplacement fluide, sprint, saut, esquive (invulnérabilité + recharge), garde
# et parade, verrouillage, visée (zoom, trajectoire, ralenti limité), joystick tactile.
extends GutTest

var W: Phase1World

func before_each():
	W = load("res://scenes/phase1/phase1_core.tscn").instantiate()
	add_child_autofree(W)
	await wait_physics_frames(5)
	for m in W.mobs: m.chase = false
	W.cam.yaw = 0.0

func after_each():
	for a in ["p1_forward", "p1_sprint", "p1_aim", "p1_guard", "p1_right"]: Input.action_release(a)
	Engine.time_scale = 1.0

func test_acceleration_puis_deceleration():
	Input.action_press("p1_forward")
	await wait_physics_frames(2)
	var v1 := Vector2(W.hero.velocity.x, W.hero.velocity.z).length()
	await wait_physics_frames(30)
	var v2 := Vector2(W.hero.velocity.x, W.hero.velocity.z).length()
	assert_gt(v2, v1, "accélère")
	assert_almost_eq(v2, W.hero.walk_speed, 0.2, "atteint la vitesse de marche")
	Input.action_release("p1_forward")
	await wait_physics_frames(3)
	var v3 := Vector2(W.hero.velocity.x, W.hero.velocity.z).length()
	assert_gt(v3, 0.0, "ne s'arrête pas net"); assert_lt(v3, v2)
	await wait_physics_frames(30)
	assert_almost_eq(Vector2(W.hero.velocity.x, W.hero.velocity.z).length(), 0.0, 0.01, "s'arrête")

func test_sprint_plus_rapide():
	Input.action_press("p1_forward"); Input.action_press("p1_sprint")
	await wait_physics_frames(40)
	assert_almost_eq(Vector2(W.hero.velocity.x, W.hero.velocity.z).length(), W.hero.sprint_speed, 0.3)

func test_saut():
	await wait_physics_frames(10)
	assert_true(W.hero.jump(), "saute depuis le sol")
	await wait_physics_frames(12)
	assert_gt(W.hero.global_position.y, 0.8, "en l'air")
	assert_false(W.hero.jump(), "pas de double saut")
	await wait_physics_frames(60)
	assert_true(W.hero.is_on_floor(), "retombe")

func test_esquive_invulnerabilite_et_recharge():
	assert_true(W.hero.dodge())
	assert_gt(W.hero.iframes, 0.3, "invulnérable")
	assert_false(W.hero.dodge(), "recharge")
	var p0 := W.hero.global_position
	await wait_physics_frames(20)
	assert_gt(p0.distance_to(W.hero.global_position), 2.0, "déplacement rapide")
	await wait_physics_frames(30)
	assert_eq(W.hero.iframes, 0.0); assert_true(W.hero.dodge(), "recharge terminée")

func test_garde_ralentit_et_ouvre_la_parade():
	Input.action_press("p1_guard")
	var ev := InputEventAction.new(); ev.action = "p1_guard"; ev.pressed = true; Input.parse_input_event(ev)
	await wait_frames(2)
	Input.action_press("p1_forward")
	await wait_physics_frames(40)
	assert_true(W.hero.guarding)
	assert_almost_eq(Vector2(W.hero.velocity.x, W.hero.velocity.z).length(), W.hero.walk_speed * 0.45, 0.2, "avance au pas en garde")
	W.hero.guard_pressed_at = Time.get_ticks_msec() / 1000.0
	assert_true(W.hero.in_parry_window(), "parade juste après l'appui")
	W.hero.guard_pressed_at -= 1.0
	assert_false(W.hero.in_parry_window(), "garde simple ensuite")

func test_visee_zoom_trajectoire_et_ralenti_limite():
	Input.action_press("p1_aim")
	await wait_physics_frames(30)
	assert_true(W.cam.aiming)
	assert_lt(W.cam.cam.fov, 60.0, "zoom progressif")
	assert_true(W.hero._trajectory.visible, "trajectoire affichée")
	assert_eq(Engine.time_scale, W.hero.AIM_SLOWMO_SCALE, "ralenti pendant la visée")
	await wait_seconds(1.6)
	assert_eq(Engine.time_scale, 1.0, "ralenti limité à 1,2 s")
	Input.action_release("p1_aim")
	await wait_physics_frames(5)
	assert_false(W.hero._trajectory.visible)

func test_rotation_vers_la_cible_verrouillee():
	W.hero.global_position = Vector3(0, 0.05, 6)
	W.hero.toggle_lock()
	assert_eq(W.lock.current, W.dummies[1])
	assert_true(W.dummies[1].locked)
	await wait_physics_frames(40)
	var f := -W.hero.visual.global_transform.basis.z
	var to := (W.dummies[1].global_position - W.hero.global_position).normalized()
	assert_gt(Vector2(f.x, f.z).normalized().dot(Vector2(to.x, to.z)), 0.95, "le héros fait face à la cible")

func test_joystick_tactile():
	W.im.touch_move = Vector2(0, -1)
	await wait_physics_frames(30)
	assert_lt(W.hero.velocity.z, -3.0, "le joystick tactile fait avancer")
	W.im.touch_move = Vector2.ZERO
	assert_not_null(W.touch, "commandes tactiles présentes")
