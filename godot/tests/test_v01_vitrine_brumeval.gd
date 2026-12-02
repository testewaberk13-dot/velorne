# Zone vitrine « forêt de Brumeval » : construction, héros au sol, quête complète (Aldric, loup-garou, dragon, retour).
extends GutTest

var V: VitrineBrumeval

func before_all():
	V = VitrineBrumeval.new(); V.sans_rendu = true
	add_child(V); await wait_physics_frames(30)

func after_all():
	V.queue_free()

func test_zone_construite_avec_les_vraies_ressources():
	assert_not_null(V.get_node_or_null("Sol")); assert_not_null(V.get_node_or_null("SolCollision"))
	assert_gt(V.get_node("Branches").multimesh.instance_count, 20000, "forêt dense")
	assert_not_null(V.loup, "loup-garou (Grab3D) chargé"); assert_not_null(V.dragon, "dragon (Grab3D) chargé")
	assert_not_null(V.loup.anim, "loup-garou animé")
	assert_true(V.loup.anim.has_animation("run") and V.loup.anim.has_animation("walk"))
	var poly := 0
	for n in V.get_children(): if n.scene_file_path.contains("polyhaven"): poly += 1
	assert_gt(poly, 60, "rochers, bois mort, plantes et lanternes Poly Haven posés")

func test_heros_debout_et_mobile():
	var y0 := V.heros.global_position.y
	assert_lt(absf(y0 - V.hauteur(V.heros.global_position.x, V.heros.global_position.z)), 0.3, "posé sur le sol")
	var p0 := V.heros.global_position
	V.heros.entree_test = Vector2(0, -1)
	await wait_physics_frames(60)
	V.heros.entree_test = Vector2.ZERO
	assert_gt(p0.distance_to(V.heros.global_position), 2.0, "il avance")
	assert_lt(absf(V.heros.global_position.y - V.hauteur(V.heros.global_position.x, V.heros.global_position.z)), 0.3, "toujours au sol")

func test_quete_complete():
	var a := V.aldric.global_position
	V.heros.global_position = a + Vector3(1.5, 0.3, 0); await wait_physics_frames(5)
	V.interagir(); for i in 3: V.interagir()
	assert_eq(V.etape, 1, "Aldric envoie au sanctuaire")
	var s := V.SANCTUAIRE
	V.heros.global_position = Vector3(s.x, V.hauteur(s.x, s.y + 4) + 0.3, s.y + 4); await wait_physics_frames(10)
	assert_eq(V.etape, 2, "embuscade"); assert_true(V.loup.visible)
	await wait_physics_frames(120)
	assert_ne(V.loup.etat, VitrineLoupGarou.E.DORT, "le loup-garou attaque")
	var coups := 0
	while V.loup.pv > 0 and coups < 20:
		V.loup.blesser(26.0, V.heros.global_position); coups += 1
	await wait_physics_frames(5)
	assert_eq(V.etape, 3, "bête vaincue")
	var f := V.FALAISE
	V.heros.global_position = Vector3(f.x, V.hauteur(f.x, f.y) + 0.3, f.y); await wait_physics_frames(10)
	assert_gte(V._dragon_t, 0.0, "le dragon se révèle")
	var y0 := V.dragon.position.y
	await wait_seconds(10.0)
	assert_gt(V.dragon.position.y, y0 + 5.0, "il s'envole"); assert_eq(V.etape, 4)
	V.heros.global_position = a + Vector3(1.5, 0.3, 0); await wait_physics_frames(5)
	V.interagir(); for i in 2: V.interagir()
	assert_eq(V.etape, 5); assert_true(V.hud.fin, "fin de la démonstration")

func test_combat_equitable():
	# le coup du loup-garou s'esquive : invulnérable pendant l'esquive
	V.heros.pv = 100.0; V.heros.invuln = 0.0; V.heros.endurance = 100.0
	V.heros.esquiver(); V.heros.blesser(22.0)
	assert_eq(V.heros.pv, 100.0, "esquive réussie")
	V.heros.invuln = 0.0; V.heros.blesser(22.0)
	assert_eq(V.heros.pv, 78.0, "touché sans esquive")
