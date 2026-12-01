# B-06 : sauvegarde du village pilote (G.flags.bru) et des missions (G.flags.narr), compatible vel_td_save_v1 ;
# collisions du village pilote ; points d'apparition ; zone sûre.
extends GutTest

const PATH := "user://test_b06_save.json"

func _world() -> BrumevalWorld:
	var W: BrumevalWorld = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W); await wait_physics_frames(20)
	W.save_sys.path = PATH; W.day.auto = false
	return W

func after_each():
	if FileAccess.file_exists(PATH): DirAccess.remove_absolute(ProjectSettings.globalize_path(PATH))

func test_village_et_missions_survivent_au_rechargement():
	var W := await _world()
	W.quest.step = P2IntroQuest.DONE; W.main_quest_accepted = true
	var L := W.bru_life
	for id in ["chat", "initiales", "grotte", "bibliotheque"]: L.discover(id)
	W.bru.items["cle_aube"] = 1; W.bru.flags["torven_lettre"] = 1; L.check_evolution()
	assert_eq(int(W.bru.repair), 1); assert_true(bool(W.bru.fete))
	W.narr.start_mission("q001"); W.narr.advance("q001"); W.narr.add_clue("brume_187", "test")
	W.inventory["herbe"] = 2; W.day.set_hour(18.5)
	assert_true(W.save_sys.save())
	var d = JSON.parse_string(FileAccess.get_file_as_string(PATH))
	assert_eq(d.key, "vel_td_save_v1"); assert_true(d.flags.has("bru") and d.flags.has("narr"), "G.flags.bru et G.flags.narr, comme jeu3d")
	assert_eq(d.flags.bru.found.size(), 4)
	var W2 := await _world()
	assert_eq(W2.bru.found.size(), 0)
	assert_true(W2.save_sys.load_save()); await wait_physics_frames(3)
	assert_eq(W2.bru.found.size(), 4, "secrets trouvés"); assert_true(W2.bru.items.has("cle_aube"))
	assert_eq(int(W2.bru.repair), 1, "réparation en cours"); assert_true(W2.bru_life.specials.ab_echafaudage.visible, "échafaudage restauré")
	assert_true(W2.bru_life.specials.fete.visible, "fête du soir (18 h 30)")
	assert_eq(W2.bru_life.bookcase_target, 1.0, "bibliothèque ouverte"); assert_true(W2.bru_life.statue_awake(), "yeux de la statue")
	assert_eq(W2.narr.narrStep("q001"), 1, "mission en cours, à la bonne étape"); assert_true(W2.narr.narrClue("brume_187"))
	assert_eq(int(W2.inventory.herbe), 2)
	assert_eq(str(W2.npc("torven").vdef.sched_now[1][1]), "ab_atelier", "Torven travaille à la maison des Vey (routine restaurée)")

func test_sauvegarde_web_sans_etat_du_village():
	var W := await _world()
	var f := FileAccess.open(PATH, FileAccess.WRITE)
	f.store_string(JSON.stringify({"key": "vel_td_save_v1", "x": 1552.0, "y": 2112.0, "hp": 90, "mp": 30, "xp": 0, "gold": 0, "style": "epee", "magic": null, "quests": {"intro": 0, "main": 0}})); f.close()
	assert_true(W.save_sys.load_save())
	assert_eq(W.bru.found.size(), 0); assert_eq(W.narr.N.m.size(), 0, "aucun état : village et missions vierges")

func test_points_d_apparition_et_zone_sure():
	var W := await _world()
	var total := 0
	for sp in W.D.spawns: total += int(sp.n)
	assert_eq(W.wild.size(), total, "13 points d'apparition de jeu3d")
	for e in W.wild:
		var lx := e.spawn_point.x - W.v4.OX; var lz := e.spawn_point.z - W.v4.OZ   # point d'apparition (avant patrouille)
		assert_false(W.in_safe_zone(e.spawn_point), e.name + " hors zone sûre")
		assert_false(W.v4.in_v4(lx, lz), e.name + " hors du village pilote")
		assert_true(W.v4.reachable(lx, lz), e.name + " atteignable")
