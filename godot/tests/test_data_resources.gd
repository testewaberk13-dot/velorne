# G-01 : tests des types de données (Resources Godot 4) — chargement, validation, enregistrement .tres, Magic Spin.
extends GutTest

const DIR := "user://g01_tests"

func before_all():
	DirAccess.make_dir_recursive_absolute(DIR)

func _skill(fam := "feu", slot := "C1", new := false) -> SkillData:
	var s := SkillData.new()
	s.id = "G%s%s" % [fam, slot]; s.family = fam; s.slot = slot; s.display_name = "Test " + slot
	s.mana_cost = 18; s.cooldown_s = 5.0; s.is_ultimate = slot == "ULT"; s.is_new = new
	return s

func test_toutes_les_classes_s_instancient():
	for c in [SkillData, FamilyData, SpinRules, EnemyData, QuestData, QuestStepData, ItemData, NpcData, RaceData, WeaponStyleData, SynergyData, ZoneData,
			EffectData, ProjectileEffect, ZoneEffect, LineEffect, DashEffect, BuffEffect, StatusEffect, SummonEffect, TransformEffect, ChainEffect]:
		var o = c.new()
		assert_true(o is Resource, "%s doit être une Resource" % o)

func test_archetypes_d_effet_ont_un_nom_distinct():
	var kinds := {}
	for c in [ProjectileEffect, ZoneEffect, LineEffect, DashEffect, BuffEffect, StatusEffect, SummonEffect, TransformEffect, ChainEffect]:
		kinds[c.new().kind()] = true
	assert_eq(kinds.size(), 9)

func test_effets_valides_sans_erreur():
	var p := ProjectileEffect.new(); p.damage_mult = 1.2; p.element = "feu"
	var z := ZoneEffect.new(); z.radius_m = 3.0; z.duration_s = 4.0; z.tick_s = 0.5
	var st := StatusEffect.new(); st.status = "burn"
	var sm := SummonEffect.new(); sm.summon_id = "chasseur"; sm.uses_slot = true
	var tr := TransformEffect.new(); tr.form_id = "orochi"
	for fx in [p, z, LineEffect.new(), DashEffect.new(), BuffEffect.new(), st, sm, tr, ChainEffect.new()]:
		assert_eq(fx.validate().size(), 0, "%s : %s" % [fx.kind(), fx.validate()])

func test_effets_invalides_detectes():
	var p := ProjectileEffect.new(); p.speed_mps = 0.0; p.element = "plasma"
	assert_true(p.validate().size() >= 2)
	var z := ZoneEffect.new(); z.duration_s = 3.0; z.tick_s = 0.0
	assert_eq(z.validate().size(), 1, "zone persistante sans tick")
	var st := StatusEffect.new(); st.status = "inconnu"; st.chance = 2.0
	assert_eq(st.validate().size(), 2)
	var sm := SummonEffect.new()
	assert_eq(sm.validate().size(), 1, "invocation sans identifiant")

func test_elements_du_jeu_web_plus_son_et_espace_d023():
	assert_eq(EffectData.ELEMENTS.slice(0, 11), ["physique", "feu", "glace", "foudre", "vent", "terre", "poison", "ombre", "lumiere", "eau", "arcane"])
	assert_eq(EffectData.ELEMENTS.slice(11), ["son", "espace"])

func test_transformation_ultime_dure_4_minutes_c08():
	assert_eq(TransformEffect.new().duration_s, 240.0)

func test_competence_valide_et_incoherences():
	var s := _skill()
	assert_eq(s.validate().size(), 0, str(s.validate()))
	var u := _skill("feu", "ULT"); assert_eq(u.validate().size(), 0)
	var bad := _skill("feu", "C11")
	assert_true("C11 réservé aux nouvelles magies" in bad.validate())
	var bad2 := _skill(); bad2.is_ultimate = true
	assert_true("is_ultimate incohérent avec l'emplacement" in bad2.validate())
	var bad3 := _skill(); bad3.has_code_effect = false
	assert_true(bad3.validate().size() == 1, "effets déclarés traduits mais liste vide")

