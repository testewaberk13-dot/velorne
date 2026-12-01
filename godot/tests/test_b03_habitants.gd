# B-03 : PNJ aux postes du v4 et 8 habitants avec routines horaires (js3d/brumevalLife.js), chemins A* sur la grille
# de jeu3d, panneaux 8 directions, répliques de story.js (talk), conversations entre habitants.
extends GutTest

var W: BrumevalWorld

func before_each():
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W)
	await wait_physics_frames(20)
	W.day.auto = false

func _run_until(n: P2Npc, poi: String, max_s := 25.0) -> float:
	var p = W.villagers.pois[poi]
	var t := 0.0
	while t < max_s:
		await wait_physics_frames(6); t += 0.1
		if n.arrived and Vector2(n.lx - float(p.x), n.lz - float(p.z)).length() < 0.6: return t
	return -1.0

func test_les_habitants_du_village_pilote():
	assert_eq(W.villagers.list.size(), 8, "8 habitants du village pilote")
	var ids := []
	for n in W.villagers.list: ids.append(str(n.vdef.id))
	ids.sort()
	assert_eq(ids, ["anselme", "borin", "edran", "gwenna", "hugues", "liora", "maelys", "torven"])
	assert_eq(W.npc("borin").vdef.id, "borin", "Borin du jeu = Borin du village pilote (MERGE)")
	assert_eq(W.npc("maelle").vdef.id, "maelys", "Maëlle la marchande du jeu = Maëlys du village pilote")
	for k in ["edran", "torven", "liora"]: assert_true(W.npc(k).npc_name.contains(","), "nom du jeu : " + W.npc(k).npc_name)
	assert_eq(W.npc("hugues").npc_name, "Hugues, le garde")
	assert_gte(W.npcs.size(), 13, "13 PNJ (et, depuis B-05, les personnages de l'arc)")
	for n in W.npcs: assert_not_null(n.figure, n.npc_name + " : panneau 8 directions de jeu3d")

func test_routine_horaire_et_chemin():
	W.day.set_hour(6.6)   # Borin part à la forge à 6 h 30
	await wait_physics_frames(3)
	var b := W.npc("borin")
	assert_eq(str(b.entry[1]), "forge_enclume"); assert_eq(b.act, "work")
	for pt in b.path: assert_true(W.villagers.walkable_at(pt.x, pt.y) or pt == b.path[b.path.size() - 1], "chemin sur la grille de jeu3d")
	var t := await _run_until(b, "forge_enclume")
	assert_gt(t, 0.0, "Borin arrive à son enclume")
	assert_true(b.arrived)

func test_sommeil_et_lever():
	var g := W.npc("gwenna")
	W.day.set_hour(23.2)
	await wait_physics_frames(3)
	assert_eq(str(g.entry[1]), "aub_lit")
	var t := await _run_until(g, "aub_lit")
	assert_gt(t, 0.0); await wait_physics_frames(3)
	assert_false(g.shown, "Gwenna dort : invisible")
	W.hero.global_position = g.global_position + Vector3(0.8, 0.3, 0); await wait_physics_frames(3)
	assert_ne(W.nearest_npc(), g, "on ne parle pas à un habitant endormi")
	W.day.set_hour(6.6); await wait_physics_frames(3)
	assert_true(g.shown, "levée à 6 h 30"); assert_eq(str(g.entry[1]), "aub_comptoir")

func test_repliques_de_story_js():
	W.day.set_hour(23.0); await wait_physics_frames(3)
	var h := W.npc("hugues")
	W.dialogues.bru_say(h)
	assert_eq(W.ui.last_text, "Halte… ah, ce n'est que toi. Je surveille le pont.")
	assert_true(h.talking, "s'arrête et regarde le héros")
	W.ui.choose(0)
	assert_string_contains(W.ui.last_text, "renard blanc")
	W.ui.choose(0); assert_false(h.talking)
	assert_eq(W.bru.flags.get("hint_renard"), 1, "indice du secret du renard (markHints)")
	var g := W.npc("gwenna")
	W.dialogues.bru_say(g)
	assert_string_contains(W.ui.last_text, "Bienvenue au Chêne Tranquille !")
	W.ui.close()

func test_habitant_reuni_role_du_jeu_puis_vie_au_village():
	W.day.set_hour(8.0); await wait_physics_frames(3)
	var b := W.npc("borin")
	b.act = "work"
	W.dialogues.talk(b)
	assert_eq(W.ui._opts[0][0], "« Et la vie au village ? »")
	W.ui.choose(0)
	assert_eq(W.ui.last_text, "*CLANG* — Hm ? Ah, un visiteur.")
	W.ui.close()

func test_conversation_entre_habitants():
	var a := W.npc("edran"); var b := W.npc("hugues")
	for n in [a, b]: n.act = "chat"; n.arrived = true; n.path = PackedVector2Array()
	b.lx = a.lx + 1.5; b.lz = a.lz
	a.chat_t = 0.01
	await wait_physics_frames(4)
	assert_eq(a.chat_with, b); assert_eq(b.chat_with, a)
	assert_gt(a.bubble_t + b.bubble_t, 0.0, "une bulle de conversation (CHAT de story.js)")

func test_secteurs_8_directions():
	assert_eq(P2Figure.sector_of(0.0, 0.0), 0, "face à la caméra : sud")
	assert_eq(P2Figure.sector_of(PI, 0.0), 4, "de dos : nord")
	assert_eq(P2Figure.sector_of(PI / 2, 0.0), 2, "vers la droite de l'écran : est")
