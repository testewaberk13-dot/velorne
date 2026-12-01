# P2-06 : ennemis autour de Brumeval — points d'apparition et données de jeu3d, patrouille, détection, poursuite,
# attaque, mort, barre de vie, dégâts affichés, réapparition, zone sûre du village.
extends GutTest

var W: BrumevalWorld

func before_each():
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W)
	await wait_physics_frames(20)
	W.quest.step = P2IntroQuest.DONE   # hors du village sans être renvoyé par le garde

## Case libre à ~3,5 m d'un ennemi, du même côté de la rivière (B-01 : relief et collisions du village pilote).
func _near(e: P1Enemy, d := 3.5) -> Vector3:
	var v := W.v4
	var lx := e.global_position.x - v.OX; var lz := e.global_position.z - v.OZ
	var side := signf(lx - v.river_x(lz))
	for k in 16:
		var a := k / 16.0 * TAU; var x := lx + cos(a) * d; var z := lz + sin(a) * d
		if v.blocked(x, z, 0.4) == "" and signf(x - v.river_x(z)) == side and absf(v.walk_h(x, z) - v.walk_h(lx, lz)) < 0.6 and not W.in_safe_zone(Vector3(x + v.OX, 0, z + v.OZ)):
			return v.to_world(x, z, 0.3)
	return e.global_position + Vector3(d, 0.3, 0)

func _first(kind: String) -> P1Enemy:
	for e in W.wild:
		if e.name.begins_with(kind): return e
	return null

func test_apparitions_de_jeu3d():
	var total := 0
	for sp in W.D.spawns: total += int(sp.n)
	assert_eq(W.wild.size(), total, "13 points d'apparition, %d ennemis" % total)
	var kinds := {}
	for e in W.wild:
		kinds[e.data.id if "id" in e.data else e.name] = 1
		assert_false(W.in_safe_zone(e.global_position), e.name + " hors de la zone sûre")
		assert_true(W.zone.has_point(Vector2(e.global_position.x, e.global_position.z)))
	var s := _first("slime"); assert_eq(s.target.max_hp, float((load("res://data/res/ennemis/slime.tres") as EnemyData).hp), "PV de jeu3d")

func test_patrouille():
	# B-05 : les monstres sont désormais au cimetière et au camp gobelin ; on vérifie qu'ils patrouillent
	var p0 := {}
	for e in W.wild: p0[e] = e.global_position
	W.hero.global_position = Vector3(48, 0.3, 66)   # loin, dans la zone sûre
	await wait_physics_frames(300)
	var moved := 0
	for e in W.wild:
		assert_eq(e.ai.state, EnemyAI.S.PATROL)
		if e.global_position.distance_to(p0[e]) > 0.2: moved += 1
	assert_gt(moved, W.wild.size() / 2, "les monstres patrouillent (%d sur %d ont bougé)" % [moved, W.wild.size()])

func test_detection_poursuite_attaque():
	var e := _first("goblin_rogue")
	var hp0: float = W.hero.health.value
	W.hero.global_position = _near(e); W.hero.velocity = Vector3.ZERO
	var seen := {}
	var hp_min := hp0
	for i in 150:
		await wait_physics_frames(1)
		seen[e.ai.state] = 1
		W.hero.velocity = Vector3.ZERO
		hp_min = minf(hp_min, W.hero.health.value)
	assert_true(seen.has(EnemyAI.S.ALERT) and seen.has(EnemyAI.S.CHASE), "détection puis poursuite")
	assert_true(seen.has(EnemyAI.S.ATTACK), "attaque")
	assert_lt(hp_min, hp0, "le héros subit des dégâts (PV min %.0f)" % hp_min)

func test_mort_barre_de_vie_degats_et_reapparition():
	var e := _first("slime")
	var events := []
	W.bridge.damage_event.connect(func(ev): events.append(ev))
	e.respawn_s = 1.0
	W.hero.global_position = e.global_position + Vector3(0, 0.3, 1.0); W.cam.yaw = 0.0
	for i in 60:
		if not e.is_alive(): break
		W.hero.global_position = e.global_position + Vector3(0, 0.3, 1.0); W.hero.velocity = Vector3.ZERO
		W.hero.weapons.attack(false); await wait_physics_frames(12)
	assert_false(e.is_alive(), "mort à l'épée")
	assert_gt(events.size(), 0, "événements de dégâts (nombres flottants)")
	assert_gt(e._shown, 0.0, "barre de vie affichée après un coup")
	W.hero.global_position = Vector3(48, 0.3, 66)
	await wait_physics_frames(100)
	assert_true(e.is_alive(), "réapparition"); assert_eq(e.target.hp, e.target.max_hp)

func test_zone_sure_les_monstres_abandonnent():
	var e := _first("slime")
	e.ai.aggro.hurt_aggro = false
	W.hero.global_position = _near(e, 3.0)
	await wait_physics_frames(60)
	assert_true(e.ai.state in [EnemyAI.S.CHASE, EnemyAI.S.ATTACK, EnemyAI.S.ALERT])
	W.hero.global_position = Vector3(48, 0.3, 60)   # place du village (zone sûre)
	await wait_physics_frames(30)
	assert_true(W.in_safe_zone(W.hero.global_position))
	assert_eq(e.ai.state, EnemyAI.S.PATROL, "le monstre renonce quand le héros est en zone sûre")
