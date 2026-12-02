# G-03 : les 954 Resources natives (.tres) se chargent sous Godot sans erreur, sont valides,
# fidèles aux données brutes de jeu3d (G-02) et portent les textes du catalogue et les corrections D-023.
extends GutTest

const RES := "res://data/res/"
const BRUT := "res://data/brut/"
var _raw := {}

func _json(n: String):
	if not _raw.has(n): _raw[n] = JSON.parse_string(FileAccess.get_file_as_string(BRUT + n + ".json"))
	return _raw[n]

func _files(dir: String) -> Array[String]:
	var out: Array[String] = []
	var d := DirAccess.open(dir)
	if d == null: return out
	for f in d.get_files():
		if f.ends_with(".tres"): out.append(dir.path_join(f))
	for s in d.get_directories(): out.append_array(_files(dir.path_join(s)))
	return out

func _load_dir(sub: String) -> Array:
	var r := []
	for p in _files(RES + sub): r.append(ResourceLoader.load(p, "", ResourceLoader.CACHE_MODE_REUSE))
	return r

func test_tout_se_charge_et_tout_est_valide():
	var t0 := Time.get_ticks_msec()
	var files := _files(RES)
	assert_eq(files.size(), 957, "954 fichiers .tres convertis + 3 dragons légendaires (N3)")
	var invalides := []
	for p in files:
		var r = ResourceLoader.load(p, "", ResourceLoader.CACHE_MODE_IGNORE)
		assert_not_null(r, p)
		if r != null and r.has_method("validate"):
			var e: PackedStringArray = r.validate()
			if e.size() > 0: invalides.append("%s : %s" % [p, e])
	assert_eq(invalides, [], "aucune ressource invalide")
	gut.p("Chargement des 954 ressources : %d ms" % (Time.get_ticks_msec() - t0))

func test_nombres_par_type():
	var attendu := {"competences": 402, "familles": 39, "ennemis": 125,   # 122 convertis + 3 dragons légendaires (N3)
		 "quetes/missions": 44, "quetes/secondaires": 42,
		"objets": 156, "pnj": 96, "zones": 26, "races": 5, "styles": 7, "synergies": 14, "regles": 1}
	for sub in attendu: assert_eq(_files(RES + sub).size(), attendu[sub], sub)

func test_competences_fideles_aux_donnees_brutes():
	var G: Dictionary = _json("competences").GRIMOIRE
	var mapped := ["id", "n", "role", "d", "mp", "cd", "bg", "cast", "ult", "type", "gain", "cost"]
	var n := 0
	for fam in G:
		for s in G[fam]:
			var k: SkillData = load(RES + "competences/%s/%s.tres" % [fam, s.id])
			assert_not_null(k, s.id)
			if k == null: continue
			n += 1
			assert_eq(k.display_name, s.n); assert_eq(k.mana_cost, int(s.mp)); assert_eq(k.cooldown_s, float(s.cd))
			assert_eq(k.description, s.d); assert_eq(k.source_code, s.cast.__fn__)
			for key in s:  # aucun champ perdu : converti ou gardé dans extra
				assert_true(mapped.has(key) or k.extra.has(key), "%s : champ %s conservé" % [s.id, key])
	assert_eq(n, 402)

func test_familles_referencent_leurs_competences():
	for f in _load_dir("familles"):
		var fam: FamilyData = f
		assert_eq(fam.skills.size(), fam.expected_skill_count(), fam.id)
		for s in fam.skills:
			assert_true(s.resource_path.begins_with(RES + "competences/" + fam.id + "/"), "%s référencée, pas recopiée" % s.id)
		assert_true(fam.catalog_identity != "" or fam.catalog_signature != "", "%s : texte de famille rattaché" % fam.id)
		if fam.is_new: assert_true(fam.catalog_appearance.length() > 100, "%s : apparence rattachée" % fam.id)

