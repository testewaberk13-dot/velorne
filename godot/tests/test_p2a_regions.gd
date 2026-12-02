# P2 (architecture) : RegionManager à partir des données de jeu3d (regions.json), graphe des routes, zones sûres,
# passages vers les régions voisines, bannières, carte du monde, météo (PROPOSITION).
extends GutTest

var RM: RegionManager

func before_each():
	RM = RegionManager.new(); add_child_autofree(RM)

func test_donnees_du_monde_lues_dans_jeu3d():
	var jeu3d := RM.regions_database.keys().filter(func(id): return not RM.regions_database[id].get("hors_carte", false))
	assert_eq(jeu3d.size(), 21, "21 grandes régions dans le code de jeu3d (+ régions propres à Godot hors carte, N4)")
	assert_eq(RM.D.zones.size(), 26, "26 entrées de zones (21 régions + 5 sous-zones)")
	assert_eq(RM.D.safe_zones.size(), 20); assert_eq(RM.D.bosses.size(), 21); assert_eq(RM.D.travel.size(), 21)
	assert_eq(RM.D.passages.size(), 28)
	for id in jeu3d: assert_gt(RM.regions_database[id].boss.size(), 0, "boss dans " + id)

func test_zone_at_comme_jeu3d():
	assert_eq(RM.region_at(Vector2(48, 66)), "forest")
	assert_eq(str(RM.zone_at(Vector2(48, 66)).name), "Village de Brumeval", "sous-zone avant la grande région")
	assert_eq(str(RM.zone_at(Vector2(10, 60)).name), "Forêt de Sylvemousse")
	assert_eq(RM.region_at(Vector2(150, 30)), "desert")

func test_zones_sures_rectangles_et_cercles():
	assert_eq(str(RM.safe_zone_at(Vector2(50, 60)).n), "Brumeval")
	assert_eq(str(RM.safe_zone_at(Vector2(113, 36)).n), "Camp d'Arkhan", "zone circulaire")
	assert_true(RM.safe_zone_at(Vector2(10, 10)).is_empty())

func test_graphe_des_routes_et_porte_de_la_citadelle():
	var r := RM.route("forest", "desert"); assert_eq(r, ["forest", "desert"])
	assert_eq(RM.route("forest", "marais"), ["forest", "marais"])
	assert_eq(RM.route("forest", "citadelle"), [], "porte de la Citadelle fermée : pas de chemin")
	var r2 := RM.route("forest", "citadelle", true)
	assert_gt(r2.size(), 2); assert_eq(r2[-1], "citadelle"); assert_eq(r2[-2], "volcan", "on entre par la porte depuis le volcan")

func test_passages_de_la_foret():
	var e := RM.passage_at(Vector2(96.5, 34)); assert_false(e.is_empty()); assert_true("desert" in [e.a, e.b])
	var s := RM.passage_at(Vector2(48, 72.6)); assert_false(s.is_empty()); assert_true("marais" in [s.a, s.b])
	assert_true(RM.passage_at(Vector2(30, 72.6)).is_empty(), "hors de la largeur du passage")

func test_meteo_proposition_et_assistance():
	RM.check_player_position(Vector2(48, 66))
	assert_true(RM.weather in RM.WEATHER.forest.keys())
	RM.assist_weather = true; RM._pick_weather(true); assert_eq(RM.weather, "clair", "option d'assistance : temps clair")

func _world() -> BrumevalWorld:
	var W: BrumevalWorld = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W); await wait_physics_frames(20); W.day.auto = false
	return W

func test_monde_branche_bannieres_et_carte():
	var W := await _world()
	assert_not_null(W.regions); assert_eq(W.regions.current_region_id, "forest")
	assert_true(W.regions.is_player_safe(), "le héros apparaît dans la zone sûre de Brumeval")
	W.quest.step = P2IntroQuest.DONE   # sinon le garde ramène le héros dans le village
	W.hero.global_position = Vector3(20, W.ground_y(20, 20) + 0.3, 20); await wait_physics_frames(3)
	assert_false(W.regions.is_player_safe())
	assert_string_contains("\n".join(W.hud._lines), "Tu quittes la zone sûre")
	assert_true(W.zone_banner.visible); assert_eq(W.zone_banner.text, "Cimetière oublié", "sous-zone du cimetière (zoneAt de jeu3d)")
	W.world_map.toggle(); assert_true(W.world_map.panel.visible); W.world_map.toggle(); assert_false(W.world_map.panel.visible)

func test_limite_de_region_remplace_le_cercle():
	var W := await _world()
	assert_eq(W.v4.blocked(98.5 - W.v4.OX, 35 - W.v4.OZ, 0.3), "bord", "au-delà du passage du désert : région pas encore construite")
	assert_true(W.v4.in_region(90 - W.v4.OX, 10 - W.v4.OZ), "toute la région de la forêt est jouable (plus de cercle de 70 m)")
	assert_true("berick2" in W.narr.pending_npcs, "Bérick au désert attend la région du désert")

func test_aucun_monstre_hors_de_la_foret_ni_en_zone_sure():
	var W := await _world()
	for e in W.bridge.enemies:
		if not is_instance_valid(e): continue
		var p := Vector2(e.global_position.x, e.global_position.z)
		assert_eq(W.regions.region_at(p), "forest", "monstre dans la région construite")
		assert_false(W.in_safe_zone(e.global_position), "aucun monstre en zone sûre")

func test_seuil_d_une_region_non_construite():
	RM.built = ["forest"]; RM.check_player_position(Vector2(94, 50))
	RM.check_player_position(Vector2(96.8, 35))
	assert_eq(RM.current_region_id, "forest", "la bande de seuil du désert reste dans la forêt tant que le désert n'existe pas")
	assert_eq(str(RM.current_zone.name), "Forêt de Sylvemousse")
