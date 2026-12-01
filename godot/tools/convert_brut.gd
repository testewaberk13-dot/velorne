# G-03 — Conversion des données brutes (data/brut/*.json, export G-02 de jeu3d gelé) en Resources Godot natives (.tres).
# Lancement : godot --headless --path godot -s res://tools/convert_brut.gd
# Règles :
# - chaque champ d'origine est soit converti en champ typé, soit conservé tel quel dans « extra » (aucune perte) ;
# - textes du catalogue rattachés mot pour mot (data/catalogue/catalogue_competences.json) ;
# - corrections D-023 appliquées ici seulement (data/corrections.json) ;
# - histoires et PNJ en PROPOSITION.
extends SceneTree

const BRUT := "res://data/brut/"
const OUT := "res://data/res/"
const SOURCE_COMMIT := "08c7b12"
const CATALOG_FIELDS := ["concept", "mechanic", "function", "visual", "animation", "vfx", "sound", "impact", "environment", "upgrades", "interactions"]

var corrections: Dictionary
var nb := {}
var problemes: Array[String] = []

func _init() -> void:
	var t0 := Time.get_ticks_msec()
	corrections = _json("res://data/corrections.json")
	_wipe(OUT)
	var C = _json(BRUT + "competences.json")
	var cat = _json("res://data/catalogue/catalogue_competences.json")
	_skills_and_families(C, cat)
	_spin(C)
	_synergies(C)
	_enemies(_json(BRUT + "ennemis.json"))
	_quests(_json(BRUT + "quetes.json"))
	_items(_json(BRUT + "objets.json"))
	_npcs(_json(BRUT + "pnj.json"))
	_zones(_json(BRUT + "zones.json"))
	_character(_json(BRUT + "personnage.json"))
	var rapport := {"source_commit": SOURCE_COMMIT, "fichiers": nb, "problemes": problemes}
	var f := FileAccess.open(OUT + "conversion.json", FileAccess.WRITE)
	f.store_string(JSON.stringify(rapport, " ", false) + "\n")
	f.close()
	print("Conversion terminée en %d ms : %s" % [Time.get_ticks_msec() - t0, JSON.stringify(nb)])
	print("Problèmes : %d" % problemes.size())
	for p in problemes: print("  ", p)
	quit(1 if problemes.size() > 0 else 0)

# ---------- outils ----------
func _json(path: String):
	var txt := FileAccess.get_file_as_string(path)
	if txt == "": push_error("illisible : " + path); quit(2)
	return JSON.parse_string(txt)

func _wipe(dir: String) -> void:
	var p := ProjectSettings.globalize_path(dir)
	if DirAccess.dir_exists_absolute(p): _rm_rec(p)
	DirAccess.make_dir_recursive_absolute(p)

func _rm_rec(p: String) -> void:
	var d := DirAccess.open(p)
	for f in d.get_files(): d.remove(f)
	for s in d.get_directories(): _rm_rec(p.path_join(s)); d.remove(s)

func _rest(d: Dictionary, used: Array) -> Dictionary:
	var r := {}
	for k in d:
		if not used.has(k): r[k] = d[k]
	return r

func _save(res: Resource, sub: String, id: String) -> Resource:
	var dir := OUT + sub
	DirAccess.make_dir_recursive_absolute(ProjectSettings.globalize_path(dir))
	var path := dir + "/" + _file(id) + ".tres"
	if FileAccess.file_exists(path): problemes.append("fichier en double : " + path)
	if res.has_method("validate"):
		for m in res.validate(): problemes.append("%s : %s" % [path, m])
	var err := ResourceSaver.save(res, path, ResourceSaver.FLAG_CHANGE_PATH)
	if err != OK: problemes.append("échec d'enregistrement %s (%d)" % [path, err])
	nb[sub] = int(nb.get(sub, 0)) + 1
	_stable_ids(path)
	# Relecture immédiate : vérifie le chargement natif et renvoie la ressource liée à son fichier,
	# pour qu'une famille référence ses compétences (ext_resource) au lieu d'en recopier le contenu.
	var back := ResourceLoader.load(path, "", ResourceLoader.CACHE_MODE_REPLACE)
	if back == null: problemes.append("relecture impossible : " + path); return res
	return back

