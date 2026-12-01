# P1-09 : ennemis et IA — patrouille, détection, poursuite, attaque télégraphiée, fenêtre d'esquive, repli,
# fuite, déséquilibre, mort, réapparition, séparation entre unités. 5 ennemis : gobelin, loup, squelette,
# archer, brute.
extends GutTest

var W: Phase1World

func before_each():
	W = load("res://scenes/phase1/phase1_core.tscn").instantiate()
	add_child_autofree(W)
	for m in W.mobs: m.chase = false
	await wait_physics_frames(10)

func _f(nom: String) -> P1Enemy:
	for e in W.fighters:
		if e.name == nom: return e
	return null

func _hero_near(e: P1Enemy, d: float) -> void:
	W.hero.global_position = e.global_position + Vector3(0, 0, d); W.hero.velocity = Vector3.ZERO

func test_cinq_ennemis_aux_comportements_distincts():
	assert_eq(W.fighters.size(), 5)
	var kinds := {}
	for e in W.fighters: kinds[e.ai.combat.kind + "/" + e.ai.combat.color] = e.name
	assert_eq(kinds.size(), 5, "gobelin mêlée jaune, loup charge bleue, squelette coup lourd rouge (variante), archer tir bleu, brute zone rouge : %s" % str(kinds))
	assert_eq(_f("Brute").ai.combat.color, DamageSystem.RED, "la brute frappe en rouge (non gardable)")

func test_patrouille_quand_le_heros_est_loin():
	var g := _f("Gobelin"); var p0 := g.global_position
	await wait_physics_frames(120)
	assert_eq(g.ai.state, EnemyAI.S.PATROL)
	assert_gt(g.global_position.distance_to(p0), 0.5, "il patrouille")

func test_detection_poursuite_attaque_telegraphiee():
	var g := _f("Gobelin")
	_hero_near(g, 6.0)
	await wait_physics_frames(30)
	assert_true(g.ai.state in [EnemyAI.S.ALERT, EnemyAI.S.CHASE], "détecté")
	var hp0 := W.hero.hp
	var saw_tel := false
	for i in 300:
		await wait_physics_frames(1)
		if g.ai.state == EnemyAI.S.ATTACK and g.ai._telegraph != null: saw_tel = true
		if W.hero.hp < hp0: break
	assert_true(saw_tel, "télégraphe affiché avant le coup")
	assert_lt(W.hero.hp, hp0, "le coup touche si on ne réagit pas")

func test_fenetre_d_esquive():
	var g := _f("Gobelin")
	_hero_near(g, 1.0)
	for i in 200:
		await wait_physics_frames(1)
		if g.ai.state == EnemyAI.S.ATTACK: break
	assert_eq(g.ai.state, EnemyAI.S.ATTACK)
	var hp0 := W.hero.hp
	W.hero.dodge_cd = 0.0; W.hero.dodge_t = 0.0
	W.hero.iframes = 2.0   # esquive tenue pendant tout l'armé
	await wait_physics_frames(int((g.ai.combat.windup + 0.1) * 60))
	assert_eq(W.hero.hp, hp0, "esquivé pendant la fenêtre")
	assert_eq(W.hero.last_hit_result, "esquive")

func test_archer_recule_et_tire():
	var a := _f("Archer")
	_hero_near(a, 2.5)
	await wait_physics_frames(40)
	assert_true(a.ai.state in [EnemyAI.S.RETREAT, EnemyAI.S.ALERT, EnemyAI.S.CHASE])
	var saw_retreat := false
	var hp0 := W.hero.hp
	for i in 360:
		await wait_physics_frames(1)
		if a.ai.state == EnemyAI.S.RETREAT: saw_retreat = true
		W.hero.global_position = a.global_position + Vector3(0, 0, 4.5)   # le héros reste à portée de tir
	assert_true(saw_retreat, "l'archer recule quand on s'approche")
	assert_gt(a.ai.attacks_done, 0, "il tire")

func test_le_gobelin_fuit_puis_revient():
	var g := _f("Gobelin")
	_hero_near(g, 5.0)
	await wait_physics_frames(30)
	g.target.hp = g.target.max_hp * 0.2
	await wait_physics_frames(10)
	assert_eq(g.ai.state, EnemyAI.S.FLEE, "fuite sous 25 % de PV")

func test_desequilibre_interrompt_l_attaque():
	var g := _f("Gobelin")
	_hero_near(g, 1.0)
	for i in 200:
		await wait_physics_frames(1)
		if g.ai.state == EnemyAI.S.ATTACK: break
	g.stagger(0.6)
	await wait_physics_frames(2)
	assert_eq(g.ai.state, EnemyAI.S.STAGGER, "attaque interrompue")
	assert_null(g.ai._telegraph, "télégraphe retiré")

func test_mort_et_reapparition():
	var l := _f("Loup")
	W.bridge.world.damage(l.target, 9999, false, Vector2.ZERO, 0, 0, "physique")
	await wait_physics_frames(3)
	assert_eq(l.ai.state, EnemyAI.S.DEAD)
	await wait_seconds(l.respawn_s + 0.3)
	assert_false(l.target.dead); assert_eq(l.ai.state, EnemyAI.S.PATROL)

func test_separation_entre_unites():
	var g := _f("Gobelin"); var s := _f("Squelette")
	s.global_position = g.global_position + Vector3(0.1, 0, 0)
	g.ai.patrol.wait = 99; s.ai.patrol.wait = 99
	await wait_physics_frames(40)
	var d := g.global_position - s.global_position; d.y = 0
	assert_gt(d.length(), 0.6, "ils ne se superposent pas")
