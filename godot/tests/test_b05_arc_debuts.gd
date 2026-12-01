# B-05 : arc « Débuts à Brumeval » (Q001 à Q008) de jeu3d — missions, lieux atteignables, personnages, étapes read /
# visit / talk / kill / item / choice, récompenses, indices, appel d'Édran, fin d'arc ; liste des 72 missions du code.
extends GutTest

var W: BrumevalWorld
var Nr: P2Narr

func before_each():
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W)
	await wait_physics_frames(20)
	W.day.auto = false; W.day.set_hour(12.0)
	Nr = W.narr

func _finish(picks := []) -> void:
	var g := 0
	while W.ui.is_open and g < 20: W.ui.choose(picks.pop_front() if not picks.is_empty() else 0); g += 1

func _to_local(p: Vector2) -> void:
	W.hero.global_position = W.v4.to_world(p.x, p.y, 0.3); W.hero.velocity = Vector3.ZERO; await wait_physics_frames(3)

func _read(id: String) -> void:
	await _to_local(Nr.PLACE[id].pos)
	var a := Nr.nearest_action(Nr.PLACE[id].pos)
	assert_eq(str(a.get("id", "")), id, "lieu examinable : " + id)
	Nr.read_place(id); _finish()

func _talk(key: String, picks := []) -> void:
	var n: P2Npc = W.npc(key)
	n.set_shown(true)
	W.dialogues.talk(n); _finish(picks)

func test_donnees_et_liste_des_72_missions():
	assert_eq(Nr.MISSIONS.size(), 8, "Q001 à Q008")
	var L = JSON.parse_string(FileAccess.get_file_as_string("res://data/brumeval_v4/aventure/missions_72.json"))
	var q := (L.list as Array).filter(func(x): return str(x.id).begins_with("q"))
	assert_eq(q.size(), 72, "72 identifiants q001 à q072 dans le code de jeu3d")
	assert_eq(q.filter(func(x): return x.kind == "mission narrative").size(), 42)
	assert_eq(q.filter(func(x): return x.kind != "mission narrative").size(), 30, "30 quêtes secondaires (SIDEQ)")

func test_lieux_de_l_arc_atteignables():
	for id in Nr.MISSIONS:
		for s in Nr.MISSIONS[id].steps:
			for key in ["place"]:
				if s.has(key): assert_true(Nr.PLACE.has(str(s[key])), "%s : lieu %s placé et atteignable" % [id, s[key]])
			if s.has("spawn"): assert_true(Nr.PLACE.has(str(s.spawn.place)))
	for k in ["neria", "orlan", "selyne", "berick", "maelys_artisane"]: assert_not_null(W.npc(k), "personnage : " + k)
	assert_eq(W.npc("edran").narr, "edran", "Édran (habitant du village pilote) = Édran de l'arc")

func test_traduction_des_conditions():
	assert_false(Nr.mission_avail("q001"), "Q001 exige la formation et la quête de Grakhul")
	W.quest.step = P2IntroQuest.DONE; W.main_quest_accepted = true
	assert_true(Nr.mission_avail("q001"))
	assert_false(Nr.mission_avail("q002"), "Q002 exige Q001")
	assert_false(Nr.place_visible("p_lant_n"), "lanterne visible seulement pendant Q002")

func test_appel_d_edran():
	W.quest.step = P2IntroQuest.DONE; W.main_quest_accepted = true
	for e in W.wild: e.target.dead = true
	W.hero.global_position = Vector3(48, 0.3, 64); await wait_physics_frames(30)
	assert_true(W.ui.is_open, "Édran interpelle le héros au village")
	assert_string_contains(W.ui.last_text, "Le registre de Brumeval".to_lower().capitalize().substr(0, 0) + "registre de Brumeval")
	W.ui.choose(0)
	assert_eq(Nr.narrStep("q001"), 0, "Q001 acceptée")

