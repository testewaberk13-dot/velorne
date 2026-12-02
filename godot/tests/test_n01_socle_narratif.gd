# N1 : socle narratif (état, conditions, quêtes, dialogues, événements) et arc 1 « Les jours de Brumeval ».
extends GutTest

# ------------------------------------------------------------------ moteur seul (sans scène)
func _engine() -> Array:
	var st := NarrState.new()
	var facts := {"hour": 10.0}
	var lg := NarrLogic.new(st, func(n, _a): return facts.get(n))
	var q := NarrQuests.new(st, lg)
	var d := NarrDialogues.new(st, lg)
	return [st, lg, q, d, facts]

func test_etat_sauvegarde_aller_retour():
	var st := NarrState.new()
	st.set_flag("a"); st.set_quest("x", NarrState.ACTIVE, 2); st.choose("medaillon", "tombe"); st.add_rel("neria", 3); st.mark_seen("s"); st.log("k", "t")
	var st2 := NarrState.new(); st2.from_dict(JSON.parse_string(JSON.stringify(st.to_dict())))
	assert_true(st2.has_flag("a")); assert_eq(st2.quest_step("x"), 2); assert_eq(st2.choices.medaillon, "tombe")
	assert_eq(st2.rel("neria"), 3); assert_true(st2.was_seen("s")); assert_eq(st2.journal.size(), 1)

func test_conditions():
	var e := _engine(); var st: NarrState = e[0]; var lg: NarrLogic = e[1]
	st.set_flag("f"); st.set_quest("q", NarrState.DONE)
	assert_true(lg.check({"flag": "f"})); assert_false(lg.check({"flag": "g"}))
	assert_true(lg.check({"all": [{"flag": "f"}, {"quest": "q", "st": "done"}]}))
	assert_true(lg.check({"any": [{"flag": "g"}, {"not": {"flag": "g"}}]}))
	assert_true(lg.check({"hour_between": [6, 12]})); assert_false(lg.check({"hour_between": [20, 6]}))
	assert_true(lg.check(null)); assert_true(lg.check({}))

func test_quete_complete_par_evenements():
	var e := _engine(); var st: NarrState = e[0]; var q: NarrQuests = e[2]
	q.defs["t"] = {"id": "t", "titre": "Test", "donneur": "a", "dispo": {"flag": "ok"},
		"etapes": [{"type": "talk", "cible": "b"}, {"type": "kill", "cible": ["loup"], "n": 2}, {"type": "flag", "cible": "fin"}],
		"fin_effets": [{"set": "t_fini"}]}
	q.order.append("t")
	assert_true(q.offers_for("a").is_empty(), "pas disponible sans la condition")
	st.set_flag("ok"); assert_eq(q.offers_for(["x", "a"]), ["t"])
	q.start("t"); assert_eq(st.quest_step("t"), 0)
	assert_true(q.notify("talk", "z").is_empty()); q.notify("talk", ["z", "b"]); assert_eq(st.quest_step("t"), 1)
	q.notify("kill", "loup"); assert_eq(st.quest_step("t"), 1, "1 sur 2"); q.notify("kill", "loup"); assert_eq(st.quest_step("t"), 2)
	st.set_flag("fin"); assert_true(st.is_done("t"), "étape « flag » validée par l'état"); assert_true(st.has_flag("t_fini"))

func test_dialogue_choix_effets_et_unique():
	var e := _engine(); var st: NarrState = e[0]; var d: NarrDialogues = e[3]
	d.defs["s"] = {"id": "s", "pnj": ["a"], "unique": true, "priorite": 5, "noeuds": {
		"debut": {"texte": "Bonjour", "choix": [{"label": "Oui", "va": "n2", "effets": [{"set": "oui"}]}, {"label": "Non", "va": ""}]},
		"n2": {"texte": "Bien", "effets": [{"rel": "a", "d": 2}]}}, "fin_effets": [{"set": "fini"}]}
	d.defs["r"] = {"id": "r", "pnj": ["a"], "type": "repliques", "lignes": ["…"], "priorite": 1}
	d.order.append_array(["s", "r"])
	assert_eq(d.pick("a"), "s")
	var shown := []
	var pres := func(_w, t, o): shown.append(t); (o[0][1] as Callable).call()
	d.run("s", pres)
	assert_eq(shown, ["Bonjour", "Bien"]); assert_true(st.has_flag("oui")); assert_true(st.has_flag("fini")); assert_eq(st.rel("a"), 2)
	assert_eq(d.pick("a"), "r", "scène unique déjà vue : place aux répliques")

