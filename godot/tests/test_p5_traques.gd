# P5 : quêtes de traque Q-CRIM-01 à 05, Écus Noirs, reliques, tableau des primes.
extends GutTest

const PATH := "user://test_p5_save.json"
var W: BrumevalWorld

func before_each():
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W); await wait_physics_frames(20)
	W.day.auto = false; W.quest.step = P2IntroQuest.DONE; W.save_sys.path = PATH

func after_each():
	if FileAccess.file_exists(PATH): DirAccess.remove_absolute(ProjectSettings.globalize_path(PATH))

func _log() -> String: return "\n".join(W.hud._lines)

func test_cinq_primes_une_par_bande():
	var B := BountyHuntSystem.BOUNTIES
	assert_eq(B.size(), 5)
	var facs := {}
	for id in ["Q-CRIM-01", "Q-CRIM-02", "Q-CRIM-03", "Q-CRIM-04", "Q-CRIM-05"]:
		assert_true(B.has(id), id); facs[B[id].faction] = true
		assert_true(CriminalFactions.LIST.has(B[id].faction))
		assert_true(W.regions.regions_database.has(B[id].region))
		assert_eq(W.regions.region_at(B[id].at), B[id].region, "repaire dans sa région")
	assert_eq(facs.size(), 5)
	assert_eq(B["Q-CRIM-03"].chief, "Garrik Bras-d'Enclume", "nom donné par le prompt")

func test_reliques_du_prompt():
	var names := {"rel_egide_sergent": ["Égide du Sergent Déchu", "bouclier", "A"], "rel_cimeterre_crochet": ["Cimeterre Crochet d'Arkhan", "sabre", "A"],
		"rel_compas_solaire": ["Compas Solaire", "", ""], "rel_broyeroche": ["Broyeroche du Scorie Noir", "masse", "S"],
		"rel_fiole_poix": ["Fiole de Poix", "", ""], "rel_harpon_abysses": ["Harpon des Abysses Côtières", "lance", "S"],
		"rel_pelisse_haldor": ["Pelisse Boréale d'Haldor", "", "S"]}
	for id in names:
		var r := BountyHuntSystem.relic(id)
		assert_not_null(r, id); if r == null: continue
		assert_eq(r.display_name, names[id][0]); assert_eq(r.style, names[id][1]); assert_eq(r.rank, names[id][2])
		assert_true(r.unique); assert_eq(r.validate(), PackedStringArray(), id + " valide")

func test_traque_complete():
	var BH := W.bounty
	W.hero.global_position = BH.board.global_position + Vector3(0, 0, 1.2); await wait_physics_frames(3)
	assert_true(W.near_board())
	assert_true(W.interact(), "le tableau s'ouvre"); assert_true(W.ui.is_open)
	assert_string_contains(W.ui.last_text, "Aldous, le Sergent Déchu")
	W.ui.choose(0)   # « Accepter Q-CRIM-01 »
	assert_eq(BH.bounties["Q-CRIM-01"].state, "acceptee")
	BH.on_ambush_cleared("chene_rouge"); assert_eq(int(BH.bounties["Q-CRIM-01"].clues), 1)
	BH.on_ambush_cleared("crochet_rouge"); assert_eq(int(BH.bounties["Q-CRIM-01"].clues), 1, "une autre bande ne compte pas")
	BH.on_ambush_cleared("chene_rouge"); assert_eq(BH.bounties["Q-CRIM-01"].state, "repaire")
	assert_string_contains(_log(), "La Souche Rouge")
	# le repaire est au Marais (pas encore construit) : on fait apparaître le chef dans la forêt pour le test
	var chief := BH.spawn_chief("Q-CRIM-01", Vector2(20, 30))
	assert_eq(chief.target.max_hp, float((load("res://data/res/ennemis/brigand.tres") as EnemyData).hp) * BountyHuntSystem.CHIEF_HP_MULT)
	chief.target.hp = 0.0; chief.target.dead = true; await wait_physics_frames(3)
	assert_eq(BH.bounties["Q-CRIM-01"].state, "chef_vaincu")
	var gold0: int = W.hero.gold
	var rw := BH.claim("Q-CRIM-01")
	assert_eq(rw.gold, 600); assert_eq(W.hero.gold - gold0, 600); assert_eq(BH.black_coins, 1)
	assert_eq(int(W.inventory.get("rel_egide_sergent", 0)), 1)
	assert_eq(BH.claim("Q-CRIM-01"), {}, "une seule fois")
	# Écus Noirs : la Fiole de Poix coûte 1
	assert_true(BH.exchange("rel_fiole_poix")); assert_eq(BH.black_coins, 0)
	assert_false(BH.exchange("rel_compas_solaire"), "pas assez d'Écus Noirs")

func test_embuscade_repoussee_donne_un_indice():
	W.bounty.accept("Q-CRIM-01")
	W.hero.global_position = Vector3(20, W.ground_y(20, 30) + 0.3, 30); await wait_physics_frames(4)
	var H := W.hazards
	assert_true(H.start_ambush("chene_rouge")); H.t += H.SPRING_DELAY + 0.1; H._check()
	for e in H.ambush.gang: e.target.hp = 0.0; e.target.dead = true
	await wait_physics_frames(2); H._check()
	assert_eq(int(W.bounty.bounties["Q-CRIM-01"].clues), 1)

func test_primes_sauvegardees():
	W.bounty.accept("Q-CRIM-02"); W.bounty.on_ambush_cleared("crochet_rouge"); W.bounty.black_coins = 3
	assert_true(W.save_sys.save())
	var d = JSON.parse_string(FileAccess.get_file_as_string(PATH))
	assert_eq(str(d.flags.crim.bounties["Q-CRIM-02"].state), "acceptee"); assert_eq(int(d.flags.crim.coins), 3)
	W.bounty.setup(W); W.bounty.black_coins = 0
	W.save_sys.load_save()
	assert_eq(W.bounty.bounties["Q-CRIM-02"].state, "acceptee"); assert_eq(int(W.bounty.bounties["Q-CRIM-02"].clues), 1); assert_eq(W.bounty.black_coins, 3)

func test_reliques_hors_des_objets_convertis():
	assert_false(FileAccess.file_exists("res://data/res/objets/rel_egide_sergent.tres"), "les 156 objets de jeu3d restent intacts")
