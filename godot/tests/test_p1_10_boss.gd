# P1-10 : boss de test — 3 phases, tirs, zones au sol, charge, invocations, coup parable, barre de boss,
# faiblesse au feu, récompense ; pas d'immobilisation (bref ralentissement), pas de blocage, battable.
extends GutTest

var W: Phase1World
var B: P1Enemy
var AI: BossAI

func before_each():
	W = load("res://scenes/phase1/phase1_core.tscn").instantiate()
	add_child_autofree(W)
	for m in W.mobs: m.chase = false
	await wait_physics_frames(10)
	B = W.boss; AI = B.ai
	W.hero.health.max_value = 1e6; W.hero.health.value = 1e6

func _near(d := 6.0) -> void:
	W.hero.global_position = B.global_position + Vector3(0, 0, d)

func test_boss_non_canon_et_faiblesse_au_feu():
	assert_true(B.data.display_name.contains("non canon"))
	assert_true(B.target.is_boss)
	assert_eq(B.target.resistances.feu, -0.2, "faiblesse au feu")
	var d := W.bridge.world.damage(B.target, 100, false, Vector2.ZERO, 0, 0, "feu")
	assert_eq(d, 120.0)

func test_activation_et_barre_de_boss():
	assert_eq(AI.state, BossAI.S.IDLE)
	_near(6.0)
	await wait_physics_frames(5)
	assert_ne(AI.state, BossAI.S.IDLE, "le boss s'active à l'approche")
	await wait_frames(2)
	assert_true(W.hud._boss_box.visible, "barre de boss affichée")
	assert_true(W.hud._boss_name.text.contains("phase 1"))

func test_trois_phases_et_toutes_les_attaques():
	_near(5.0)
	var seen := {}
	for p in [1, 2, 3]:
		B.target.hp = B.target.max_hp * [0.9, 0.5, 0.2][p - 1]
		for i in 420:
			await wait_physics_frames(1)
			W.hero.global_position = B.global_position + Vector3(0, 0, 4.0)
		assert_eq(AI.phase, p, "phase %d" % p)
		for a in AI.attacks_log: seen[a] = true
	for a in ["coup", "salve", "charge", "zones", "invocation"]:
		assert_true(seen.has(a), "attaque « %s » utilisée" % a)
	assert_gt(AI.summons.size(), 0, "invocations présentes")

func test_controles_deviennent_un_bref_ralentissement():
	_near(6.0); await wait_physics_frames(5)
	B.target.root_t = 3.0; B.target.stun = 2.0
	await wait_physics_frames(2)
	assert_eq(B.target.root_t, 0.0, "pas d'immobilisation"); assert_eq(B.target.stun, 0.0, "pas d'étourdissement")
	assert_gt(B.target.slow_t, 0.0, "bref ralentissement à la place")

func test_garde_fou_jamais_bloque():
	_near(6.0); await wait_physics_frames(5)
	AI.set_state(BossAI.S.ATTACK); AI._attack = "zones"; AI._t = 0.0
	AI._t = BossAI.STUCK_MAX + 0.1
	await wait_physics_frames(2)
	assert_ne(AI.state, BossAI.S.ATTACK, "sort de l'état au bout de 6 s au plus")

func test_parade_interrompt_et_le_boss_est_battable():
	_near(2.0); await wait_physics_frames(5)
	AI.set_state(BossAI.S.ATTACK); AI._attack = "coup"; AI._t = 0.0
	AI.interrupt()
	assert_eq(AI.state, BossAI.S.CHASE, "la parade annule l'attaque en cours")
	var xp0 := W.hero.xp
	W.bridge.world.damage(B.target, 99999, false, Vector2.ZERO, 0, 0, "feu")
	await wait_physics_frames(3)
	assert_true(B.target.dead, "battable"); assert_eq(AI.state, BossAI.S.DEAD)
	assert_eq(W.hero.xp - xp0, 300, "récompense de test")
	for s in AI.summons: assert_true(s.target.dead, "les invocations disparaissent avec lui")
