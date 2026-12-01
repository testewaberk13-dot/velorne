# B-04 : les 25 animaux du village pilote et les 7 secrets de story.js (objets à examiner, énigme de la bibliothèque,
# statue à l'aube, renard blanc la nuit, maison des Vey), évolution du village (réparation, fête), journal.
extends GutTest

var W: BrumevalWorld
var L: P2BruLife

func before_each():
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W)
	await wait_physics_frames(20)
	W.day.auto = false; W.quest.step = P2IntroQuest.DONE
	L = W.bru_life
	for n in W.npcs: n.set_shown(false)   # PNJ endormis : seuls les objets et les animaux répondent

func _item(id: String) -> Dictionary:
	for it in W.v4.D.interact: if it.id == id: return it
	return {}

func _go(id: String) -> void:
	var it := _item(id)
	W.hero.global_position = W.v4.to_world(float(it.x), float(it.z), 0.3); W.hero.velocity = Vector3.ZERO
	await wait_physics_frames(4)

func _act(id: String) -> void:
	await _go(id)
	var a := L.nearest_action()
	assert_eq(str(a.get("it", {}).get("id", a.get("type", ""))), id, "action la plus proche : " + id)
	L.do_action(a)

func _finish(picks := []) -> void:
	var guard := 0
	while W.ui.is_open and guard < 20:
		W.ui.choose(picks.pop_front() if not picks.is_empty() else 0); guard += 1

func test_vingt_cinq_animaux():
	assert_eq(L.crit.size(), 25, "25 animaux (34 sprites de jeu3d − 8 habitants − 1 héros)")
	var count := {}
	for c in L.crit: count[c.kind] = count.get(c.kind, 0) + 1
	assert_eq(count, {"poule": 6, "mouton": 5, "cheval": 1, "canard": 3, "oiseau": 7, "chat": 1, "chien": 1, "renard": 1})
	assert_not_null(L.critter("mousse")); assert_not_null(L.critter("pataud")); assert_not_null(L.critter("renard"))
	W.day.set_hour(12.0); await wait_physics_frames(30)
	assert_false(L.critter("renard").visible, "le renard blanc ne sort que la nuit")
	var pen: Dictionary = W.v4.D.pen
	for c in L.crit: if c.kind == "mouton": assert_true(c.lx > float(pen.x0) and c.lx < float(pen.x1) and c.lz > float(pen.z0) and c.lz < float(pen.z1), "mouton dans l'enclos")

func test_les_oiseaux_s_envolent():
	var b: P2Critter = null
	for c in L.crit: if c.kind == "oiseau": b = c; break
	W.hero.global_position = W.v4.to_world(b.lx + 1.0, b.lz, 0.3); await wait_physics_frames(10)
	assert_eq(b.state, "fly"); assert_gt(b.fly, 0.0, "l'oiseau s'envole")

func test_evolution_au_depart():
	for k in ["fete", "ab_echafaudage", "ab_toit_repare"]: assert_false(L.specials[k].visible, k + " masqué au départ")
	for k in ["ab_toit_ancien", "ab_planches", "bibliotheque", "statue_yeux"]: assert_true(L.specials[k].visible, k)

func test_secret_chat_mousse():
	W.day.set_hour(12.0)
	var c := L.critter("mousse")
	W.hero.global_position = W.v4.to_world(c.lx + 0.6, c.lz, 0.3); await wait_physics_frames(4)
	var a := L.nearest_action(); assert_eq(a.get("type"), "cat")
	L.do_action(a)
	assert_eq(W.ui.last_text, "Le chat s'étire, ronronne bruyamment et se frotte contre vos jambes.")
	_finish()
	assert_true(W.bru.found.has("chat")); assert_gt(float(c.o.follow), 0.0, "Mousse suit le héros")

