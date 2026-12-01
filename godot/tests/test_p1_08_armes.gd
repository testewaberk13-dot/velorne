# P1-08 : les 7 styles d'armes ont chacun un rythme, une allonge, un angle, des combos et des règles de garde /
# d'esquive distincts ; l'arc tire des flèches ; le katana a sa ruée « iai » ; la synergie Épée + Feu s'applique.
extends GutTest

var W: Phase1World
var WS: WeaponStyleSystem

func before_each():
	W = load("res://scenes/phase1/phase1_core.tscn").instantiate()
	add_child_autofree(W)
	for m in W.mobs: m.chase = false
	WS = W.hero.weapons
	await wait_physics_frames(20)
	W.bridge.auto_step = false
	W.bridge.world.fixed_random = 0.5

## Place le mannequin central à « dist » mètres devant le héros (angle « ang » par rapport à la visée).
func _setup(dist: float, ang := 0.0) -> P1Enemy:
	var d: P1Enemy = W.dummies[1]
	W.hero.global_position = Vector3(0, 0.05, 6)
	var a := -PI / 2.0 + ang
	var p := Vector2(0, 6) + Vector2(cos(a), sin(a)) * dist
	d.global_position = Vector3(p.x, 0.05, p.y); d.target.pos = p
	for o in W.dummies: if o != d: o.target.pos = Vector2(100, 100); o.global_position = Vector3(100, 0, 100)
	W.lock.current = null; W.cam.yaw = 0.0
	return d

func _swing(heavy := false) -> int:
	WS._busy = 0.0
	return WS.attack(heavy)

func test_les_7_styles_existent_et_s_equipent():
	assert_eq(WS.ORDER.size(), 7)
	for id in WS.ORDER:
		WS.equip(id)
		assert_eq(WS.current, id)
		assert_not_null(WS.style()); assert_not_null(WS.weapon())
		assert_eq(W.bridge.caster.base_atk, WS.ATK_BASE + WS.weapon().base_damage, "%s : atk = base + arme" % id)

func test_identites_distinctes():
	var sig := {}
	for id in WS.ORDER:
		WS.equip(id)
		sig[id] = [snappedf(WS.swing_time(), 0.01), snappedf(WS.reach_m(false), 0.01), snappedf(WS.half_arc(false), 0.01), WS.style().combos.size(), WS.knockback(false), WS.guard_mult(), WS.dodge_cost_mult()]
	var uniq := {}
	for id in sig: uniq[str(sig[id])] = id
	assert_eq(uniq.size(), 7, "7 profils différents : %s" % str(sig))
	WS.equip("dagues"); var t_dag := WS.swing_time()
	WS.equip("faux"); var t_faux := WS.swing_time()
	assert_lt(t_dag, t_faux * 0.5, "les dagues frappent plus de deux fois plus vite que la faux")
	WS.equip("lance"); var r_lance := WS.reach_m(false)
	WS.equip("dagues"); assert_gt(r_lance, WS.reach_m(false) * 1.6, "la lance porte bien plus loin que les dagues")

func test_allonge_reelle_de_chaque_arme():
	for id in WS.ORDER:
		if id == "arc": continue
		WS.equip(id)
		var reach := WS.reach_m(false) + W.dummies[1].target.radius_m * 0.6
		_setup(reach - 0.1)
		assert_eq(_swing(), 1, "%s : touche juste avant sa portée (%.2f m)" % [id, reach])
		_setup(reach + 0.25)
		assert_eq(_swing(), 0, "%s : rate juste après" % id)

func test_angle_faux_large_lance_etroite():
	WS.equip("faux"); _setup(1.0, 1.4)
	assert_eq(_swing(), 1, "la faux balaie sur le côté (80°)")
	WS.equip("lance"); _setup(1.0, 1.0)
	assert_eq(_swing(), 0, "la lance ne touche pas à 57° de côté")
	_setup(1.0, 0.3)
	assert_eq(_swing(), 1, "mais touche dans l'axe")

