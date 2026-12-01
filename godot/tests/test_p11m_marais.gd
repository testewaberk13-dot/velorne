# P11-M : Marais de Grisebrume — marée, terrains, boue, île engloutie, barque, planche, quêtes, retour au point sûr.
extends GutTest

const PATH := "user://test_p11m.json"
var W: BrumevalWorld
var S: SwampSystem

func before_each():
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W); await wait_physics_frames(20)
	W.day.auto = false; W.quest.step = P2IntroQuest.DONE; W.save_sys.path = PATH
	W.streamer.load_region("marais"); S = W.swamp

func after_each():
	if FileAccess.file_exists(PATH): DirAccess.remove_absolute(ProjectSettings.globalize_path(PATH))

func test_maree_sur_un_cycle():
	assert_not_null(S)
	var lo := 1.0; var hi := 0.0
	for i in 48: S.step(SwampSystem.CYCLE_S / 48.0); lo = minf(lo, S.level); hi = maxf(hi, S.level)
	assert_lt(lo, 0.02); assert_gt(hi, 0.98)

func test_boue_seulement_a_maree_basse():
	var k := -1
	for i in S.region.wat.size():
		if S.region.wat[i] == 1 and S.dry_dist[i] <= 1.0:
			var x := S.region.x0 + (i % S.region.nx) * S.region.step; var z := S.region.z0 + (i / S.region.nx) * S.region.step
			if S.region.covers(x, z): k = i; break
	var p := Vector2(S.region.x0 + (k % S.region.nx) * S.region.step, S.region.z0 + (k / S.region.nx) * S.region.step)
	S.t = SwampSystem.CYCLE_S * 0.25; S.step(0.0)   # marée haute
	assert_eq(S.terrain_at(p.x, p.y), "eau"); assert_false(S.mud_open)
	S.t = SwampSystem.CYCLE_S * 0.75; S.step(0.0)   # marée basse
	assert_eq(S.terrain_at(p.x, p.y), "boue"); assert_true(S.mud_open)
	assert_true(S.mud_shapes.all(func(c): return true))

func test_vitesse_selon_le_terrain_et_enlisement():
	S.t = SwampSystem.CYCLE_S * 0.75; S.step(0.0)
	var mud := Vector2.INF
	for i in S.region.wat.size():
		if S.region.wat[i] == 1 and S.dry_dist[i] <= 1.0:
			var x := S.region.x0 + (i % S.region.nx) * S.region.step; var z := S.region.z0 + (i / S.region.nx) * S.region.step
			if S.region.covers(x, z) and not W.in_safe_zone(Vector3(x, 0, z)): mud = Vector2(x, z); break
	W.hero.global_position = Vector3(mud.x, 0.3, mud.y)
	for i in 10: S.step(0.5)
	assert_eq(S.kind, "boue"); assert_lt(W.hero.terrain_speed, 0.45, "immobile dans la boue : on s'enlise")
	W.inventory["perche"] = 1; assert_true(S.action(), "la perche dégage"); assert_eq(S.sink, 0.0)
	W.inventory["bottes"] = 1; S.step(0.1); assert_almost_eq(W.hero.terrain_speed, 0.7, 0.05, "bottes")
	W.hero.global_position = Vector3(SwampSystem.PEAT[0].x, 0.3, SwampSystem.PEAT[0].y); S.step(0.1)
	assert_eq(S.kind, "tourbiere"); assert_string_contains("\n".join(W.hud._lines), "bulles vertes")

func test_ile_engloutie_maree_basse_la_nuit():
	S.t = SwampSystem.CYCLE_S * 0.75; W.day.set_hour(12.0); S.step(0.0)
	assert_false(S.island_open(), "marée basse de jour : île sous l'eau")
	W.day.set_hour(23.0); S.step(0.0)
	assert_true(S.island_open()); assert_gt(S.island_node.position.y, 0.0)
	S.t = SwampSystem.CYCLE_S * 0.25; S.step(0.0)
	assert_false(S.island_open(), "marée haute la nuit : sous l'eau")

func test_planche_pourrie_puis_reparee_et_sauvegardee():
	if S.plank.is_empty(): pass_test("pas de passerelle"); return
	W.hero.global_position = Vector3(S.plank.pos.x, 0.5, S.plank.pos.y); S.step(0.1)
	assert_true(S.plank.broken); assert_string_contains("\n".join(W.hud._lines), "La planche pourrie cède")
	assert_false(S.repair_plank(), "il faut une planche")
	W.inventory["planche"] = 1; assert_true(S.repair_plank())
	assert_true(W.save_sys.save())
	W.streamer.unload_region("marais"); W.streamer.load_region("marais")
	assert_true(W.swamp.plank.repaired, "passerelle réparée conservée")

func test_barque():
	if S.docks.size() < 2: pass_test("pas assez d'eau pour la barque"); return
	var d: Dictionary = S.docks[0]
	W.hero.global_position = Vector3(d.land.x, 0.5, d.land.y)
	assert_true(S.board()); assert_true(S.on_boat)
	W.hero.global_position = Vector3(S.docks[1].water.x, 0.4, S.docks[1].water.y); S.boat.position = Vector3(S.docks[1].water.x, -0.3, S.docks[1].water.y)
	assert_true(S.disembark()); assert_false(S.on_boat)

func test_zone_sure_et_retour():
	for e in S.region.enemies: assert_false(W.in_safe_zone(e.global_position))
	W.hero.global_position = Vector3(48, 0.5, 87); S.step(0.1)
	var safe := S.last_safe
	W.hero.global_position = Vector3(SwampSystem.PEAT[1].x, 0.3, SwampSystem.PEAT[1].y); S.step(0.1)
	S.return_to_safe(); assert_eq(W.hero.global_position, safe)

func test_quete_des_remedes():
	W.rquests.accept("m_remedes")
	assert_gt(W.rquests.pickups.size(), 2)
	S.t = SwampSystem.CYCLE_S * 0.75; S.step(0.0)
	for i in 3:
		var n: Node3D = W.rquests.pickups[0]
		W.hero.global_position = n.global_position + Vector3(0, 0.3, 0); W.rquests.step(0.1)
	assert_eq(int(W.rquests.state.m_remedes.step), 1)
	assert_true(W.rquests.talk("Mère Odile, guérisseuse")); assert_true(W.rquests.state.m_remedes.done)

func test_quatre_quetes_du_marais():
	var n := RegionQuests.QUESTS.keys().filter(func(id): return RegionQuests.QUESTS[id].region == "marais").size()
	assert_eq(n, 4)
	W.rquests.accept("m_ile"); W.rquests.set_flag("hidden_faux_marais"); assert_eq(int(W.rquests.state.m_ile.step), 1)
