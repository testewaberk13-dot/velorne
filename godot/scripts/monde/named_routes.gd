## Routes nommées (P3, prompt V2 §8) posées sur le réseau des chemins de jeu3d et le graphe des régions.
## Le code de jeu3d fait foi pour la géographie : quand deux étapes ne sont pas voisines, la route passe par les régions
## intermédiaires (plus court chemin du graphe des passages) ; quand aucun chemin ne relie deux étapes, le tronçon est
## une « piste » (à travers la nature), signalé comme tel.
class_name NamedRoutes
extends RefCounted

const ROUTES := [
	{"id": "grande_route_royale", "name": "Grande Route Royale", "stops": ["cote", "forest", "plaines"]},
	{"id": "route_caravanes_arkhan", "name": "Route des Caravanes d'Arkhan", "stops": ["plaines", "oasis", "desert"]},
	{"id": "voie_des_metaux", "name": "Voie des Métaux", "stops": ["plaines", "monts", "hurlevents"]},
	{"id": "voie_du_sel", "name": "Voie du Sel", "stops": ["hurlevents", "fjord"]},
	{"id": "souterrains", "name": "Souterrains", "stops": ["mines", "lave", "temple"]},
]
var rm: RegionManager
var rn: RoadNetwork
var built := {}      # id → {name, regions: [...], legs: [{from, to, path, road: bool}], length, offroad}

func setup(regions: RegionManager, roads: RoadNetwork) -> NamedRoutes:
	rm = regions; rn = roads
	for r in ROUTES: built[r.id] = _build(r)
	return self

## Point d'étape d'une région : sa destination de voyage (village, camp, refuge) du code de jeu3d.
func stop_point(region_id: String) -> Vector2:
	var t: Array = rm.regions_database[region_id].travel
	if not t.is_empty(): return Vector2(t[0].x, t[0].y)
	return (rm.regions_database[region_id].rect as Rect2).get_center()

## Chaque tronçon entre deux étapes suit le plus court chemin des routes de jeu3d ; les régions traversées sont
## lues le long du tracé. Sans chemin, le tronçon suit le graphe des passages et devient une piste.
func _build(r: Dictionary) -> Dictionary:
	var regions: Array = [r.stops[0]]; var legs: Array = []; var length := 0.0; var off := 0.0
	for i in r.stops.size() - 1:
		var a := stop_point(r.stops[i]); var b := stop_point(r.stops[i + 1])
		# détour excessif par les chemins (plus de 1,6 fois l'enchaînement direct des régions) : on suit les régions
		var chain := rm.route(r.stops[i], r.stops[i + 1]); var direct := 0.0
		for k in range(1, chain.size()): direct += stop_point(chain[k - 1]).distance_to(stop_point(chain[k]))
		var path := rn.route(a, b) if rn.connected(a, b) else PackedVector2Array()
		if not path.is_empty() and rn.route_length(path) <= direct * 1.6:
			for q in path:  # régions traversées
				var reg := rm.region_at(q)
				if reg != "" and reg != regions[-1]: regions.append(reg)
			if regions[-1] != r.stops[i + 1]: regions.append(r.stops[i + 1])
			var l := rn.route_length(path); length += l
			legs.append({"from": r.stops[i], "to": r.stops[i + 1], "path": path, "road": true})
		else:
			var seg := rm.route(r.stops[i], r.stops[i + 1])
			for k in range(1, seg.size()):
				var pa := stop_point(seg[k - 1]); var pb := stop_point(seg[k])
				var road := rn.connected(pa, pb)
				var lp := rn.route(pa, pb) if road else PackedVector2Array([pa, pb])
				var ll := rn.route_length(lp); length += ll
				if not road: off += ll
				legs.append({"from": seg[k - 1], "to": seg[k], "path": lp, "road": road})
				regions.append(seg[k])
	return {"id": r.id, "name": r.name, "stops": r.stops, "regions": regions, "legs": legs, "length": length, "offroad": off}

## Routes nommées qui passent à moins de d mètres d'un point (sur leurs tronçons de route réelle).
func routes_at(p: Vector2, d := 4.0) -> Array:
	var out: Array = []
	for id in built:
		for leg in built[id].legs:
			if not leg.road: continue
			var path: PackedVector2Array = leg.path; var hit := false
			for i in range(1, path.size() - 2):
				if p.distance_to(Geometry2D.get_closest_point_to_segment(p, path[i], path[i + 1])) <= d: hit = true; break
			if hit: out.append(id); break
	return out

## Écarts avec la liste du prompt : la route traverse des régions qui ne sont pas parmi ses étapes.
func gaps() -> Array:
	var out: Array = []
	for id in built:
		var b: Dictionary = built[id]
		var extra := (b.regions as Array).filter(func(x): return not (x in b.stops))
		if not extra.is_empty(): out.append("%s : passe aussi par %s" % [b.name, ", ".join(extra.map(func(x): return rm.regions_database[x].name))])
		if b.offroad > 0.0: out.append("%s : %d m sans chemin dans jeu3d" % [b.name, int(b.offroad)])
	return out
