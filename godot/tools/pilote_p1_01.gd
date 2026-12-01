# Pilote P1-01 (outil, hors jeu) : lance la scène 3D réelle (rendu OpenGL sous Xvfb), envoie de vrais
# événements clavier, lance les 10 sorts de Feu sur les mannequins et capture une image par sort.
# Usage : xvfb-run godot --path godot --rendering-driver opengl3 -s res://tools/pilote_p1_01.gd -- <dossier_captures>
extends SceneTree

var W: Phase1World
var out := ""
var t0 := 0.0
var journal := PackedStringArray()

func say(s: String) -> void:
	var l := "[%6.2f s] %s" % [Time.get_ticks_msec() / 1000.0 - t0, s]
	print(l); journal.append(l)

func frames(n: int) -> void:
	for i in n: await physics_frame

func shot(name: String) -> void:
	await process_frame; await process_frame
	root.get_viewport().get_texture().get_image().save_png(out + name + ".png")
	say("capture " + name)

func key(code: Key, down: bool) -> void:
	var ev := InputEventKey.new(); ev.physical_keycode = code; ev.keycode = code; ev.pressed = down
	Input.parse_input_event(ev)

## Les événements d'entrée sont distribués une fois par image (process), pas par pas physique.
func tap(code: Key) -> void:
	key(code, true); await process_frame; await process_frame; key(code, false); await process_frame; await process_frame

func dmg_since(i0: int) -> Dictionary:
	var r := {"touches": 0, "degats": 0.0, "brulures": 0, "cibles": {}}
	for i in range(i0, W.bridge.world.log.size()):
		var ev: Dictionary = W.bridge.world.log[i]
		if not ev.has("dmg"): continue
		if ev.src == "brulure": r.brulures += 1
		else: r.touches += 1
		r.degats += ev.dmg; r.cibles[int(ev.e)] = true
	return r

func _initialize() -> void:
	t0 = Time.get_ticks_msec() / 1000.0
	var args := OS.get_cmdline_user_args()
	out = (args[0] if args.size() > 0 else "/tmp/") .trim_suffix("/") + "/"
	# une sauvegarde laissée par une session précédente afficherait le menu Continuer / Nouvelle partie
	# (jeu en pause) : le pilote part d'une partie neuve.
	if FileAccess.file_exists("user://velorne_phase1_save.json"): DirAccess.remove_absolute(ProjectSettings.globalize_path("user://velorne_phase1_save.json"))
	var sc: PackedScene = load("res://scenes/phase1/phase1_core.tscn")
	W = sc.instantiate(); root.add_child(W)
	await frames(30)
	for m in W.mobs: m.chase = false  # pour les captures des sorts : les ennemis mobiles restent à leur place
	say("scène chargée : héros %s, %d ennemis" % [W.hero.global_position, W.bridge.enemies.size()])
	await shot("p1_01_00_scene")
	# déplacement réel au clavier (Z/W avant pendant 0,6 s)
	var p0 := W.hero.global_position
	key(KEY_W, true); await frames(36); key(KEY_W, false); await frames(20)
	say("déplacement clavier : %.2f m" % p0.distance_to(W.hero.global_position))
	# placement face aux mannequins, verrouillage réel (Tab)
	W.hero.global_position = Vector3(0, 0.1, 6); W.cam.yaw = 0.0; await frames(10)
	await tap(KEY_TAB)
	say("verrouillage : %s" % (W.lock.current.name if W.lock.current else "aucun"))
	W.bridge.caster.mp = W.bridge.caster.max_mp
	var res := {}
	for i in 10:
		W.bridge.caster.mp = W.bridge.caster.max_mp; W.bridge.caster.cooldowns.clear()
		if i == 9: W.bridge.caster.ult = 100.0
		for d in W.dummies:
			d.target.hp = d.target.max_hp
		var near := i in [1, 7, 8]
		W.hero.global_position = Vector3(0, 0.1, -0.7 if near else 6.0); W.hero.velocity = Vector3.ZERO
		await frames(6)
		if W.lock.current == null: await tap(KEY_TAB)
		var i0 := W.bridge.world.log.size()
		var mp0 := W.bridge.caster.mp
		var k: Key = [KEY_1, KEY_2, KEY_3, KEY_4, KEY_5, KEY_6, KEY_7, KEY_8, KEY_9, KEY_0][i]
		await tap(k)
		var cost := mp0 - W.bridge.caster.mp
		var sk := W.bridge.fire_skills[i]
		var delays := [0.45, 0.6, 0.4, 1.5, 1.05, 1.2, 1.25, 0.3, 0.3, 2.5]
		await frames(int(delays[i] * 60))
		if i == 7 or i == 8:
			for j in 3:
				W.hero.attack_cd = 0.0; W.hero.attack(); await frames(12)
			if i == 8: W.hero.dodge(); await frames(20)
		await shot("p1_01_%02d_%s" % [i + 1, sk.id])
		await frames(150)
		var r := dmg_since(i0)
		res[sk.id] = r
		say("%s %-22s mana %3.0f  touches %2d  brûlures %2d  dégâts %6.0f  cibles %d  ult après %d" % [sk.id, sk.display_name, cost, r.touches, r.brulures, r.degats, r.cibles.size(), int(W.bridge.caster.ult)])
	# un ennemi qui poursuit et reçoit un sort
	await shot("p1_01_11_fin")
	var f := FileAccess.open(out + "journal_pilote_p1_01.txt", FileAccess.WRITE); f.store_string("\n".join(journal) + "\n"); f.close()
	quit(0)
