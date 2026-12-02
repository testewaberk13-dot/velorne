# N3 : les trois dragons légendaires (boss 022-024) — comportements distincts, phases, équité, défaite.
extends GutTest

var W: Phase1World

func before_each():
	W = load("res://scenes/phase1/phase1_core.tscn").instantiate()
	add_child_autofree(W)
	for m in W.mobs: m.chase = false
	await wait_physics_frames(10)
	W.hero.health.max_value = 1e9; W.hero.health.value = 1e9

func _spawn(id: String) -> P1Enemy:
	var e := P1Enemy.new(); e.name = id; W.add_child(e)
	e.setup(load("res://data/res/ennemis/%s.tres" % id), Vector3(-20, 0.05, 20), Color(0.6, 0.2, 0.2), false)
	e.hero = W.hero; e.respawn_s = 1e9; W.bridge.register_enemy(e)
	var ai := DragonAI.new(); ai.name = "DragonIA"; e.add_child(ai); ai.setup(e, W.hero, W)
	if W.boss: W.boss.target.dead = true
	return e

func _run(e: P1Enemy, frames: int, keep := 5.0) -> void:
	for i in frames:
		await wait_physics_frames(1)
		W.hero.global_position = e.global_position + Vector3(0, 0, keep)

func test_trois_boss_ultimes_enregistres():
	for id in ["boss_varkharys", "boss_neragor", "boss_tharzul"]:
		var d: EnemyData = load("res://data/res/ennemis/%s.tres" % id)
		assert_true(d.is_boss, id); assert_eq(d.ai, "dragon"); assert_eq(d.extra.difficulte, "ultime")
		assert_true(DragonAI.PROFILES.has(DragonAI.kind_of(d)))
	assert_eq([22, 23, 24], [load("res://data/res/ennemis/boss_varkharys.tres").extra.boss_n, load("res://data/res/ennemis/boss_neragor.tres").extra.boss_n, load("res://data/res/ennemis/boss_tharzul.tres").extra.boss_n])

## Chaque dragon traverse ses 3 phases et utilise toutes ses attaques ; les répertoires ne se recouvrent pas.
func test_phases_attaques_distinctes_et_annoncees():
	var sets := {}
	for id in ["boss_varkharys", "boss_neragor", "boss_tharzul"]:
		var e := _spawn(id); var ai: DragonAI = e.ai
		var seen := {}
		for p in [1, 2, 3]:
			e.target.hp = e.target.max_hp * [0.9, 0.5, 0.2][p - 1]
			await _run(e, 600, ai.profile().keep)
			assert_eq(ai.phase, p, "%s phase %d" % [id, p])
			for a in ai.attacks_log: seen[a] = true
		var all := {}
		for p in ai.profile().patterns: for a in ai.profile().patterns[p]: all[a] = true
		for a in all: assert_true(seen.has(a), "%s utilise « %s »" % [id, a])
		for tg in ai.telegraphs: assert_gte(float(tg.delai), DragonAI.TELEGRAPH_MIN, "%s : « %s » annoncée assez tôt" % [id, tg.attaque])
		assert_false(ai.submerged and e.target.resistances.get("physique", 0.0) >= 1.0, "jamais invincible")
		sets[id] = all
		e.target.dead = true; await wait_physics_frames(2)
	for a in sets.boss_varkharys: assert_false(sets.boss_neragor.has(a) or sets.boss_tharzul.has(a), "attaque propre à Varkharys : " + a)
	for a in sets.boss_neragor: assert_false(sets.boss_tharzul.has(a), "attaque propre à Néragor : " + a)

