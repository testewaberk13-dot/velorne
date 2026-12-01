# P1-05 : jauges de combat — Mana (sorts), Endurance (sprint, saut, esquive ; vol en P1-06), PV, états,
# régénération, coûts, pénurie.
extends GutTest

var W: Phase1World

func before_each():
	W = load("res://scenes/phase1/phase1_core.tscn").instantiate()
	add_child_autofree(W)
	await wait_physics_frames(5)
	for m in W.mobs: m.chase = false
	W.cam.yaw = 0.0

func after_each():
	for a in ["p1_forward", "p1_sprint"]: Input.action_release(a)

func test_un_sort_consomme_du_mana_puis_le_mana_remonte():
	var mp0 := W.bridge.caster.mp
	assert_eq(W.hero.cast(0), "")
	assert_almost_eq(W.bridge.caster.mp, mp0 - 14.0, 0.2)
	var mp1 := W.bridge.caster.mp
	await wait_physics_frames(60)
	assert_gt(W.bridge.caster.mp, mp1 + 2.0, "régénération du mana (4/s)")

func test_penurie_de_mana():
	W.bridge.caster.mp = 5.0; W.hero.mana.regen = 0.0
	assert_eq(W.hero.cast(4), "pas assez de mana")
	assert_eq(W.bridge.caster.mp, 5.0, "rien n'est dépensé")

func test_courir_consomme_l_endurance_et_epuise():
	Input.action_press("p1_forward"); Input.action_press("p1_sprint")
	await wait_physics_frames(60)
	assert_lt(W.hero.stamina, 90.0, "le sprint consomme (12/s)")
	W.hero.stamina = 1.0
	await wait_physics_frames(10)
	assert_true(W.hero.stamina_c.exhausted_state, "épuisé à 0")
	assert_almost_eq(Vector2(W.hero.velocity.x, W.hero.velocity.z).length(), W.hero.walk_speed, 0.4, "repasse à la marche")
	assert_false(W.hero.dodge(), "pas d'esquive quand on est épuisé")

func test_saut_et_esquive_coutent_de_l_endurance():
	await wait_physics_frames(20)  # le héros apparaît 10 cm au-dessus du sol
	var s0 := W.hero.stamina
	assert_true(W.hero.jump()); assert_almost_eq(W.hero.stamina, s0 - 10.0, 0.01)
	await wait_physics_frames(60)
	var s1 := W.hero.stamina
	assert_true(W.hero.dodge()); assert_almost_eq(W.hero.stamina, s1 - 20.0, 0.5)

func test_regeneration_apres_delai_et_sortie_de_penurie():
	W.hero.stamina_c.value = 0.0; W.hero.stamina_c.exhausted_state = true; W.hero.stamina_c._since_use = 0.0
	await wait_physics_frames(30)
	assert_eq(W.hero.stamina, 0.0, "pas de régénération pendant 0,8 s")
	await wait_physics_frames(60)
	assert_gt(W.hero.stamina, 5.0, "puis régénère (18/s)")
	await wait_seconds(1.3)
	assert_false(W.hero.stamina_c.exhausted_state, "sort de l'épuisement à 25 %")

func test_pv_degats_regeneration_et_etats():
	W.hero.health.damage(30)
	assert_eq(W.hero.hp, 70.0)
	await wait_physics_frames(30)
	assert_eq(W.hero.hp, 70.0, "pas de régénération juste après un coup")
	W.hero.health._since_hit = 10.0
	await wait_physics_frames(30)
	assert_gt(W.hero.hp, 70.0, "régénération hors combat")
	W.hero.status.apply("slow", 2.0)
	assert_eq(W.hero.status.speed_mult(), 0.5, "ralenti")
	W.hero.status.apply("stun", 0.5)
	assert_eq(W.hero.status.speed_mult(), 0.0, "étourdi")

func test_hud_affiche_les_jauges_des_composants():
	W.hero.stamina = 42.0
	await wait_frames(2)
	assert_almost_eq(W.hud._bars.sta.value, W.hero.stamina, 1.0)
	assert_eq(W.hud._bars.hp.value, W.hero.hp)
	var save := {}
	for c in [W.hero.health, W.hero.mana, W.hero.stamina_c]: save.merge(c.to_dict())
	for k in ["hp", "maxhp", "mp", "maxmp", "sta", "maxsta"]: assert_true(save.has(k), "clé de sauvegarde %s" % k)
