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
func talk(k: String) -> void:
	await view(W.npc_pos(k) + Vector3(0, 0.3, 2.2), 0.0, -0.25, 4.5); await key(KEY_G); await frames(3)
func mode_quete() -> void:
	await talk("theobald"); await key(KEY_1); await frames(3)
	await view(W.pois["Cercle des Arcanes"] + Vector3(0, 0.3, 4), 0.0, -0.35, 7.0); await shot("p2_05_vers_le_cercle_des_arcanes")
	await talk("orvael"); await key(KEY_1); await key(KEY_1); await key(KEY_1); await frames(4)
	print("Magic Spin : ", W.magic, " rareté ", W.magic_tier, " (", W.magic_tier_name(), ")")
	await shot("p2_05_magic_spin_resultat")
	W.ui.close()
	await talk("kaelen"); await shot("p2_05_kaelen_initiation"); await key(KEY_1); await frames(5)
	await view(W.npc_pos("kaelen") + Vector3(0, 0.3, 6), 0.0, -0.4, 7.0); await shot("p2_05_mannequins")
	for d in W.quest.dummies.duplicate():
		for i in 80:
			if not d.is_alive(): break
			W.hero.global_position = d.global_position + Vector3(0, 0.3, 1.0); W.hero.velocity = Vector3.ZERO; W.cam.yaw = 0.0
			W.hero.weapons.attack(false); await frames(12)
		print("mannequin détruit, restant ", W.quest.trial_left)
	await shot("p2_05_mannequins_detruits")
	await talk("kaelen"); print("quête terminée : ", W.quest.is_done(), " xp ", W.hero.xp, " or ", W.hero.gold)
	await shot("p2_05_fin_kaelen"); W.ui.close()
	await key(KEY_J); await frames(3); await shot("p2_05_journal_termine")
func mode_ennemis() -> void:
	W.quest.step = P2IntroQuest.DONE
	var g: P1Enemy = null; var s: P1Enemy = null
	for e in W.wild:
		if g == null and e.name.begins_with("goblin"): g = e
		if s == null and e.name.begins_with("slime"): s = e
	await view(Vector3(48, 0.5, 40), PI, -0.5, 14.0); await shot("p2_06_ennemis_au_nord_du_village")
	await view(s.global_position + Vector3(0, 0.3, 6), 0.0, -0.35, 6.0); await shot("p2_06_slimes_patrouille")
	W.hero.global_position = g.global_position + Vector3(-3.5, 0.3, 0); W.cam.yaw = -PI / 2
	await frames(70); print("gobelin : ", g.ai.NAMES[g.ai.state], " PV héros ", W.hero.health.value)
	await shot("p2_06_gobelin_poursuite_attaque")
	for i in 6:
		W.hero.weapons.attack(false); await frames(10)
	print("gobelin PV ", g.target.hp, " / ", g.target.max_hp)
	await shot("p2_06_barre_de_vie_degats")
	for i in 80:
		if not g.is_alive(): break
		W.hero.weapons.attack(false); await frames(10)
	print("gobelin vivant : ", g.is_alive())
	await shot("p2_06_gobelin_vaincu")
func mode_reprise() -> void:
	await talk("theobald"); await key(KEY_1); await frames(3)
	W.quest.start_ritual(); W.ui.close()
	await view(W.npc_pos("kaelen") + Vector3(3, 0.3, 4), 0.3, -0.3, 5.0)
	W.hero.health.value = 64.0
	print("sauvegarde : ", W.save_sys.save(), " magie ", W.magic, " étape ", W.quest.step)
	var pos := W.hero.global_position
	W.queue_free(); await process_frame; await process_frame
	W = load("res://scenes/phase2/brumeval.tscn").instantiate(); root.add_child(W)
	await process_frame; await process_frame; await process_frame
	var menu: Node = null
	for c in W.get_children():
		if c is SaveSystem.StartMenu: menu = c
	print("menu Continuer / Nouvelle partie affiché : ", menu != null, " ; jeu en pause : ", paused)
	await shot("p2_07_menu_continuer")
	menu._choose(true); await frames(20)
	print("reprise : magie ", W.magic, " étape ", W.quest.step, " PV ", W.hero.health.value, " écart position ", W.hero.global_position.distance_to(pos))
	await shot("p2_07_partie_reprise")
	W.save_sys.delete_save()
