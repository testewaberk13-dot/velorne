# N4 : région « Monde des Dragons » (arc 16) — données, chargement, PNJ dragons, portail du seuil, quêtes sur place.
extends GutTest

var W: BrumevalWorld

func before_each():
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W); await wait_physics_frames(20)
	W.day.auto = false; W.quest.step = P2IntroQuest.DONE
	W.hero.health.max_value = 1e9; W.hero.health.value = 1e9

func test_region_declaree_hors_carte():
	assert_true(RegionNode.available("dragons"))
	var r: Dictionary = W.regions.regions_database.get("dragons", {})
	assert_false(r.is_empty(), "région connue du gestionnaire")
	assert_true(r.hors_carte, "hors de la carte du monde")
	for id in W.regions.regions_database:
		if id != "dragons": assert_false((W.regions.regions_database[id].rect as Rect2).intersects(r.rect), "ne chevauche pas " + id)
	assert_eq(W.regions.region_at(Vector2(-250, 300)), "dragons")
	assert_eq(str(W.regions.zone_at(Vector2(-250, 300)).get("name", "")), "Monde des Dragons", "bannière de zone")

func test_chargement_lieux_pnj_decors():
	W.streamer.enabled = false
	var R := W.streamer.load_region("dragons")
	assert_not_null(R); if R == null: return
	assert_not_null(R.get_node_or_null("sol"), "sol maillé"); assert_gt(R.instances, 200, "décors posés")
	for k in R.R.lieux:
		if k == "lac": continue
		var L: Dictionary = R.R.lieux[k]
		assert_true(R.is_reachable(float(L.x), float(L.y)), "%s atteignable" % L.n)
	assert_eq(R.npcs.size(), 5, "cinq dragons qui parlent")
	for n in R.npcs:
		assert_eq(n.role, "dragon"); assert_not_null(n.get_node_or_null("Dragon"), "%s : silhouette de dragon" % n.npc_name)
	var deco: DragonDecor = R.get_node("objets")
	assert_eq(deco.flyers.size(), 3, "dragons en vol (routes aériennes)")
	var p0: Vector3 = deco.flyers[0].node.position
	await wait_physics_frames(30)
	assert_ne(deco.flyers[0].node.position, p0, "ils volent")
	assert_true(W.in_safe_zone(Vector3(-210, 0, 295)), "le seuil est un refuge")

func test_portail_du_seuil_aller_retour():
	var hz := Vector3(12, 0, 294)
	W.hero.global_position = Vector3(30, W.ground_y(30, 300) + 1.0, 300)
	await wait_physics_frames(60)
	assert_true(W.streamer.loaded.has("hurlevents"), "Hurlevents chargé")
	W.hero.global_position = Vector3(hz.x, W.streamer.height(hz.x, hz.z) + 0.3, hz.z)
	await wait_physics_frames(30)
	assert_false(W.streamer.loaded.has("dragons"), "seuil fermé avant la fin de l'arc 15")
	W.saga.state.set_flag("arc15_termine")
	W.hero.global_position = Vector3(hz.x + 0.5, W.streamer.height(hz.x, hz.z) + 0.3, hz.z)
	await wait_physics_frames(40)
	assert_true(W.streamer.loaded.has("dragons"), "Monde des Dragons chargé")
	assert_eq(W.regions.region_at(Vector2(W.hero.global_position.x, W.hero.global_position.z)), "dragons", "héros de l'autre côté du seuil")
	await wait_physics_frames(90)
	var R: RegionNode = W.streamer.loaded["dragons"]
	var hp := W.hero.global_position
	assert_lt(absf(hp.y - R.height(hp.x, hp.z)), 0.6, "debout sur le sol (pas de chute)")
	assert_true(W.saga.state.has_flag("portail_seuil_aller"))
	# retour
	W.hero.global_position = Vector3(-205, R.height(-205, 295) + 0.3, 295)
	await wait_physics_frames(40)
	assert_eq(W.regions.region_at(Vector2(W.hero.global_position.x, W.hero.global_position.z)), "hurlevents", "retour à Hurlevents")

func test_arc16_se_joue_sur_place():
	var sg := W.saga
	for f in ["arc15_termine", "freres_mission"]: sg.state.set_flag(f)
	W.streamer.enabled = false
	var R := W.streamer.load_region("dragons")
	var ys: P2Npc = null; var gt: P2Npc = null
	for n in R.npcs:
		if n.npc_name.begins_with("Ysgarath"): ys = n
		if n.npc_name == "Gardien du territoire": gt = n
	assert_not_null(ys); assert_not_null(gt)
	# Ysgarath propose l'arc sur place
	W.talk_to(ys); var i := 0
	while W.ui.is_open and i < 10: W.ui.choose(0); i += 1
	if not sg.state.is_active("a16_seuil"): sg.quests.start("a16_seuil")
	W.hero.global_position = Vector3(-212, R.height(-212, 295) + 0.3, 295)
	await wait_physics_frames(30)
	i = 0
	while W.ui.is_open and i < 10: W.ui.choose(0); i += 1
	assert_eq(sg.state.quest_step("a16_seuil"), 1, "arrivée vue (premier regard)")
	W.talk_to(ys); i = 0
	while W.ui.is_open and i < 10: W.ui.choose(0); i += 1
	W.talk_to(gt); i = 0
	while W.ui.is_open and i < 10: W.ui.choose(0); i += 1
	assert_true(sg.state.is_done("a16_seuil"), "Ysgarath puis le Gardien : premier regard terminé")
	assert_true(sg.quests.available("dr_tharzul"), "Ysgarath confie son dernier frère")
	assert_true("dr_tharzul" in sg.quests.offers_for(sg.npc_ids(ys)), "proposée par Ysgarath")
	assert_false(sg.quests.available("a16_clans"), "les clans attendent Tharz'ul")
