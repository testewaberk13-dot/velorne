# Exporte toutes les fiches de données Godot (.tres) en JSON lisible par Unreal (sous-système de données Vélorne).
# Chaque type devient un fichier : tableau de lignes, chaque ligne a un champ "Name" (= id) et tous les champs exportés.
# Usage : godot --headless --path . -s res://tools/ue5/exporter_donnees.gd -- <dossier_sortie>
extends SceneTree

var compte := {}

func _initialize() -> void:
	var sortie: String = OS.get_cmdline_user_args()[0].trim_suffix("/")
	DirAccess.make_dir_recursive_absolute(sortie)
	var par_type := {}
	for chemin in _fichiers("res://data/res", ".tres") + _fichiers("res://data/monde", ".tres"):
		var res := load(chemin)
		if res == null: push_error("illisible : " + chemin); continue
		var type: String = chemin.trim_prefix("res://data/res/").trim_prefix("res://data/").split("/")[0]
		if chemin.begins_with("res://data/monde/"): type = chemin.trim_prefix("res://data/monde/").split("/")[0]
		var ligne: Dictionary = _vers_json(res)
		ligne["Name"] = str(ligne.get("id", chemin.get_file().get_basename()))
		ligne["_source"] = chemin
		if not par_type.has(type): par_type[type] = []
		par_type[type].append(ligne)
		# une famille référence ses compétences par identifiant (les fiches complètes sont dans competences.json)
		if res is FamilyData:
			var ids := []
			for sk in (res as FamilyData).skills: ids.append(sk.id)
			ligne["skills"] = ids
	# armes de départ de chaque style (jeu3d gelé : START_WEAPON)
	var brut = JSON.parse_string(FileAccess.get_file_as_string("res://data/brut/objets.json"))
	var depart := []
	for st in brut.START_WEAPON: depart.append({"Name": st, "style": st, "weapon": brut.START_WEAPON[st]})
	par_type["armes_depart"] = depart
	var bilan := {}
	for type in par_type:
		var f := FileAccess.open(sortie + "/" + type + ".json", FileAccess.WRITE)
		f.store_string(JSON.stringify(par_type[type], "\t", false)); f.close()
		bilan[type] = par_type[type].size()
	var fb := FileAccess.open(sortie + "/_bilan.json", FileAccess.WRITE); fb.store_string(JSON.stringify(bilan, "\t")); fb.close()
	print("export : ", bilan)
	quit(0)

func _fichiers(dossier: String, ext: String) -> Array:
	var r := []
	var d := DirAccess.open(dossier)
	if d == null: return r
	for sous in d.get_directories(): r.append_array(_fichiers(dossier + "/" + sous, ext))
	for f in d.get_files():
		if f.ends_with(ext): r.append(dossier + "/" + f)
	r.sort()
	return r

func _vers_json(v):
	match typeof(v):
		TYPE_OBJECT:
			if v == null: return null
			if v is Resource:
				var o := {"_type": _type_de(v)}
				for p in v.get_property_list():
					if p.usage & PROPERTY_USAGE_SCRIPT_VARIABLE and p.usage & PROPERTY_USAGE_STORAGE:
						o[p.name] = _vers_json(v.get(p.name))
				return o
			return str(v)
		TYPE_COLOR: return {"r": v.r, "g": v.g, "b": v.b, "a": v.a}
		TYPE_VECTOR2, TYPE_VECTOR2I: return {"x": v.x, "y": v.y}
		TYPE_VECTOR3, TYPE_VECTOR3I: return {"x": v.x, "y": v.y, "z": v.z}
		TYPE_RECT2, TYPE_RECT2I: return {"x": v.position.x, "y": v.position.y, "w": v.size.x, "h": v.size.y}
		TYPE_ARRAY, TYPE_PACKED_STRING_ARRAY, TYPE_PACKED_FLOAT32_ARRAY, TYPE_PACKED_INT32_ARRAY, TYPE_PACKED_FLOAT64_ARRAY, TYPE_PACKED_INT64_ARRAY:
			var a := []
			for x in v: a.append(_vers_json(x))
			return a
		TYPE_DICTIONARY:
			var o := {}
			for k in v: o[str(k)] = _vers_json(v[k])
			return o
		_: return v

func _type_de(r: Resource) -> String:
	var s: Script = r.get_script()
	if s and s.get_global_name() != "": return s.get_global_name()
	return r.get_class()
