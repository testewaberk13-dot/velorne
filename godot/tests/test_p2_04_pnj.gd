# P2-04 : PNJ d'introduction — noms, rôles et positions de jeu3d ; parler (touche G réelle), lire les dialogues
# (textes repris de js/story.js et js/menus.js), accepter une quête.
extends GutTest

var W: BrumevalWorld

func before_each():
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W)
	await wait_physics_frames(20)

func _press_key(k: int) -> void:
	var e := InputEventKey.new(); e.physical_keycode = k; e.keycode = k; e.pressed = true
	Input.parse_input_event(e); await wait_frames(2)
	var r := InputEventKey.new(); r.physical_keycode = k; r.keycode = k; r.pressed = false
	Input.parse_input_event(r); await wait_frames(2)

func _go_near(key: String) -> void:
	var p := W.npc_pos(key)
	W.hero.global_position = p + Vector3(0, 0.3, 1.4); W.hero.velocity = Vector3.ZERO
	await wait_physics_frames(6)

func test_pnj_noms_roles_positions():
	# B-03 : 13 PNJ (7 de l'introduction + 6 habitants du village pilote) ; on vérifie ici les 7 de l'introduction
	for k in ["theobald", "orvael", "kaelen", "borin", "maelle", "isolde", "aldric"]: assert_not_null(W.npc(k), k)
	var t := W.npc("theobald"); assert_eq(t.npc_name, "Ancien Théobald"); assert_eq(t.role, "quest")
	assert_almost_eq(t.global_position.x, 1472.0 / 32.0, 0.01); assert_almost_eq(t.global_position.z, 1926.4 / 32.0, 0.01)
	assert_eq(W.npc("orvael").role, "archmage"); assert_eq(W.npc("kaelen").role, "master")
	assert_eq(W.npc("aldric").role, "guard"); assert_eq(W.npc("isolde").role, "mage")
	for k in ["theobald", "orvael", "kaelen", "borin", "maelle", "isolde", "aldric"]:
		var n: P2Npc = W.npc(k); assert_true(W.village.has_point(Vector2(n.global_position.x, n.global_position.z)), n.npc_name + " dans le village")

func test_parler_avec_la_touche_g_et_accepter_la_quete():
	await _go_near("theobald")
	assert_eq(W.nearest_npc().key, "theobald")
	await _press_key(KEY_G)
	assert_true(W.ui.is_open, "la fenêtre de dialogue s'ouvre")
	assert_eq(W.ui.title.text, "Ancien Théobald")
	assert_string_contains(W.ui.last_text, "Bienvenue à Brumeval, Voyageur.")
	assert_string_contains(W.ui.last_text, "Seul le [b]Maître Mage Orvael[/b] peut la révéler.")
	assert_false(W.hero.input_enabled, "le héros ne bouge pas pendant le dialogue")
	assert_false(W.quest.accepted)
	await _press_key(KEY_1)   # « J'y vais »
	assert_false(W.ui.is_open); assert_true(W.hero.input_enabled)
	assert_true(W.quest.accepted, "quête acceptée"); assert_eq(W.quest.step, 1)
	assert_string_contains(W.quest.objective(), "Orvael")

func test_lire_les_pages_d_orvael():
	W.quest.accept()
	await _go_near("orvael")
	assert_true(W.interact())
	assert_string_contains(W.ui.last_text, "Je suis [b]Orvael[/b], Maître Mage de Brumeval.")
	W.ui.choose(0)
	assert_string_contains(W.ui.last_text, "Le rituel s'appelle le [b]Magic Spin[/b].")
	W.ui.choose(0)
	assert_string_contains(W.ui.last_text, "Es-tu prêt à découvrir ce que tu es ?")
	assert_eq(W.ui._opts[0][0], "Commencer le rituel")
	W.ui.choose(1)
	assert_false(W.ui.is_open)

func test_garde_kaelen_isolde_sans_formation():
	await _go_near("aldric"); W.interact()
	assert_string_contains(W.ui.last_text, "Halte ! Personne ne quitte Brumeval sans formation")
	assert_string_contains(W.ui.last_text, "Commence par rencontrer le [b]Maître Mage Orvael[/b], à l'est.")
	W.ui.close()
	await _go_near("kaelen"); W.interact()
	assert_string_contains(W.ui.last_text, "Tu n'as pas encore traversé le rituel du Maître Mage.")
	W.ui.close()
	await _go_near("isolde"); W.interact()
	assert_string_contains(W.ui.last_text, "Je sens une magie endormie en toi")
	W.ui.close()

func test_conversion_balisage():
	assert_eq(P2DialogueUI.to_bbcode("a<br><b>b</b> <span style='x'>c</span>"), "a\n[b]b[/b] c")

func test_trop_loin_pas_de_dialogue():
	# B-03 : les habitants bougent ; on les endort pour ce test de distance
	for n in W.npcs: if n.key != "theobald": n.set_shown(false)
	W.hero.global_position = W.npc_pos("theobald") + Vector3(6, 0.3, 0)
	await wait_physics_frames(4)
	assert_null(W.nearest_npc()); assert_false(W.interact())
