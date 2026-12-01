# P7 : toutes les familles de magie lançables dans le monde (Feu : G-04 exact ; autres : archétypes par rôle),
# réactions élémentaires, visée et verrouillage.
extends GutTest

var W: BrumevalWorld

func before_each():
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W); await wait_physics_frames(20); W.day.auto = false; W.quest.step = P2IntroQuest.DONE

func _families() -> Array:
	return Array(DirAccess.get_files_at("res://data/res/familles")).filter(func(f): return f.ends_with(".tres")).map(func(f): return f.get_basename())

func test_toutes_les_familles_ont_dix_competences_lancables():
	var fams := _families(); assert_eq(fams.size(), 39, "27 familles historiques + 12 nouvelles")
	var kinds := {}
	for f in fams:
		var lo := FamilySpells.loadout(f); assert_eq(lo.size(), 10, f)
		for sk in lo: kinds[FamilySpells.archetype(sk) if f != "feu" else "feu"] = true
	for k in ["proj", "nova", "zone", "buff", "ultime"]: assert_true(kinds.has(k), "archétype utilisé : " + k)

func _dummy_near() -> P1Enemy:
	var e: P1Enemy = W.wild[0]
	e.global_position = W.hero.global_position + Vector3(2.0, 0, 0); e.target.pos = Vector2(e.global_position.x, e.global_position.z)
	e.target.hp = 1e6; e.target.max_hp = 1e6; e.target.dead = false
	return e

func test_chaque_famille_fait_des_degats():
	W.hero.global_position = Vector3(20, W.ground_y(20, 30) + 0.3, 30); await wait_physics_frames(3)
	var C: CombatCaster = W.bridge.caster
	for f in _families():
		W.bridge.set_family(f)
		var e := _dummy_near(); var hp0 := e.target.hp
		var dealt := false
		for i in 9:   # les 9 premières (l'ultime demande la jauge)
			C.mp = 9999; C.cooldowns.clear(); W.bridge.world.caster.buffs.clear()
			var err := W.bridge.cast_fire(i, 0.0, e)
			assert_eq(err, "", "%s %d : %s" % [f, i, err])
			for k in 40: W.bridge.physics_step(1.0 / 30.0)
			if e.target.hp < hp0: dealt = true
		assert_true(dealt, f + " : au moins une compétence touche")

func test_ultime_avec_jauge():
	W.bridge.set_family("glace")
	var e := _dummy_near(); W.bridge.caster.ult = 100.0
	assert_eq(W.bridge.cast_fire(9, 0.0, e), ""); assert_eq(W.bridge.caster.ult, 0.0)
	assert_ne(W.bridge.cast_fire(9, 0.0, e), "", "jauge vide")

func test_reactions_elementaires_entre_familles():
	W.hero.global_position = Vector3(20, W.ground_y(20, 30) + 0.3, 30); await wait_physics_frames(3)
	var e := _dummy_near(); var w := W.bridge.world
	e.target.slow_t = 3.0; e.target.react_until = -1.0
	var n0 := w.log.filter(func(l): return l.has("reaction")).size()
	W.bridge.set_family("feu"); W.bridge.caster.mp = 999; W.bridge.caster.cooldowns.clear()
	W.bridge.cast_fire(0, 0.0, e)
	for k in 60: W.bridge.physics_step(1.0 / 30.0)
	var r := w.log.filter(func(l): return l.has("reaction")).map(func(l): return l.reaction)
	assert_true("fonte" in r, "Fonte : feu sur une cible ralentie (G-03)")
	W.bridge.set_family("glace"); e.target.burn = 3.0; e.target.react_until = -1.0; W.bridge.caster.cooldowns.clear()
	W.bridge.cast_fire(0, 0.0, e)
	for k in 60: W.bridge.physics_step(1.0 / 30.0)
	r = w.log.filter(func(l): return l.has("reaction")).map(func(l): return l.reaction)
	assert_true("choc_thermique" in r, "Choc thermique : glace sur brûlure")

func test_magie_tiree_equipee():
	W.set_magic("foudre", 3)
	assert_eq(W.bridge.family, "foudre"); assert_eq(W.bridge.fire_skills[0].family, "foudre")

func test_verrouillage_vise_la_cible():
	var e := _dummy_near()
	var ctx := W.bridge.make_ctx(PI, e)
	assert_eq(ctx.t, e.target, "la cible verrouillée l'emporte sur la direction de visée")
