# P1-01 : les 10 sorts de Feu branchés sur le héros dans la scène 3D réelle (scenes/phase1/phase1_core.tscn).
# La scène est instanciée ; la simulation du combat avance pas à pas (1/60 s) pour être reproductible.
extends GutTest

var W: Phase1World

func before_each():
	W = load("res://scenes/phase1/phase1_core.tscn").instantiate()
	add_child_autofree(W)
	await wait_physics_frames(3)
	W.bridge.auto_step = false; W.bridge.mp_regen = 0.0
	for m in W.mobs: m.chase = false

func _step(seconds: float) -> void:
	for i in int(seconds * 60.0): W.bridge.physics_step(1.0 / 60.0)

func _place(z: float) -> void:
	W.hero.global_position = Vector3(0, 0.05, z); W.hero.velocity = Vector3.ZERO
	W.bridge.caster.pos = Vector2(0, z)
	W.lock.current = W.dummies[1]; W.dummies[1].locked = true

func test_scene_charge_heros_camera_hud():
	assert_not_null(W.hero); assert_not_null(W.cam.cam); assert_not_null(W.hud)
	assert_eq(W.bridge.fire_skills.size(), 10)
	assert_eq(W.bridge.enemies.size(), 12, "3 mannequins + 3 ennemis simples + 5 ennemis de combat (P1-09) + boss (P1-10)")
	assert_true(W.cam.cam.current, "caméra active")

func test_les_10_sorts_se_lancent_et_touchent_en_3d():
	var near := [1, 7, 8]
	for i in 10:
		W.bridge.caster.cooldowns.clear(); W.bridge.caster.mp = 500; W.bridge.caster.max_mp = 500
		if i == 9: W.bridge.caster.ult = 100.0
		_place(-0.7 if i in near else 6.0)
		var i0 := W.bridge.world.log.size()
		var mp0 := W.bridge.caster.mp
		var sk := W.bridge.fire_skills[i]
		assert_eq(W.hero.cast(i), "", "%s : lancé" % sk.id)
		if not sk.is_ultimate: assert_eq(mp0 - W.bridge.caster.mp, float(sk.mana_cost), "%s : coût en mana" % sk.id)
		else: assert_eq(W.bridge.caster.ult, 0.0, "ultime : jauge consommée")
		if i == 7 or i == 8:
			_step(0.2)
			for j in 3: W.hero.attack_cd = 0.0; W.hero.weapons._busy = 0.0; W.hero.attack(); _step(0.2)
		if i == 8:
			W.hero.dodge(); _step(0.1)
		_step(4.0)
		var hits := 0; var burns := 0
		for k in range(i0, W.bridge.world.log.size()):
			var ev: Dictionary = W.bridge.world.log[k]
			if ev.has("dmg"):
				if ev.src == "brulure": burns += 1
				else: hits += 1
		assert_gt(hits, 0, "%s : touche au moins une cible" % sk.id)
		assert_gt(burns, 0, "%s : la brûlure s'applique" % sk.id)

func test_etats_visibles_sur_les_ennemis():
	_place(6.0)
	W.hero.cast(3)  # Fournaise : ralentit
	_step(0.5)
	assert_gt(W.dummies[1].target.slow_t + W.dummies[1].target.burn, 0.0, "ralenti ou brûlé")
	W.bridge.caster.cooldowns.clear(); W.bridge.caster.mp = 500
	_step(6.0)
	W.hero.cast(5)  # Chaînes : immobilise
	_step(0.6)
	assert_gt(W.dummies[1].target.root_t, 0.0, "immobilisé")

func test_un_mur_arrete_la_lance():
	# mur (calque 2) en x -12..-6, z -4 : le héros tire à travers vers un mannequin placé derrière
	W.hero.global_position = Vector3(-9, 0.05, 0); W.bridge.caster.pos = Vector2(-9, 0)
	W.dummies[0].global_position = Vector3(-9, 0.05, -8); W.dummies[0].target.pos = Vector2(-9, -8)
	W.lock.current = null
	var i0 := W.bridge.world.log.size()
	assert_eq(W.bridge.cast_fire(2, -PI / 2.0, null), "")
	_step(1.5)
	var touched := false
	for k in range(i0, W.bridge.world.log.size()):
		if W.bridge.world.log[k].has("dmg") and int(W.bridge.world.log[k].e) == W.dummies[0].target.id: touched = true
	assert_false(touched, "la Lance ardente ne traverse pas le mur")

func test_verrouillage_et_visee():
	W.hero.global_position = Vector3(0, 0.05, 6)
	var t := W.lock.toggle(W.hero.global_position, Vector3(0, 0, -1))
	assert_eq(t, W.dummies[1], "verrouille le mannequin central, le plus proche du centre")
	var a := W.hero.aim_angle()
	assert_almost_eq(a, -PI / 2.0, 0.05, "la visée suit la cible verrouillée")
	assert_null(W.lock.toggle(W.hero.global_position, Vector3(0, 0, -1)), "second appui : déverrouille")

func test_recul_et_mort_puis_reapparition():
	var mob: P1Enemy = W.mobs[0]  # gelée verte : 26 PV
	W.hero.global_position = mob.global_position + Vector3(0, 0, 3); W.bridge.caster.pos = Vector2(mob.global_position.x, mob.global_position.z + 3)
	assert_eq(W.bridge.cast_fire(0, -PI / 2.0, mob), "")
	_step(2.0)
	assert_true(mob.target.dead, "la gelée meurt")
	_step(mob.respawn_s + 0.5)
	assert_false(mob.target.dead, "elle réapparaît")
	assert_eq(mob.target.hp, mob.target.max_hp)
