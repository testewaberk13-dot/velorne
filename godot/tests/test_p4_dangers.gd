# P4 : dangers de la route (événements dynamiques de jeu3d) et factions / réputation.
extends GutTest

const PATH := "user://test_p4_save.json"
var W: BrumevalWorld

func before_each():
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W); await wait_physics_frames(20)
	W.day.auto = false; W.quest.step = P2IntroQuest.DONE; W.save_sys.path = PATH

func after_each():
	if FileAccess.file_exists(PATH): DirAccess.remove_absolute(ProjectSettings.globalize_path(PATH))

func _go(x: float, z: float) -> void:
	W.hero.global_position = Vector3(x, W.ground_y(x, z) + 0.3, z); await wait_physics_frames(4)

func _log() -> String: return "\n".join(W.hud._lines)

func test_factions_comme_jeu3d():
	var F := Factions.new()
	assert_eq(F.FACTIONS.size(), 9); assert_eq(F.REP_RANKS.size(), 7)
	var msgs: Array = []; F.toast.connect(func(t, _c): msgs.append(t))
	F.gain("garde", 25); assert_eq(msgs[-1], "Faction découverte : Garde des Routes")
	F.gain("garde", 80); assert_eq(F.rank_name("garde"), "Connu"); assert_eq(msgs[-1], "Garde des Routes : rang « Connu »")

func test_direction_comme_dir_word():
	assert_eq(TravelHazardManager.dir_word(Vector2(1, 0)), "est")
	assert_eq(TravelHazardManager.dir_word(Vector2(0, -1)), "nord")
	assert_eq(TravelHazardManager.dir_word(Vector2(-1, 1)), "sud-ouest")
	assert_eq(TravelHazardManager.vers("est"), "vers l'est"); assert_eq(TravelHazardManager.vers("nord"), "vers le nord")

func test_rythme_des_evenements():
	var H := W.hazards
	assert_eq(H.next, 120.0, "premier événement possible après 120 s")
	H.t = 121.0; H._tick = 1.0; await _go(20, 30); H._process(0.0)
	assert_between(H.next, 121.0 + 150.0, 121.0 + 270.0, "puis toutes les 2,5 à 4,5 min")

func test_jamais_en_zone_sure():
	await _go(48, 60)
	assert_false(W.hazards.dynamic_event("voyageur"), "village / zone sûre : aucun événement")
	assert_false(W.hazards.dynamic_event("caravane"))

func test_voyageur_et_rumeur():
	await _go(20, 30)
	assert_true(W.hazards.dynamic_event("voyageur"))
	var d: Dictionary = W.hazards.temps[-1]; var n: P2Npc = d.npc
	assert_string_contains(_log(), "passe sur le chemin.")
	assert_false(W.in_safe_zone(n.global_position))
	assert_lt(n.global_position.distance_to(W.hero.global_position), 14.0)
	W.dialogues.talk(n); assert_true(W.ui.is_open)
	if str(d.target) != "": assert_string_contains(W.narr.N.log[-1][1], "a parlé d'un lieu étrange vers")
	W.ui.close()
	W.hazards.t = float(d.until) + 1.0; W.hazards._check(); await wait_physics_frames(2)
	assert_false(is_instance_valid(n), "le voyageur repart après 110 s")

func test_caravane_defendue():
	await _go(20, 30)
	var gold0: int = W.hero.gold
	assert_true(W.hazards.dynamic_event("caravane"))
	var d: Dictionary = W.hazards.temps[-1]
	assert_eq(d.wave.size(), 3, "3 créatures de la région")
	assert_string_contains(_log(), "Des cris ! Un caravanier est attaqué tout près.")
	for e in d.wave:
		assert_false(W.in_safe_zone(e.global_position)); assert_eq(W.regions.region_at(Vector2(e.global_position.x, e.global_position.z)), "forest")
		assert_gt(e.global_position.distance_to(W.hero.global_position), 2.0, "pas d'attaque sans signal : ils arrivent de quelques mètres")
		assert_true(W.v4.reachable(e.global_position.x - W.v4.OX, e.global_position.z - W.v4.OZ), "case atteignable par le héros")
	W.dialogues.talk(d.npc); assert_string_contains(W.ui.last_text, "À l'aide"); W.ui.close()
	for e in d.wave: e.target.hp = 0.0; e.target.dead = true
	await wait_physics_frames(2); gold0 = W.hero.gold   # l'or des 3 créatures elles-mêmes est déjà compté
	W.hazards._check()
	assert_true(d.saved); assert_eq(W.hero.gold - gold0, 26, "20 + niveau × 6 (niveau 1 : pas encore de niveaux dans Godot)")
	assert_eq(W.factions.rep.get("garde"), 25)
	assert_string_contains(_log(), "Caravanier sauvé : +26 or (Garde des Routes)")
	assert_string_contains(W.narr.N.log[-1][1], "Tu as défendu un caravanier")

func test_pas_d_evenement_pendant_un_combat():
	await _go(20, 30)
	var e: P1Enemy = W.wild[0]; e.global_position = W.hero.global_position + Vector3(3, 0, 0); e.chase = true
	assert_false(W.hazards.calm())

func test_assistance_sans_embuscade():
	await _go(20, 30); W.hazards.assist_no_ambush = true
	for i in 6: W.hazards.dynamic_event()
	assert_true(W.hazards.temps.all(func(d): return d.tk == "voyageur"))

func test_reputation_sauvegardee():
	W.factions.gain("garde", 40)
	assert_true(W.save_sys.save())
	var d = JSON.parse_string(FileAccess.get_file_as_string(PATH)); assert_eq(int(d.flags.rep.garde), 40, "G.flags.rep, comme jeu3d")
	W.factions.rep = {}; W.save_sys.load_save()
	assert_eq(int(W.factions.rep.get("garde", 0)), 40)
