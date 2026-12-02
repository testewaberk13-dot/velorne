# P9 : armes cachées — absentes des butins, Spins et marchands ; une seule par partie ; état sauvegardé ; indice ;
# accès conditionné par le monde ; récupération en cas de perte.
extends GutTest

const PATH := "user://test_p9.json"
var W: BrumevalWorld

func before_each():
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W); await wait_physics_frames(20)
	W.day.auto = false; W.quest.step = P2IntroQuest.DONE; W.save_sys.path = PATH

func after_each():
	if FileAccess.file_exists(PATH): DirAccess.remove_absolute(ProjectSettings.globalize_path(PATH))

func test_sept_armes_du_prompt():
	var H := W.hidden
	assert_eq(H.sources.size(), 7)
	var styles := {}
	for id in H.sources:
		var it := HiddenWeaponSystem.weapon(id); var s: HiddenWeaponSource = H.sources[id]
		assert_not_null(it); assert_true(it.rank in ["A", "S"]); assert_true(it.unique)
		assert_true(it.style in ["sabre", "epee", "arc", "faux", "bouclier", "dagues", "lance", "masse"], it.style)
		assert_gt(s.hint_sources.size(), 0, id + " : au moins un indice"); assert_ne(s.hint_text, "")
		assert_true(s.exclude_from_loot and s.one_per_world); styles[it.style] = true
		assert_eq(it.validate(), PackedStringArray())
	assert_gt(styles.size(), 5)

func test_absentes_des_butins_spins_et_marchands():
	var hidden_ids: Array = W.hidden.sources.keys()
	# coffres des 20 régions de jeu3d
	for id in W.regions.regions_database:
		if id == "forest": continue
		var R = JSON.parse_string(FileAccess.get_file_as_string("res://data/regions/%s/region.json" % id))
		for c in R.chests:
			for it in HiddenWeaponSystem.filter_items(c.items): assert_false(str(it) in hidden_ids)
	# boutique de Gobo, échanges d'Écus Noirs, objets convertis de jeu3d (Spins, marchands : data/res/objets)
	for it in HiddenWeaponSystem.filter_items(SwampSystem.SHOP.keys()): assert_false(it in hidden_ids)
	for it in BountyHuntSystem.EXCHANGE: assert_false(it in hidden_ids)
	for f in DirAccess.get_files_at("res://data/res/objets"): assert_false(f.get_basename() in hidden_ids, "pas dans les objets de jeu3d")
	assert_eq(HiddenWeaponSystem.filter_items(["hid_lame_maree", "potion", "gold:10"]), ["potion", "gold:10"], "filtre des tables de butin")

func test_faux_du_marais_marée_basse_la_nuit_une_seule_fois():
	W.streamer.load_region("marais"); var S: SwampSystem = W.swamp
	assert_true(W.hidden.spots.has("hid_faux_marais"), "présentoir sur l'île")
	S.t = SwampSystem.CYCLE_S * 0.25; S.step(0.0)
	assert_false(W.hidden.try_take("hid_faux_marais"), "marée haute : inaccessible")
	S.t = SwampSystem.CYCLE_S * 0.75; W.day.set_hour(23.0); S.step(0.0)
	W.rquests.accept("m_ile")
	assert_true(W.hidden.try_take("hid_faux_marais")); assert_eq(int(W.inventory.hid_faux_marais), 1)
	assert_false(W.hidden.try_take("hid_faux_marais"), "une seule instance par partie")
	assert_eq(int(W.rquests.state.m_ile.step), 1, "quête de l'île avancée")
	assert_false(W.hidden.spots.hid_faux_marais.has_node("Arme") and not W.hidden.spots.hid_faux_marais.get_node("Arme").is_queued_for_deletion(), "emplacement vide visible")

func test_etat_conserve_et_recuperation():
	W.hidden.open_access("hid_dague_sceaux"); assert_true(W.hidden.try_take("hid_dague_sceaux"))
	assert_true(W.save_sys.save())
	W.hidden.recovered.clear(); W.inventory.erase("hid_dague_sceaux")
	W.save_sys.load_save()
	assert_true(W.hidden.recovered.has("hid_dague_sceaux"), "récupérée après chargement")
	W.inventory.erase("hid_dague_sceaux")   # perdue
	assert_eq(W.hidden.recover_lost(), ["hid_dague_sceaux"], "jamais irrécupérable")

func test_indice_d_un_pnj_avant_d_arriver():
	W.streamer.load_region("marais")
	var brin: P2Npc = W.npcs.filter(func(n): return n.npc_name.begins_with("Brin"))[0]
	W.rquests.state["m_ile"] = {"step": 0, "n": 0, "done": false}; W.rquests.state["m_follets"] = {"step": 0, "n": 0, "done": true}
	W.rquests.state.m_ile.done = true
	W.dialogues.talk(brin)
	assert_true(W.hidden.hints_heard.has("hid_faux_marais") or W.ui.last_text.contains("faux") or W.ui.last_text.contains("île"))

func test_arc_du_vent_mort_seulement_dans_la_tempete():
	W.streamer.load_region("hurlevents")
	assert_true(W.hidden.spots.has("hid_arc_vent_mort"), "présentoir au sommet de Hurlevents")
	W.regions.current_region_id = "hurlevents"; W.regions.weather = "clair"
	assert_false(W.hidden.try_take("hid_arc_vent_mort"))
	W.regions.weather = "tempete"
	assert_true(W.hidden.try_take("hid_arc_vent_mort"))