func test_directeur_sequence():
	var e := _engine(); var st: NarrState = e[0]; var lg: NarrLogic = e[1]; var d: NarrDialogues = e[3]
	d.defs["dd"] = {"id": "dd", "pnj": [], "noeuds": {"debut": {"texte": "x"}}}; d.order.append("dd")
	var dir := NarrDirector.new(st, lg, d)
	dir.defs["ev"] = {"id": "ev", "quand": {"flag": "go"}, "declencheur": {"type": "zone", "at": [10, 10], "r": 2},
		"sequence": [{"attente": 0.5}, {"effets": [{"set": "milieu"}]}, {"dialogue": "dd"}, {"effets": [{"set": "fin"}]}]}
	dir.order.append("ev")
	var pending := []
	dir.present = func(_w, _t, o): pending.append(o[0][1])
	assert_eq(dir.scan(10, 10), "", "condition fausse"); st.set_flag("go")
	assert_eq(dir.scan(0, 0), "", "hors zone"); assert_eq(dir.scan(10.5, 10), "ev")
	assert_false(st.has_flag("milieu")); dir.tick(0.6); assert_true(st.has_flag("milieu"))
	assert_true(dir.busy() and pending.size() == 1, "attend la fin du dialogue"); (pending[0] as Callable).call()
	assert_true(st.has_flag("fin")); assert_false(dir.busy()); assert_eq(dir.scan(10, 10), "", "unique")

# ------------------------------------------------------------------ données de l'arc 1
func test_donnees_arc01_coherentes():
	var e := _engine(); var q: NarrQuests = e[2]; var d: NarrDialogues = e[3]
	q.load_dir(""); d.load_dir()
	var saga = JSON.parse_string(FileAccess.get_file_as_string("res://data/narratif/saga.json"))
	assert_eq(saga.arcs.size(), 17, "17 arcs")
	for n in ["q001", "q002", "q003", "q004", "q005", "q006", "q007", "q008"]:
		assert_eq(str(q.def(n).runtime), "p2_narr", n + " encore jouée par P2Narr")
	for n in ["q057", "q058", "q061", "q064", "q059", "q060", "a1_fin"]: assert_eq(str(q.def(n).runtime), "narr", n)
	var dir := NarrDirector.new(e[0], e[1], d); dir.load_dir()
	var refs := []
	for id in q.defs:
		if q.defs[id].has("dialogue_offre"): refs.append(q.defs[id].dialogue_offre)
		for s in q.defs[id].get("etapes", []): if s.has("dialogue"): refs.append(s.dialogue)
	for id in dir.defs:
		for s in dir.defs[id].sequence: if s.has("dialogue"): refs.append(s.dialogue)
	for r in refs: assert_true(d.defs.has(r), "dialogue %s défini" % r)
	assert_gt(refs.size(), 5)
	for id in d.defs:
		for k in d.defs[id].get("noeuds", {}):
			var n: Dictionary = d.defs[id].noeuds[k]
			if n.has("suite"): assert_true(d.defs[id].noeuds.has(n.suite), "%s : nœud %s" % [id, n.suite])

# ------------------------------------------------------------------ dans Brumeval
var W: BrumevalWorld

func _world() -> void:
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W); await wait_physics_frames(20)
	W.day.auto = false; W.quest.step = P2IntroQuest.DONE

func _click_through(max_n := 30) -> Array:
	var texts := []
	var i := 0
	while W.ui.is_open and i < max_n:
		texts.append(W.ui.last_text); W.ui.choose(0); i += 1
	return texts

func _done(ids: Array) -> void:
	for id in ids: W.narr.N.m[id] = {"st": 2, "step": 99, "n": 0}

func test_scene_a_avec_aldric():
	await _world()
	assert_not_null(W.saga); assert_eq(W.saga.current_arc(), 1)
	W.talk_to(W.npc("aldric"))
	var t := _click_through()
	assert_string_contains(t[0], "Halte"); assert_true(W.saga.state.has_flag("a1_accueilli"))
	W.talk_to(W.npc("aldric")); assert_false(W.ui.last_text.contains("Halte"), "scène unique"); W.ui.close()

