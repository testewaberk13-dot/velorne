# Pilote de validation P2-08 : une partie complète de Brumeval en rendu réel, avec de vrais événements d'entrée
# (touches G / 1 / J, clic gauche pour attaquer, ZQSD pour marcher) ; les longs trajets sont faits par téléportation.
# Usage : xvfb-run godot --path godot --rendering-driver opengl3 -s res://tools/pilote_p2_final.gd -- <dossier>
extends SceneTree
var W: BrumevalWorld
var out := ""
var ok := 0
var ko := 0
func frames(n: int) -> void:
	for i in n: await physics_frame
func shot(name: String) -> void:
	await process_frame; await process_frame
	root.get_viewport().get_texture().get_image().save_png(out + name + ".png")
func check(cond: bool, what: String) -> void:
	if cond: ok += 1; print("[OK] ", what)
	else: ko += 1; print("[ÉCHEC] ", what)
func key(k: int) -> void:
	var e := InputEventKey.new(); e.physical_keycode = k; e.keycode = k; e.pressed = true; Input.parse_input_event(e)
	await process_frame; await process_frame; await frames(2)
	var r := InputEventKey.new(); r.physical_keycode = k; r.keycode = k; r.pressed = false; Input.parse_input_event(r)
	await process_frame; await process_frame; await frames(2)
func click() -> void:
	var e := InputEventMouseButton.new(); e.button_index = MOUSE_BUTTON_LEFT; e.pressed = true; e.position = Vector2(640, 360); Input.parse_input_event(e)
	await process_frame; await process_frame
	var r := InputEventMouseButton.new(); r.button_index = MOUSE_BUTTON_LEFT; r.pressed = false; r.position = Vector2(640, 360); Input.parse_input_event(r)
	await process_frame; await frames(10)
func goto(p: Vector3, yaw := 0.0) -> void:
	W.hero.global_position = p; W.hero.velocity = Vector3.ZERO; W.cam.yaw = yaw; await frames(8)
func talk(k: String) -> void:
	await goto(W.npc_pos(k) + Vector3(0, 0.3, 2.0)); await key(KEY_G); await frames(3)
func walk(action: String, n: int) -> void:
	Input.action_press(action); await frames(n); Input.action_release(action)
func kill(e: P1Enemy, yaw := 0.0) -> void:
	for i in 100:
		if not e.is_alive(): return
		var off := Vector3(0, 0.3, 1.0).rotated(Vector3.UP, yaw)
		W.hero.global_position = e.global_position + off; W.hero.velocity = Vector3.ZERO; W.cam.yaw = yaw
		await click()

func _initialize() -> void:
	out = OS.get_cmdline_user_args()[0].trim_suffix("/") + "/"
	if FileAccess.file_exists("user://velorne_brumeval_save.json"): DirAccess.remove_absolute(ProjectSettings.globalize_path("user://velorne_brumeval_save.json"))
	var t0 := Time.get_ticks_msec()
	W = load("res://scenes/phase2/brumeval.tscn").instantiate(); root.add_child(W)
	await frames(30)
	check(W.npcs.size() == 7 and W.wild.size() == 24, "monde chargé : 7 PNJ, 24 ennemis, %d bâtiments" % W.buildings.size())
	# marche réelle sur la place
	W.cam.yaw = PI; await frames(5)
	var p0 := W.hero.global_position; await walk("p1_forward", 60)
	check(W.hero.global_position.distance_to(p0) > 1.5, "le héros marche (%.1f m)" % W.hero.global_position.distance_to(p0))
	# 1. Théobald
	await talk("theobald"); check(W.ui.is_open and W.ui.title.text == "Ancien Théobald", "dialogue de l'Ancien Théobald ouvert avec G")
	await key(KEY_1); check(W.quest.accepted and W.quest.step == 1, "quête acceptée (touche 1)")
	await shot("p2_08_01_quete_acceptee")
	# sortie bloquée par le garde
	await goto(Vector3(48, 0.3, 32.2)); await walk("p1_forward", 90)
	check(W.hero.global_position.z > W.village.position.y - 0.6, "le garde bloque la sortie sans formation")
	# 2-3. Orvael et Magic Spin
	await goto(W.pois["Cercle des Arcanes"] + Vector3(0, 0.3, 3)); check(W.quest.step == 2, "arrivé au Cercle des Arcanes")
	await talk("orvael"); await key(KEY_1); await key(KEY_1); await key(KEY_1); await frames(4)
	check(W.magic != "" and W.quest.step == 3, "Magic Spin : %s (%s)" % [W.magic_name(), W.magic_tier_name()])
	await shot("p2_08_02_magic_spin"); await key(KEY_1)
	# 4-5. Kaelen et initiation
	await talk("kaelen"); await key(KEY_1); check(W.quest.step == 4 and W.quest.dummies.size() == 3, "initiation commencée : 3 mannequins")
	for d in W.quest.dummies.duplicate(): await kill(d)
	check(W.quest.step == 5, "3 mannequins détruits au clic gauche (épée)")
	await shot("p2_08_03_mannequins_detruits")
	var xp0 := W.hero.xp
	await talk("kaelen"); check(W.quest.is_done() and W.hero.xp - xp0 == P2IntroQuest.REWARD_XP, "quête terminée, récompense de test reçue")
	await key(KEY_1)
	await key(KEY_J); await frames(3); await shot("p2_08_04_journal"); await key(KEY_J)
	# 6. combat hors du village
	var g: P1Enemy = null
	for e in W.wild:
		if e.name.begins_with("goblin"): g = e; break
	await goto(g.global_position + Vector3(-3.5, 0.3, 0), -PI / 2); await frames(80)
	check(g.ai.state in [EnemyAI.S.CHASE, EnemyAI.S.ATTACK], "gobelin : détection puis poursuite")
	await shot("p2_08_05_combat")
	await kill(g, -PI / 2); check(not g.is_alive(), "gobelin vaincu")
	# 7. sauvegarde et reprise
	await goto(Vector3(50, 0.3, 64), PI)
	W.hero.health.value = 58.0
	check(W.save_sys.save(), "sauvegarde écrite")
	var pos := W.hero.global_position; var magic := W.magic; var xp := W.hero.xp
	W.queue_free(); await frames(3)
	W = load("res://scenes/phase2/brumeval.tscn").instantiate(); root.add_child(W); await process_frame; await process_frame
	var menu: Node = null
	for c in W.get_children():
		if c is SaveSystem.StartMenu: menu = c
	check(menu != null, "menu Continuer / Nouvelle partie au relancement")
	await shot("p2_08_06_menu")
	menu._choose(true); await frames(20)
	check(W.hero.global_position.distance_to(pos) < 0.3 and W.magic == magic and W.hero.xp == xp and W.quest.is_done(), "partie reprise : position, magie, XP, quête")
	await shot("p2_08_07_reprise")
	W.save_sys.delete_save()
	print("RÉSULTAT : %d OK, %d échec(s), durée %.0f s" % [ok, ko, (Time.get_ticks_msec() - t0) / 1000.0])
	quit(0 if ko == 0 else 1)