func test_textes_du_catalogue_rattaches():
	var st := {"conforme": 0, "proposition_maj": 0}
	for k in _load_dir("competences"):
		var s: SkillData = k
		assert_true(st.has(s.catalog_status), "%s : statut %s" % [s.id, s.catalog_status])
		st[s.catalog_status] = int(st.get(s.catalog_status, 0)) + 1
		assert_ne(s.catalog_function, "", "%s : fonctionnement rattaché" % s.id)
		assert_ne(s.catalog_visual, "", "%s : visuel rattaché" % s.id)
		if not s.is_new:
			for fld in ["concept", "mechanic", "animation", "vfx", "sound", "impact", "environment", "upgrades", "interactions"]:
				assert_ne(s.get("catalog_" + fld), "", "%s : rubrique %s" % [s.id, fld])
		if s.catalog_status == "conforme": assert_eq(s.catalog_name.to_lower().replace("’", "'"), s.display_name.to_lower().replace("’", "'"))
		if s.catalog_status == "proposition_maj":
			assert_true(s.catalog_function.begins_with("[PROPOSITION] ") and s.catalog_visual.begins_with("[PROPOSITION] "), "%s : marquée PROPOSITION" % s.id)
			assert_ne(s.catalog_name.to_lower(), s.display_name.to_lower(), "%s : ancien nom du document conservé" % s.id)
			assert_true(s.catalog_archive.has("champs") and s.catalog_archive.champs.function != "", "%s : ancien texte archivé" % s.id)
	assert_eq(st, {"conforme": 353, "proposition_maj": 49})

func test_ennemis_fideles():
	var E: Dictionary = _json("ennemis").ENEMIES
	for key in E:
		var d: EnemyData = load(RES + "ennemis/%s.tres" % key)
		assert_eq(d.hp, int(E[key].hp)); assert_eq(d.damage, int(E[key].dmg))
		assert_eq(d.gold_min, int(E[key].gold[0])); assert_eq(d.gold_max, int(E[key].gold[1]))
		assert_eq(d.resistances, E[key].get("res", {}))

func test_d023_elements_son_espace():
	assert_eq((load(RES + "ennemis/gardien_silence.tres") as EnemyData).validate().size(), 0)
	assert_true((load(RES + "ennemis/gardien_silence.tres") as EnemyData).resistances.has("son"))
	assert_true((load(RES + "ennemis/gardien_astral.tres") as EnemyData).resistances.has("espace"))

func test_d023_quete_loups_garous_vers_wolf_brute():
	var vu := false
	for q in _load_dir("quetes/missions"):
		for st in q.steps:
			if st.type == "kill" and st.extra.has("alias_appliques"):
				vu = true
				assert_eq(st.targets, PackedStringArray(["wolf_brute"]))
				assert_eq(st.extra.alias_appliques, {"werewolf": "wolf_brute", "loup_garou": "wolf_brute"})
			if st.type == "kill":
				for t in st.targets: assert_true(FileAccess.file_exists(RES + "ennemis/%s.tres" % t), "%s : cible %s existe" % [q.id, t])
	assert_true(vu, "étape des loups-garous trouvée")

func test_d023_zones_village():
	var ids := []
	for z in _load_dir("zones"): ids.append(z.id)
	assert_false(ids.has("village"))
	assert_true(ids.has("village_brumeval") and ids.has("village_brumeval_est"))
	var a: ZoneData = load(RES + "zones/village_brumeval.tres")
	var b: ZoneData = load(RES + "zones/village_brumeval_est.tres")
	assert_eq(a.rect_tiles, Rect2i(21, 31, 44, 41)); assert_eq(b.rect_tiles, Rect2i(65, 46, 7, 26))
	assert_eq(a.source_id, "village"); assert_eq(b.source_id, "village")
	assert_eq(ids.size(), 26)

func test_quetes_objets_pnj():
	var Q = _json("quetes")
	for key in Q.MISSIONS:
		var q: QuestData = load(RES + "quetes/missions/%s.tres" % key)
		assert_eq(q.steps.size(), Q.MISSIONS[key].steps.size(), key)
		assert_eq(q.lore_status, "PROPOSITION")
		assert_true(q.extra.has("req"), "%s : condition d'origine conservée" % key)
	var O: Dictionary = _json("objets").REG
	for key in O:
		var it: ItemData = load(RES + "objets/%s.tres" % key)
		assert_eq(it.display_name, O[key].name); assert_eq(it.rarity, int(O[key].rarity))
	var noms := {}
	for n in _load_dir("pnj"): noms[n.display_name] = true
	for n in _json("pnj")["WORLD.npcs"]: assert_true(noms.has(n.name), n.name)

func test_magic_spin_converti_est_canon():
	var r: SpinRules = load(RES + "regles/magic_spin.tres")
	assert_true(r.is_canon())
