# Références des 7 styles d'armes pour le portage Unreal (scène Phase 1 réelle, hasard fixe).
# Usage : godot --headless --path . -s res://tools/ue5/reference_armes.gd -- sortie.json
extends SceneTree

func _initialize() -> void:
	var W: Phase1World = load("res://scenes/phase1/phase1_core.tscn").instantiate()
	root.add_child(W)
	for i in 20: await physics_frame
	for m in W.mobs: m.chase = false
	W.bridge.auto_step = false
	W.bridge.world.fixed_random = 0.5
	var WS: WeaponStyleSystem = W.hero.weapons
	var out := {"styles": {}, "touches": [], "combos": {}, "iai": []}
	var d: P1Enemy = W.dummies[1]
	for id in WS.ORDER:
		WS.equip(id)
		var c := W.bridge.caster
		out.styles[id] = {"swing": WS.swing_time(), "reach": WS.reach_m(false), "reach_h": WS.reach_m(true), "arc": WS.half_arc(false), "arc_h": WS.half_arc(true),
			"kb": WS.knockback(false), "kb_h": WS.knockback(true), "stun": WS.stun(false), "stun_h": WS.stun(true), "guard": WS.guard_mult(), "parry": WS.parry_window(),
			"dodge": WS.dodge_cost_mult(), "atk": c.base_atk, "crit": c.crit, "crit_dmg": c.crit_dmg, "rayon_cible": d.target.radius_m}
		# combo : 6 coups légers à la suite
		var steps := []
		WS.combo = 0
		for i in 6: steps.append(WS.combo); WS._busy = 0.0; WS.combo = (WS.combo + 1) % max(1, WS.style().combos.size())
		out.combos[id] = steps
		if id == "arc": continue
		# grille de touches : distance × angle, coup léger et lourd
		for heavy in [false, true]:
			for dist in [0.3, 0.8, 1.2, 1.6, 2.0, 2.4, 2.8]:
				for ang in [0.0, 0.5, 1.0, 1.3, 1.6, 2.2, 3.0]:
					W.hero.global_position = Vector3(0, 0.05, 6)
					var a: float = -PI / 2.0 + ang
					var p: Vector2 = Vector2(0, 6) + Vector2(cos(a), sin(a)) * dist
					d.target.pos = p; d.target.hp = 1.0e9; d.target.dead = false
					for o in W.dummies: if o != d: o.target.pos = Vector2(100, 100)
					var n0 := W.bridge.world.log.size()
					var hits := WS.melee_hit(-PI / 2.0, heavy, (1.6 + float(WS.tune().charge) * 1.4) if heavy else 1.0)
					var dmg := 0.0
					if W.bridge.world.log.size() > n0: dmg = W.bridge.world.log[-1].dmg
					out.touches.append([id, heavy, dist, ang, hits, dmg])
	# katana « iai » : ruée de 4 m
	WS.equip("katana")
	for spec in [[0.0, 1.0], [0.0, 3.9], [0.0, 4.6], [0.7, 2.0], [1.0, 2.0], [0.0, -0.5]]:
		W.hero.global_position = Vector3(0, 0.05, 6)
		var a := -PI / 2.0
		var dir := Vector2(cos(a), sin(a))
		var p: Vector2 = Vector2(0, 6) + dir * float(spec[1]) + Vector2(-dir.y, dir.x) * float(spec[0])
		d.target.pos = p; d.target.hp = 1.0e9; d.target.dead = false
		for o in W.dummies: if o != d: o.target.pos = Vector2(100, 100)
		out.iai.append([spec[0], spec[1], WS._iai(a)])
	var f := FileAccess.open(OS.get_cmdline_user_args()[0], FileAccess.WRITE); f.store_string(JSON.stringify(out)); f.close()
	print("armes : %d styles, %d touches, %d essais de ruée" % [out.styles.size(), out.touches.size(), out.iai.size()])
	quit(0)