func mode_v4() -> void:
	await shot("b01_depart")
	W.quest.step = P2IntroQuest.DONE   # captures hors du village sans être renvoyé par le garde
	await view(Vector3(48, 0.5, 52), 0.0, -0.75, 26.0); await shot("b01_village_vue_haute")
	await view(Vector3(48, 0.5, 66), 0.0, -0.3, 9.0); await shot("b01_place_vers_le_nord")
	await view(W.pois["Pont"] + Vector3(-4, 0.3, 0), -PI / 2, -0.3, 8.0); await shot("b01_pont_riviere")
	await view(W.pois["Bassin de la cascade"] + Vector3(0, 0.3, 9), 0.0, -0.2, 7.0); await shot("b01_cascade_bassin")
	var a: Vector3 = W.pois["Auberge « Le Chêne Tranquille »"]
	await view(a + Vector3(0, 0.3, 0), PI, -0.3, 7.0); await shot("b01_auberge")
	await view(W.pois["Chapelle de l'Aube"] + Vector3(0, 0.3, 2), PI, -0.3, 8.0); await shot("b01_chapelle")
	await view(Vector3(48, 0.5, 80), 0.0, -0.15, 6.0); await shot("b01_route_sud_vers_village")
	await view(W.pois["Grotte (crevasse derrière la cascade)"] + Vector3(0, 0.3, 1), 0.0, -0.2, 4.0); await shot("b01_grotte")
	await view(Vector3(14, 0.5, 60), -PI / 2, -0.3, 10.0); await shot("b01_ferme_grange_ouest")
func mode_b02() -> void:
	W.quest.step = P2IntroQuest.DONE; W.day.auto = false
	for hh in [[9.5, "matin"], [13.0, "midi"], [18.5, "soir"], [23.0, "nuit"]]:
		W.day.set_hour(hh[0]); await view(Vector3(48, 0.5, 68), 0.0, -0.35, 12.0); await shot("b02_place_%s" % hh[1])
	W.day.set_hour(12.0)
	for id in ["auberge", "chapelle", "edran"]:
		var d: Dictionary
		for x in W.v4.D.doors: if x.b == id: d = x
		var i := W.v4.to_world(float(d["in"].x), float(d["in"].z), 0.3)
		await view(i, 0.0, -0.9, 7.0); await frames(5)
		print(id, " : dedans = ", W.inside_building, " ; toit visible = ", W.v4.roofs[id].visible)
		await shot("b02_interieur_%s" % id)
	W.day.set_hour(23.0)
	var e: Dictionary
	for x in W.v4.D.doors: if x.b == "edran": e = x
	await view(W.v4.to_world(float(e.out.x), float(e.out.z), 0.3), 0.0, -0.3, 5.0)
	await key(KEY_G); await frames(3); print("porte d'Édran la nuit : ", W.ui.last_text); await shot("b02_porte_nuit_edran"); W.ui.close()
func mode_b03() -> void:
	W.quest.step = P2IntroQuest.DONE; W.day.auto = false
	W.day.set_hour(8.0); await frames(400)
	await view(Vector3(48, 0.5, 66), 0.0, -0.35, 10.0); await shot("b03_place_8h_habitants")
	var b := W.npc("borin"); print("Borin : ", b.entry[1], " arrivé ", b.arrived)
	await view(b.global_position + Vector3(0, 0.3, 3.5), 0.0, -0.25, 4.0); await shot("b03_borin_a_la_forge")
	W.dialogues.talk(b); W.ui.choose(0); await frames(3); await shot("b03_borin_vie_au_village"); W.ui.close()
	var h := W.npc("hugues"); await view(h.global_position + Vector3(0, 0.3, 3.0), 0.0, -0.25, 4.0); await shot("b03_hugues_ronde")
	W.day.set_hour(19.2); await frames(500)
	await view(Vector3(48, 0.5, 64), 0.0, -0.4, 9.0); await shot("b03_soir_fontaine_conversations")
	for n in W.villagers.list: print(n.npc_name, " : ", n.entry[1], " (", n.act, ")", " bulle " if n.bubble_t > 0 else "")
