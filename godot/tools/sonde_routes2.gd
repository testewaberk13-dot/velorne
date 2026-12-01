extends SceneTree
func _initialize():
	var rm := RegionManager.new(); rm.load_data()
	var rn := RoadNetwork.new().load_data(rm)
	var comp := {}; var c := 0
	for i in rn.pts.size():
		if comp.has(i): continue
		var q := [i]; comp[i] = c
		while not q.is_empty():
			var x: int = q.pop_back()
			for y in rn.astar.get_point_connections(x):
				if not comp.has(y): comp[y] = c; q.append(y)
		c += 1
	var roads_by := {}
	for i in rn.pts.size():
		var k: int = comp[i]
		if not roads_by.has(k): roads_by[k] = {}
		roads_by[k][rn.roads[rn.road_of[i]].id] = true
	for k in roads_by: print(k, " ", roads_by[k].keys())
	print("près de 48,66 : ", rn.roads[rn.road_of[rn.nearest_id(Vector2(48,66))]].id, " 20,18 : ", rn.roads[rn.road_of[rn.nearest_id(Vector2(20,18))]].id)
	quit()
