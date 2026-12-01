## Réseau des routes (P3) : les chemins tracés par jeu3d (path() de js/world.js, world2.js, south.js, row2-5.js) et,
## dans le rectangle du village pilote, ses propres chemins (ROADS de assets/demo/v4/core.js), comme à l'écran dans
## jeu3d. Exportés dans data/monde/roads.json. Graphe AStar2D sur les points des routes (densifiés tous les 3 m), raccords aux
## croisements (≤ 2,5 m) et aux clairières où une route s'arrête (bout de route ≤ 14 m d'une autre).
## Sert au voyage (itinéraire par la route), aux poteaux indicateurs, à la carte et aux dangers des routes (P4).
class_name RoadNetwork
extends RefCounted

const DATA := "res://data/monde/roads.json"
const STEP := 3.0
const JOIN := 2.5
const END_JOIN := 14.0
var roads: Array = []
var pts := PackedVector2Array()
var road_of := PackedInt32Array()
var astar := AStar2D.new()
var landmarks: Array = []     # {name, p} : destinations de voyage et sous-zones (noms du code de jeu3d)

func load_data(regions: RegionManager = null) -> RoadNetwork:
	var D: Dictionary = JSON.parse_string(FileAccess.get_file_as_string(DATA))
	roads = D.roads
	for ri in roads.size():
		var r: Dictionary = roads[ri]; var prev := -1
		for k in r.pts.size() - 1:
			var a := Vector2(r.pts[k][0], r.pts[k][1]); var b := Vector2(r.pts[k + 1][0], r.pts[k + 1][1])
			var n := maxi(1, ceili(a.distance_to(b) / STEP))
			for s in range(0 if k == 0 else 1, n + 1):
				var id := pts.size(); pts.append(a.lerp(b, float(s) / n)); road_of.append(ri)
				astar.add_point(id, pts[id])
				if prev >= 0: astar.connect_points(prev, id)
				prev = id
	# croisements
	for i in pts.size():
		for j in range(i + 1, pts.size()):
			if road_of[i] != road_of[j] and pts[i].distance_to(pts[j]) <= JOIN: astar.connect_points(i, j)
	# bouts de route arrêtés au bord d'une place ou d'une clairière : raccord au point le plus proche de chaque autre route
	# à moins de 14 m (les chemins du village pilote partent tous du bord de la place)
	for i in pts.size():
		if astar.get_point_connections(i).size() != 1: continue
		var best := {}
		for j in pts.size():
			var r := road_of[j]
			if r == road_of[i]: continue
			var d := pts[i].distance_to(pts[j])
			if d <= END_JOIN and (not best.has(r) or d < best[r].d): best[r] = {"j": j, "d": d}
		for r in best: astar.connect_points(i, best[r].j)
	if regions: _join_passages(regions)
	if regions:
		for t in regions.D.travel: landmarks.append({"name": str(t.name), "p": Vector2(t.x, t.y)})
		for z in regions.D.zones:
			if regions.regions_database.has(z.id) or z.get("bru2", false): continue
			if str(z.name) in landmarks.map(func(l): return l.name): continue
			landmarks.append({"name": str(z.name), "p": Vector2((z.x0 + z.x1) / 2.0, (z.y0 + z.y1) / 2.0)})
	return self

## Raccords aux passages entre régions : dans jeu3d, les chemins de deux régions voisines s'arrêtent de part et d'autre
## du passage (la route continue à pied par l'ouverture). On relie le point de route le plus proche de chaque côté,
## à moins de 26 m du milieu du passage, si les deux points sont à moins de 34 m l'un de l'autre.
var passage_links: Array = []
func _join_passages(regions: RegionManager) -> void:
	for ps in regions.D.passages:
		var mid := Vector2(float(ps.at), (float(ps.from) + float(ps.to)) / 2.0) if ps.axis == "x" else Vector2((float(ps.from) + float(ps.to)) / 2.0, float(ps.at))
		var ra: Rect2 = regions.regions_database[ps.a].rect; var rb: Rect2 = regions.regions_database[ps.b].rect
		var ba := -1; var bb := -1; var da := 26.0; var db := 26.0
		for i in pts.size():
			var d := pts[i].distance_to(mid)
			if d < da and ra.has_point(pts[i]): da = d; ba = i
			if d < db and rb.has_point(pts[i]): db = d; bb = i
		if ba < 0 or bb < 0 or pts[ba].distance_to(pts[bb]) > 34.0: continue
		if not astar.are_points_connected(ba, bb) and astar.get_id_path(ba, bb).is_empty():
			astar.connect_points(ba, bb); passage_links.append([ba, bb, ps])