func mode_b04() -> void:
	W.quest.step = P2IntroQuest.DONE; W.day.auto = false; W.day.set_hour(11.0)
	var L: P2BruLife = W.bru_life
	var pen: Dictionary = W.v4.D.pen
	await view(W.v4.to_world((pen.x0 + pen.x1) / 2.0, pen.z1 + 4.0, 0.3), 0.0, -0.4, 6.0); await frames(30); await shot("b04_moutons_enclos")
	var coop: Dictionary = W.v4.D.coop
	await view(W.v4.to_world((coop.x0 + coop.x1) / 2.0, coop.z1 + 3.0, 0.3), 0.0, -0.4, 5.0); await frames(20); await shot("b04_poules")
	await view(W.pois["Bassin de la cascade"] + Vector3(0, 0.3, 6), 0.0, -0.3, 6.0); await frames(20); await shot("b04_canards_bassin_statue")
	var c := L.critter("mousse"); await view(W.v4.to_world(c.lx, c.lz + 2.0, 0.3), 0.0, -0.3, 3.5); await shot("b04_mousse_le_chat")
	# bibliothèque d'Édran ouverte
	for id in ["chat", "initiales", "grotte", "bibliotheque"]: L.discover(id)
	await frames(120)
	var it: Dictionary
	for x in W.v4.D.interact: if x.id == "livres": it = x
	await view(W.v4.to_world(float(it.x), float(it.z), 0.3), 0.0, -0.85, 6.0); await frames(10); await shot("b04_bibliotheque_ouverte")
	W.day.set_hour(18.0); L.apply_evolution()
	await view(Vector3(48, 0.5, 67), 0.0, -0.35, 10.0); await shot("b04_fete_sur_la_place")
	W.day.set_hour(22.5); await frames(10)
	var f := L.critter("renard"); await view(W.v4.to_world(f.lx - 4.0, f.lz, 0.3), -PI / 2, -0.25, 4.0); await frames(10); await shot("b04_renard_blanc_nuit")
	print("journal : ", L.journal_bbcode().replace("\n", " | "))
var _fc: Camera3D
func free_cam(pos: Vector3, target: Vector3) -> void:
	if _fc == null: _fc = Camera3D.new(); _fc.far = 400.0; W.add_child(_fc)
	_fc.global_position = pos; _fc.look_at(target, Vector3.UP); _fc.make_current(); await frames(15)
func mode_monde() -> void:
	W.quest.step = P2IntroQuest.DONE; W.day.auto = false; W.day.set_hour(11.0)
	W.hero.global_position = Vector3(48, 1, 66)
	await free_cam(Vector3(48, 70, 125), Vector3(48, 0, 50)); await shot("monde_vue_d_ensemble_sud")
	await free_cam(Vector3(48, 95, 58.1), Vector3(48, 0, 58)); await shot("monde_vue_du_dessus")
	await free_cam(Vector3(62, 14, 46), Vector3(76, 0, 32)); await shot("monde_camp_gobelin")
	await free_cam(Vector3(36, 14, 34), Vector3(25, 0, 22)); await shot("monde_cimetiere")
	await free_cam(Vector3(48, 10, 100), Vector3(48, 0, 70)); await shot("monde_route_sud_vers_village")
