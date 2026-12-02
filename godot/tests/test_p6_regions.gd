# P6 : les 20 autres régions de jeu3d exportées, chargées en continu autour de Brumeval.
extends GutTest

var W: BrumevalWorld

func before_each():
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W); await wait_physics_frames(20)
	W.day.auto = false; W.quest.step = P2IntroQuest.DONE

func test_vingt_regions_chargeables():
	W.streamer.enabled = false
	var n := 0
	for id in W.regions.regions_database:
		if id == "forest" or W.regions.regions_database[id].get("hors_carte", false): continue   # régions propres à Godot : test_n04
		assert_true(RegionNode.available(id), id)
		var r := W.streamer.load_region(id)
		assert_not_null(r, id); if r == null: continue
		n += 1
		assert_gt(r.instances, 1000, id + " : décors kit3d")
		assert_gt(r.enemies.size(), 2, id + " : monstres"); assert_not_null(r.boss, id + " : boss de la région")
		for e in r.enemies + [r.boss]:
			assert_false(W.in_safe_zone(e.global_position), id + " : aucun monstre en zone sûre")
			assert_true(r.covers(e.global_position.x, e.global_position.z), id + " : monstre dans sa région")
		assert_lt(int(r.get_meta("load_ms")), 3000, id + " : chargement")
		W.streamer.unload_region(id)
	assert_eq(n, 20)

func test_passage_vers_le_marais_ouvert():
	W.hero.global_position = Vector3(48, W.ground_y(48, 71.0) + 0.3, 71.0); await wait_physics_frames(40)
	assert_true(W.streamer.loaded.has("marais"), "le Marais se charge à la sortie sud")
	assert_true("marais" in W.regions.built)
	W.cam.yaw = PI
	Input.action_press("p1_forward"); await wait_physics_frames(150); Input.action_release("p1_forward")
	assert_gt(W.hero.global_position.z, 75.0, "on entre dans le Marais par la route (z = %.1f)" % W.hero.global_position.z)
	assert_false("Passage vers Marais" in "\n".join(W.hud._lines), "plus de message « région pas construite »")
	await wait_physics_frames(5)
	assert_eq(W.regions.current_region_id, "marais")

func test_zone_sure_de_vasebourg():
	assert_true(W.in_safe_zone(Vector3(48, 0, 87)), "Vasebourg (zone sûre de jeu3d)")
	assert_eq(W.v4.blocked(130 - W.v4.OX, 30 - W.v4.OZ, 0.3), "bord", "désert pas encore chargé")
	W.streamer.load_region("desert")
	assert_ne(W.v4.blocked(113 - W.v4.OX, 37 - W.v4.OZ, 0.3), "bord", "désert chargé : sa grille répond")

func test_dechargement_loin():
	W.streamer.load_region("desert"); await wait_physics_frames(2)
	W.hero.global_position = Vector3(20, W.ground_y(20, 50) + 0.3, 50); await wait_physics_frames(40)
	assert_false(W.streamer.loaded.has("desert"), "déchargé à plus de 70 m")

## jeu3d empile des PNJ sur la même case (désert, Plaines d'Or) : ils sont écartés d'au moins 1,5 m.
func test_pnj_de_region_jamais_empiles():
	W.streamer.enabled = false
	var total := 0
	for id in W.regions.regions_database:
		if id == "forest": continue
		var r := W.streamer.load_region(id)
		if r == null: continue
		for i in r.npcs.size():
			for j in range(i + 1, r.npcs.size()):
				var d: float = r.npcs[i].global_position.distance_to(r.npcs[j].global_position)
				assert_gte(d, 1.4, "%s : %s / %s à %.2f m" % [id, r.npcs[i].name, r.npcs[j].name, d])
				total += 1
		W.streamer.unload_region(id)
	assert_gt(total, 20, "paires de PNJ comparées : %d" % total)
