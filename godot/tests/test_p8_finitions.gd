# P8 : finitions — effets des renforcements, distance d'affichage selon la qualité, texte d'aide, chef renommé.
extends GutTest

var W: BrumevalWorld

func before_each():
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W); await wait_physics_frames(20); W.day.auto = false; W.quest.step = P2IntroQuest.DONE

func test_renforcements_ont_un_effet():
	var c := W.bridge.caster; var t := W.bridge.world.time
	c.buffs["shield"] = t + 5.0; c.buffs["haste"] = t + 5.0
	W.bridge.physics_step(1.0 / 60.0)
	assert_almost_eq(W.hero.damage_taken_mult, 0.7, 0.001); assert_almost_eq(W.hero.buff_speed, 1.2, 0.001)
	var hp0: float = W.hero.health.value
	DamageSystem.hit_hero(W.hero, {"dmg": 10.0, "color": "jaune"})
	assert_almost_eq(hp0 - W.hero.health.value, 7.0, 0.01, "bouclier : −30 %")
	c.buffs.clear(); W.bridge.physics_step(1.0 / 60.0)
	assert_eq(W.hero.damage_taken_mult, 1.0); assert_eq(W.hero.buff_speed, 1.0)

func test_distance_d_affichage_selon_qualite():
	W.quality = "performance"; W.streamer.enabled = false
	var r := W.streamer.load_region("desert")
	var mm := r.find_children("*", "MultiMeshInstance3D", false, false)
	assert_gt(mm.size(), 0); assert_eq((mm[0] as MultiMeshInstance3D).visibility_range_end, 80.0)

func test_aide_et_noms():
	assert_false("Phase 1 — Feu" in "\n".join(W.hud._lines))
	assert_eq(BountyHuntSystem.BOUNTIES["Q-CRIM-01"].chief, "Aldous, le Sergent Déchu", "pas d'homonyme avec Varn (Mines)")
	assert_eq(BountyHuntSystem.BOUNTIES["Q-CRIM-03"].chief, "Garrik Bras-d'Enclume", "décision du créateur")
