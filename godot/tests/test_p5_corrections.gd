# Corrections relevées en P5 : la limite sud de la région (P2) coupait la maison abandonnée et le panneau d'entrée.
extends GutTest

var W: BrumevalWorld

func before_each():
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W); await wait_physics_frames(20); W.day.auto = false; W.quest.step = P2IntroQuest.DONE

func test_maison_abandonnee_accessible_malgre_la_limite_sud():
	for id in ["ab_lettre", "ab_berceau", "ab_portrait", "ab_journal", "ab_plancher"]:
		var it: Dictionary = W.v4.D.interact.filter(func(i): return i.id == id)[0]
		assert_ne(W.v4.blocked(float(it.x), float(it.z), 0.1), "bord", id + " : pas « bord »")
	assert_eq(W.v4.blocked(2.6, 22.0, 0.3), "bord", "au-delà, la région du marais reste fermée")

func test_panneau_et_souche_ramenes_dans_la_region():
	for id in ["panneau", "souche_renard"]:
		assert_true(W.bru_life.relocated.has(id), id)
		var it: Dictionary = W.v4.D.interact.filter(func(i): return i.id == id)[0]
		assert_true(W.v4.in_region(float(it.x), float(it.z)), id + " dans la région")
		assert_eq(W.v4.blocked(float(it.x), float(it.z), 0.3), "")
	var p: Dictionary = W.v4.D.interact.filter(func(i): return i.id == "panneau")[0]
	var wp := W.v4.to_world(float(p.x), float(p.z), 0.3)
	W.hero.global_position = wp; await wait_physics_frames(3)
	var a: Dictionary = W.bru_life.nearest_action()
	assert_false(a.is_empty()); assert_eq(str(a.get("it", {}).get("id", "")), "panneau", "le panneau se lit")
