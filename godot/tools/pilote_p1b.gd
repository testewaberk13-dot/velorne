# Pilote de validation de la phase 1B (Brumeval fidèle au v4) en rendu réel, avec de vrais événements d'entrée.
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
func check(c: bool, what: String) -> void:
	if c: ok += 1; print("[OK] ", what)
	else: ko += 1; print("[ÉCHEC] ", what)
func key(k: int) -> void:
	var e := InputEventKey.new(); e.physical_keycode = k; e.keycode = k; e.pressed = true; Input.parse_input_event(e)
	await process_frame; await process_frame; await frames(2)
	var r := InputEventKey.new(); r.physical_keycode = k; r.keycode = k; r.pressed = false; Input.parse_input_event(r)
	await process_frame; await process_frame; await frames(2)
func walk(action: String, n: int) -> void:
	Input.action_press(action); await frames(n); Input.action_release(action)
func _initialize() -> void:
	out = OS.get_cmdline_user_args()[0].trim_suffix("/") + "/"
	if FileAccess.file_exists("user://velorne_brumeval_save.json"): DirAccess.remove_absolute(ProjectSettings.globalize_path("user://velorne_brumeval_save.json"))
	var t0 := Time.get_ticks_msec()
	W = load("res://scenes/phase2/brumeval.tscn").instantiate(); root.add_child(W)
	await frames(30)
	print("chargement : %d ms" % (Time.get_ticks_msec() - t0))
	check(W.v4 != null and W.v4.buildings.size() == 12, "Brumeval v4 : 12 bâtiments")
	check(W.npcs.size() >= 19 and W.villagers.list.size() == 8 and W.bru_life.crit.size() == 25, "PNJ, 8 habitants, 25 animaux")
	W.cam.yaw = PI; await frames(5); var p0 := W.hero.global_position; await walk("p1_forward", 60)
	check(W.hero.global_position.distance_to(p0) > 2.0, "marche réelle (%.1f m)" % W.hero.global_position.distance_to(p0))
	# entrer dans l'auberge par sa porte
	W.day.auto = false; W.day.set_hour(12.0)
	var d: Dictionary
	for x in W.v4.D.doors: if x.b == "auberge": d = x
	var o := W.v4.to_world(float(d.out.x), float(d.out.z), 0.3); var i := W.v4.to_world(float(d["in"].x), float(d["in"].z), 0.3)
	var dir := (i - o); dir.y = 0; dir = dir.normalized()
	W.hero.global_position = o - dir * 1.2; W.cam.yaw = atan2(-dir.x, -dir.z); await frames(5); await walk("p1_forward", 70)
	check(W.inside_building == "auberge" and not W.v4.roofs.auberge.visible, "entrée à pied dans l'auberge « Le Chêne Tranquille » (toit masqué)")
	await shot("p1b_01_interieur_auberge")
	# parler à un habitant
	W.hero.global_position = Vector3(48, 0.3, 66); await frames(5)
	var g := W.npc("gwenna"); W.dialogues.bru_say(g); await frames(3)
	check(W.ui.is_open and W.ui.last_text.begins_with("Bonne journée. Bienvenue au Chêne Tranquille !"), "réplique de Gwenna (story.js)")
	await shot("p1b_02_gwenna"); while W.ui.is_open: W.ui.choose(0)
	# secret des initiales avec la touche G
	for n in W.npcs: n.set_shown(false)
	var it: Dictionary
	for x in W.v4.D.interact: if x.id == "initiales": it = x
	W.hero.global_position = W.v4.to_world(float(it.x), float(it.z), 0.3); await frames(5)
	await key(KEY_G); await frames(3)
	check(W.ui.is_open, "examiner l'écorce du vieux chêne (G)")
	while W.ui.is_open: await key(KEY_1)
	check(W.bru.found.has("initiales"), "secret découvert : les initiales")
	# la nuit
	W.day.set_hour(23.0); await frames(10)
	check(W.door_locked("edran") and not W.door_locked("auberge"), "portes fermées la nuit, sauf l'auberge")
	await view_night()
	# sauvegarde et reprise
	check(W.save_sys.save(), "sauvegarde")
	W.queue_free(); await frames(3)
	W = load("res://scenes/phase2/brumeval.tscn").instantiate(); root.add_child(W); await process_frame; await process_frame
	var menu: Node = null
	for c in W.get_children(): if c is SaveSystem.StartMenu: menu = c
	menu._choose(true); await frames(10)
	check(W.bru.found.has("initiales") and absf(W.day.h - 23.0) < 0.5, "reprise : secret et heure restaurés")
	W.save_sys.delete_save()
	print("RÉSULTAT : %d OK, %d échec(s), durée %.0f s" % [ok, ko, (Time.get_ticks_msec() - t0) / 1000.0])
	quit(0 if ko == 0 else 1)
func view_night() -> void:
	W.hero.global_position = Vector3(48, 0.3, 68); W.cam.yaw = 0.0; W.cam.pitch = -0.35; W.cam.distance = 10.0
	for n in W.npcs: n.set_shown(true)
	await frames(20); await shot("p1b_03_nuit_place")
