# P12 : alphas qui commandent des meutes — désorganisation à la mort, territoire, zone sûre, pas de retour après
# chargement, attaques jamais répétées plus de 2 fois, aura, signal interruptible, renforts.
extends GutTest

const PATH := "user://test_p12.json"
var W: BrumevalWorld

func before_each():
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W); await wait_physics_frames(20)
	W.day.auto = false; W.quest.step = P2IntroQuest.DONE; W.save_sys.path = PATH; W.streamer.enabled = false

func after_each():
	if FileAccess.file_exists(PATH): DirAccess.remove_absolute(ProjectSettings.globalize_path(PATH))

func _alpha(id := "gorrak") -> PackAlpha:
	if id == "gorrak": W.streamer.load_region("monts")
	elif id == "mere_grisebrume": W.streamer.load_region("marais")
	return W.alpha_mgr.alphas.get(id)

func test_alphas_places():
	var g := _alpha("gorrak"); assert_not_null(g)
	assert_eq(g.members_alive().size(), 5, "meute de loups des montagnes")
	assert_false(W.in_safe_zone(g.node.global_position), "jamais en zone sûre")
	for e in g.members_alive(): assert_false(W.in_safe_zone(e.global_position))
	assert_not_null(W.alpha_mgr.alphas.get("cerf_cendre"), "Grand Cerf Cendré dans Sylvemousse")
	assert_true(W.alpha_mgr.alphas.cerf_cendre.territory.has_point(W.alpha_mgr.alphas.cerf_cendre.lair))
	assert_false(W.village.has_point(W.alpha_mgr.alphas.cerf_cendre.lair), "hors de la zone de Brumeval")

func test_mort_de_l_alpha_desorganise_la_meute():
	var g := _alpha()
	g.node.target.hp = 0.0; g.node.target.dead = true; await wait_physics_frames(3)
	assert_true(g.disorganized); assert_true(W.alphas_dead.has("gorrak"))
	for e in g.members_alive(): assert_lt(e.ai.aggro.detect, 3.0, "chaque membre désorganisé")
	assert_true(W.hidden.access_open("hid_lance_gardienne"), "la Lance-Gardienne est libérée")
	assert_eq(int(W.inventory.get("trophee_gorrak", 0)), 1, "trophée")

func test_alpha_reste_dans_son_territoire():
	var g := _alpha()
	g.node.global_position = Vector3(g.territory.end.x + 20, g.node.global_position.y, g.territory.end.y + 20)
	g.step(0.1)
	assert_true(g.territory.grow(0.01).has_point(Vector2(g.node.global_position.x, g.node.global_position.z)))

func test_attaques_jamais_trois_fois_de_suite():
	var g := _alpha(); g.phase = 2
	var seq: Array = []
	for i in 300: seq.append(g.next_attack())
	for i in range(2, seq.size()): assert_false(seq[i] == seq[i - 1] and seq[i] == seq[i - 2], "pas 3 fois la même")
	assert_gte((g.D.attacks as Array).size(), 5)

func test_signal_renforts_et_interruption():
	var g := _alpha()
	g.start_signal(); assert_true(g.interrupt_signal(), "signal interruptible")
	var m0 := g.members_alive().size()
	g.members_alive()[0].target.dead = true; g.members_alive()[0].target.dead = true
	g.start_signal(); g.step(2.1)
	assert_eq(g.order, "RENFORTS"); assert_gt(g.members_alive().size(), m0 - 2, "renforts arrivés")
	var near: P1Enemy = g.members_alive()[0]; near.global_position = g.node.global_position + Vector3(1, 0, 0)
	assert_gt(g.aura_bonus(near), 0.2, "aura forte près de l'alpha")
	near.global_position = g.node.global_position + Vector3(20, 0, 0); assert_eq(g.aura_bonus(near), 0.0, "s'estompe avec la distance")

func test_pas_de_meute_en_zone_sure():
	var g := _alpha()
	W.hero.global_position = Vector3(48, 0.5, 60); g.step(0.1)
	assert_eq(g.order, "RETRAITE")

func test_alpha_vaincu_ne_revient_pas():
	var g := _alpha()
	g.die(); assert_true(W.save_sys.save())
	W.alphas_dead.clear(); W.save_sys.load_save()
	assert_true(W.alphas_dead.has("gorrak"))
	W.alpha_mgr.alphas.erase("gorrak"); W.streamer.unload_region("monts"); W.streamer.load_region("monts")
	var g2: PackAlpha = W.alpha_mgr.alphas.gorrak
	assert_null(g2.node, "l'alpha ne réapparaît pas"); assert_gt(g2.members_alive().size(), 0, "meute reconstituée, plus faible")
	assert_lt(g2.members_alive().size(), 5)

func test_mere_grisebrume_fait_avancer_la_quete():
	var g := _alpha("mere_grisebrume"); assert_not_null(g)
	W.rquests.accept("m_grisebrume"); g.die()
	assert_eq(int(W.rquests.state.m_grisebrume.step), 1)

func test_roi_des_recifs_alpha_marin():
	var vol: Node3D = W.ocean._build_site("cimetiere_coques")
	var a := W.alpha_mgr.spawn_at("roi_recifs", vol.global_position + Vector3(0, 0.2, 30), vol)
	assert_true(a.D.marine); assert_eq(a.members_alive().size(), 5)
	assert_true(W.ocean.pockets.cimetiere_coques.size() > 0, "poche d'air pour le combat sous l'eau")
	var seq: Array = []
	for i in 100: seq.append(a.next_attack())
	assert_true(seq.has("charge_du_fond"))
