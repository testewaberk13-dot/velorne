# P2-05 : quête d'introduction complète — Théobald → Orvael → Magic Spin (SpinRules réel) → Kaelen → 3 mannequins
# à l'épée (combat réel) → retour à Kaelen ; objectifs, repères, journal, récompense de test, garde du village.
extends GutTest

var W: BrumevalWorld

func before_each():
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W)
	await wait_physics_frames(20)

func _talk(key: String) -> void:
	W.hero.global_position = W.npc_pos(key) + Vector3(0, 0.3, 1.4); W.hero.velocity = Vector3.ZERO
	await wait_physics_frames(6)
	assert_true(W.interact(), "parler à " + key)

func _kill_with_sword(d: P1Enemy) -> void:
	W.hero.global_position = d.global_position + Vector3(0, 0.3, 1.0); W.hero.velocity = Vector3.ZERO; W.cam.yaw = 0.0
	await wait_physics_frames(4)
	for i in 80:
		if not d.is_alive(): break
		W.hero.global_position = d.global_position + Vector3(0, 0.3, 1.0); W.hero.velocity = Vector3.ZERO
		W.hero.weapons.attack(false)
		await wait_physics_frames(12)
	await wait_physics_frames(3)

func test_deroule_complet():
	# 1. Théobald
	assert_eq(W.npc("theobald").marker.visible, true, "repère sur Théobald avant la quête")
	await _talk("theobald"); W.ui.choose(0)
	assert_true(W.quest.accepted); assert_eq(W.quest.step, 1)
	assert_true(W.npc("orvael").marker.visible, "repère sur Orvael"); assert_false(W.npc("theobald").marker.visible)
	# 2. aller au Cercle des Arcanes
	W.hero.global_position = W.pois["Cercle des Arcanes"] + Vector3(0, 0.3, 2); await wait_physics_frames(6)
	assert_eq(W.quest.step, 2, "arrivé au Cercle des Arcanes")
	# 3. Magic Spin
	await _talk("orvael"); W.ui.choose(0); W.ui.choose(0)
	assert_eq(W.ui._opts[0][0], "Commencer le rituel"); W.ui.choose(0)
	assert_ne(W.magic, "", "magie innée révélée"); assert_between(W.magic_tier, 1, 5)
	assert_true(W.families_by_tier[W.magic_tier].has(W.magic), "famille tirée dans la bonne rareté")
	assert_string_contains(W.ui.last_text, "Ta magie innée : [b]%s[/b]" % W.magic_name())
	W.ui.close()
	assert_eq(W.quest.step, 3); assert_true(W.npc("kaelen").marker.visible)
	# 4. Kaelen : initiation
	await _talk("kaelen")
	assert_string_contains(W.ui.last_text, "L'épée est le premier langage du combattant")
	W.ui.choose(0)
	assert_eq(W.quest.step, 4); assert_eq(W.quest.dummies.size(), 3)
	# 5. trois mannequins détruits à l'épée (attaques réelles du système d'armes)
	for d in W.quest.dummies.duplicate():
		await _kill_with_sword(d)
		assert_false(d.is_alive(), "mannequin détruit à l'épée")
	assert_eq(W.quest.trial_left, 0); assert_eq(W.quest.step, 5)
	# 6. retour à Kaelen : fin et récompense de test
	var xp0: int = W.hero.xp; var gold0: int = W.hero.gold
	await _talk("kaelen")
	assert_true(W.quest.is_done()); assert_true(W.quest.has_style())
	assert_eq(W.hero.xp - xp0, P2IntroQuest.REWARD_XP); assert_eq(W.hero.gold - gold0, P2IntroQuest.REWARD_GOLD)
	assert_string_contains(W.ui.last_text, "Bien. Tu as compris l'essentiel.")
	assert_string_contains(W.qhud.journal_bbcode(), "(terminée)")
	W.ui.close()
	# après la formation : Théobald propose la quête de Grakhul, le garde laisse passer
	await _talk("theobald"); assert_string_contains(W.ui.last_text, "Grakhul"); W.ui.close()

func test_les_taux_du_spin_restent_canon():
	assert_true(W.spin_rules.is_canon(), "5/25/35/25/10 intouchables")
	var tot := 0
	for t in W.families_by_tier: tot += W.families_by_tier[t].size()
	assert_eq(tot, W.families.size()); assert_gt(tot, 26, "toutes les familles converties sont dans le tirage")

func test_garde_bloque_la_sortie_sans_formation():
	# B-01 : au nord, la falaise du village pilote ferme le village ; la sortie se fait par la route du sud
	W.hero.global_position = Vector3(48, W.ground_y(48, 70.5) + 0.3, 70.5); W.cam.yaw = PI
	await wait_physics_frames(6)
	Input.action_press("p1_forward"); await wait_physics_frames(120); Input.action_release("p1_forward")
	assert_lt(W.hero.global_position.z, W.village.end.y + 0.6, "renvoyé dans le village (z = %.2f)" % W.hero.global_position.z)
	W.quest.step = P2IntroQuest.DONE
	Input.action_press("p1_forward"); await wait_physics_frames(120); Input.action_release("p1_forward")
	# P2 : la route du sud mène au passage vers le Marais (y = 72, x 42–54) ; le Marais n'est pas encore construit, le héros
	# franchit le poste du garde, atteint le seuil du passage et reçoit le message de transition.
	assert_gt(W.hero.global_position.z, W.village.end.y + 0.5, "sortie libre après la formation (z = %.2f)" % W.hero.global_position.z)
	assert_string_contains("\n".join(W.hud._lines), "Passage vers Marais", "message du passage vers la région voisine")

func test_mannequin_hors_style_ne_compte_pas():
	W.quest.accept(); W.set_magic("feu", 1); W.quest.step = 3
	W.quest.start_trial()
	W.hero.weapons.equip("lance")
	var d: P1Enemy = W.quest.dummies[0]
	d.target.dead = true; await wait_physics_frames(3)
	assert_eq(W.quest.trial_left, 3, "un mannequin détruit avec la lance ne compte pas")
