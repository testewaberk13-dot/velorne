# G-04 : les 10 compétences Feu traduites en GDScript reproduisent les mesures réelles de jeu3d gelé
# (data/mesures/feu_jeu3d.json, produit par tools/mesures_jeu3d/mesurer_feu.py) : mêmes cibles touchées,
# même nombre de touches, dégâts à ±5 %, mêmes états (brûlure, ralentissement, immobilisation, étourdissement),
# même coût en mana et même recharge.
extends GutTest

const TOL := 0.05
var M: Dictionary
var skills := {}

func before_all():
	M = JSON.parse_string(FileAccess.get_file_as_string("res://data/mesures/feu_jeu3d.json"))
	var fam: FamilyData = load("res://data/res/familles/feu.tres")
	for s in fam.skills: skills[int(s.id.substr(1))] = s
	FireSkills.set_state_skills(skills[8], skills[9])

func _run(sc: Dictionary) -> Dictionary:
	var w := CombatWorld.new()
	w.fixed_random = float(sc.get("rnd", 0.5))
	var c := CombatCaster.new()
	c.base_mag = M.mag; c.base_atk = M.atk; c.crit = 0.0; c.max_mp = 500; c.mp = 500
	c.ult = 100.0 if sc.get("ult", false) else 0.0
	w.caster = c
	for d in sc.dummies:
		var t := CombatTarget.new()
		t.pos = Vector2(d[0], d[1]) / 32.0; t.radius_m = 13.0 / 32.0; t.hp = 1e9; t.max_hp = 1e9
		w.add_target(t)
	var E: Dictionary = sc.resultat.E
	var ctx := {"t": w.targets[int(E.t)] if E.t != null else null, "tx": Vector2(E.tx, E.ty) / 32.0, "a": float(E.a)}
	var sk: SkillData = skills[int(sc.n)]
	var mp0 := c.mp
	var err := SkillCaster.try_cast(w, sk, ctx, "s1")
	assert_eq(err, "", "%s : lancement" % sc.id)
	var cost := mp0 - c.mp
	var cd := float(c.cooldowns.get("s1", 0.0))
	var pins := []
	for t in w.targets: pins.append(t.pos)
	var st := []
	for t in w.targets: st.append({"burn": 0.0, "slow": 0.0, "root": 0.0, "stun": 0.0})
	var strikes: Array = sc.get("strikes", []).duplicate()
	var dodges: Array = sc.get("dodge", []).duplicate()
	var tsim := 0.0
	for i in int(round(float(sc.dur) * 60.0)):
		while strikes.size() > 0 and tsim >= float(strikes[0][0]):
			var s = strikes.pop_front(); w.strike(w.targets[int(s[1])], 1.0, false, "physique")
		while dodges.size() > 0 and tsim >= float(dodges[0]):
			dodges.pop_front(); c.dodge_vel = Vector2.ZERO; FireSkills.on_dodge(w)
		w.step(1.0 / 60.0); tsim += 1.0 / 60.0
		for k in w.targets.size():
			var t := w.targets[k]
			st[k].burn = max(st[k].burn, t.burn); st[k].slow = max(st[k].slow, t.slow_t); st[k].root = max(st[k].root, t.root_t); st[k].stun = max(st[k].stun, t.stun)
			t.pos = pins[k]; t.kb = Vector2.ZERO; t.hp = 1e9; t.dead = false
	return {"cost": cost, "cd": cd, "ult": c.ult, "log": w.log, "status": st}

func _totals(log: Array) -> Dictionary:
	var tot := {}
	for ev in log:
		if not ev.has("dmg"): continue
		var k := str(int(ev.e))
		if not tot.has(k): tot[k] = {"sort": 0.0, "brulure": 0.0, "coups_sort": 0, "coups_brulure": 0, "kb": []}
		tot[k][ev.src] += float(ev.dmg); tot[k]["coups_" + ev.src] += 1
		if ev.src == "sort": tot[k].kb.append(float(ev.kb))
	for k in tot: tot[k].kb.sort()
	return tot

func _close(a: float, b: float) -> bool:
	return absf(a - b) <= TOL * max(1.0, absf(b))

func test_les_10_competences_feu_sont_traduites_et_rattachees():
	assert_eq(skills.size(), 10)
	for n in skills:
		var s: SkillData = skills[n]
		assert_false(s.has_code_effect, "%s : effets traduits" % s.id)
		assert_true(s.effects.size() >= 2, "%s : effets typés dans la fiche" % s.id)
		assert_eq(s.validate().size(), 0, "%s : %s" % [s.id, s.validate()])