func test_combos_enchaines_et_fenetre():
	WS.equip("dagues"); _setup(0.8)
	var steps := []
	for i in 5:
		steps.append(WS.combo); _swing()
		WS._busy = 0.0
	assert_eq(steps, [0, 1, 2, 3, 0], "combo des dagues en 4 coups")
	WS.equip("epee"); _setup(0.8)
	_swing(); WS._busy = 0.0; WS._combo_t = 0.0; WS.physics(0.016)
	assert_eq(WS.combo, 0, "hors de la fenêtre, le combo repart à zéro")

func test_recul_etourdissement_et_lourde():
	WS.equip("bouclier"); var d := _setup(0.8)
	_swing()
	var ev: Dictionary = W.bridge.world.log[-1]
	assert_eq(ev.kb, 220.0, "recul du bouclier"); assert_eq(ev.stun, 0.35, "le bouclier étourdit")
	WS.equip("epee"); _setup(0.8)
	_swing()
	var light: float = W.bridge.world.log[-1].dmg
	_swing(true)
	var heavy: float = W.bridge.world.log[-1].dmg
	assert_almost_eq(heavy / light, 1.6 + 0.5 * 1.4, 0.05, "lourde = 1,6 + charge × 1,4")

func test_arc_tire_des_fleches_et_le_tir_charge_perce():
	WS.equip("arc"); var d := _setup(7.0)
	assert_eq(_swing(), 0, "la flèche touche en vol, pas au moment du tir")
	var i0 := W.bridge.world.log.size()
	for i in 60: W.bridge.physics_step(1.0 / 60.0)
	assert_gt(W.bridge.world.log.size(), i0, "la flèche atteint la cible à 7 m")
	_setup(12.0)
	i0 = W.bridge.world.log.size(); _swing()
	for i in 70: W.bridge.physics_step(1.0 / 60.0)
	assert_eq(W.bridge.world.log.size(), i0, "portée limitée (0,9 s de vol ≈ 9,3 m)")
	_setup(5.0); W.dummies[0].global_position = Vector3(0, 0.05, 3); W.dummies[0].target.pos = Vector2(0, 3)
	i0 = W.bridge.world.log.size(); _swing(true)
	for i in 40: W.bridge.physics_step(1.0 / 60.0)
	var targets := {}
	for k in range(i0, W.bridge.world.log.size()): targets[int(W.bridge.world.log[k].e)] = true
	assert_eq(targets.size(), 2, "le tir chargé traverse deux cibles alignées")

func test_katana_iai_ruee_invulnerable():
	WS.equip("katana"); _setup(3.0)
	var hits := _swing(true)
	assert_eq(hits, 1, "la ruée tranche la cible sur son trajet")
	assert_gt(W.hero.iframes, 0.3, "invulnérable pendant la ruée")
	assert_gt(W.hero.dodge_t, 0.0, "déplacement fulgurant")

func test_garde_et_esquive_selon_le_style():
	WS.equip("bouclier"); W.hero.guarding = true; W.hero.guard_pressed_at = -10.0
	var r := DamageSystem.hit_hero(W.hero, {"dmg": 20, "color": DamageSystem.YELLOW})
	assert_almost_eq(r.dmg, 3.0, 0.01, "le bouclier garde mieux (× 0,15)")
	W.hero.guarding = false
	WS.equip("dagues"); W.hero.stamina = 100; W.hero.dodge_cd = 0.0
	W.hero.dodge(); assert_almost_eq(W.hero.stamina, 90.0, 0.01, "esquive économe des dagues (10 au lieu de 20)")
	WS.equip("arc"); W.hero.guarding = true; W.hero.guard_pressed_at = Time.get_ticks_msec() / 1000.0
	assert_false(W.hero.in_parry_window(), "pas de parade à l'arc")

func test_synergie_epee_feu_et_effets_au_coup():
	WS.equip("epee"); var d := _setup(0.8)
	W.bridge.caster.mp = 100
	_swing(true)
	assert_eq(d.target.burn, 3.0, "Lame ardente : la lourde enflamme")
	assert_eq(W.bridge.caster.mp, 97.0, "coût de 3 mana")
	W.hero.cast(7)   # Fourreau solaire : les coups d'arme ajoutent du feu
	var i0 := W.bridge.world.log.size()
	_swing()
	var els := []
	for k in range(i0, W.bridge.world.log.size()): els.append(W.bridge.world.log[k].el)
	assert_true(els.has("physique") and els.has("feu"), "arme + feu du Fourreau : %s" % str(els))
