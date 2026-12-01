# Mesure de performance de la Phase 1 (P1-13), rendu OpenGL réel sous Xvfb (rendu LOGICIEL llvmpipe : les
# chiffres absolus ne représentent pas un vrai appareil ; ils servent à comparer les scénarios et les niveaux).
# Usage : xvfb-run godot --path godot --rendering-driver opengl3 -s res://tools/mesure_perf_p1.gd -- <fichier.md>
extends SceneTree
var W: Phase1World
func frames(n: int) -> void:
	for i in n: await process_frame
func measure(n: int) -> Dictionary:
	var t0 := Time.get_ticks_usec(); var dc := 0; var obj := 0; var prim := 0; var proc := 0.0; var phys := 0.0
	for i in n:
		await process_frame
		dc += RenderingServer.get_rendering_info(RenderingServer.RENDERING_INFO_TOTAL_DRAW_CALLS_IN_FRAME)
		obj += RenderingServer.get_rendering_info(RenderingServer.RENDERING_INFO_TOTAL_OBJECTS_IN_FRAME)
		prim += RenderingServer.get_rendering_info(RenderingServer.RENDERING_INFO_TOTAL_PRIMITIVES_IN_FRAME)
		proc += Performance.get_monitor(Performance.TIME_PROCESS); phys += Performance.get_monitor(Performance.TIME_PHYSICS_PROCESS)
	var ms := (Time.get_ticks_usec() - t0) / 1000.0 / n
	return {"ms": ms, "ips": 1000.0 / ms, "dc": dc / n, "obj": obj / n, "prim": prim / n, "proc": proc / n * 1000.0, "phys": phys / n * 1000.0}
func _initialize() -> void:
	var out: String = OS.get_cmdline_user_args()[0]
	var lines := PackedStringArray(["| Qualité | Scénario | ms/image | IPS (llvmpipe) | appels de dessin | objets | primitives | temps « process » Godot ms | temps physique ms |", "|---|---|---|---|---|---|---|---|---|"])
	# une sauvegarde laissée par une session précédente afficherait le menu Continuer / Nouvelle partie
	# (jeu en pause) : le pilote part d'une partie neuve.
	if FileAccess.file_exists("user://velorne_phase1_save.json"): DirAccess.remove_absolute(ProjectSettings.globalize_path("user://velorne_phase1_save.json"))
	for q in P1Quality.LEVELS:
		W = load("res://scenes/phase1/phase1_core.tscn").instantiate(); root.add_child(W)
		await frames(20)
		P1Quality.apply(W, q)
		W.hero.health.max_value = 1e6; W.hero.health.value = 1e6
		var sc := {}
		W.hero.global_position = Vector3(0, 0.05, 8); await frames(10)
		sc["au sol"] = await measure(40)
		W.hero.global_position = Vector3(4, 0.05, -17); await frames(60)
		sc["combat (5 ennemis)"] = await measure(40)
		W.hero.global_position = Vector3(0, 0.05, 6); W.hero.lock.current = W.dummies[1]; await frames(5)
		W.bridge.caster.mp = 999; W.bridge.caster.ult = 100
		for i in [0, 1, 3, 4, 9]: W.bridge.caster.cooldowns.clear(); W.hero.cast(i)
		await frames(5)
		sc["5 sorts simultanés"] = await measure(40)
		W.hero.global_position = Vector3(22, 0.05, 27); await frames(10)
		W.hero.stamina_c.max_value = 999; W.hero.stamina = 999; W.hero.levitation.try_takeoff(); await frames(30)
		sc["lévitation"] = await measure(40)
		for k in sc:
			var m: Dictionary = sc[k]
			lines.append("| %s | %s | %.1f | %.1f | %d | %d | %d | %.2f | %.2f |" % [q, k, m.ms, m.ips, m.dc, m.obj, m.prim, m.proc, m.phys])
			print(lines[-1])
		W.queue_free(); await frames(5)
	var f := FileAccess.open(out, FileAccess.WRITE); f.store_string("\n".join(lines) + "\n"); f.close()
	quit(0)
