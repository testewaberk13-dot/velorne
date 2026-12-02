# P10 : mines explorables — 3 niveaux, 2 chemins, refuge, raccourci, gabarits, paroi, filons, ascenseur x1 et x10,
# étais, lanterne, aucune zone sans sortie, état sauvegardé.
extends GutTest

const PATH := "user://test_p10.json"
var W: BrumevalWorld

func before_each():
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W); await wait_physics_frames(20)
	W.day.auto = false; W.quest.step = P2IntroQuest.DONE; W.save_sys.path = PATH
	W.streamer.enabled = false
	for id in ["mines", "monts", "lave"]: W.streamer.load_region(id)

func after_each():
	Engine.time_scale = 1.0
	if FileAccess.file_exists(PATH): DirAccess.remove_absolute(ProjectSettings.globalize_path(PATH))

func test_trois_mines_structure():
	for id in ["mines", "monts", "lave"]:
		assert_true(W.mine_mgr.portals.has(id), id + " : entrée en surface")
		var m := W.mine_mgr.mine(id)
		assert_eq(m.rooms.size(), MineLevel.COLS * MineLevel.ROWS * MineLevel.LEVELS, "3 niveaux")
		assert_eq(m.reachable_from_entry(), m.rooms.size(), "aucune zone sans sortie")
		assert_gte(m.paths_entry_to_bottom(), 2, "au moins 2 chemins vers le fond")
		assert_eq(m.rooms[Vector3i(0, 0, 0)].template, "refuge"); assert_eq(m.rooms[Vector3i(3, 2, 2)].template, "alpha")
		assert_true(m.links.any(func(l): return l[2] == "raccourci"), "raccourci du fond vers l'entrée")
		var used := {}
		for k in m.rooms: used[m.rooms[k].template] = true
		assert_gte(used.size(), 5, "au moins 5 gabarits")
		for a in m.rooms:
			for b in m.rooms[a].links:
				var t: String = m.rooms[a].template
				if t not in ["refuge", "alpha", "secrete", "puits"]: assert_ne(m.rooms[b].template, t, "jamais deux salles identiques à la suite")

func test_entree_refuge_sur_et_sortie():
	var p: Vector3 = W.mine_mgr.portals.mines.surface.global_position
	W.hero.global_position = p + Vector3(0, 0.3, 1.0); await wait_physics_frames(2)
	assert_true(W.mine_mgr.action()); assert_eq(W.mine_mgr.inside, "mines")
	await wait_physics_frames(30)
	assert_true(W.in_safe_zone(W.hero.global_position), "refuge : zone sûre")
	assert_gt(W.hero.global_position.y, MineLevel.DEPTH - 2.0, "le héros tient sur le sol de la mine")
	var m := W.mine_mgr.mine("mines")
	for e in m.get_children().filter(func(c): return c is P1Enemy): assert_false(W.in_safe_zone(e.global_position))
	W.hero.global_position = W.mine_mgr.portals.mines.exit.global_position + Vector3(0, 0.3, 0)
	assert_true(W.mine_mgr.action()); assert_eq(W.mine_mgr.inside, "")

func test_paroi_brisee_reste_brisee():
	var m := W.mine_mgr.mine("mines")
	assert_false(m.break_wall("paroi_secrete", "epee"), "il faut une masse ou un explosif")
	assert_true(m.break_wall("paroi_secrete", "masse"))
	assert_true(W.hidden.access_open("hid_pioche_eclat"), "la salle secrète ouvre l'accès à la Pioche-Éclat")
	assert_true(W.save_sys.save())
	W.mine_mgr.mines.clear(); m.queue_free()
	W.save_sys.load_save()
	assert_true(W.mine_mgr.mine("mines").cracked.paroi_secrete.broken, "paroi brisée après chargement")

func test_filon_reapparait():
	var m := W.mine_mgr.mine("monts"); var n: MiningNode = m.nodes[0]
	n.hit(0, 1); assert_false(n.is_depleted(), "outil trop faible")
	for i in n.hits_to_mine: n.hit(5, 1)
	assert_true(n.is_depleted())
	n.on_day(2); assert_true(n.is_depleted()); n.on_day(4); assert_false(n.is_depleted(), "réapparu après 3 jours de jeu")

func _ride_elevator(scale: float) -> bool:
	var m := W.mine_mgr.mine("mines")
	Engine.time_scale = scale
	W.hero.global_position = m.elevator.global_position + Vector3(0, 0.8, 0); W.hero.velocity = Vector3.ZERO
	await wait_physics_frames(10)   # le héros se pose sur la plateforme
	var ok := true
	for i in 120:
		await wait_physics_frames(1)
		m.step(1.0 / 60.0 * scale, true)
		var dy: float = W.hero.global_position.y - m.elevator.global_position.y
		var dxz := Vector2(W.hero.global_position.x - m.elevator.global_position.x, W.hero.global_position.z - m.elevator.global_position.z).length()
		if dy < -0.8 or dxz > 2.0: ok = false; gut.p("décroché : dy %.2f dxz %.2f image %d" % [dy, dxz, i]); break
	Engine.time_scale = 1.0
	return ok

func test_ascenseur_x1_et_x10():
	assert_true(await _ride_elevator(1.0), "le joueur reste sur l'ascenseur (x1)")
	assert_true(await _ride_elevator(10.0), "le joueur reste sur l'ascenseur (x10)")

func test_etai_et_lanterne():
	var m := W.mine_mgr.mine("monts")
	var id: String = m.props.keys()[0]
	m.props[id].broken = true; assert_true(m.repair_prop(id)); assert_true(m.props[id].repaired)
	assert_true(W.save_sys.save()); W.mine_mgr.mines.clear(); W.save_sys.load_save()
	assert_true(W.mine_mgr.mine("monts").props[id].repaired, "étai réparé reste réparé")
	var mm := W.mine_mgr.mine("monts"); mm.oil = 100.0
	mm.step(10.0, true); assert_lt(mm.oil, 100.0, "l'huile baisse dans la mine")
	mm.refill_oil(); assert_eq(mm.oil, 100.0)
	mm.oil = 0.0; mm.torch = 0.0
	var dark_room := Vector3i(1, 2, 1)
	assert_gt(mm.darkness_at(dark_room), 1); mm.assist_vision = true; assert_lte(mm.darkness_at(dark_room), 1, "vision de mine")
	assert_lte(mm.darkness_at(dark_room), 3, "jamais totalement illisible")

func test_eboulement_signale_et_leviers():
	var m := W.mine_mgr.mine("lave")
	m.start_rockfall(W.hero.global_position)
	assert_string_contains("\n".join(W.hud._lines), "craquements", "signal avant la chute")
	assert_gt(float(m.rockfall.t), 2.0, "2 à 3 s pour s'écarter")
	m.lever(0); m.lever(1); m.lever(2); assert_false(W.hidden.access_open("hid_dague_sceaux"), "mauvais ordre")
	for i in m.lever_order: m.lever(i)
	assert_true(W.hidden.access_open("hid_dague_sceaux"), "bon ordre : salle secrète des Cavernes de Lave")
