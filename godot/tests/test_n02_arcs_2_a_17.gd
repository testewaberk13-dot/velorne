# N2 : arcs 2 à 17 — cohérence des données, points atteignables, déroulé complet de la saga par le moteur.
extends GutTest

const ARCS := 17

func _load_all() -> Array:
	var st := NarrState.new()
	var lg := NarrLogic.new(st, func(n, _a):
		match n:
			"narr_done", "item_gte", "places_count_gte", "intro_done", "main_accepted": return true
			"hour": return 12.0
		return null)
	var q := NarrQuests.new(st, lg); q.load_dir("narr")
	var d := NarrDialogues.new(st, lg); d.load_dir()
	var dir := NarrDirector.new(st, lg, d); dir.load_dir()
	return [st, lg, q, d, dir]

func test_donnees_completes_et_references():
	var e := _load_all(); var q: NarrQuests = e[2]; var d: NarrDialogues = e[3]; var dir: NarrDirector = e[4]
	for n in range(2, ARCS + 1):
		assert_true(FileAccess.file_exists("res://data/narratif/quetes/arc%02d.json" % n), "quêtes arc %d" % n)
		assert_true(FileAccess.file_exists("res://data/narratif/dialogues/arc%02d.json" % n), "dialogues arc %d" % n)
		var fin := 0
		for id in q.defs:
			if int(q.defs[id].get("arc", 0)) != n: continue
			for f in q.defs[id].get("fin_effets", []): if f.get("set", "") == "arc%02d_termine" % n: fin += 1
		assert_eq(fin, 1, "arc %d : une seule quête finale pose arc%02d_termine" % [n, n])
	var refs := 0
	for id in q.defs:
		var Q: Dictionary = q.defs[id]
		if Q.has("dialogue_offre"): assert_true(d.defs.has(Q.dialogue_offre), "%s : offre %s" % [id, Q.dialogue_offre]); refs += 1
		assert_false((Q.get("etapes", []) as Array).is_empty(), id + " a des étapes")
		for s in Q.etapes:
			if s.has("dialogue"): assert_true(d.defs.has(s.dialogue), "%s : dialogue %s" % [id, s.dialogue]); refs += 1
			assert_true(str(s.type) in ["talk", "go", "visit", "inspect", "kill", "collect", "choice", "flag", "wait"], "%s : type %s" % [id, s.type])
			if s.has("apparition"): assert_true(ResourceLoader.exists("res://data/res/ennemis/%s.tres" % s.apparition.kind), "%s : ennemi %s" % [id, s.apparition.kind])
			if s.type == "kill":
				for k in s.cible: if str(k).begins_with("boss_"): assert_true(ResourceLoader.exists("res://data/res/ennemis/%s.tres" % k), "boss %s" % k)
	for id in dir.defs:
		for s in dir.defs[id].sequence: if s.has("dialogue"): assert_true(d.defs.has(s.dialogue), "événement %s" % id)
	assert_gt(refs, 80)

## Chaque dialogue se joue jusqu'au bout en choisissant toujours la première option (aucun nœud mort).
func test_tous_les_dialogues_se_terminent():
	var e := _load_all(); var d: NarrDialogues = e[3]
	var n := 0
	for id in d.defs:
		var done := [false]; var steps := [0]
		var pres := func(_w, _t, o): steps[0] += 1; if steps[0] < 50: (o[0][1] as Callable).call()
		d.run(id, pres, func(): done[0] = true)
		assert_true(done[0], "dialogue %s terminé" % id); n += 1
	assert_gt(n, 100)

## Déroulé complet : de l'arc 2 à la conclusion, en jouant chaque étape comme le monde le ferait.
func test_saga_complete_jusqua_la_conclusion():
	var e := _load_all(); var st: NarrState = e[0]; var q: NarrQuests = e[2]; var d: NarrDialogues = e[3]
	st.set_flag("arc01_termine")
	for id in ["q058"]: st.set_quest(id, NarrState.DONE)
	var guard := 0
	while not st.has_flag("saga_conclue") and guard < 2000:
		guard += 1
		var started := false
		for id in q.order:
			# principales, plus les quêtes des dragons légendaires (secondaires mais obligatoires)
			if q.available(id) and (bool(q.defs[id].get("principale", true)) or str(id).begins_with("dr_")): q.start(id); started = true; break
		var act := q.active_ids()
		if act.is_empty():
			if not started: break
			continue
		var id: String = act[0]; var s := q.cur_step(id)
		match str(s.type):
			"talk": q.notify("talk", s.cible)
			"go":
				if s.has("dialogue"): d.run(str(s.dialogue), func(_w, _t, o): (o[0][1] as Callable).call())
				q.check_position(float(s.at[0]), float(s.at[1]))
			"kill":
				for i in int(s.get("n", 1)): q.notify("kill", s.cible[0])
			"choice": st.choose(str(s.cle), s.options[0][1]); q.advance(id)
			_: q.advance(id)
	assert_true(st.has_flag("saga_conclue"), "saga conclue (boucles : %d)" % guard)
	for n in range(2, ARCS + 1): assert_true(st.has_flag("arc%02d_termine" % n), "arc %d terminé" % n)
	assert_true(st.choices.has("voie_finale"), "choix final enregistré")

