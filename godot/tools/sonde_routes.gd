extends SceneTree
func _initialize():
	print("début")
	var rm := RegionManager.new(); rm.load_data(); print("régions ", rm.regions_database.size())
	var t := Time.get_ticks_msec(); var rn := RoadNetwork.new().load_data(rm)
	print("routes ", rn.roads.size(), " points ", rn.pts.size(), " ms ", Time.get_ticks_msec() - t)
	var r := rn.route(Vector2(48, 66), Vector2(48, 9)); print("brumeval->clairière ", r.size(), " ", rn.route_length(r))
	r = rn.route(Vector2(48, 66), Vector2(150, 32)); print("brumeval->désert ", r.size(), " ", rn.route_length(r))
	r = rn.route(Vector2(48, 66), Vector2(240, 108)); print("brumeval->citadelle ", rn.route_length(r))
	print("camp relié ", rn.connected(Vector2(48,66), Vector2(79,34)), " cimetière ", rn.connected(Vector2(48,66), Vector2(20,18)), " marais ", rn.connected(Vector2(48,66), Vector2(48,89)))
	for j in rn.junctions(Rect2(0, 0, 96, 72)): print("croisement ", rn.pts[j], " ", rn.signs_at(j).map(func(s): return "%s %.0f" % [s.name, s.dist]))
	for l in rn.landmarks: print(" lieu ", l.name, " ", l.p)
	print(rn.on_road(Vector2(48, 40)), rn.on_road(Vector2(30, 50)))
	quit()
