# Produit les valeurs de référence (exécution du vrai code Godot) pour vérifier le portage C++ vers Unreal.
# Usage : godot --headless --path . -s res://tools/ue5/references_regles.gd -- sortie.json
extends SceneTree

func _initialize() -> void:
	var out := {"spin": [], "combat": []}
	# --- Magic Spin : 6000 tirages sur des graines différentes ; on enregistre la suite de hasard consommée
	var rules := SpinRules.new()
	var since := 0
	for seed in range(1, 6001):
		var trace := RandomNumberGenerator.new(); trace.seed = seed
		var seq: Array = []
		for k in 8: seq.append(trace.randf())
		var rng := RandomNumberGenerator.new(); rng.seed = seed
		var r: Dictionary = rules.spin(rng, since)
		out.spin.append({"seq": seq, "since": since, "tier": r.tier, "forced": r.forced, "double": r.double, "tier2": r.tier2, "since_after": r.since})
		since = r.since
	# --- Noyau de combat : scénarios à hasard fixe
	for sc in _scenarios(): out.combat.append(sc)
	var f := FileAccess.open(OS.get_cmdline_user_args()[0], FileAccess.WRITE); f.store_string(JSON.stringify(out)); f.close()
	print("références écrites : %d tirages, %d scénarios" % [out.spin.size(), out.combat.size()])
	quit(0)

func _cible(w: CombatWorld, pos: Vector2, hp: float, res: Dictionary, boss := false, heavy := false) -> CombatTarget:
	var t := CombatTarget.new(); t.pos = pos; t.hp = hp; t.max_hp = hp; t.resistances = res; t.is_boss = boss; t.is_heavy = heavy; t.radius_m = 0.5
	return w.add_target(t)

func _monde(fixed: float) -> CombatWorld:
	var w := CombatWorld.new(); w.fixed_random = fixed
	var c := CombatCaster.new(); c.base_mag = 37.0; c.base_atk = 23.0; c.crit = 0.25; c.crit_dmg = 1.8; c.pos = Vector2(0, 0); w.caster = c
	return w

func _resume(nom: String, w: CombatWorld) -> Dictionary:
	var cibles := []
	for t in w.targets: cibles.append({"hp": t.hp, "dead": t.dead, "burn": t.burn, "slow": t.slow_t, "root": t.root_t, "stun": t.stun, "kbx": t.kb.x, "kby": t.kb.y})
	var log := []
	for l in w.log: log.append({"t": l.t, "e": l.e, "dmg": l.get("dmg", 0.0), "el": l.get("el", ""), "reaction": l.get("reaction", ""), "crit": l.get("crit", false), "src": l.get("src", "")})
	return {"nom": nom, "cibles": cibles, "log": log}

func _scenarios() -> Array:
	var r := []
	for fixed in [0.0, 0.1, 0.24, 0.5, 0.77, 0.99]:
		var w := _monde(fixed)
		var a := _cible(w, Vector2(3, 1), 500.0, {"feu": 0.2, "glace": -0.3})
		var b := _cible(w, Vector2(-2, 4), 2000.0, {"foudre": 0.5}, true)
		var c := _cible(w, Vector2(0, -6), 300.0, {}, false, true)
		w.strike(a, 1.4, false, "physique")
		w.strike(b, 2.0, true, "foudre", 200.0, 1.0)
		w.innate_hit(a, 1.1, "burn", 3, "feu", 90.0)
		for i in 9: w.step(0.25)
		w.strike(a, 1.0, true, "glace")                 # choc thermique sur brûlure
		w.apply_status(c, "slow"); w.strike(c, 1.2, true, "foudre", 60.0, 0.5)   # conduction
		w.step(1.6)
		w.apply_status(c, "slow"); w.strike(c, 0.8, true, "feu")                   # fonte
		c.poison = 2.0; w.step(1.6); w.strike(c, 0.5, true, "feu")                 # explosion toxique
		b.curse_until = w.time + 5.0; w.strike(b, 1.0, true, "lumiere")            # purification
		w.innate_hit(b, 3.0, "root", 5, "ombre", 150.0, 2.0)
		w.innate_hit(c, 50.0, "stun", 2, "terre", 300.0)                           # mort
		w.caster.buffs["volcan"] = w.time + 10.0; w.strike(a, 1.0, true, "arcane", 120.0, 0.0, true); w.strike(a, 1.0, false, "physique", 120.0, 0.0, true)
		r.append(_resume("scenario_hasard_%.2f" % fixed, w))
	return r
