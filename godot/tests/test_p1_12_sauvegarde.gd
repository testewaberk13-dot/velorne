# P1-12 : sauvegarde — position, PV, Mana, Endurance, niveau, XP, arme, sorts, réglages ; fermer puis rouvrir
# la scène restaure l'état ; structure alignée sur vel_td_save_v1 ; Continuer / Nouvelle partie.
extends GutTest

const PATH := "user://test_p1_12_save.json"

func _scene() -> Phase1World:
	var W: Phase1World = load("res://scenes/phase1/phase1_core.tscn").instantiate()
	add_child(W)
	W.save_sys.path = PATH
	for m in W.mobs: m.chase = false
	return W

func after_all():
	if FileAccess.file_exists(PATH): DirAccess.remove_absolute(ProjectSettings.globalize_path(PATH))

func test_fermer_puis_rouvrir_restaure_l_etat():
	var W := _scene(); await wait_physics_frames(10)
	W.hero.global_position = Vector3(5, 0.05, -3); W.hero.health.value = 63; W.bridge.caster.mp = 77
	W.hero.stamina = 41; W.hero.xp = 250; W.hero.gold = 90; W.hero.kills = 4
	W.hero.weapons.equip("dagues"); W.hero.selected_spell = 6; W.cam.sensitivity = 0.005
	W.hero.health.regen = 0.0; W.hero.stamina_c.regen = 0.0; W.hero.mana.regen = 0.0
	assert_true(W.save_sys.save())
	W.queue_free(); await wait_frames(2)
	var W2 := _scene(); await wait_physics_frames(5)
	W2.hero.health.regen = 0.0; W2.hero.stamina_c.regen = 0.0; W2.hero.mana.regen = 0.0
	assert_true(W2.save_sys.load_save())
	assert_almost_eq(W2.hero.global_position.x, 5.0, 0.01); assert_almost_eq(W2.hero.global_position.z, -3.0, 0.01)
	assert_eq(W2.hero.hp, 63.0); assert_almost_eq(W2.bridge.caster.mp, 77.0, 0.01); assert_almost_eq(W2.hero.stamina, 41.0, 0.01)
	assert_eq(W2.hero.xp, 250); assert_eq(W2.hero.gold, 90); assert_eq(W2.hero.kills, 4)
	assert_eq(W2.hero.weapons.current, "dagues"); assert_eq(W2.hero.selected_spell, 6)
	assert_eq(W2.cam.sensitivity, 0.005, "réglages")
	W2.queue_free()

func test_structure_compatible_vel_td_save_v1():
	var W := _scene(); await wait_physics_frames(5)
	W.hero.global_position = Vector3(2, 0.05, 1)
	var d := W.save_sys.snapshot()
	assert_eq(d.key, "vel_td_save_v1")
	for k in ["x", "y", "lvl", "xp", "gold", "kills", "hp", "mp", "ult", "style", "magic", "spells"]:
		assert_true(d.has(k), "champ du format web : %s" % k)
	assert_almost_eq(float(d.x), 64.0, 0.1, "x en pixels du jeu web (32 px = 1 m)")
	assert_eq(d.spells.size(), 10, "10 sorts de Feu débloqués")
	W.queue_free()

func test_nouvelle_partie_efface_la_sauvegarde():
	var W := _scene(); await wait_physics_frames(5)
	W.save_sys.save(); assert_true(W.save_sys.has_save())
	var menu := SaveSystem.StartMenu.new(W.save_sys); W.add_child(menu)
	await wait_frames(2)
	assert_true(get_tree().paused, "le menu met le jeu en pause")
	menu._choose(false)
	assert_false(get_tree().paused); assert_false(W.save_sys.has_save(), "Nouvelle partie : sauvegarde effacée")
	W.queue_free()