## Godot tire au hasard les identifiants internes (ext_resource / sub_resource) à chaque enregistrement :
## on les renumérote dans l'ordre d'apparition pour que deux conversions donnent des fichiers identiques.
func _stable_ids(path: String) -> void:
	var txt := FileAccess.get_file_as_string(path)
	var re := RegEx.create_from_string('\\[(ext|sub)_resource [^\\]]*id="([^"]+)"')
	var map := {}
	for m in re.search_all(txt):
		var old := m.get_string(2)
		if not map.has(old): map[old] = "%s_%d" % [m.get_string(1), map.size() + 1]
	for old in map:
		txt = txt.replace('id="%s"' % old, 'id="%s"' % map[old])
		txt = txt.replace('Resource("%s")' % old, 'Resource("%s")' % map[old])
	var f := FileAccess.open(path, FileAccess.WRITE)
	f.store_string(txt)
	f.close()

func _file(id: String) -> String:
	return id.replace(":", "__").replace("/", "_").replace(" ", "_")

func _slug(s: String) -> String:
	var t := s.to_lower()
	var from := "àâäáãéèêëíìîïóòôöõúùûüçñœæ'’ ,.;:()«»"
	var to := "aaaaaeeeeiiiiooooouuuucnoa__________"
	var r := ""
	for ch in t:
		var i := from.find(ch)
		r += to[i] if i >= 0 else (ch if (ch >= "a" and ch <= "z") or (ch >= "0" and ch <= "9") or ch == "_" or ch == "-" else "_")
	while r.contains("__"): r = r.replace("__", "_")
	return r.strip_edges().trim_prefix("_").trim_suffix("_")

func _color(s) -> Color:
	if s is String and Color.html_is_valid(s): return Color.html(s)
	return Color.WHITE

func _fn(v) -> String:
	return v["__fn__"] if v is Dictionary and v.has("__fn__") else ""

