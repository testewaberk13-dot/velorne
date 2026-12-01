extends SceneTree
func _initialize():
	var W: BrumevalWorld = load("res://scenes/phase2/brumeval.tscn").instantiate(); root.add_child(W)
	for i in 30: await physics_frame
	W.streamer.enabled = false
	for k in W.streamer.loaded.keys(): W.streamer.unload_region(k)
	W.quest.step = P2IntroQuest.DONE
	var ids: Array = W.regions.regions_database.keys().filter(func(i): return i != "forest")
	if OS.get_cmdline_user_args().size() > 0: ids = OS.get_cmdline_user_args()
	for id in ids:
		var t := Time.get_ticks_msec(); var r: RegionNode = W.streamer.load_region(id)
		if r == null: print(id, " : pas de données"); continue
		var safe_bad := 0
		for e in r.enemies: if W.in_safe_zone(e.global_position): safe_bad += 1
		print(r.timing)
		print("%s : %d ms, instances %d, monstres %d, boss %s, PNJ %d, coffres %d, en zone sûre %d" % [id, Time.get_ticks_msec() - t, r.instances, r.enemies.size(), r.boss != null, r.npcs.size(), r.chests.size(), safe_bad])
		if OS.get_cmdline_user_args().size() == 0: W.streamer.unload_region(id)
	quit()
