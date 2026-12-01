# P1-11 : interface de combat — barres, sorts avec recharge visuelle, armes, réticule, mini-carte, journal de combat.
extends GutTest

var W: Phase1World

func before_each():
	W = load("res://scenes/phase1/phase1_core.tscn").instantiate()
	add_child_autofree(W)
	for m in W.mobs: m.chase = false
	await wait_physics_frames(10)

func test_hud_phase1_complet():
	assert_true(W.hud is HUDPhase1)
	var h: HUDPhase1 = W.hud
	assert_eq(h._spells.size(), 10); assert_eq(h._cd_overlays.size(), 10)
	assert_eq(h._weapons.size(), 7, "7 icônes d'armes")
	assert_not_null(h.minimap, "mini-carte"); assert_not_null(h._reticle, "réticule")
	for k in ["hp", "mp", "sta", "lev", "ult"]: assert_true(h._bars.has(k))

func test_recharge_visible_apres_un_sort():
	var h: HUDPhase1 = W.hud
	W.hero.cast(0)
	await wait_frames(3)
	assert_gt(h._cd_overlays[0].size.y, 0.0, "voile de recharge sur le Brasier")
	assert_eq(h._cd_overlays[1].size.y, 0.0, "pas sur les autres sorts")

func test_arme_courante_en_evidence_et_journal_de_combat():
	var h: HUDPhase1 = W.hud
	W.hero.weapons.equip("lance")
	await wait_frames(2)
	assert_eq(h._weapons[WeaponStyleSystem.ORDER.find("lance")].modulate, Color(1, 0.85, 0.4))
	W.hero.global_position = Vector3(0, 0.05, -0.8); W.lock.current = W.dummies[1]
	await wait_physics_frames(3)
	W.hero.weapons._busy = 0.0; W.hero.weapons.attack(false)
	await wait_physics_frames(3)
	assert_true(h._combat_log.text.contains("Mannequin"), "coup inscrit au journal de combat : %s" % h._combat_log.text)
