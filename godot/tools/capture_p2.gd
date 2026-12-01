# Captures de Brumeval (Phase 2) en rendu réel (OpenGL sous Xvfb).
# Usage : xvfb-run godot --path godot --rendering-driver opengl3 -s res://tools/capture_p2.gd -- <dossier> <mode>
extends SceneTree
var W: BrumevalWorld
var out := ""
func frames(n: int) -> void:
	for i in n: await physics_frame
func shot(name: String) -> void:
	await process_frame; await process_frame
	root.get_viewport().get_texture().get_image().save_png(out + name + ".png"); print("capture ", name)
func view(pos: Vector3, yaw: float, pitch := -0.4, dist := 5.2) -> void:
	W.hero.global_position = pos; W.hero.velocity = Vector3.ZERO; W.cam.yaw = yaw; W.cam.pitch = pitch; W.cam.distance = dist
	await frames(25)
func _initialize() -> void:
	var a := OS.get_cmdline_user_args()
	out = a[0].trim_suffix("/") + "/"; var mode: String = a[1] if a.size() > 1 else "terrain"
	if FileAccess.file_exists("user://velorne_brumeval_save.json"): DirAccess.remove_absolute(ProjectSettings.globalize_path("user://velorne_brumeval_save.json"))
	W = load("res://scenes/phase2/brumeval.tscn").instantiate(); root.add_child(W)
	await frames(30)
	if W.has_method("capture_" + mode): await W.call("capture_" + mode, self)
	else: await call("mode_" + mode)
	quit(0)
func mode_terrain() -> void:
	await shot("p2_02_depart_place")
	await view(Vector3(48, 1, 50), PI, -0.55, 14.0); await shot("p2_02_village_vue_haute")
	await view(Vector3(47.5, 0.5, 45.5), PI, -0.35, 6.0); await shot("p2_02_pont_ruisseau")
	await view(Vector3(22, 1, 38), PI * 0.3, -0.45, 9.0); await shot("p2_02_etang_ouest")
	await view(Vector3(66, 2, 28), PI, -0.4, 8.0); await shot("p2_02_collines_foret_nord")
	# marche contre la limite de zone (est)
	W.hero.global_position = Vector3(78, 1, 50); W.cam.yaw = -PI / 2; await frames(10)
	Input.action_press("p1_forward"); await frames(150); Input.action_release("p1_forward")
	print("limite est : x = %.2f (limite 82)" % W.hero.global_position.x)
	await shot("p2_02_limite_est")
func mode_village() -> void:
	await view(Vector3(48, 0.3, 66), 0.0, -0.45, 12.0); await shot("p2_03_place_et_batiments")
	var f: Dictionary = W.buildings["Forge de Borin"]
	await view(f.door + Vector3(0, 0.3, 4), 0.0, -0.3, 6.0); await shot("p2_03_forge_de_borin")
	var a: Dictionary = W.buildings["Auberge du Brouillard (PROPOSITION)"]
	await view(a.door + Vector3(0, 0.3, 4), 0.0, -0.3, 6.0); await shot("p2_03_auberge")
	W.cam.yaw = 0.0; Input.action_press("p1_forward"); await frames(60); Input.action_release("p1_forward")
	print("porte atteinte : ", W.last_door, " ; PV ", W.hero.hp)
	await view(Vector3(47.5, 0.3, 37.0), PI, -0.35, 6.0)
	Input.action_press("p1_forward"); await frames(240); Input.action_release("p1_forward")
	print("traversée du pont vers le village : z = %.2f" % W.hero.global_position.z)
	await shot("p2_03_entree_par_le_pont")
func key(k: int) -> void:
	var e := InputEventKey.new(); e.physical_keycode = k; e.keycode = k; e.pressed = true; Input.parse_input_event(e); await process_frame; await process_frame
	var r := InputEventKey.new(); r.physical_keycode = k; r.keycode = k; r.pressed = false; Input.parse_input_event(r); await process_frame; await process_frame
func mode_pnj() -> void:
	var t := W.npc_pos("theobald")
	await view(t + Vector3(0, 0.3, 2.2), 0.0, -0.25, 4.5); await shot("p2_04_ancien_theobald_invite")
	await key(KEY_G); await frames(5)
	print("dialogue ouvert : ", W.ui.is_open, " — ", W.ui.title.text)
	await shot("p2_04_dialogue_theobald")
	await key(KEY_1); await frames(5)
	print("quête acceptée : ", W.quest.accepted, " étape ", W.quest.step, " — ", W.quest.objective())
	await shot("p2_04_quete_acceptee")
	var o := W.npc_pos("orvael")
	await view(o + Vector3(0, 0.3, 2.2), 0.0, -0.25, 4.5)
	await key(KEY_G); await frames(3); await key(KEY_1); await frames(3)
	await shot("p2_04_orvael_page2")
	W.ui.close()
	var k := W.npc_pos("kaelen")
	await view(k + Vector3(0, 0.3, 2.2), 0.0, -0.25, 4.5); await key(KEY_G); await frames(3); await shot("p2_04_kaelen_avant_rituel")
	W.ui.close()
	await view(W.npc_pos("aldric") + Vector3(0, 0.3, 2.2), 0.0, -0.25, 4.5); await key(KEY_G); await frames(3); await shot("p2_04_garde_aldric")
	W.ui.close()
	await key(KEY_J); await frames(3); await shot("p2_04_journal_de_quete")