func nearest_id(p: Vector2) -> int: return astar.get_closest_point(p)

## Deux lieux reliés par la route ?
func connected(a: Vector2, b: Vector2) -> bool: return not astar.get_id_path(nearest_id(a), nearest_id(b)).is_empty()

## Distance au chemin le plus proche (au segment, pas seulement aux points).
func distance_to_road(p: Vector2) -> float:
	var best := INF
	for r in roads:
		for k in r.pts.size() - 1:
			var a := Vector2(r.pts[k][0], r.pts[k][1]); var b := Vector2(r.pts[k + 1][0], r.pts[k + 1][1])
			best = minf(best, p.distance_to(Geometry2D.get_closest_point_to_segment(p, a, b)))
	return best

## Sur la route : à moins de la demi-largeur du tracé + 1 m (les chemins de jeu3d ondulent de ± 0,6 case).
func on_road(p: Vector2) -> bool:
	var id := nearest_id(p)
	return p.distance_to(pts[id]) <= float(roads[road_of[id]].w) + 1.0 + STEP * 0.5 and distance_to_road(p) <= float(roads[road_of[id]].w) + 1.0

## Itinéraire par la route entre deux points (on rejoint la route la plus proche au départ et à l'arrivée).
func route(a: Vector2, b: Vector2) -> PackedVector2Array:
	var path := astar.get_point_path(nearest_id(a), nearest_id(b))
	var out := PackedVector2Array([a])
	if path.is_empty(): out.append(b); return out   # aucun chemin ne relie ces deux lieux : à travers la nature
	out.append_array(path); out.append(b)
	return out

func route_length(path: PackedVector2Array) -> float:
	var l := 0.0
	for i in path.size() - 1: l += path[i].distance_to(path[i + 1])
	return l

## Croisements (au moins 3 directions), regroupés à 4 m près, dans un rectangle donné.
func junctions(area: Rect2) -> Array:
	var out: Array = []
	for i in pts.size():
		if astar.get_point_connections(i).size() < 3 or not area.has_point(pts[i]): continue
		var near := false
		for j in out:
			if pts[j].distance_to(pts[i]) < 4.0: near = true; break
		if not near: out.append(i)
	return out

## Panneaux d'un croisement : pour chaque direction, le premier lieu nommé atteint en suivant la route (≤ 6 m d'un point).
func signs_at(junction: int, max_dist := 160.0) -> Array:
	var out: Array = []
	var cluster := {junction: true}
	for c in astar.get_point_connections(junction):
		if pts[c].distance_to(pts[junction]) < 0.01 or (astar.get_point_connections(c).size() >= 3 and pts[c].distance_to(pts[junction]) <= JOIN): cluster[c] = true
	var firsts: Array = []
	for j in cluster:
		for c in astar.get_point_connections(j):
			if not cluster.has(c): firsts.append(c)
	for f in firsts:
		var seen := cluster.duplicate(); seen[f] = true
		var q := [[f, pts[junction].distance_to(pts[f])]]; var found := {}
		while not q.is_empty() and found.is_empty():
			var cur: Array = q.pop_front(); var id: int = cur[0]; var dist: float = cur[1]
			if dist > max_dist: continue
			for l in landmarks:
				if pts[id].distance_to(l.p) <= 6.0 or (l.name.begins_with("Village") and pts[id].distance_to(l.p) <= 9.0): found = {"name": l.name, "dist": dist + pts[id].distance_to(l.p), "dir": (pts[f] - pts[junction]).normalized()}; break
			for c in astar.get_point_connections(id):
				if not seen.has(c): seen[c] = true; q.append([c, dist + pts[id].distance_to(pts[c])])
		if not found.is_empty() and not out.any(func(o): return o.name == found.name): out.append(found)
	return out
