# Référence du moteur narratif pour le portage Unreal : joue toute la saga (même déroulé que le test N2)
# et enregistre la trace des actions et l'état narratif final (NarrState.to_dict).
# Usage : godot --headless --path . -s res://tools/ue5/reference_saga.gd -- sortie.json
extends SceneTree

func _initialize() -> void:
	var st := NarrState.new()
	var lg := NarrLogic.new(st, func(n, _a):
		match n:
			"narr_done", "item_gte", "places_count_gte", "intro_done", "main_accepted": return true
			"hour": return 12.0
		return null)
	var q := NarrQuests.new(st, lg); q.load_dir("narr")
	var d := NarrDialogues.new(st, lg); d.load_dir()
	var trace := []
	st.set_flag("arc01_termine")
	st.set_quest("q058", NarrState.DONE)
	var guard := 0
	while not st.has_flag("saga_conclue") and guard < 2000:
		guard += 1
		var started := false
		for id in q.order:
			if q.available(id) and (bool(q.defs[id].get("principale", true)) or str(id).begins_with("dr_")):
				q.start(id); started = true; trace.append("start " + id); break
		var act := q.active_ids()
		if act.is_empty():
			if not started: break
			continue
		var id: String = act[0]; var s := q.cur_step(id)
		trace.append("%s %d %s" % [id, st.quest_step(id), str(s.type)])
		match str(s.type):
			"talk": q.notify("talk", s.cible)
			"go":
				if s.has("dialogue"): d.run(str(s.dialogue), func(_w, _t, o): (o[0][1] as Callable).call())
				q.check_position(float(s.at[0]), float(s.at[1]))
			"kill":
				for i in int(s.get("n", 1)): q.notify("kill", s.cible[0])
			"choice": st.choose(str(s.cle), s.options[0][1]); q.advance(id)
			_: q.advance(id)
	# chaque dialogue joué seul jusqu'au bout (première option), sur un état neuf : drapeaux posés
	var dial := {}
	for id in d.order:
		var s2 := NarrState.new(); var l2 := NarrLogic.new(s2); var d2 := NarrDialogues.new(s2, l2); d2.defs = d.defs; d2.order = d.order; d2.names = d.names
		var lignes := []
		var pres := func(w, t, o): lignes.append(str(w) + "|" + str(t)); if lignes.size() < 50: (o[0][1] as Callable).call()
		if str(d.defs[id].get("type", "scene")) == "repliques": continue
		d2.run(id, pres)
		dial[id] = {"lignes": lignes, "etat": s2.to_dict()}
	var out := {"boucles": guard, "trace": trace, "etat": st.to_dict(), "dialogues": dial, "nb_quetes": q.defs.size(), "nb_dialogues": d.defs.size()}
	var f := FileAccess.open(OS.get_cmdline_user_args()[0], FileAccess.WRITE); f.store_string(JSON.stringify(out)); f.close()
	print("saga : %d boucles, %d actions, conclue=%s, %d quêtes, %d dialogues (%d scènes rejouées)" % [guard, trace.size(), st.has_flag("saga_conclue"), q.defs.size(), d.defs.size(), dial.size()])
	quit(0)