# ---------- compétences et familles ----------
func _skills_and_families(C: Dictionary, cat: Dictionary) -> void:
	var G: Dictionary = C.GRIMOIRE
	var MD: Dictionary = C.MAGIC_DATA
	for fam in G:
		var md: Dictionary = MD[fam]
		var is_new := bool(md.get("nm", false))
		var f := FamilyData.new()
		f.id = fam; f.display_name = md.n; f.tier = int(md.tier); f.color = _color(md.col); f.is_new = is_new
		f.element = md.el; f.category = md.cat; f.description = md.desc; f.ultimate_name = md.ult
		f.extra = _rest(md, ["n", "tier", "col", "nm", "el", "cat", "desc", "ult"])
		var cf: Dictionary = cat.familles.get(fam, {})
		f.catalog_identity = cf.get("identity", ""); f.catalog_rarity_category = cf.get("rarity_category", "")
		f.catalog_signature = cf.get("signature", ""); f.catalog_resource = cf.get("resource", "")
		f.catalog_appearance = cf.get("appearance", "")
		f.catalog_source = cf.get("source", "") + ((" ; apparence : " + cf.appearance_source) if cf.has("appearance_source") else "")
		var list: Array = G[fam]
		var skills: Array[SkillData] = []
		for i in list.size():
			var s: Dictionary = list[i]
			var k := SkillData.new()
			k.id = s.id; k.family = fam; k.display_name = s.n; k.role = s.get("role", ""); k.description = s.get("d", "")
			k.mana_cost = int(s.mp); k.cooldown_s = float(s.cd); k.color = _color(s.get("bg", ""))
			k.is_new = is_new
			if is_new:
				var suf: String = s.id.get_slice("-", 2)
				k.slot = "ULT" if suf == "U" else ("C11" if suf == "10" else "C%d" % int(suf))
			else:
				k.slot = "ULT" if s.get("ult", false) else "C%d" % (i + 1)
			k.is_ultimate = k.slot == "ULT"
			var used := ["id", "n", "role", "d", "mp", "cd", "bg", "cast", "ult"]
			if s.has("type"):
				if SkillData.TYPES.has(s.type): k.skill_type = s.type; used.append("type")
				else: problemes.append("%s : type inconnu %s (gardé dans extra)" % [k.id, s.type])
			if s.has("gain"): k.gain = int(s.gain); used.append("gain")
			if s.has("cost"): k.energy_cost = int(s.cost); used.append("cost")
			if s.has("ult") and bool(s.ult) != k.is_ultimate: used.erase("ult")
			k.source_code = _fn(s.cast); k.has_code_effect = true; k.source_commit = SOURCE_COMMIT
			# G-04 : familles traduites en GDScript → effets typés lus par le code de la famille.
			if fam == "feu":
				k.effects = FireSkills.build_effects(k.id); k.has_code_effect = k.effects.is_empty()
				if k.effects.is_empty(): problemes.append("%s : aucune traduction Feu" % k.id)
			k.extra = _rest(s, used)
			var c: Dictionary = cat.competences.get(k.id, {})
			if c.is_empty(): problemes.append("%s : aucun texte de catalogue" % k.id)
			else:
				k.catalog_status = c.statut; k.catalog_name = c.nom_document; k.catalog_source = c.source
				k.catalog_archive = c.get("archive", {})
				for fld in c.champs:
					if not CATALOG_FIELDS.has(fld): problemes.append("%s : rubrique de catalogue inconnue %s" % [k.id, fld]); continue
					k.set("catalog_" + fld, c.champs[fld])
			skills.append(_save(k, "competences/" + fam, k.id))
		f.skills = skills
		_save(f, "familles", fam)

func _spin(C: Dictionary) -> void:
	var r := SpinRules.new()
	var rates := {}
	for k in C.MAGIC_TIERS: rates[int(k)] = int(C.MAGIC_TIERS[k].rate)
	r.rates = rates; r.pity_at = int(C.MAGIC_PITY_AT); r.pity_min_tier = int(C.MAGIC_PITY_MIN_TIER); r.double_magic_rate = float(C.DOUBLE_MAGIC_RATE)
	_save(r, "regles", "magic_spin")

func _synergies(C: Dictionary) -> void:
	for key in C.SYNERGIES:
		var s: Dictionary = C.SYNERGIES[key]
		var y := SynergyData.new()
		y.id = key; y.style = key.get_slice(":", 0); y.family = key.get_slice(":", 1); y.display_name = s.n
		y.trigger = s.on; y.mana_cost = int(s.cost); y.internal_cooldown_s = float(s.icd); y.description = s.desc
		y.extra = _rest(s, ["n", "on", "cost", "icd", "desc"])
		_save(y, "synergies", key)

# ---------- ennemis ----------
func _enemies(E: Dictionary) -> void:
	for key in E.ENEMIES:
		var e: Dictionary = E.ENEMIES[key]
		var d := EnemyData.new()
		var used := ["name", "hp", "dmg", "spd", "xp", "gold", "ai", "res", "boss", "elite", "scale", "range", "cd", "wind", "r", "el"]
		d.id = key; d.display_name = e.name; d.hp = int(e.hp); d.damage = int(e.dmg); d.speed = float(e.spd); d.xp = int(e.xp)
		d.gold_min = int(e.gold[0]); d.gold_max = int(e.gold[1]); d.ai = e.ai
		d.resistances = e.get("res", {}); d.is_boss = bool(e.get("boss", 0)); d.is_elite = bool(e.get("elite", 0))
		d.scale = float(e.get("scale", 1.0)); d.attack_range = float(e.get("range", 0)); d.attack_cooldown_s = float(e.get("cd", 0))
		d.windup_s = float(e.get("wind", 0)); d.radius = float(e.get("r", 0)); d.element = e.get("el", "")
		if e.has("look"): d.source_look = e.look; used.append("look")
		elif e.has("mon"): d.source_look = e.mon; used.append("mon")
		if e.gold.size() != 2: used.erase("gold")
		d.extra = _rest(e, used)
		_save(d, "ennemis", key)

