# G-02 : les fichiers exportés de jeu3d (godot/data/brut) se lisent dans Godot et contiennent les nombres attendus.
extends GutTest

const DIR := "res://data/brut/"
var _cache := {}

func _load(name: String):
	if not _cache.has(name):
		var txt := FileAccess.get_file_as_string(DIR + name + ".json")
		assert_ne(txt, "", "%s.json lisible" % name)
		_cache[name] = JSON.parse_string(txt)
	return _cache[name]

func test_manifeste():
	var m = _load("manifeste")
	assert_eq(m.source_commit, "08c7b12")
	assert_eq(m.fichiers.size(), 9)
	for f in m.fichiers:
		assert_true(FileAccess.file_exists(DIR + f), f)

func test_competences():
	var c = _load("competences")
	assert_eq(c.GRIMOIRE.size(), 39)
	var n := 0; var ids := {}
	for fam in c.GRIMOIRE:
		for s in c.GRIMOIRE[fam]:
			n += 1; ids[s.id] = true
			assert_true(s.cast is Dictionary and s.cast.has("__fn__"), "%s : code de cast conservé" % s.id)
	assert_eq(n, 402); assert_eq(ids.size(), 402)
	assert_eq(c.MAGIC_TIERS["4"].n, "Épique", "accents UTF-8 intacts")
	var rates := []
	for k in ["1", "2", "3", "4", "5"]: rates.append(int(c.MAGIC_TIERS[k].rate))
	assert_eq(rates, [5, 25, 35, 25, 10])
	assert_eq(c.ELEMENTS.size(), 11)
	for e in c.ELEMENTS: assert_true(EffectData.ELEMENTS.has(e), "élément %s connu de EffectData" % e)

func test_ennemis_quetes_objets_pnj_zones():
	assert_eq(_load("ennemis").ENEMIES.size(), 122)
	var q = _load("quetes")
	assert_eq(q.MISSIONS.size() + q.SIDEQ.size(), 86)
	for m in q.MISSIONS.values():
		for st in m.steps: assert_true(QuestStepData.TYPES.has(st.t), "type d'étape %s connu" % st.t)
	var o = _load("objets")
	assert_eq(o.REG.size(), 156)
	for it in o.REG.values(): assert_true(ItemData.KINDS.has(it.kind), "catégorie %s connue" % it.kind)
	assert_eq(_load("pnj")["WORLD.npcs"].size(), 96)
	assert_eq(_load("zones")["WORLD.zones"].size(), 26)
	var p = _load("personnage")
	assert_eq(p.RACES.keys(), RaceData.CANON_IDS)
	for s in p.STYLES: assert_true(WeaponStyleData.CANON_IDS.has(s))

func test_monde():
	var w = _load("monde")
	assert_eq(int(w.MW) * int(w.MH), 145152)
	assert_eq(w["WORLD.cells"].size(), 145152)
	assert_eq(Marshalls.base64_to_raw(w["WORLD.solid"].b64).size(), 145152)
	assert_eq(w["WORLD.props"].size(), 7839)