func test_arc_complet():
	W.quest.step = P2IntroQuest.DONE; W.main_quest_accepted = true
	for n in W.npcs: n.set_shown(false)
	Nr.N.ev["edran_appel"] = 1; Nr.N.ev["selyne_appel"] = 1
	var gold0: int = W.hero.gold
	# Q001
	await _talk("edran"); assert_eq(Nr.narrStep("q001"), 0, "Q001 proposée par Édran et acceptée")
	for id in ["p_etang", "p_chene", "p_borne"]: await _read(id)
	await _talk("edran")
	assert_true(Nr.narrDone("q001")); assert_eq(W.hero.gold - gold0, 80, "récompense de jeu3d : 80 or")
	assert_true(Nr.narrClue("etranger"), "indice de l'étranger au sceau noir")
	# Q002 : lanternes, feux follets, Maëlys
	await _talk("maelys_artisane"); assert_eq(Nr.narrStep("q002"), 0)
	assert_true(Nr.place_visible("p_lant_n"))
	for id in ["p_lant_n", "p_lant_o", "p_lant_e"]: await _read(id)
	await _to_local(Nr.PLACE["p_lant_e"].pos); await wait_physics_frames(15)
	assert_eq((Nr.spawned.get("q002", []) as Array).size(), 3, "3 feux follets de brume")
	for e in Nr.spawned["q002"]: e.target.dead = true
	await wait_physics_frames(5)
	assert_eq(Nr.narrStep("q002"), 4, "feux follets dissipés")
	await _talk("maelys_artisane"); assert_true(Nr.narrDone("q002"))
	# Q003 : souche noire, homme sans visage
	await _talk("torven", [0]); await _read("p_souche")
	await _to_local(Nr.PLACE["p_souche"].pos); await wait_physics_frames(15)
	for e in Nr.spawned["q003"]: e.target.dead = true
	await wait_physics_frames(5); await _talk("torven"); assert_true(Nr.narrDone("q003"))
	# Q004 : source, gelées, 3 herbes
	await _talk("liora", [0]); await _read("p_source")
	await _to_local(Nr.PLACE["p_source"].pos); await wait_physics_frames(15)
	for e in Nr.spawned["q004"]: e.target.dead = true
	await wait_physics_frames(5)
	var picked := 0
	for h in Nr.herbs:
		if picked >= 3: break
		await _to_local(h.pos); var a := Nr.nearest_action(h.pos); if a.get("type") == "herb": Nr.do_action(a); picked += 1
	assert_eq(picked, 3, "3 herbes médicinales cueillies")
	await _talk("liora"); assert_true(Nr.narrDone("q004")); assert_eq(int(W.inventory.get("herbe", 0)), 0, "herbes remises à Liora")
	# Q005 : coffre de Bérick, choix
	await _talk("berick"); await _read("p_coffre")
	var g1: int = W.hero.gold
	await _talk("berick", [0, 0])   # « Tout lui rendre, médaillon compris »
	assert_true(Nr.narrDone("q005")); assert_eq(Nr.N.ws.get("choix_berick"), "rendu")
	assert_eq(W.hero.gold - g1, 150 + 120, "récompense + part du choix « rendu »")
	assert_false(W.npc("berick").shown, "Bérick part après la mission (npcPresent)")
	# Q006 : cimetière ; Q007 : puits d'Aube ; Q008 : cercle de la brume
	await _talk("neria"); for id in ["p_tombe", "p_stele", "p_ossuaire"]: await _read(id)
	await _talk("neria"); assert_true(Nr.narrDone("q006"))
	await _talk("orlan"); await _to_local(Nr.PLACE["p_puits"].pos); await wait_physics_frames(15); _finish()
	await _talk("orlan"); assert_true(Nr.narrDone("q007"))
	await _talk("selyne"); await _read("p_cercle")
	await _to_local(Nr.PLACE["p_cercle"].pos); await wait_physics_frames(15)
	for e in Nr.spawned.get("q008", []): e.target.dead = true
	await wait_physics_frames(5)
	await _talk("selyne")
	assert_true(Nr.narrDone("q008"))
	assert_true(Nr.N.ev.has("arc_a1"), "fin de l'arc")
	assert_string_contains(W.ui.last_text, "La brume s'est retirée du cimetière oublié.")
	_finish()
	assert_string_contains(Nr.journal_bbcode(), "☑ Q008")
