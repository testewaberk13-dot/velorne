# Captures du personnage humain réglable (Forward+, Vulkan logiciel sous Xvfb).
extends SceneTree
func _initialize() -> void:
	var out: String = OS.get_cmdline_user_args()[0].trim_suffix("/") + "/"
	var we := WorldEnvironment.new(); var e := Environment.new(); e.background_mode = Environment.BG_COLOR; e.background_color = Color(0.08, 0.08, 0.09)
	e.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR; e.ambient_light_color = Color(0.5, 0.5, 0.55); e.ambient_light_energy = 0.6
	e.tonemap_mode = Environment.TONE_MAPPER_ACES; e.ssao_enabled = true; we.environment = e; root.add_child(we)
	var sun := DirectionalLight3D.new(); sun.rotation_degrees = Vector3(-30, -30, 0); sun.light_energy = 1.6; sun.shadow_enabled = true; root.add_child(sun)
	var fill := OmniLight3D.new(); fill.position = Vector3(-2, 1.6, 2); fill.light_energy = 1.2; fill.omni_range = 8; root.add_child(fill)
	var persos := []
	var regl := [{"genre": 1.0, "muscle": 0.75, "tenue": "voyageur"}, {"genre": 0.0, "muscle": 0.5, "tenue": "rodeur"}, {"genre": 0.8, "age": 0.85, "muscle": 0.4, "poids": 0.7, "tenue": "mage"}, {"genre": 0.3, "muscle": 0.9, "tenue": "chevalier", "africain": 1.0, "europeen": 0.0}]
	for i in regl.size():
		var h := HumainReglable.new(); root.add_child(h); h.position = Vector3(-1.8 + i * 1.2, 0, 0)
		for k in regl[i]:
			if k == "tenue": h.tenue = regl[i][k]
			else: h.r[k] = regl[i][k]
		h.teint = HumainReglable.TEINTS[[1, 0, 2, 4][i]]; h.couleur_cheveux = HumainReglable.CHEVEUX[[0, 2, 4, 0][i]]
		h.appliquer(); persos.append(h)
	var cam := Camera3D.new(); cam.position = Vector3(0, 1.1, 4.2); cam.fov = 45; root.add_child(cam); cam.look_at(Vector3(0, 0.9, 0))
	for k in 30: await process_frame
	root.get_viewport().get_texture().get_image().save_png(out + "h1_quatre_personnages.png"); print("capture h1")
	cam.position = Vector3(-1.8, 1.62, 0.9); cam.look_at(Vector3(-1.8, 1.55, 0))
	for k in 20: await process_frame
	root.get_viewport().get_texture().get_image().save_png(out + "h2_visage.png"); print("capture h2")
	for p in persos: p.jouer("marche")
	cam.position = Vector3(0, 1.1, 4.2); cam.look_at(Vector3(0, 0.9, 0))
	for k in 40: await process_frame
	root.get_viewport().get_texture().get_image().save_png(out + "h3_marche.png"); print("capture h3")
	for p in persos: p.jouer("epee")
	for k in 40: await process_frame
	root.get_viewport().get_texture().get_image().save_png(out + "h4_epee.png"); print("capture h4")
	quit(0)
