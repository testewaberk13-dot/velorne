extends GutTest
## Tests GUT de la build Web : commandes tactiles et menu d'accueil.

var t: VelTouchControls

func before_each() -> void:
	t = VelTouchControls.new()
	add_child_autofree(t)

func after_each() -> void:
	t.release_all()
	await wait_process_frames(1)

func test_joystick_right_holds_d() -> void:
	t.set_joystick(Vector2(1, 0))
	await wait_process_frames(2)
	assert_true(Input.is_physical_key_pressed(KEY_D))
	assert_false(Input.is_physical_key_pressed(KEY_A))

func test_joystick_diagonal_holds_two_keys() -> void:
	t.set_joystick(Vector2(-0.7, -0.7))
	await wait_process_frames(2)
	assert_true(Input.is_physical_key_pressed(KEY_A))
	assert_true(Input.is_physical_key_pressed(KEY_W))

func test_joystick_release_releases_keys() -> void:
	t.set_joystick(Vector2(0, 1))
	await wait_process_frames(2)
	assert_true(Input.is_physical_key_pressed(KEY_S))
	t.set_joystick(Vector2.ZERO)
	await wait_process_frames(2)
	assert_false(Input.is_physical_key_pressed(KEY_S))

func test_small_joystick_movement_ignored() -> void:
	t.set_joystick(Vector2(0.2, 0.1))
	await wait_process_frames(2)
	for k in [KEY_W, KEY_A, KEY_S, KEY_D]:
		assert_false(Input.is_physical_key_pressed(k))

func test_button_hit_zones() -> void:
	for i in VelTouchControls.BUTTONS.size():
		assert_eq(t.button_at(VelTouchControls.BUTTONS[i]["pos"]), i)
	assert_eq(t.button_at(Vector2(576, 100)), -1)

func test_buttons_cover_required_actions() -> void:
	var keys := VelTouchControls.BUTTONS.map(func(b): return b["key"])
	for k in [KEY_SPACE, KEY_F, KEY_TAB, KEY_T, KEY_N]:
		assert_has(keys, k)

func test_touch_button_drives_arena() -> void:
	var a := M04Arena.new()
	a.auto_spawn = false
	a.build_ui = false
	add_child_autofree(a)
	t.press_button(1)  # Invoquer (touche F)
	await wait_process_frames(2)
	assert_eq(a.active_creatures().size(), 1)

func test_menu_opens_arenas() -> void:
	for path in ["res://scenes/m03/m03_arena.tscn", "res://scenes/m04/m04_arena.tscn"]:
		var m = load("res://scenes/web/web_menu.tscn").instantiate()
		m.touch_enabled = true
		add_child_autofree(m)
		m.open_scene(path)
		assert_not_null(m.arena)
		assert_true(m.arena is M03Arena)
		assert_not_null(m.touch)

func test_menu_opens_m05_with_side_layout() -> void:
	var m = load("res://scenes/web/web_menu.tscn").instantiate()
	m.touch_enabled = true
	add_child_autofree(m)
	m.open_scene("res://scenes/m05/m05_arena.tscn")
	assert_true(m.arena is M05Arena)
	assert_true(m.arena.touch_mode)
	assert_eq(m.touch.joy_center, M05Arena.touch_layout()["joy_center"])
	assert_eq(m.touch.buttons.size(), 7)