func mode_b05() -> void:
	W.quest.step = P2IntroQuest.DONE; W.main_quest_accepted = true; W.day.auto = false; W.day.set_hour(12.0)
	for e in W.wild: e.target.dead = true
	await view(Vector3(48, 0.5, 64), 0.0, -0.3, 6.0); await frames(40)
	print("appel d'Édran : ", W.ui.is_open, " — ", W.ui.title.text); await shot("b05_appel_d_edran"); W.ui.choose(0)
	var N: P2Narr = W.narr
	var p: Vector2 = N.PLACE["p_etang"].pos
	await view(W.v4.to_world(p.x, p.y + 2.5, 0.3), 0.0, -0.3, 5.0); await shot("b05_lieu_etang_de_sylwen")
	N.read_place("p_etang"); await frames(3); await shot("b05_page_du_registre"); W.ui.choose(0)
	var c: Vector2 = N.PLACE["p_tombe"].pos
	await free_cam(W.v4.to_world(c.x + 8, c.y + 8, 7.0), W.v4.to_world(c.x, c.y)); await shot("b05_cimetiere_tombe_sans_nom")
	W.cam.make_current() if W.cam.has_method("make_current") else null
	await key(KEY_J); await frames(3); await shot("b05_journal_missions")
func mode_p2() -> void:
	W.quest.step = P2IntroQuest.DONE
	# sortie de la zone sûre par le poste du garde
	await view(Vector3(48, W.ground_y(48, 71.6) + 0.3, 71.6), PI, -0.35, 6.0)
	print("zone sûre : ", W.regions.is_player_safe(), " — ", W.hud._lines.slice(-2)); await shot("p2a_sortie_zone_sure")
	# seuil du passage vers le Marais (y = 72, x 42–54)
	W.hero.global_position = Vector3(48, W.ground_y(48, 72.4) + 0.3, 72.4); W.cam.yaw = PI; await frames(5)
	Input.action_press("p1_forward"); await frames(90); Input.action_release("p1_forward")
	print("passage sud : z = %.2f ; " % W.hero.global_position.z, W.hud._lines.slice(-1)); await shot("p2a_passage_marais")
	# passage vers le désert (x = 96, y 28–40)
	await view(Vector3(94.5, W.ground_y(94.5, 34) + 0.3, 34), -PI / 2, -0.35, 7.0)
	Input.action_press("p1_forward"); await frames(120); Input.action_release("p1_forward")
	print("passage est : x = %.2f ; " % W.hero.global_position.x, W.hud._lines.slice(-1)); await shot("p2a_passage_desert")
	# bannière de sous-zone (cimetière)
	await view(Vector3(20, W.ground_y(20, 20) + 0.3, 20), 0.6, -0.4, 7.0); await frames(2)
	print("bannière : ", W.zone_banner.visible, " ", W.zone_banner.text); await shot("p2a_banniere_cimetiere")
	# carte du monde
	W.world_map.toggle(); await frames(3); await shot("p2a_carte_du_monde")
func mode_p3() -> void:
	W.quest.step = P2IntroQuest.DONE
	print("poteaux : ", W.signposts.size())
	for sp in W.signposts:
		print(" ", sp.name, " ", (sp.get_meta("signs") as Array).map(func(s): return "%s %d m" % [s.name, int(s.dist)]))
	var i := 0
	for sp in W.signposts.slice(0, 3):
		var p: Vector3 = sp.global_position
		var sg: Array = sp.get_meta("signs"); var d0: Vector2 = sg[0].dir; var side := Vector3(-d0.y, 0, d0.x)
		await free_cam(p + side * 3.2 + Vector3(0, 2.0, 0), p + Vector3(0, 1.7, 0)); await shot("p3_poteau_%d" % i); i += 1
	W.road_guide = true; W.hero.global_position = Vector3(92, W.ground_y(92, 8) + 0.3, 8); await frames(10)
	print("guide : ", W.hud._lines.slice(-1))
	W.world_map.toggle(); await frames(3); await shot("p3_carte_routes")
