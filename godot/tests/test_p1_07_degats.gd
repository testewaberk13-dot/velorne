# P1-07 : système de dégâts — coups reçus (esquive, garde, parade, brise-garde, télégraphes rouge / jaune /
# bleu), coups donnés (faiblesse, résistance, critique, recul, déséquilibre, arrêt sur image), mort, réapparition,
# récompense ; Hitbox, Projectile et zone au sol.
extends GutTest

var W: Phase1World
var H: PlayerController3D

func before_each():
	W = load("res://scenes/phase1/phase1_core.tscn").instantiate()
	add_child_autofree(W)
	for m in W.mobs: m.chase = false
	H = W.hero
	await wait_physics_frames(20)

func after_each():
	Input.action_release("p1_guard")

func _atk(color: String, dmg := 20.0) -> Dictionary:
	return {"dmg": dmg, "color": color, "attacker": W.mobs[1], "from": H.global_position + Vector3(0, 0, -2)}

func test_coup_normal_et_reaction():
	var r := DamageSystem.hit_hero(H, _atk(DamageSystem.YELLOW))
	assert_eq(r.result, "touche"); assert_eq(H.hp, 80.0)
	assert_gt(H._react_t, 0.0, "recul visible")

func test_esquive_annule_tout_meme_le_rouge():
	H.dodge()
	assert_eq(DamageSystem.hit_hero(H, _atk(DamageSystem.RED)).result, "esquive")
	assert_eq(H.hp, 100.0)

func test_garde_reduit_le_jaune_et_coute_de_l_endurance():
	H.guarding = true; H.guard_pressed_at = -10.0
	var s0 := H.stamina
	var r := DamageSystem.hit_hero(H, _atk(DamageSystem.YELLOW))
	assert_eq(r.result, "garde"); assert_almost_eq(H.hp, 100.0 - 20.0 * 0.3, 0.01)
	assert_almost_eq(s0 - H.stamina, 16.0, 0.01)

func test_parade_annule_et_desequilibre_l_attaquant():
	H.guarding = true; H.guard_pressed_at = Time.get_ticks_msec() / 1000.0
	var r := DamageSystem.hit_hero(H, _atk(DamageSystem.YELLOW))
	assert_eq(r.result, "parade"); assert_eq(H.hp, 100.0)
	assert_gt(W.mobs[1].stagger_t, 1.0, "attaquant déséquilibré")

func test_rouge_non_gardable():
	H.guarding = true; H.guard_pressed_at = Time.get_ticks_msec() / 1000.0
	var r := DamageSystem.hit_hero(H, _atk(DamageSystem.RED))
	assert_eq(r.result, "touche", "ni garde ni parade contre le rouge"); assert_eq(H.hp, 80.0)

func test_bleu_mal_garde_et_pas_de_parade():
	H.guarding = true; H.guard_pressed_at = Time.get_ticks_msec() / 1000.0
	var r := DamageSystem.hit_hero(H, _atk(DamageSystem.BLUE))
	assert_eq(r.result, "garde", "pas de parade sur le bleu"); assert_almost_eq(H.hp, 100.0 - 20.0 * 0.6, 0.01)

func test_brise_garde():
	H.guarding = true; H.guard_pressed_at = -10.0; H.stamina = 5.0
	var r := DamageSystem.hit_hero(H, _atk(DamageSystem.YELLOW, 30.0))
	assert_eq(r.result, "garde_brisee")
	assert_true(H.status.has("stun"), "étourdi après une garde brisée"); assert_true(H.stamina_c.exhausted_state)

func test_faiblesse_resistance_critique_recul_desequilibre_arret_sur_image():
	var slime: P1Enemy = W.mobs[0]   # Gelée verte : feu -0,3 (faiblesse), poison +0,5 (résistance)
	W.bridge.world.fixed_random = 0.5; W.bridge.caster.crit = 0.0
	var d1 := W.bridge.world.damage(slime.target, 10, false, Vector2.ZERO, 0, 0, "feu")
	var d2 := W.bridge.world.damage(slime.target, 10, false, Vector2.ZERO, 0, 0, "poison")
	assert_eq(d1, 13.0, "faiblesse au feu"); assert_eq(d2, 5.0, "résistance au poison")
	slime.target.hp = 1e6; slime.target.max_hp = 1e6
	W.bridge.caster.crit = 1.0
	W.bridge.world.strike(slime.target, 1.0, false, "physique")
	assert_true(W.bridge.world.log[-1].crit, "critique"); assert_eq(W.bridge.world.log[-1].dmg, roundf(30 * 1.6))
	W.bridge.caster.crit = 0.0
	var gob: P1Enemy = W.mobs[1]
	H.global_position = gob.global_position + Vector3(0, 0, 1.5); W.bridge.caster.pos = Vector2(H.global_position.x, H.global_position.z)
	var a := atan2(gob.global_position.z - H.global_position.z, gob.global_position.x - H.global_position.x)
	assert_eq(W.bridge.weapon_strike(a, 2.0, deg_to_rad(110), 1.0), 1)
	assert_gt(gob.target.kb.length() + gob.kb_vel.length(), 0.0, "recul")
	assert_gt(H.hitstop, 0.0, "arrêt sur image du héros"); assert_gt(gob.freeze_t, 0.0, "et de la cible")
	gob.on_hit(gob.target.max_hp * 0.25, "arme")
	assert_gt(gob.stagger_t, 0.0, "déséquilibre (interruption)")

func test_mort_reapparition_et_recompense():
	var slime: P1Enemy = W.mobs[0]
	W.bridge.world.damage(slime.target, 999, false, Vector2.ZERO, 0, 0, "physique")
	W.bridge.physics_step(1.0 / 60.0)
	assert_eq(H.kills, 1); assert_eq(H.xp, slime.data.xp, "récompense d'XP")
	H.health.damage(200)
	assert_true(H.health.is_dead()); assert_false(H.input_enabled)
	await wait_seconds(3.3)
	assert_eq(H.hp, H.max_hp, "le héros se relève"); assert_true(H.input_enabled)

func test_hitbox_projectile_et_zone_au_sol():
	var area := DamageSystem.AreaEffect.new(H, H.global_position, 2.0, 0.3, {"dmg": 15, "color": DamageSystem.RED})
	W.add_child(area)
	await wait_physics_frames(25)
	assert_eq(H.hp, 85.0, "zone au sol rouge après 0,3 s d'annonce")
	var p := DamageSystem.Projectile.new(H, H.global_position + Vector3(0, 0.9, -4), Vector3(0, 0, 10), {"dmg": 10, "color": DamageSystem.BLUE})
	W.add_child(p)
	await wait_physics_frames(40)
	assert_eq(H.hp, 75.0, "projectile")
	var hb := DamageSystem.Hitbox.new(Vector3(2, 2, 2), {"dmg": 5, "color": DamageSystem.YELLOW})
	W.add_child(hb); hb.global_position = H.global_position + Vector3(0, 1, 0)
	await wait_physics_frames(3)
	assert_true(hb.check(), "la boîte de touche rencontre la zone du héros"); assert_false(hb.check(), "une seule fois")
	assert_eq(H.hp, 70.0)