## Les points « go » et les apparitions sont dans une région existante et atteignables à pied.
func test_points_atteignables():
	var W: BrumevalWorld = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W); await wait_physics_frames(10)
	W.streamer.enabled = false
	var e := _load_all(); var q: NarrQuests = e[2]
	var pts := []
	for id in q.defs:
		for s in q.defs[id].etapes:
			if s.type == "go": pts.append([id, Vector2(float(s.at[0]), float(s.at[1])), float(s.get("r", 4.0))])
			if s.has("apparition"): pts.append([id, Vector2(float(s.apparition.at[0]), float(s.apparition.at[1])), 6.0])
	var by := {}
	for p in pts:
		var rid := ""
		for k in W.regions.regions_database:
			var rr: Rect2 = W.regions.regions_database[k].rect
			if k != "forest" and rr.has_point(p[1]): rid = k
		if rid == "": by.get_or_add("forest", []).append(p)
		else: by.get_or_add(rid, []).append(p)
	var ok := 0
	for rid in by:
		if rid == "forest":
			for p in by[rid]: assert_true(Rect2(0, 0, 97.5, 73.5).has_point(p[1]), "%s : point %s dans la forêt" % [p[0], p[1]]); ok += 1
			continue
		var R := W.streamer.load_region(rid)
		assert_not_null(R, rid)
		if R == null: continue
		for p in by[rid]:
			var near: Vector2 = R.nearest_reachable(p[1].x, p[1].y, maxf(p[2], 4.0) + 2.0)
			assert_ne(near, Vector2.INF, "%s : %s atteignable dans %s" % [p[0], p[1], rid]); ok += 1
		W.streamer.unload_region(rid)
	assert_gt(ok, 100)

## Dans le monde : l'arc 2 démarre à Brumeval (Édran) et se poursuit dans le désert chargé (Nadir, PNJ de région).
func test_arc2_dans_le_monde():
	var W: BrumevalWorld = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W); await wait_physics_frames(20)
	W.day.auto = false; W.quest.step = P2IntroQuest.DONE
	W.saga.state.set_flag("arc01_termine")
	assert_eq(W.saga.current_arc(), 2)
	W.talk_to(W.npc("edran")); assert_string_contains(W.ui.last_text, "Tu pars vers Arkhan"); W.ui.choose(0)
	assert_true(W.saga.state.is_active("a2_route"))
	W.talk_to(W.npc("edran"))
	var i := 0
	while W.ui.is_open and i < 10: W.ui.choose(0); i += 1
	assert_eq(W.saga.state.quest_step("a2_route"), 1, "paquet reçu")
	W.hero.global_position = Vector3(113, W.ground_y(113, 38) + 1.0, 38)
	await wait_physics_frames(60)
	W.hero.global_position = Vector3(113, W.streamer.height(113, 38) + 0.5, 38)
	await wait_physics_frames(30)
	assert_true(W.streamer.loaded.has("desert"), "désert chargé")
	assert_true(W.ui.is_open, "dialogue de Nadir à l'arrivée"); assert_string_contains(W.ui.last_text, "Je connais le désert")
	while W.ui.is_open and i < 30: W.ui.choose(0); i += 1
	assert_true(W.saga.state.is_done("a2_route"))
	var nadir: P2Npc = null
	for n in W.npcs: if n.npc_name == "Nadir, chef caravanier": nadir = n
	assert_not_null(nadir, "Nadir présent dans le désert")
	W.talk_to(nadir); assert_string_contains(W.ui.last_text, "outres"); W.ui.choose(0)
	assert_true(W.saga.state.is_active("a2_outres"), "quête offerte par un PNJ de région")
	# boss déjà vaincu : l'étape « vaincre » est validée dès qu'on l'atteint
	W.saga.state.set_flag("tue_boss_sultan")
	W.saga.quests.defs["t_boss"] = {"id": "t_boss", "titre": "t", "donneur": "x", "etapes": [{"type": "kill", "cible": ["boss_sultan"], "n": 1}, {"type": "flag", "cible": "jamais"}]}
	W.saga.quests.order.append("t_boss"); W.saga.quests.start("t_boss")
	assert_eq(W.saga.state.quest_step("t_boss"), 1, "boss déjà tombé")