func mode_p4() -> void:
	W.quest.step = P2IntroQuest.DONE; W.day.auto = false; W.day.set_hour(11.0)
	await view(Vector3(20, W.ground_y(20, 30) + 0.3, 30), 0.0, -0.35, 7.0)
	W.hazards.dynamic_event("voyageur"); await frames(20)
	var n: P2Npc = W.hazards.temps[-1].npc
	print("voyageur : ", n.npc_name, " à ", n.global_position)
	await free_cam(n.global_position + Vector3(2.5, 2.2, 3.5), n.global_position + Vector3(0, 1.0, 0))
	W.dialogues.talk(n); await frames(5); print("rumeur : ", W.ui.last_text); await shot("p4_voyageur_rumeur"); W.ui.close()
	W.hazards.rng.seed = 11
	for spot in [Vector2(40, 25), Vector2(60, 20), Vector2(10, 50), Vector2(15, 45)]:
		await view(Vector3(spot.x, W.ground_y(spot.x, spot.y) + 0.3, spot.y), 0.0, -0.35, 8.0)
		var ok := W.hazards.dynamic_event("caravane"); print("événement caravane en ", spot, " : ", ok)
		if ok: break
	await frames(40)
	var d: Dictionary = W.hazards.temps[-1]
	var cp: Vector3 = d.npc.global_position
	var sp := W.get_world_3d().direct_space_state
	for q in [cp] + d.wave.map(func(e): return e.global_position):
		var rq := PhysicsRayQueryParameters3D.create(Vector3(q.x, 40, q.z), Vector3(q.x, -20, q.z)); rq.collision_mask = 1 | 2
		var hit := sp.intersect_ray(rq); print("sol physique en ", Vector2(q.x, q.z), " : ", hit.get("position", "rien"), " ", hit.get("collider"), " ground_y ", W.ground_y(q.x, q.z))
	print("PNJ ", cp, " visible ", d.npc.visible, " shown ", d.npc.shown, " figure ", d.npc.figure != null, " ennemis ", d.wave.map(func(e): return e.global_position))
	await free_cam(cp + Vector3(5.0, 4.5, -6.0), cp + Vector3(0, 0.5, -1.0))
	print("caravane : ", d.kind, " ", d.wave.size(), " — ", W.hud._lines.slice(-1)); await shot("p4_caravane_attaquee")
	for e in d.wave: e.target.hp = 0.0; e.target.dead = true
	await frames(10); W.hazards._check(); await frames(5)
	print("après : ", W.hud._lines.slice(-3)); await shot("p4_caravane_sauvee")
func mode_p5() -> void:
	W.quest.step = P2IntroQuest.DONE; W.day.auto = false; W.day.set_hour(11.0)
	var bp: Vector3 = W.bounty.board.global_position
	W.hero.global_position = bp + Vector3(0.6, 0.3, 2.2); await frames(10)
	await free_cam(bp + Vector3(2.2, 2.0, 4.0), bp + Vector3(0, 1.3, 0)); await shot("p5_tableau_des_primes")
	W.cam.make_current() if W.cam.has_method("make_current") else null
	W.bounty.open_board(); await frames(5); print("tableau : ", W.ui.last_text.substr(0, 300)); await shot("p5_tableau_ouvert")
	W.ui.choose(0); W.bounty.on_ambush_cleared("chene_rouge"); W.bounty.on_ambush_cleared("chene_rouge")
	print("repaire : ", W.hud._lines.slice(-1))
	W.hero.global_position = Vector3(60, W.ground_y(60, 22) + 0.3, 22); await frames(10)
	var c := W.bounty.spawn_chief("Q-CRIM-01", Vector2(57, 25)); await frames(30)
	await free_cam(c.global_position + Vector3(3.5, 3.0, 4.5), c.global_position + Vector3(0, 0.8, 0)); await shot("p5_chef_varn")
	c.target.hp = 0.0; c.target.dead = true; await frames(5)
	W.bounty.claim("Q-CRIM-01"); W.bounty.open_board(); await frames(5); await shot("p5_prime_touchee")
	print("après : ", W.hud._lines.slice(-2), " écus ", W.bounty.black_coins)