# ---------- quêtes ----------
func _step(s: Dictionary) -> QuestStepData:
	var q := QuestStepData.new()
	var used := ["t", "hint"]
	q.type = s.t; q.hint = s.get("hint", "")
	for tk in ["say", "found", "q"]:
		if s.has(tk) and s[tk] is String: q.text = s[tk]; used.append(tk); break  # texte dynamique (fonction) : gardé dans extra
	if s.has("c"): q.count = int(s.c); used.append("c")
	var targets: Array = []
	match q.type:
		"read", "visit", "riddle":
			if s.has("place"): targets = [s.place]; used.append("place")
		"talk", "choice":
			if s.has("who"): targets = [s.who]; used.append("who")
		"item":
			if s.has("id"): targets = [s.id]; used.append("id")
		"kill":
			var alias: Dictionary = corrections.alias_ennemis
			var appl := {}
			for k in s.kinds:
				var r: String = alias.get(k, k)
				if r != k: appl[k] = r
				if not targets.has(r): targets.append(r)
			if not appl.is_empty(): q.extra["alias_appliques"] = appl; q.extra["kinds_origine"] = s.kinds
			used.append("kinds")
	q.targets = PackedStringArray(targets)
	q.target = targets[0] if targets.size() > 0 else ""
	if s.has("opts"):
		var ch: Array[Dictionary] = []
		for o in s.opts:
			if o is Array: ch.append({"label": o[0] if o.size() > 0 else "", "key": o[1] if o.size() > 1 else "", "result": o[2] if o.size() > 2 else ""})
			else: ch.append({"label": str(o)})
		q.choices = ch
	for k in _rest(s, used): q.extra[k] = s[k]
	return q

func _quests(Q: Dictionary) -> void:
	for key in Q.MISSIONS:
		var m: Dictionary = Q.MISSIONS[key]
		var d := QuestData.new()
		d.id = key; d.kind = "mission"; d.arc = m.arc; d.number = int(m.num); d.quest_type = m.type; d.display_name = m.n
		d.giver = m.giver; d.level = int(m.lvl); d.context = m.ctx; d.trigger = m.trig; d.intro = m.intro; d.goal = m.goal
		d.discoveries = m.disc; d.events = m.events; d.outro = m.outro; d.consequences = m.cons; d.link = m.link; d.reward = m.reward
		var st: Array[QuestStepData] = []
		for s in m.steps: st.append(_step(s))
		d.steps = st
		d.extra = _rest(m, ["arc", "num", "type", "n", "giver", "lvl", "ctx", "trig", "intro", "goal", "disc", "events", "outro", "cons", "link", "reward", "steps"])
		_save(d, "quetes/missions", key)
	for s in Q.SIDEQ:
		var d := QuestData.new()
		d.id = s.id; d.kind = "secondaire"; d.display_name = s.n; d.giver = s.npc; d.goal = s.desc; d.level = 0
		var step := {"t": s.t, "c": s.c}
		if s.t == "kill": step["kinds"] = s.k
		elif s.has("i"): step["id"] = s.i
		var st: Array[QuestStepData] = [_step(step)]
		d.steps = st
		d.reward = {"gold": s.gold, "xp": s.xp, "items": [s.it]}
		d.extra = _rest(s, ["id", "n", "npc", "desc", "t", "c", "k", "i", "gold", "xp", "it"])
		_save(d, "quetes/secondaires", s.id)

