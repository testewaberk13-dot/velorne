# P2-07 : sauvegarde et reprise de Brumeval — position, PV, Mana, Endurance, niveau, arme, sorts, magie innée,
# quête en cours, réglages ; Continuer / Nouvelle partie ; compatibilité vel_td_save_v1.
extends GutTest

const PATH := "user://test_p2_07_save.json"

func _world() -> BrumevalWorld:
	var W: BrumevalWorld = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W)
	await wait_physics_frames(20)
	W.save_sys.path = PATH
	return W

func after_each():
	if FileAccess.file_exists(PATH): DirAccess.remove_absolute(ProjectSettings.globalize_path(PATH))

func test_sauver_et_reprendre_la_partie():
	var W := await _world()
	W.quest.accept(); W.set_magic("poison", 2); W.quest.step = 3
	W.main_quest_accepted = false
	W.hero.global_position = Vector3(40.5, 0.3, 60.25); W.hero.velocity = Vector3.ZERO
	W.hero.health.value = 61.0; W.bridge.caster.mp = 33.0; W.hero.stamina = 47.0
	W.hero.xp = 250; W.hero.gold = 77; W.hero.weapons.equip("lance"); W.hero.selected_spell = 4
	W.cam.sensitivity = 0.0042
	await wait_physics_frames(2)
	var pos := W.hero.global_position
	assert_true(W.save_sys.save(), "écriture de la sauvegarde")
	var d = JSON.parse_string(FileAccess.get_file_as_string(PATH))
	assert_eq(d.key, "vel_td_save_v1"); assert_eq(d.godot_phase, "P2")
	assert_almost_eq(float(d.x), pos.x * 32.0, 0.01); assert_eq(int(d.lvl), 3)
	assert_eq(d.magic, "poison"); assert_eq(int(d.quests.intro), 2)
	# nouvelle session
	var W2 := await _world()
	assert_eq(W2.quest.step, 0); assert_eq(W2.magic, "")
	assert_true(W2.save_sys.load_save(), "lecture")
	await wait_physics_frames(1)
	assert_almost_eq(W2.hero.global_position.x, pos.x, 0.05); assert_almost_eq(W2.hero.global_position.z, pos.z, 0.05)
	assert_almost_eq(W2.hero.health.value, 61.0, 0.5); assert_almost_eq(W2.bridge.caster.mp, 33.0, 0.5)
	assert_almost_eq(W2.hero.stamina, float(d.sta), 1.0, "endurance sauvegardée")
	assert_eq(W2.hero.xp, 250); assert_eq(W2.hero.gold, 77)
	assert_eq(W2.hero.weapons.current, "lance"); assert_eq(W2.hero.selected_spell, 4)
	assert_eq(W2.magic, "poison"); assert_eq(W2.magic_tier, 2)
	assert_true(W2.quest.accepted); assert_eq(W2.quest.step, 3, "quête reprise à « Parler à Kaelen »")
	assert_true(W2.npc("kaelen").marker.visible, "repère restauré")
	assert_almost_eq(W2.cam.sensitivity, 0.0042, 0.00001, "réglage de sensibilité")

func test_initiation_en_cours_reprise():
	var W := await _world()
	W.quest.accept(); W.set_magic("feu", 1); W.quest.step = 3; W.quest.start_trial()
	W.quest.dummies[0].target.dead = true; await wait_physics_frames(3)
	assert_eq(W.quest.trial_left, 2)
	W.save_sys.save()
	var W2 := await _world()
	W2.save_sys.load_save(); await wait_physics_frames(2)
	assert_eq(W2.quest.step, 4); assert_eq(W2.quest.trial_left, 2)
	var alive := 0
	for e in W2.quest.dummies:
		if is_instance_valid(e) and not e.is_queued_for_deletion(): alive += 1
	assert_eq(alive, 2, "2 mannequins restants")

func test_avant_le_rituel_la_magie_est_nulle():
	var W := await _world()
	var d := W.save_sys.snapshot()
	assert_eq(d.magic, null, "comme jeu3d : pas de magie avant le Magic Spin")
	assert_eq(int(d.quests.intro), 0)

func test_sauvegarde_au_format_web_sans_etat_godot():
	var W := await _world()
	var f := FileAccess.open(PATH, FileAccess.WRITE)
	f.store_string(JSON.stringify({"key": "vel_td_save_v1", "x": 1536.0, "y": 1920.0, "hp": 80, "mp": 20, "xp": 120, "gold": 5,
		"style": "epee", "magic": "glace", "quests": {"intro": 5, "main": 1}})); f.close()
	assert_true(W.save_sys.load_save())
	assert_almost_eq(W.hero.global_position.x, 48.0, 0.01); assert_almost_eq(W.hero.global_position.z, 60.0, 0.01)
	assert_eq(W.magic, "glace"); assert_true(W.quest.is_done()); assert_true(W.main_quest_accepted)

func test_nouvelle_partie_et_menu():
	var W := await _world()
	W.save_sys.save(); assert_true(W.save_sys.has_save())
	assert_eq(W.save_sys.title, "Vélorne — Brumeval")
	W.save_sys.delete_save()   # « Nouvelle partie »
	assert_false(W.save_sys.has_save())
	assert_eq(W.save_path(), "user://velorne_brumeval_save.json", "fichier distinct de la Phase 1")
