extends SceneTree
func _initialize():
	var ks := {}; var sts := {}; var n := 0; var keys := {}
	for f in DirAccess.get_files_at("res://data/res/familles"):
		if not f.ends_with(".tres"): continue
		var fam: FamilyData = load("res://data/res/familles/" + f)
		for s in fam.extra.get("spells", []):
			n += 1; ks[s.get("k")] = ks.get(s.get("k"), 0) + 1; sts[s.get("st", "-")] = sts.get(s.get("st", "-"), 0) + 1
			for k in s: keys[k] = true
	print(n, " sorts ; k=", ks); print("st=", sts); print("champs=", keys.keys())
	quit()
