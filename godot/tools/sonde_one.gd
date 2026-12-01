extends SceneTree
func _initialize():
	var W: BrumevalWorld = load("res://scenes/phase2/brumeval.tscn").instantiate(); root.add_child(W)
	for i in 10: await physics_frame
	W.streamer.enabled = false
	for k in W.streamer.loaded.keys(): W.streamer.unload_region(k)
	print("monde prêt"); var t := Time.get_ticks_msec()
	var r := RegionNode.new(); W.add_child(r)
	r.rid = "marais"; r.w = W
	r.load_region("marais", W); print("chargé ", Time.get_ticks_msec() - t, " ", r.timing)
	t = Time.get_ticks_msec(); r.populate(W.streamer.rng); print("peuplé ", Time.get_ticks_msec() - t)
	quit()