func mode_p6() -> void:
	W.quest.step = P2IntroQuest.DONE; W.day.auto = false; W.day.set_hour(10.0)
	W.hero.global_position = Vector3(48, W.ground_y(48, 71) + 0.3, 71); await frames(40)
	W.hero.global_position = Vector3(48, W.ground_y(48, 86) + 0.3, 86); await frames(30)
	await free_cam(Vector3(48, 14, 104), Vector3(48, 0, 86)); await shot("p6_vasebourg_marais")
	await free_cam(Vector3(30, 30, 140), Vector3(48, 0, 100)); await shot("p6_marais_vue")
	var S: SwampSystem = W.swamp
	S.t = SwampSystem.CYCLE_S * 0.75; W.day.set_hour(23.0); S.step(0.0); await frames(10)
	await free_cam(Vector3(S.island.x + 8, 7, S.island.y + 8), Vector3(S.island.x, 0, S.island.y)); await shot("p11m_ile_maree_basse_nuit")
	W.day.set_hour(10.0)
	for id in ["desert", "plaines", "neige", "volcan"]:
		var r := W.streamer.load_region(id); var c: Vector2 = r.rect.get_center()
		var tr = r.R.travel
		var f := Vector2(tr.x, tr.y) if tr else c
		W.hero.global_position = Vector3(f.x, r.height(f.x, f.y) + 0.3, f.y); await frames(15)
		await free_cam(Vector3(f.x, 18, f.y + 22), Vector3(f.x, 0, f.y)); await shot("p6_region_" + id)
	print("régions chargées : ", W.streamer.loaded.keys())
func mode_p7() -> void:
	W.quest.step = P2IntroQuest.DONE; W.day.auto = false; W.day.set_hour(12.0)
	W.hero.global_position = Vector3(20, W.ground_y(20, 30) + 0.3, 30); await frames(10)
	var e: P1Enemy = W.wild[0]; e.global_position = W.hero.global_position + Vector3(0, 0, -3.0); e.target.hp = 1e6; e.target.max_hp = 1e6
	for pair in [["glace", 0], ["foudre", 3], ["nature", 5], ["ombre", 1], ["dragon", 2], ["lumiere", 4]]:
		W.bridge.set_family(pair[0]); W.bridge.caster.mp = 999; W.bridge.caster.cooldowns.clear()
		var err := W.bridge.cast_fire(int(pair[1]), -PI / 2, e)
		print(pair[0], " ", W.bridge.fire_skills[int(pair[1])].display_name, " (", FamilySpells.archetype(W.bridge.fire_skills[int(pair[1])]), ") ", err)
		await free_cam(W.hero.global_position + Vector3(4.5, 3.5, 3.0), W.hero.global_position + Vector3(0, 0.8, -1.5))
		await frames(4); await shot("p7_%s" % pair[0])
		for k in 30: await physics_frame
func _fps(label: String, n := 90) -> void:
	await frames(20)
	var t0 := Time.get_ticks_usec(); for i in n: await process_frame
	var ms := (Time.get_ticks_usec() - t0) / 1000.0 / n
	print("mesure %s : %.1f ms par image (%.1f images/s), régions chargées %s" % [label, ms, 1000.0 / ms, W.streamer.loaded.keys()])
func mode_p8() -> void:
	W.quest.step = P2IntroQuest.DONE; W.day.auto = false; W.day.set_hour(12.0)
	for q in ["performance", "standard", "qualite"]:
		P1Quality.apply(W, q)
		W.hero.global_position = Vector3(48, W.ground_y(48, 62) + 0.3, 62); await _fps("%s, place de Brumeval" % q)
		W.hero.global_position = Vector3(48, W.ground_y(48, 86) + 0.3, 86); await frames(40); await _fps("%s, Vasebourg (marais)" % q)
		W.hero.global_position = Vector3(90, W.ground_y(90, 34) + 0.3, 34); await frames(40); await _fps("%s, lisière forêt-désert" % q)
	await shot("p8_qualite_lisiere")