func test_famille_historique_10_nouvelle_11():
	var f := FamilyData.new(); f.id = "feu"; f.tier = 1
	for sl in ["C1", "C2", "C3", "C4", "C5", "C6", "C7", "C8", "C9", "ULT"]: f.skills.append(_skill("feu", sl))
	assert_eq(f.validate().size(), 0, str(f.validate()))
	var n := FamilyData.new(); n.id = "orochi"; n.tier = 4; n.is_new = true
	for sl in ["C1", "C2", "C3", "C4", "C5", "C6", "C7", "C8", "C9", "ULT", "C11"]: n.skills.append(_skill("orochi", sl, true))
	assert_eq(n.validate().size(), 0, str(n.validate()))
	n.skills.pop_back()
	assert_true(n.validate().size() >= 1, "10 compétences pour une nouvelle famille : erreur attendue")

func test_enregistrement_et_relecture_tres():
	var s := _skill("feu", "C3")
	s.description = "Les flammes se compriment en une lance fine."
	s.catalog_visual = "Lance incandescente"
	var p := ProjectileEffect.new(); p.damage_mult = 1.4; p.element = "feu"; p.pierce = -1
	var st := StatusEffect.new(); st.status = "burn"; st.duration_s = 3.0
	s.effects = [p, st]
	var f := FamilyData.new(); f.id = "feu"; f.skills = [s]
	assert_eq(ResourceSaver.save(f, DIR + "/famille_feu.tres"), OK)
	var r: FamilyData = ResourceLoader.load(DIR + "/famille_feu.tres", "", ResourceLoader.CACHE_MODE_IGNORE)
	assert_not_null(r)
	assert_eq(r.skills.size(), 1)
	var rs: SkillData = r.skills[0]
	assert_eq(rs.display_name, "Test C3"); assert_eq(rs.description, s.description); assert_eq(rs.catalog_visual, "Lance incandescente")
	assert_eq(rs.effects.size(), 2)
	assert_true(rs.effects[0] is ProjectileEffect); assert_eq(rs.effects[0].pierce, -1); assert_eq(rs.effects[0].damage_mult, 1.4)
	assert_true(rs.effects[1] is StatusEffect); assert_eq(rs.effects[1].status, "burn")
	var txt := FileAccess.get_file_as_string(DIR + "/famille_feu.tres")
	assert_true(txt.begins_with("[gd_resource"), "format texte lisible")

func test_magic_spin_taux_canon():
	var r := SpinRules.new()
	assert_true(r.is_canon()); assert_eq(r.validate().size(), 0)
	var bad := SpinRules.new(); bad.rates = {1: 10, 2: 20, 3: 35, 4: 25, 5: 10}
	assert_false(bad.is_canon()); assert_eq(bad.validate().size(), 1)

func test_magic_spin_100000_tirages():
	var r := SpinRules.new(); var rng := RandomNumberGenerator.new(); rng.seed = 20261201
	var cnt := {1: 0, 2: 0, 3: 0, 4: 0, 5: 0}; var N := 100000
	for i in N: cnt[r.roll_tier(rng)] += 1
	for k in cnt:
		var pct: float = 100.0 * cnt[k] / N
		assert_almost_eq(pct, float(SpinRules.CANON_RATES[k]), 0.5, "rareté %d : %.2f %%" % [k, pct])

func test_magic_spin_garantie_au_5e_tirage():
	var r := SpinRules.new(); var rng := RandomNumberGenerator.new(); rng.seed = 7
	for i in 2000:
		var res := r.spin(rng, 4)
		assert_true(res.tier >= 4, "5e tirage sans Épique : Épique ou mieux obligatoire")
		if res.tier >= 4: assert_eq(res.since, 0)
	var res2 := r.spin(rng, 0)
	assert_true(res2.since == 0 or res2.since == 1)