func test_scenarios_mesures_dans_jeu3d():
	assert_eq(M.source_commit, "08c7b12")
	assert_eq(M.scenarios.size(), 11)
	var ecarts := []
	for sc in M.scenarios:
		var r := _run(sc)
		var res: Dictionary = sc.resultat
		assert_eq(r.cost, float(res.cost), "%s : coût en mana" % sc.id)
		assert_eq(r.cd, float(res.cd), "%s : recharge" % sc.id)
		if sc.get("ult", false): assert_eq(r.ult, float(res.ultAfter), "%s : jauge d'ultime consommée" % sc.id)
		var mine := _totals(r.log)
		var ref: Dictionary = sc.totaux
		assert_eq(mine.keys().size(), ref.keys().size(), "%s : mêmes cibles touchées (%s / %s)" % [sc.id, mine.keys(), ref.keys()])
		for k in ref:
			assert_true(mine.has(k), "%s : mannequin %s touché" % [sc.id, k])
			if not mine.has(k): continue
			var a: Dictionary = mine[k]; var b: Dictionary = ref[k]
			assert_eq(a.coups_sort, int(b.coups_sort), "%s/%s : nombre de touches du sort" % [sc.id, k])
			assert_eq(a.coups_brulure, int(b.coups_brulure), "%s/%s : nombre de touches de brûlure" % [sc.id, k])
			assert_true(_close(a.sort, float(b.sort)), "%s/%s : dégâts du sort %.1f / mesuré %.1f" % [sc.id, k, a.sort, b.sort])
			assert_true(_close(a.brulure, float(b.brulure)), "%s/%s : dégâts de brûlure %.1f / mesuré %.1f" % [sc.id, k, a.brulure, b.brulure])
			ecarts.append(absf(a.sort + a.brulure - float(b.sort) - float(b.brulure)) / max(1.0, float(b.sort) + float(b.brulure)))
		# reculs des touches du sort (identiques événement par événement)
		var refkb := {}
		for ev in res.log:
			if ev.has("dmg") and ev.src == "sort":
				var k := str(int(ev.e)); if not refkb.has(k): refkb[k] = []
				refkb[k].append(float(ev.kb))
		for k in refkb:
			refkb[k].sort()
			if mine.has(k): assert_eq(mine[k].kb, refkb[k], "%s/%s : reculs" % [sc.id, k])
		# états
		for k in sc.dummies.size():
			var ms: Dictionary = res.status[k]; var gs: Dictionary = r.status[k]
			for key in ["burn", "slow", "root"]:
				assert_eq(gs[key] > 0.0, float(ms[key]) > 0.0, "%s/%d : état %s" % [sc.id, k, key])
			assert_true(_close(gs.stun, float(ms.stun)) or absf(gs.stun - float(ms.stun)) < 0.02, "%s/%d : étourdissement %.3f / %.3f" % [sc.id, k, gs.stun, ms.stun])
	var mx := 0.0
	for e in ecarts: mx = max(mx, e)
	gut.p("Écart maximal sur les dégâts totaux par mannequin : %.2f %%" % (mx * 100.0))

func test_recharge_mana_et_ultime_bloquent_le_lancement():
	var w := CombatWorld.new(); var c := CombatCaster.new(); c.base_mag = 40; c.mp = 10; w.caster = c
	assert_eq(SkillCaster.try_cast(w, skills[1], {"t": null, "tx": Vector2(3, 0), "a": 0.0}), "pas assez de mana")
	c.mp = 100
	assert_eq(SkillCaster.try_cast(w, skills[1], {"t": null, "tx": Vector2(3, 0), "a": 0.0}), "")
	assert_eq(SkillCaster.try_cast(w, skills[1], {"t": null, "tx": Vector2(3, 0), "a": 0.0}), "en recharge")
	for i in 181: w.step(1.0 / 60.0)
	assert_eq(SkillCaster.try_cast(w, skills[1], {"t": null, "tx": Vector2(3, 0), "a": 0.0}), "", "recharge de 3 s écoulée")
	c.ult = 50
	assert_eq(SkillCaster.try_cast(w, skills[10], {"t": null, "tx": Vector2(3, 0), "a": 0.0}), "ultime pas encore chargé")
	# P7 : les autres familles sont désormais lançables (archétypes FamilySpells) ; avant P7 : « famille non traduite »
	var other: SkillData = load("res://data/res/competences/eau/Geau1.tres")
	assert_eq(SkillCaster.try_cast(w, other, {"t": null, "tx": Vector2(3, 0), "a": 0.0}), "")

func test_resistances_et_boss():
	var w := CombatWorld.new(); var c := CombatCaster.new(); c.base_mag = 40; w.caster = c; w.fixed_random = 0.5
	var slime: EnemyData = load("res://data/res/ennemis/slime.tres")  # feu : -0,3 (faiblesse)
	var t := w.add_target(CombatTarget.from_enemy(slime, Vector2(1, 0)))
	t.hp = 1e6
	FireSkills.fire_hit(w, t, FireSkills.base(w, 40, 1.2), 100)
	assert_eq(w.log[-1].dmg, roundf(62 * 1.3), "faiblesse au feu de la gelée : +30 %")
	var boss := CombatTarget.new(); boss.is_boss = true; boss.hp = 1e6; w.add_target(boss)
	w.damage(boss, 10, false, Vector2.RIGHT, 320, 0.9, "feu")
	assert_eq(boss.stun, 0.0, "un boss n'est pas étourdi")
	assert_almost_eq(boss.kb.x, 320 / 32.0 * 0.25, 0.001, "recul d'un boss × 0,25")
