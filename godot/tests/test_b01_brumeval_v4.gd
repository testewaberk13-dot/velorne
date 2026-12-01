# B-01 : Brumeval v4 — terrain sculpté, rivière, pont, étang, cascade, grotte, 12 bâtiments, décors et végétation,
# collisions du village pilote ; données exportées de jeu3d (assets/demo/v4, lecture seule).
extends GutTest

var W: BrumevalWorld

func before_each():
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W)
	await wait_physics_frames(20)

func after_each():
	for a in ["p1_forward", "p1_back", "p1_left", "p1_right"]: Input.action_release(a)

func _walk(frames: int) -> void:
	Input.action_press("p1_forward"); await wait_physics_frames(frames); Input.action_release("p1_forward")

func test_village_pilote_charge():
	assert_false(W.legacy_2d); assert_not_null(W.v4)
	assert_eq(W.v4.buildings.size(), 12, "12 bâtiments de village.js")
	assert_true(W.buildings.has("Auberge « Le Chêne Tranquille »"))
	var enter := []
	for id in W.v4.buildings: if W.v4.buildings[id].enter: enter.append(id)
	enter.sort()
	assert_eq(enter, ["abandon", "auberge", "chapelle", "echoppe", "edran", "liora"], "6 bâtiments où l'on entre")
	for old in ["Auberge du Brouillard (PROPOSITION)", "Pont du ruisseau"]:
		assert_false(W.pois.has(old), "élément inventé retiré : " + old)
	for k in ["Pont", "Bassin de la cascade", "Cascade", "Grotte (crevasse derrière la cascade)", "Fontaine (place du village)", "Cercle des Arcanes"]:
		assert_true(W.pois.has(k), "lieu : " + k)
	assert_eq(W.v4.roofs.size(), 13, "toits séparés par bâtiment (12) + voûte de la grotte (B-02)")
	assert_eq(W.v4.instance_total, 5153, "végétation du village pilote dans son rectangle (InstancedMesh de jeu3d, découpés comme dans jeu3d)")
	assert_eq(W.v4.D.col.circles.size() + W.v4.D.col.segs.size(), 534 + 81, "collisions du village pilote")
	assert_gt(W.v4.monde_instances, 25000, "décors du monde du jeu dans la région de la forêt (kit3d ; P2 : limités à la région, 0–118 × 0–94 m)")

func test_hauteurs_et_collisions_identiques_a_jeu3d():
	var maxe := 0.0; var bad := 0
	var B: Dictionary = W.v4.D.water.BRIDGE
	for c in W.v4.D.checks:
		if not W.v4.in_local(float(c.x), float(c.z)): continue   # hors du village pilote : monde du jeu (comme jeu3d)
		# bords du tablier du pont : la grille de 0,5 m lisse la marche entre tablier et lit (les garde-corps y bloquent le passage)
		var near_bridge := absf(absf(float(c.z) - float(B.z)) - float(B.w)) < 0.5 and float(c.x) > float(B.x0) - 0.5 and float(c.x) < float(B.x1) + 0.5
		if not near_bridge: maxe = maxf(maxe, absf(W.v4.walk_h(float(c.x), float(c.z)) - float(c.h)))
		if W.v4.in_local(float(c.x), float(c.z)) and (W.v4.blocked(float(c.x), float(c.z), 0.32) != "") != (str(c.blocked) != ""): bad += 1
	assert_lt(maxe, 0.3, "walkH : écart max %.3f m (grille de 0,5 m ; falaise et grotte comprises)" % maxe)
	assert_eq(bad, 0, "blocked() : mêmes cases bloquées que jeu3d sur 60 points de contrôle")

func test_village_de_80_sur_58():
	var X0 := float(W.v4.D.inLocal.X0); var X1 := float(W.v4.D.inLocal.X1); var Z0 := float(W.v4.D.inLocal.Z0); var Z1 := float(W.v4.D.inLocal.Z1)
	assert_eq(X1 - X0, 81.0); assert_eq(Z1 - Z0, 58.0)

func test_le_heros_part_au_sol_et_marche():
	assert_true(W.hero.is_on_floor(), "départ sur le sol")
	var p0 := W.hero.global_position; W.cam.yaw = PI
	await _walk(60)
	assert_gt(W.hero.global_position.distance_to(p0), 1.5)
	assert_almost_eq(W.hero.global_position.y, W.ground_y(W.hero.global_position.x, W.hero.global_position.z), 0.25, "suit le relief")

func test_la_riviere_bloque_sauf_le_pont():
	W.quest.step = P2IntroQuest.DONE
	var v := W.v4
	var z := -12.0; var x := v.river_x(z) - 5.0
	W.hero.global_position = v.to_world(x, z, 0.3); W.cam.yaw = -PI / 2   # vers l'est
	await wait_physics_frames(5); await _walk(150)
	assert_lt(W.hero.global_position.x - v.OX, v.river_x(z) - 2.5, "arrêté par la rive (x local %.2f)" % (W.hero.global_position.x - v.OX))
	var B: Dictionary = v.D.water.BRIDGE
	W.hero.global_position = v.to_world(float(B.x0) - 2.0, float(B.z), 0.3); W.cam.yaw = -PI / 2
	await wait_physics_frames(5); await _walk(200)
	assert_gt(W.hero.global_position.x - v.OX, float(B.x1), "le pont permet de traverser (x local %.2f)" % (W.hero.global_position.x - v.OX))

func test_les_murs_bloquent():
	var b: Dictionary = W.v4.buildings["chapelle"]   # rot 0 : façade avant vers +z, porte au milieu
	W.hero.global_position = W.v4.to_world(float(b.x) + 1.8, float(b.z) - float(b.d) / 2.0 - 1.5, 0.3); W.cam.yaw = PI   # derrière, vers +z
	await wait_physics_frames(5); await _walk(120)
	assert_lt(W.hero.global_position.z - W.v4.OZ, float(b.z) - float(b.d) / 2.0 + 0.2, "arrêté par le mur arrière de la chapelle")

func test_bord_du_monde():
	W.quest.step = P2IntroQuest.DONE
	W.hero.global_position = W.v4.to_world(0, 30, 0.3); W.cam.yaw = PI
	await wait_physics_frames(5); await _walk(500)
	var l := Vector2(W.hero.global_position.x - W.v4.OX, W.hero.global_position.z - W.v4.OZ)
	assert_lt(l.length(), 70.5, "ne dépasse pas le bord (r = %.1f m)" % l.length())

func test_pnj_aux_postes_et_zone_sure_vide():
	var t: P2Npc = W.npc("theobald")
	assert_lt(Vector2(t.global_position.x - (W.v4.OX - 2.5), t.global_position.z - (W.v4.OZ + 2.2)).length(), 1.0, "Ancien Théobald à son poste (POSTS)")
	var g: P2Npc = W.npc("aldric")
	assert_lt(Vector2(g.global_position.x - W.v4.OX, g.global_position.z - (W.v4.OZ - 25)).length(), 1.0, "Garde Aldric à son poste")
	for e in W.wild: assert_false(W.in_safe_zone(e.global_position), e.name + " hors de la zone sûre (décision 4)")
	for n in W.npcs: assert_eq(W.v4.blocked(n.global_position.x - W.v4.OX, n.global_position.z - W.v4.OZ, 0.3), "", n.npc_name + " sur une case libre")