## Zénith / Jugement : un abri existe toujours, atteignable à pied pendant l'annonce, et il protège réellement.
func test_abri_toujours_atteignable_et_protecteur():
	for id in ["boss_varkharys", "boss_tharzul"]:
		var e := _spawn(id); var ai: DragonAI = e.ai
		e.target.hp = e.target.max_hp * 0.5; await _run(e, 90, ai.profile().keep)
		# on laisse retomber les attaques en cours, héros hors de portée
		e.freeze_t = 99.0; W.hero.global_position = e.global_position + Vector3(0, 0, 40)
		await wait_physics_frames(260)
		e.freeze_t = 0.0; ai.set_state(DragonAI.S.CHASE); ai._cd = 0.0; ai._pi = 0
		if id == "boss_tharzul": ai._pi = 1
		W.hero.global_position = e.global_position + Vector3(0, 0, ai.profile().keep)
		await wait_physics_frames(3)
		e.freeze_t = 99.0   # seule l'attaque de zone compte
		assert_true(ai._attack in ["zenith", "jugement"], "%s lance son attaque de zone (%s)" % [id, ai._attack])
		assert_false(ai.safe_spots.is_empty(), "au moins un abri")
		var near := INF
		for s in ai.safe_spots: near = minf(near, Vector2(s.x - W.hero.global_position.x, s.z - W.hero.global_position.z).length())
		assert_lt(near, W.hero.walk_speed * 2.8, "%s : abri à portée de marche (%.1f m)" % [id, near])
		# le héros se met à l'abri : aucun dégât
		var s0: Vector3 = ai.safe_spots[0]
		var before := W.hero.health.value
		for i in 240:
			await wait_physics_frames(1)
			W.hero.global_position = Vector3(s0.x, W.hero.global_position.y, s0.z)
		assert_eq(W.hero.health.value, before, "%s : l'abri protège" % id)
		e.target.dead = true; await wait_physics_frames(2)

## Néragor : sous l'eau il encaisse moins (jamais zéro) ; le tourbillon attire moins vite que la marche.
func test_neragor_plongee_et_tourbillon():
	var e := _spawn("boss_neragor"); var ai: DragonAI = e.ai
	ai._dive()
	assert_true(ai.submerged)
	assert_almost_eq(float(e.target.resistances.physique), DragonAI.SUBMERGED_RESIST, 0.001)
	ai._surface(); assert_false(e.target.resistances.has("physique") and float(e.target.resistances.physique) > 0.5)
	ai._pull = 3.0; ai._pull_at = W.hero.global_position + Vector3(10, 0, 0)
	ai._passives(0.016)
	assert_gt(W.hero.env_push.length(), 0.5, "attraction active")
	assert_lt(W.hero.env_push.length(), W.hero.walk_speed, "plus faible que la marche : on peut s'échapper")
	e.target.dead = true; await wait_physics_frames(3)
	assert_eq(W.hero.env_push, Vector3.ZERO, "relâché à la défaite")

## Tharz'ul : rester immobile attire un éclair annoncé ; bouger l'évite.
func test_tharzul_charge_statique():
	var e := _spawn("boss_tharzul"); var ai: DragonAI = e.ai
	ai.phase = 2; ai.state = DragonAI.S.CHASE; ai._cd = 99.0
	var n0 := ai.telegraphs.size()
	for i in 160: ai._passives(1.0 / 60.0)
	assert_gt(ai.telegraphs.size(), n0, "éclair de charge statique annoncé")
	assert_eq(ai.telegraphs[-1].attaque, "charge_statique")

func test_battable_et_signal_de_defaite():
	var e := _spawn("boss_varkharys"); var ai: DragonAI = e.ai
	var got := [false]; ai.defeated.connect(func(): got[0] = true)
	e.target.hp = 0; e.target.dead = true
	await wait_physics_frames(3)
	assert_true(got[0]); assert_eq(ai.state, DragonAI.S.DEAD)