func test_magic_spin_jamais_plus_de_4_tirages_sans_epique():
	var r := SpinRules.new(); var rng := RandomNumberGenerator.new(); rng.seed = 99
	var since := 0; var worst := 0
	for i in 50000:
		var res := r.spin(rng, since); since = res.since; worst = max(worst, since)
	assert_true(worst <= 4, "série maximale sans Épique : %d" % worst)

func test_magic_spin_double_magie_0_5_pourcent():
	var r := SpinRules.new(); var rng := RandomNumberGenerator.new(); rng.seed = 12345
	var d := 0; var N := 200000
	for i in N:
		if r.spin(rng, 0).double: d += 1
	assert_almost_eq(100.0 * d / N, 0.5, 0.06)

func test_ennemi_resistances_et_valeurs():
	var e := EnemyData.new(); e.id = "slime"; e.hp = 20; e.resistances = {"feu": 0.3}
	assert_eq(e.validate().size(), 0)
	e.resistances = {"plasma": 0.3}; e.hp = 0
	assert_eq(e.validate().size(), 2)

func test_quete_mission_et_etapes():
	var q := QuestData.new(); q.id = "q003"; q.display_name = "Ce que Torven a vu"; q.level = 4
	assert_true("mission sans étape" in q.validate())
	var s1 := QuestStepData.new(); s1.type = "read"; s1.target = "p_souche"
	var s2 := QuestStepData.new(); s2.type = "kill"; s2.target = "sans_visage"
	var s3 := QuestStepData.new(); s3.type = "choice"
	q.steps = [s1, s2, s3]
	assert_eq(q.validate().size(), 1, "un choix sans options")
	assert_eq(q.lore_status, "PROPOSITION", "histoires en PROPOSITION par défaut")
	var sq := QuestData.new(); sq.id = "SQ1"; sq.kind = "secondaire"; sq.display_name = "Chasse"
	assert_eq(sq.validate().size(), 0)

func test_canons_races_styles():
	assert_eq(RaceData.CANON_IDS.size(), 5); assert_eq(WeaponStyleData.CANON_IDS.size(), 7)
	var r := RaceData.new(); r.id = "slime"; assert_eq(r.validate().size(), 1)
	var w := WeaponStyleData.new(); w.id = "marteau"; assert_true(w.validate().size() >= 1)

func test_objet_synergie_zone_pnj():
	var i := ItemData.new(); i.id = "sword1"; i.kind = "weapon"
	assert_eq(i.validate().size(), 1, "arme sans style")
	var sy := SynergyData.new(); sy.id = "epee:feu"; sy.style = "epee"; sy.family = "feu"; sy.trigger = "heavy"
	assert_eq(sy.validate().size(), 0)
	var z := ZoneData.new(); z.id = "desert"; z.rect_tiles = Rect2i(96, 0, 96, 72)
	assert_eq(z.validate().size(), 0)
	var n := NpcData.new(); n.id = "edran"; n.display_name = "Édran"
	assert_eq(n.validate().size(), 0); assert_eq(n.lore_status, "PROPOSITION")

func test_magic_spin_double_epique_remet_le_compteur_a_zero():
	# performMagicSpin : « good » si m1 OU m2 est Épique ou mieux.
	var r := SpinRules.new(); r.double_magic_rate = 1.0
	var rng := RandomNumberGenerator.new(); rng.seed = 3
	var vus := 0
	for i in 5000:
		var res := r.spin(rng, 1)
		assert_true(res.double and res.tier2 >= 1)
		if res.tier < 4 and res.tier2 >= 4:
			vus += 1; assert_eq(res.since, 0)
		elif res.tier < 4 and res.tier2 < 4:
			assert_eq(res.since, 2)
	assert_true(vus > 100, "cas « seconde magie Épique » rencontré %d fois" % vus)
	var r2 := SpinRules.new(); var res2 := r2.spin(rng, 0)
	if not res2.double: assert_eq(res2.tier2, 0)

func test_objet_categories_reelles():
	assert_eq(ItemData.KINDS, ["weapon", "armor", "accessory", "material", "consumable", "grimoire", "relic", "relicraw", "quest", "lore", "upgrade"])
