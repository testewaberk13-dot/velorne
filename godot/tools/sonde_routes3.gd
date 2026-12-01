extends SceneTree
func _initialize():
	var rm := RegionManager.new(); rm.load_data()
	var rn := RoadNetwork.new().load_data(rm)
	var nr := NamedRoutes.new().setup(rm, rn)
	for id in nr.built:
		var b: Dictionary = nr.built[id]
		print(b.name, " : ", " → ".join(b.regions), " ; %d m dont %d m de piste" % [b.length, b.offroad], " ", b.legs.map(func(l): return "%s-%s:%s" % [l.from, l.to, "route" if l.road else "piste"]))
	for g in nr.gaps(): print("écart : ", g)
	print("au sud de Brumeval : ", nr.routes_at(Vector2(48, 69)), " marais : ", nr.routes_at(Vector2(48, 80)))
	quit()