## Dans le monde : les quêtes des dragons verrouillent l'étape suivante, le dragon apparaît avec son IA, sa défaite change la météo.
func test_integration_saga_monde():
	var B: BrumevalWorld = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(B); await wait_physics_frames(20)
	B.day.auto = false; B.quest.step = P2IntroQuest.DONE
	var sg := B.saga
	for f in ["arc14_termine"]: sg.state.set_flag(f)
	for id in ["q062", "a15_odran", "a15_grand_dragon", "q067", "q068", "q069"]: sg.state.set_quest(id, NarrState.DONE)
	assert_false(sg.quests.available("dr_varkharys"), "pas de quête des frères sans la parole du Grand Dragon")
	sg.state.set_flag("freres_mission")
	assert_false(sg.quests.available("q070"), "épreuve du volcan verrouillée tant que Varkharys n'est pas vaincu")
	assert_true(sg.quests.available("dr_varkharys"), "quête du dragon proposée")
	assert_true("dr_varkharys" in sg.quests.offers_for(["odran"]), "proposée par Maître Odran")
	sg.quests.start("dr_varkharys"); sg.quests.advance("dr_varkharys")   # observation faite
	var st: Dictionary = sg.quests.cur_step("dr_varkharys")
	assert_eq(st.type, "kill")
	var at := Vector2(float(st.apparition.at[0]), float(st.apparition.at[1]))
	B.hero.global_position = Vector3(at.x, B.ground_y(at.x, at.y) + 1.0, at.y + 6.0)
	await wait_physics_frames(60)
	B.hero.global_position = Vector3(at.x, B.streamer.height(at.x, at.y + 6.0) + 0.5, at.y + 6.0)
	await wait_physics_frames(40)
	assert_true(B.streamer.loaded.has("volcan"), "Cendrefeu chargé")
	var drag: Array = sg.spawned.get("dr_varkharys", [])
	assert_eq(drag.size(), 1, "Varkharys apparaît")
	if drag.is_empty(): return
	assert_true(drag[0].ai is DragonAI, "IA de dragon"); assert_eq(drag[0].ai.kind, "varkharys")
	assert_true((drag[0].ai as DragonAI).snap.is_valid(), "abris posés sur un sol atteignable")
	B.hero.health.max_value = 1e9; B.hero.health.value = 1e9
	drag[0].target.hp = 0; drag[0].target.dead = true
	await wait_physics_frames(10)
	assert_eq(sg.state.quest_step("dr_varkharys"), 2, "défaite comptée")
	sg.quests.advance("dr_varkharys"); sg.quests.advance("dr_varkharys")
	assert_true(sg.state.is_done("dr_varkharys"))
	assert_true(sg.state.has_flag("dragon_varkharys_vaincu"))
	assert_eq(JSON.stringify(B.regions.regions_database.volcan.weather), JSON.stringify({"clair": 4.0, "cendres": 1.0}), "conséquence : moins de cendres sur Cendrefeu")
	assert_true(sg.quests.available("q070"), "épreuve du volcan débloquée")
	# la conséquence survit à la sauvegarde
	var saved := sg.to_dict()
	B.regions.regions_database.volcan.weather = {"cendres": 5, "clair": 2}
	sg.applied_consequences.clear(); sg.from_dict(saved)
	assert_eq(JSON.stringify(B.regions.regions_database.volcan.weather), JSON.stringify({"clair": 4.0, "cendres": 1.0}))

## Créateur 02/12 : la première rencontre draconique est une négociation ; le Grand Dragon confie ses trois frères.
func test_premiere_rencontre_negociation():
	var st := NarrState.new()
	var lg := NarrLogic.new(st, func(_n, _a): return null)
	var q := NarrQuests.new(st, lg); q.load_dir("narr")
	var d := NarrDialogues.new(st, lg); d.load_dir()
	# aucune quête n'affronte un dragon avant la négociation
	var idx := q.order.find("a15_grand_dragon")
	assert_gt(idx, -1, "quête de la négociation présente")
	for i in idx:
		for s in q.defs[q.order[i]].etapes:
			if s.type == "kill": for k in s.cible: assert_false(str(k).contains("dragon") or str(k) in ["boss_varkharys", "boss_neragor", "boss_tharzul"], "%s : pas de dragon combattu avant la négociation" % q.order[i])
	for k in ["dr_varkharys", "dr_neragor", "dr_tharzul"]: assert_gt(q.order.find(k), idx, k + " vient après la négociation")
	# la négociation se termine sans combat, sur la mission confiée
	var seen := []
	d.run("a15_grand_dragon", func(who, txt, o): seen.append(str(who)); (o[0][1] as Callable).call())
	assert_true(st.has_flag("freres_mission"), "mission des trois frères confiée")
	assert_true("Ysgarath, l'Ancien des cimes" in seen, "Ysgarath parle")
	# vaincus, les frères se retirent et remercient
	for k in ["varkharys", "neragor", "tharzul"]:
		var txt := JSON.stringify(d.defs["dr_%s_fin" % k])
		assert_true(txt.contains("Merci") or txt.contains("remercie"), k + " remercie")
		assert_true(txt.contains("retire") or txt.contains("redescend") or txt.contains("remonte"), k + " se retire")
