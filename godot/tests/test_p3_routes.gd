# P3 : routes du jeu (chemins de jeu3d + chemins du village pilote), graphe, itinéraires, poteaux, carte, assistance.
extends GutTest

var RM: RegionManager
var RN: RoadNetwork

func before_all():
	RM = RegionManager.new(); RM.load_data()
	RN = RoadNetwork.new().load_data(RM)

func after_all(): RM.free()

func test_routes_lues_dans_jeu3d():
	assert_eq(RN.roads.size(), 39, "chemins du monde (coupés au rectangle du village pilote) + 6 chemins du village pilote")
	var v4 := RN.roads.filter(func(r): return r.layer == "village_pilote")
	assert_eq(v4.size(), 6)
	assert_true(v4.any(func(r): return r.label == "route du sud"))
	for r in RN.roads: assert_true(str(r.src).begins_with("js/") or str(r.src).begins_with("assets/demo/v4/"), "source : " + str(r.src))

func test_itineraires_par_la_route():
	var r := RN.route(Vector2(48, 66), Vector2(48, 89))   # Brumeval → Vasebourg (marais)
	assert_gt(r.size(), 4); assert_lt(RN.route_length(r), 40.0, "route du sud puis route du marais")
	assert_true(RN.connected(Vector2(48, 66), Vector2(18, 14)), "Brumeval → cimetière par le sentier de la cascade")
	var d := RN.route(Vector2(48, 66), Vector2(113, 37))
	assert_gt(RN.route_length(d), Vector2(48, 66).distance_to(Vector2(113, 37)), "plus long qu'à vol d'oiseau")
	for q in d: assert_true(RN.distance_to_road(q) < 1.0 or q == d[0] or q == d[d.size() - 1], "chaque étape est sur une route")

func test_lieux_sans_route():
	assert_false(RN.connected(Vector2(48, 66), Vector2(48, 9)), "dans jeu3d, la clairière du chef n'a qu'un bout de chemin isolé")
	assert_eq(RN.route(Vector2(48, 66), Vector2(48, 9)).size(), 2, "itinéraire direct à travers la nature")

func test_sur_la_route():
	assert_true(RN.on_road(Vector2(48, 67)), "route du sud du village pilote")
	assert_true(RN.on_road(Vector2(48, 80)), "route du marais")
	assert_false(RN.on_road(Vector2(30, 50)))

func test_panneaux_des_croisements():
	var js := RN.junctions(Rect2(0, 0, 96, 72))
	assert_gt(js.size(), 0)
	for j in js:
		for s in RN.signs_at(j):
			assert_true(RN.landmarks.any(func(l): return l.name == s.name), "nom tiré du code de jeu3d : " + s.name)
			assert_gt(s.dist, 0.0)

func _world() -> BrumevalWorld:
	var W: BrumevalWorld = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W); await wait_physics_frames(20); W.day.auto = false
	return W

func test_monde_poteaux_carte_et_guide():
	var W := await _world()
	assert_not_null(W.roads); assert_eq(W.world_map.roads, W.roads)
	assert_gt(W.signposts.size(), 0, "au moins un poteau indicateur dans la forêt")
	for sp in W.signposts:
		var p := Vector2(sp.global_position.x, sp.global_position.z)
		assert_gt(W.roads.distance_to_road(p), 0.9, "poteau au bord du chemin, pas dessus")
		assert_false(W.v4.blocked(p.x - W.v4.OX, p.y - W.v4.OZ, 0.1) == "bord")
	W.quest.step = P2IntroQuest.DONE; W.road_guide = true
	W.hero.global_position = Vector3(92, W.ground_y(92, 8) + 0.3, 8); await wait_physics_frames(4)
	assert_string_contains("\n".join(W.hud._lines), "Route la plus proche", "option d'assistance : direction de la route")
