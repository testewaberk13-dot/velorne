# Références des réglages du corps (formes MakeHuman) pour le portage Unreal : HumainReglable.poids_formes().
extends SceneTree
func _initialize() -> void:
	var out := []
	var rng := RandomNumberGenerator.new(); rng.seed = 11
	for i in 40:
		var h := HumainReglable.new()
		h.r = {"genre": rng.randf(), "age": rng.randf_range(0.5, 1.0), "muscle": rng.randf(), "poids": rng.randf(), "taille": rng.randf(),
			"africain": rng.randf(), "asiatique": rng.randf() * 0.5, "europeen": rng.randf()}
		if i == 0: h.r = HumainReglable.REGLAGES.duplicate()
		h.visage = {}
		for k in HumainReglable.VISAGE: if rng.randf() < 0.6: h.visage[k] = rng.randf_range(-1.0, 1.0)
		out.append({"r": h.r, "visage": h.visage, "poids": h.poids_formes()})
		h.free()
	var f := FileAccess.open(OS.get_cmdline_user_args()[0], FileAccess.WRITE); f.store_string(JSON.stringify(out)); f.close()
	print("apparence : %d réglages" % out.size())
	quit(0)
