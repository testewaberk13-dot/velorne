# P11-O : océan — hauteur déterministe, bateau, nage et plongée, air et remontée forcée, zones sûres marines,
# sauvegarde (profondeur, air, bateau), arme cachée sous-marine, ambiance sous-marine, événements marins.
extends GutTest

const PATH := "user://test_p11o.json"
var W: BrumevalWorld
var O: OceanSystem

func before_each():
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W); await wait_physics_frames(20)
	W.day.auto = false; W.quest.step = P2IntroQuest.DONE; W.save_sys.path = PATH; W.streamer.enabled = false
	O = W.ocean

func after_each():
	OceanSurface.storm = false
	if FileAccess.file_exists(PATH): DirAccess.remove_absolute(ProjectSettings.globalize_path(PATH))

func test_hauteur_deterministe():
	var a := OceanSurface.get_height(Vector2(12.3, 45.6), 7.0); var b := OceanSurface.get_height(Vector2(12.3, 45.6), 7.0)
	assert_eq(a, b); assert_ne(a, OceanSurface.get_height(Vector2(12.3, 45.6), 7.5), "la houle bouge")
	var calm := OceanSurface.amplitude(); OceanSurface.storm = true; assert_gt(OceanSurface.amplitude(), calm, "tempête : vagues plus hautes")

func test_bateau_inertie_et_houle():
	W.streamer.load_region("cote")
	assert_gt(W.docks.size(), 0, "ponton au port")
	var b := O.spawn_boat(W.docks[0].water); O.boat_heading = 0.0; O.boat_vel = Vector2.ZERO
	O.boat_step(0.0, 0.0, 0.0)
	for i in 60: O.boat_step(1.0 / 30.0, 1.0, 0.0)
	assert_gt(O.boat_vel.length(), 1.0, "poussée")
	var v := O.boat_vel.length()
	for i in 30: O.boat_step(1.0 / 30.0, 0.0, 0.0)
	assert_lt(O.boat_vel.length(), v, "inertie : ralentit sans poussée"); assert_gt(O.boat_vel.length(), 0.0)
	assert_almost_eq(b.global_position.y, OceanSurface.get_height(Vector2(b.global_position.x, b.global_position.z), O.t), 0.01, "flotte sur la houle")

func test_etats_de_nage_et_air():
	assert_eq(O.state, OceanSystem.Swim.LAND)
	O.enter_water(Vector2(20, 195)); assert_eq(O.STATE_NAMES[O.state], "SURFACE_SWIM")
	assert_true(O.dive("jardins_corail")); assert_eq(O.STATE_NAMES[O.state], "DIVING")
	var vol: Node3D = O.site_nodes.jardins_corail
	W.hero.global_position = vol.global_position + Vector3(5, 3, 10)
	O.underwater_step(0.1, false); assert_eq(O.STATE_NAMES[O.state], "UNDERWATER_IDLE")
	var a0 := O.air; O.underwater_step(2.0, false); assert_lt(O.air, a0, "l'air baisse")
	var a1 := O.air; O.underwater_step(2.0, true); assert_lt(O.air, a1 - 2.5, "plus vite en effort")
	W.hero.global_position = O.pockets.jardins_corail[0]; O.underwater_step(1.0, false); assert_gt(O.air, a1 - 3.3, "poche d'air : récupération")
	W.hero.global_position = vol.global_position + Vector3(5, 3, 10)
	O.air = 0.5
	for i in 50: O.underwater_step(0.1, false)
	assert_eq(O.site, "", "à zéro : remontée forcée vers la surface (jamais de mort instantanée)")
	assert_eq(O.STATE_NAMES[O.state], "SURFACE_SWIM")

func test_zones_sures_marines_sans_evenement():
	O.on_boat = true; O.spawn_boat(OceanSystem.SAFE["Port-Baleine"])
	W.hero.global_position = Vector3(236, 0.5, 320); O.events_t = 0.0
	assert_eq(O.marine_event_due(0.1), "", "aucun événement dans un port sûr")
	W.hero.global_position = Vector3(150, 0.5, 400); O.events_t = 0.0
	assert_ne(O.marine_event_due(0.1), "", "un événement hors zone sûre")

func test_sauvegarde_profondeur_air_bateau():
	O.spawn_boat(Vector2(20, 195)); O.boat_hp = 63.0
	O.enter_water(Vector2(20, 195)); O.dive("foret_algues")
	var vol: Node3D = O.site_nodes.foret_algues
	W.hero.global_position = vol.global_position + Vector3(0, 6, 5); O.underwater_step(1.0, false)
	var d0 := O.depth; var a0 := O.air
	assert_true(W.save_sys.save())
	O.site = ""; O.air = 45.0; O.boat_hp = 100.0
	W.save_sys.load_save()
	assert_eq(O.site, "foret_algues"); assert_almost_eq(O.air, a0, 0.01); assert_almost_eq(O.depth, d0, 0.01); assert_eq(O.boat_hp, 63.0)

func test_arme_cachee_sous_marine_unique():
	O.enter_water(Vector2(30, 206)); O.dive("la_breche")
	assert_true(O.take_reward("la_breche")); assert_eq(int(W.inventory.get("hid_lame_maree", 0)), 1)
	assert_false(O.take_reward("la_breche"), "une seule fois")
	assert_false(W.hidden.try_take("hid_lame_maree"))

func test_ambiance_sous_marine_et_lampe():
	O.enter_water(Vector2(262, 345)); O.dive("fosse_fjord")
	var vol: Node3D = O.site_nodes.fosse_fjord
	W.hero.global_position = vol.global_position + Vector3(0, 2, 0); O.underwater_step(0.1, false)
	var A := O.ambience()
	assert_true(A.fog); assert_true(A.lamp, "lampe nécessaire sous 30 m"); assert_lt(A.saturation, 1.0)
	O.quality = "test_leger"; assert_eq(O.ambience().particles, 0, "mode test léger")

func test_fiole_de_poix_bulle_d_air():
	W.inventory["rel_fiole_poix"] = 1; O.air = 10.0
	assert_true(O.use_air_item("rel_fiole_poix")); assert_eq(O.air, 30.0)

func test_harpon_grappin_et_broyeroche():
	W.inventory["rel_harpon_abysses"] = 1
	var e: P1Enemy = W.wild[0]; e.global_position = W.hero.global_position + Vector3(8, 0, 0)
	assert_true(W.relics.grapple(e), "Harpon : grappin vers une cible légère")
	assert_lt(e.global_position.distance_to(W.hero.global_position), 8.0)
	W.streamer.load_region("mines"); var m := W.mine_mgr.mine("mines")
	W.inventory["rel_broyeroche"] = 1
	assert_true(W.relics.break_wall(m, "paroi_secrete"), "Broyeroche : brise-paroi")