# ---------- objets ----------
func _items(O: Dictionary) -> void:
	for key in O.REG:
		var it: Dictionary = O.REG[key]
		var d := ItemData.new()
		var used := ["id", "name", "kind", "rarity", "unique"]
		d.id = it.id; d.display_name = it.name; d.kind = it.kind; d.rarity = int(it.rarity); d.unique = bool(it.get("unique", false))
		var opt := {"slot": "slot", "style": "style", "price": "price", "lore": "lore",
			"baseDamage": "base_damage", "attackSpeed": "attack_speed", "range": "attack_range",
			"criticalChance": "critical_chance", "criticalDamage": "critical_damage"}
		for src in opt:
			if it.has(src) and it[src] != null:
				var prop: String = opt[src]
				d.set(prop, int(it[src]) if prop == "price" else it[src]); used.append(src)
		if it.has("rank") and it.rank != null: d.rank = str(it.rank); used.append("rank")
		if it.has("description"): d.description = it.description; used.append("description")
		elif it.has("desc"): d.description = it.desc; used.append("desc")
		d.stackable = int(it.get("stack", 1)) > 1
		d.extra = _rest(it, used)
		_save(d, "objets", key)

# ---------- PNJ ----------
func _npcs(P: Dictionary) -> void:
	var seen := {}
	for n in P["WORLD.npcs"]:
		var d := NpcData.new()
		var base := _slug(n.name)
		var id := base
		var k := 2
		while seen.has(id): id = "%s_%d" % [base, k]; k += 1
		seen[id] = true
		d.id = id; d.display_name = n.name; d.role = n.role; d.source_look = n.look
		d.tile = Vector2(float(n.x) / 32.0, float(n.y) / 32.0)
		d.extra = _rest(n, ["name", "role", "look"])  # x, y d'origine (pixels) gardés dans extra
		_save(d, "pnj", id)

# ---------- zones ----------
func _zones(Z: Dictionary) -> void:
	var ren := {}
	for r in corrections.zones_renommees: ren[int(r.index)] = r
	var list: Array = Z["WORLD.zones"]
	for i in list.size():
		var z: Dictionary = list[i]
		var d := ZoneData.new()
		d.id = z.id
		if ren.has(i):
			if ren[i].source_id != z.id: problemes.append("zone %d : identifiant d'origine inattendu %s" % [i, z.id])
			d.id = ren[i].id; d.source_id = z.id
		d.display_name = z.name; d.rect_tiles = Rect2i(int(z.x0), int(z.y0), int(z.x1) - int(z.x0), int(z.y1) - int(z.y0))
		d.music = z.music; d.darkness = float(z.dark)
		d.extra = _rest(z, ["id", "name", "x0", "y0", "x1", "y1", "music", "dark"])
		d.extra["ordre"] = i
		_save(d, "zones", d.id)

# ---------- races, styles ----------
func _character(PE: Dictionary) -> void:
	for key in PE.RACES:
		var r: Dictionary = PE.RACES[key]
		var d := RaceData.new()
		d.id = key; d.display_name = r.n; d.origin = r.origin; d.resistances = r.res
		d.traits = PackedStringArray(r.traits); d.weaknesses = PackedStringArray([r.weak])
		d.extra = _rest(r, ["n", "origin", "res", "traits", "weak"])
		_save(d, "races", key)
	for key in PE.STYLES:
		var s: Dictionary = PE.STYLES[key]
		var d := WeaponStyleData.new()
		d.id = key; d.display_name = s.n; d.combos = PackedStringArray(s.combos); d.heavy = s.heavy; d.arc = float(s.get("arc", 0.0))  # 0 = sans objet (l'arc, arme à distance, n'a pas d'angle de frappe)
		d.ranged = bool(s.get("ranged", false)); d.technique = s.tech; d.description = s.desc
		d.extra = _rest(s, ["n", "combos", "heavy", "arc", "ranged", "tech", "desc"])
		_save(d, "styles", key)