func test_secret_initiales_et_grotte():
	await _act("initiales"); _finish()
	assert_true(W.bru.found.has("initiales"))
	await _act("grotte_coffre"); _finish()
	assert_true(W.bru.found.has("grotte")); assert_true(W.bru.items.has("carte"))

func test_enigme_de_la_bibliotheque():
	W.day.set_hour(12.0)
	await _act("livres")
	_finish([0, 2])   # intro, puis mauvais premier livre
	assert_false(W.bru.found.has("bibliotheque"), "mauvais ordre : rien ne se passe")
	await _act("livres")
	_finish([0, 1, 0, 2])   # Traité de l'Aube, Chroniques du Zénith, Contes du Crépuscule
	assert_true(W.bru.found.has("bibliotheque"), "bon ordre : secret de la bibliothèque")
	assert_eq(L.bookcase_target, 1.0)
	await wait_physics_frames(60)
	assert_gt(L.specials.bibliotheque.position.distance_to(L.bookcase_home), 0.5, "la bibliothèque coulisse")
	await _act("coffre_edran"); _finish()
	assert_true(W.bru.items.has("registre"), "registre de Brumeval dans le coffre")

func test_statue_a_l_aube():
	W.day.set_hour(12.0); await _act("grenouille")
	assert_eq(W.ui.last_text, str(W.v4.D.text.grenouille_jour[0])); _finish()
	assert_false(W.bru.found.has("grenouille"))
	W.day.set_hour(6.0); await _act("grenouille"); _finish()
	assert_true(W.bru.found.has("grenouille")); assert_true(W.bru.items.has("cle_aube"), "clé de l'aube")

func test_renard_blanc_la_nuit():
	W.day.set_hour(22.0)
	var f := L.critter("renard")
	for k in 4:
		W.hero.global_position = W.v4.to_world(f.lx - 3.0, f.lz, 0.3)
		await wait_physics_frames(90)
	assert_true(W.bru.flags.has("renard"), "le renard a guidé le héros jusqu'à la souche")
	await _act("souche_renard"); _finish()
	assert_true(W.bru.found.has("renard")); assert_true(W.bru.items.has("pendentif"))

func test_maison_des_vey_et_reparation():
	W.day.set_hour(12.0)
	W.bru.items["cle_aube"] = 1
	for id in ["ab_lettre", "ab_berceau", "ab_portrait", "ab_journal"]:
		await _act(id); _finish()
	assert_eq(W.bru.story.size(), 4)
	await _act("ab_plancher"); _finish()
	assert_true(W.bru.found.has("maison")); assert_true(W.bru.items.has("lettre_torven"))
	# Torven lit la lettre : il commence la réparation, finie un jour de jeu plus tard
	var t := W.npc("torven"); t.set_shown(true)
	W.dialogues.bru_say(t); _finish()
	assert_eq(int(W.bru.repair), 1, "réparation commencée"); assert_true(L.specials.ab_echafaudage.visible, "échafaudage")
	W.hero.global_position = Vector3(48, 0.3, 66); await wait_physics_frames(4)   # dehors (dedans, le toit est masqué)
	W.bru.day = int(W.bru.day) + 1; L.check_evolution()
	assert_eq(int(W.bru.repair), 2, "maison réparée"); assert_true(L.specials.ab_toit_repare.visible, "toit neuf"); assert_false(L.specials.ab_planches.visible, "planches retirées")

func test_fete_apres_quatre_secrets_et_journal():
	for id in ["chat", "initiales", "grotte", "grenouille"]: L.discover(id)
	assert_true(bool(W.bru.fete), "fête après 4 secrets")
	W.day.set_hour(17.5); L.apply_evolution()
	assert_true(L.specials.fete.visible, "décor de fête le soir")
	W.day.set_hour(10.0); L.apply_evolution(); assert_false(L.specials.fete.visible)
	var j := L.journal_bbcode()
	assert_string_contains(j, "Secrets : 4 / 7"); assert_string_contains(j, "✔ Mousse, le chat de l’auberge")