func mode_p10() -> void:
	W.quest.step = P2IntroQuest.DONE; W.day.auto = false; W.day.set_hour(12.0); W.streamer.enabled = false
	for id in ["mines", "cote", "monts"]: W.streamer.load_region(id)
	W.mine_mgr.enter("mines"); await frames(20)
	var m := W.mine_mgr.mine("mines"); var c: Vector3 = m.rooms[Vector3i(0, 0, 0)].center
	await free_cam(c + Vector3(4, 3.2, 4), c + Vector3(-2, 0.5, -2)); await shot("p10_refuge_mine")
	var c2: Vector3 = m.rooms[Vector3i(1, 1, 1)].center
	W.hero.global_position = c2 + Vector3(0, 0.5, 0); await frames(10)
	await free_cam(c2 + Vector3(3, 3, 4), c2 + Vector3(0, 1.5, 4)); await shot("p10_paroi_fissuree")
	W.mine_mgr.leave(); await frames(10)
	# océan : bateau au port, plongée au Cimetière des Coques, Roi des Récifs
	var d: Dictionary = W.docks[0]
	W.ocean.spawn_boat(d.water); W.ocean.on_boat = true; W.hero.collision_mask = 1; await frames(10)
	var bp: Vector3 = W.ocean.boat.global_position
	await free_cam(bp + Vector3(6, 4, 7), bp); await shot("p11o_bateau_port")
	W.ocean.enter_water(d.water); W.ocean.dive("cimetiere_coques"); W.hero.swim = true; await frames(10)
	var vol: Node3D = W.ocean.site_nodes.cimetiere_coques
	W.alpha_mgr.spawn_at("roi_recifs", vol.global_position + Vector3(0, 0.2, 12), vol)
	W.hero.global_position = vol.global_position + Vector3(0, 6, 4); W.ocean.underwater_step(0.1, false); W._apply_underwater_env(); await frames(15)
	var rr: PackAlpha = W.alpha_mgr.alphas.roi_recifs; print("roi des récifs : ", rr.node.global_position, " héros ", W.hero.global_position)
	await free_cam(W.hero.global_position + Vector3(5, 3, -4), vol.global_position + Vector3(0, 1, 12)); await shot("p11o_sous_l_eau_roi_des_recifs")
	print("profondeur %.1f m, air %.0f s, état %s" % [W.ocean.depth, W.ocean.air, OceanSystem.STATE_NAMES[W.ocean.state]])
	W.ocean.surface(); W.hero.swim = false; W._apply_underwater_env(); await frames(5)
	var g: PackAlpha = W.alpha_mgr.alphas.get("gorrak")
	if g and g.node:
		W.hero.global_position = g.node.global_position + Vector3(8, 0.5, 8); await frames(10)
		await free_cam(g.node.global_position + Vector3(9, 6, 9), g.node.global_position); await shot("p12_gorrak_et_sa_meute")
## N4 : Monde des Dragons (portail du seuil, lieux, dragons).
func mode_dragons() -> void:
	W.quest.step = P2IntroQuest.DONE; W.day.auto = false
	W.saga.state.set_flag("arc15_termine")
	W.streamer.enabled = false
	W.streamer.load_region("hurlevents")
	await view(Vector3(18, 1.5, 296), -PI / 2, -0.3, 7.0); await shot("n4_01_portail_du_seuil_hurlevents")
	W.saga.use_portal(W.saga.portals[0]); await frames(40)
	var R: RegionNode = W.streamer.loaded["dragons"]
	for s in [["n4_02_arrivee_ysgarath", Vector3(-214, 0, 300), PI * 0.5, -0.3, 9.0], ["n4_03_vue_haute", Vector3(-240, 0, 295), PI * 0.5, -0.75, 26.0],
			["n4_04_nids_clan_du_silence", Vector3(-280, 0, 274), PI * 0.8, -0.4, 12.0], ["n4_05_salle_des_chants", Vector3(-252, 0, 272), 0.0, -0.4, 10.0],
			["n4_06_aire_de_la_revelation", Vector3(-254, 0, 318), PI, -0.45, 14.0], ["n4_07_lieu_de_memoire", Vector3(-298, 0, 336), PI, -0.35, 10.0],
			["n4_08_passage_ancien", Vector3(-300, 0, 298), PI * 0.5, -0.35, 9.0]]:
		var p: Vector3 = s[1]; p.y = R.height(p.x, p.z) + 0.3
		await view(p, s[2], s[3], s[4]); await shot(s[0])
