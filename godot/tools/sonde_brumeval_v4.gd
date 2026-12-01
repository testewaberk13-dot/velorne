extends SceneTree
func _initialize():
	var t := Time.get_ticks_msec()
	var W = load("res://scenes/phase2/brumeval.tscn").instantiate(); root.add_child(W)
	for i in 30: await physics_frame
	print("chargement ms ", Time.get_ticks_msec() - t)
	print("héros ", W.hero.global_position, " sol ", W.ground_y(W.hero.global_position.x, W.hero.global_position.z), " sur le sol ", W.hero.is_on_floor())
	print("multimesh ", W.v4.multimesh_count, " instances ", W.v4.instance_total, " décors gardés ", W.v4_kept, " bâtiments ", W.buildings.size())
	for n in W.npcs: print(n.npc_name, " ", n.global_position)
	var inside := 0
	for e in W.wild:
		if W.in_safe_zone(e.global_position): inside += 1; print("EN ZONE SURE ", e.name, " ", e.global_position)
	print("ennemis ", W.wild.size(), " en zone sûre ", inside)
	for e in W.wild: print(e.name, " ", e.global_position)
	quit()
