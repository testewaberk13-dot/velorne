# Références des magies pour le portage Unreal : les 10 sorts de Feu (traduction exacte de jeu3d) et les
# compétences des 38 autres familles (archétypes), lancés dans un monde de combat à hasard fixe.
# Usage : godot --headless --path . -s res://tools/ue5/reference_magies.gd -- sortie.json
extends SceneTree

const DT := 1.0 / 60.0

func _initialize() -> void:
	var out := {"feu": [], "familles": [], "lancement": [], "au_coup": []}
	var feu := {}
	for id in ["F1", "F2", "F3", "F4", "F5", "F6", "F7", "F8", "F9", "F10"]:
		feu[id] = load("res://data/res/competences/feu/%s.tres" % id) if ResourceLoader.exists("res://data/res/competences/feu/%s.tres" % id) else _cherche(id)
	FireSkills.set_state_skills(feu.F8, feu.F9)
	for fixed in [0.42, 0.9]:
		for id in feu:
			var w := _monde(fixed, id == "F7")
			FireSkills.cast(w, feu[id], _ctx(w))
			for i in 300: w.step(DT)
			out.feu.append(_resume("%s@%.2f" % [id, fixed], w))
	# effets au coup d'arme (Fourreau solaire, Cœur du volcan) et flammes d'esquive
	for fixed in [0.1, 0.6]:
		var w := _monde(fixed, false)
		FireSkills.cast(w, feu.F8, _ctx(w)); FireSkills.cast(w, feu.F9, _ctx(w))
		for i in 6:
			w.strike(w.targets[i % 3], 1.0, false, "physique"); w.step(0.1)
		w.caster.dodge_vel = Vector2(3, -1); FireSkills.on_dodge(w)
		for i in 180: w.step(DT)
		out.au_coup.append(_resume("au_coup@%.2f" % fixed, w))
	# toutes les compétences des autres familles
	var noms := []
	for f in DirAccess.get_files_at("res://data/res/familles"): if f.ends_with(".tres"): noms.append(f.get_basename())
	noms.sort()
	for fam in noms:
		if fam == "feu": continue
		var F: FamilyData = load("res://data/res/familles/%s.tres" % fam)
		for sk in F.skills:
			var w := _monde(0.42, false)
			FamilySpells.cast(w, sk, _ctx(w))
			for i in 240: w.step(DT)
			var r := _resume(sk.id, w); r["famille"] = fam; r["archetype"] = FamilySpells.archetype(sk); r["etat"] = FamilySpells.status_of(sk, FamilySpells.element_of(fam)); r["puissance"] = FamilySpells.power(sk)
			out.familles.append(r)
	# lancement : mana, recharges, ultime, économie de mana
	var w := _monde(0.42, false)
	var c := w.caster; c.mp = 40.0; c.max_mp = 100.0
	var essais := []
	for spec in [["F1", ""], ["F1", ""], ["F3", ""], ["F10", ""], ["F2", "s2"], ["F2", "s3"]]:
		essais.append([spec[0], SkillCaster.try_cast(w, feu[spec[0]], _ctx(w), spec[1]), c.mp])
		w.step(0.5)
	c.ult = 100.0; essais.append(["F10", SkillCaster.try_cast(w, feu.F10, _ctx(w)), c.mp, c.ult])
	c.mana_thrift = true; c.mp = 100.0; c.cooldowns.clear(); essais.append(["F5", SkillCaster.try_cast(w, feu.F5, _ctx(w)), c.mp])
	out.lancement = essais
	var f := FileAccess.open(OS.get_cmdline_user_args()[0], FileAccess.WRITE); f.store_string(JSON.stringify(out)); f.close()
	print("magies : %d scénarios de Feu, %d compétences de familles, %d essais de lancement" % [out.feu.size() + out.au_coup.size(), out.familles.size(), essais.size()])
	quit(0)

func _cherche(id: String) -> SkillData:
	var F: FamilyData = load("res://data/res/familles/feu.tres")
	for s in F.skills: if s.id == id: return s
	return null

func _monde(fixed: float, murs: bool) -> CombatWorld:
	var w := CombatWorld.new(); w.fixed_random = fixed
	var c := CombatCaster.new(); c.base_mag = 40.0; c.base_atk = 30.0; c.crit = 0.05; c.crit_dmg = 1.6; c.pos = Vector2(0, 0); c.mp = 1000.0; c.max_mp = 1000.0; w.caster = c
	if murs: w.is_solid = func(p: Vector2) -> bool: return p.x > 5.0
	var spec := [[Vector2(2.5, 0.8), 400.0, {}, false, false], [Vector2(3.2, 0.4), 900.0, {"feu": 0.3}, false, true], [Vector2(1.0, -1.5), 300.0, {"glace": -0.2}, false, false],
		[Vector2(4.0, 2.0), 5000.0, {"feu": 0.5, "ombre": 0.2}, true, false], [Vector2(-2.0, 1.0), 250.0, {}, false, false]]
	for s in spec:
		var t := CombatTarget.new(); t.pos = s[0]; t.hp = s[1]; t.max_hp = s[1]; t.resistances = s[2]; t.is_boss = s[3]; t.is_heavy = s[4]; t.radius_m = 0.5
		w.add_target(t)
	return w

func _ctx(w: CombatWorld) -> Dictionary:
	return {"t": w.targets[1], "tx": Vector2(3.0, 0.5), "a": 0.3}

func _resume(nom: String, w: CombatWorld) -> Dictionary:
	var cibles := []
	for t in w.targets: cibles.append([t.hp, t.dead, t.burn, t.slow_t, t.root_t, t.stun, t.kb.x, t.kb.y, t.poison, t.curse_until])
	var log := []
	for l in w.log: log.append([l.t, l.e, l.get("dmg", 0.0), l.get("el", ""), l.get("reaction", ""), l.get("crit", false), l.get("src", "")])
	var buffs := {}
	for k in w.caster.buffs: buffs[k] = w.caster.buffs[k]
	return {"nom": nom, "cibles": cibles, "log": log, "buffs": buffs, "dodge": [w.caster.dodge_vel.x, w.caster.dodge_vel.y], "sorts": w.spells.size()}