func test_scene_d_liora_ouvre_q004():
	await _world()
	_done(["q001"])
	W.talk_to(W.npc("liora"))
	var t := _click_through()
	assert_string_contains(t[0], "Pas besoin de savoir manier une épée")
	assert_true(W.narr.narrStep("q004") >= 0, "Q004 lancée par la scène D")

func test_q057_mariage_complet():
	await _world()
	_done(["q001", "q002", "q003", "q004", "q006", "q008"])
	W.talk_to(W.npc("liora")); assert_string_contains(W.ui.last_text, "Chêne des serments"); W.ui.choose(0)
	assert_true(W.saga.state.is_active("q057"))
	W.talk_to(W.npc("torven")); assert_string_contains(W.ui.last_text, "Trente ans"); W.ui.choose(0)
	W.talk_to(W.npc("edran")); assert_string_contains(W.ui.last_text, "page heureuse"); W.ui.choose(0)
	var pc: Vector2 = W.narr.PLACE["p_chene"].pos
	var at := W.v4.to_world(pc.x, pc.y); W.hero.global_position = at + Vector3(0, 0.5, 0)
	await wait_physics_frames(30)
	assert_true(W.ui.is_open); assert_string_contains(W.ui.last_text, "An 214"); W.ui.choose(0)
	assert_true(W.saga.state.is_done("q057")); assert_true(W.narr.narrDone("q057"), "visible par l'ancien moteur")
	await wait_physics_frames(20)
	for i in 10: W.saga.director.tick(0.5)
	var t := _click_through()
	assert_true(t.any(func(x): return x.contains("J'avais préparé quelque chose")), "cinématique du mariage (scène F)")
	assert_true(W.saga.state.has_flag("a1_mariage_vu"))
	W.talk_to(W.npc("liora")); assert_false(W.ui.last_text.is_empty()); W.ui.close()

func test_q058_choix_et_kael_apres_q008():
	await _world()
	_done(["q001", "q005", "q006", "q008"])
	var b := W.npc("berick2")
	if b == null:   # Bérick du désert : ici, on vérifie la quête par le moteur
		W.saga.quests.start("q058")
	else:
		W.talk_to(b); W.ui.choose(0)
	assert_true(W.saga.state.is_active("q058"))
	W.talk_to(W.npc("neria")); var t := _click_through(); assert_string_contains(t[1], "La fente est au même endroit")
	assert_eq(W.saga.state.quest_step("q058"), 1)
	W.narr.read_place("p_tombe"); assert_string_contains(W.ui.last_text, "s'emboîte exactement"); W.ui.choose(0)
	W.talk_to(W.npc("neria")); W.ui.choose(1); W.ui.choose(0)
	assert_true(W.saga.state.is_done("q058")); assert_eq(W.saga.state.choices.medaillon, "berick")
	W.saga._sync_placed(); var k := W.npc("kael"); assert_not_null(k); assert_true(k.shown, "Kaël présent après Q008")

func test_cloture_arc1_et_sauvegarde():
	await _world()
	_done(["q001", "q002", "q003", "q004", "q006", "q008"])
	W.saga.state.mark_seen("a1_scene_b"); W.main_quest_accepted = true
	W.talk_to(W.npc("theobald")); assert_string_contains(W.ui.last_text, "Orlan t'attend"); W.ui.choose(0)
	assert_true(W.saga.state.is_active("a1_fin"))
	var pb: Vector2 = W.narr.PLACE["p_borne"].pos
	W.hero.global_position = W.v4.to_world(pb.x, pb.y) + Vector3(0, 0.5, 0); await wait_physics_frames(30)
	var t := _click_through(); assert_string_contains(t[0], "Une carte ne montre jamais tout")
	assert_true(W.saga.state.has_flag("arc01_termine")); assert_eq(W.saga.current_arc(), 2)
	var d: Dictionary = W.save_extra()
	assert_true(d.flags.saga.flags.has("arc01_termine"))
	W.saga.state.from_dict({}); assert_eq(W.saga.current_arc(), 1)
	W.load_extra(d); assert_eq(W.saga.current_arc(), 2, "état de la saga restauré depuis la sauvegarde")
