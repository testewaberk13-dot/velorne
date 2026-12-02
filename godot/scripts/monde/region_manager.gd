## Architecture du monde (P2) : régions, zones sûres, boss, passages et connexions, destinations de voyage, météo.
## Données lues dans jeu3d.html en cours d'exécution (tools/export_jeu3d/export_regions.mjs → data/monde/regions.json) :
## 21 grandes régions (grille 96 × 72), sous-zones (village, clairière du chef, cimetière, camp), 50 murs, porte de la
## Citadelle, 28 passages, 21 destinations de voyage, 20 zones sûres, 21 boss. Coordonnées : mètres du monde du jeu.
## Reprend l'interface du squelette de l'annexe (region_changed, safe_zone_state_changed, check_player_position,
## is_player_safe), avec des identifiants de région textuels (ceux du code de jeu3d).
class_name RegionManager
extends Node

signal region_changed(region: Dictionary)
signal zone_changed(zone: Dictionary)
signal safe_zone_state_changed(is_safe: bool, refuge_name: String)
signal weather_changed(state: String)
signal transition_requested(passage: Dictionary, target: String)

const DATA := "res://data/monde/regions.json"
const DATA_GODOT := "res://data/monde/regions_godot.json"
var godot_zones: Array = []   # zones propres à Godot (après celles de jeu3d dans zone_at)
var D: Dictionary
var regions_database := {}      # id → {id, name, rect, boss, safe_zones, travel, passages, weather}
var routes := {}                # graphe : id de région → [{to, passage}]
var current_region_id := ""
var current_zone := {}
var _is_safe := false
var _safe_name := ""
## Zones sûres supplémentaires propres à Godot (décision 4 : Brumeval jusqu'au poste du garde). Rect2 en mètres.
var extra_safe: Array = []
## Météo par région — PROPOSITION (aucune météo dans le code de jeu3d) : poids des états, durée d'un état en secondes.
const WEATHER := {
	"forest": {"clair": 5, "brume": 3, "pluie": 2}, "desert": {"clair": 7, "tempete_sable": 2, "chaleur": 3},
	"neige": {"clair": 3, "neige": 5, "blizzard": 2}, "marais": {"brume": 6, "pluie": 3, "clair": 1},
	"volcan": {"cendres": 5, "clair": 2}, "citadelle": {"orage": 4, "brume": 3, "clair": 1}, "cote": {"clair": 4, "pluie": 3, "tempete": 2},
	"plaines": {"clair": 7, "pluie": 2, "vent": 2}, "cristal": {"clair": 5, "brume": 2}, "jungle": {"pluie": 5, "clair": 3, "brume": 2},
	"oasis": {"clair": 6, "chaleur": 3, "tempete_sable": 1}, "monts": {"clair": 4, "vent": 3, "neige": 2}, "hurlevents": {"vent": 6, "tempete": 3, "clair": 1},
	"ombres": {"brume": 6, "orage": 2}, "fjord": {"neige": 4, "clair": 3, "tempete": 2}, "archipel": {"clair": 5, "pluie": 2, "tempete": 2},
	"aether": {"clair": 6, "vent": 3}, "corrompues": {"orage": 5, "cendres": 3}, "mines": {"souterrain": 1}, "lave": {"souterrain": 1}, "temple": {"souterrain": 1},
}
const WEATHER_SECONDS := 150.0
var weather := "clair"
var _wt := 0.0
var rng := RandomNumberGenerator.new()
var assist_weather := false     # option d'assistance : météo toujours claire

func _ready() -> void:
	name = "RegionManager"; rng.seed = 7224
	load_data()

func load_data() -> void:
	if not D.is_empty(): return
	D = JSON.parse_string(FileAccess.get_file_as_string(DATA))
	for z in D.zones:
		if not D.regions.has(z.id) or regions_database.has(z.id): continue
		regions_database[z.id] = {"id": z.id, "name": z.name, "rect": Rect2(z.x0, z.y0, z.x1 - z.x0, z.y1 - z.y0), "music": z.music, "dark": z.dark,
			"boss": [], "safe_zones": [], "travel": [], "passages": [], "weather": WEATHER.get(z.id, {"clair": 1})}
	# régions propres à Godot (Monde des Dragons) : hors de la grille de jeu3d, ajoutées après les 21 régions
	var G = JSON.parse_string(FileAccess.get_file_as_string(DATA_GODOT)) if FileAccess.file_exists(DATA_GODOT) else {}
	if G is Dictionary:
		for z in G.get("zones", []):
			regions_database[z.id] = {"id": z.id, "name": z.name, "rect": Rect2(z.x0, z.y0, z.x1 - z.x0, z.y1 - z.y0), "music": z.music, "dark": z.dark,
				"boss": [], "safe_zones": [], "travel": [], "passages": [], "weather": z.get("meteo", {"clair": 1}), "hors_carte": true}
			godot_zones.append(z)
		for sz in G.get("safe", []):
			extra_safe.append({"id": sz.id, "n": sz.n, "rect": Rect2(sz.rect[0], sz.rect[1], sz.rect[2] - sz.rect[0], sz.rect[3] - sz.rect[1])})
	for b in D.bosses:
		var r := region_at(Vector2(b.x, b.y)); if r != "": regions_database[r].boss.append(b)
	for s in D.safe_zones:
		var c := Vector2(s.c[0], s.c[1]) if s.has("c") else Vector2((s.rect[0] + s.rect[2]) / 2.0, (s.rect[1] + s.rect[3]) / 2.0)
		var r := region_at(c); if r != "": regions_database[r].safe_zones.append(s)
	for t in D.travel:
		var r := region_at(Vector2(t.x, t.y)); if r != "": regions_database[r].travel.append(t)
	for p in D.passages:
		regions_database[p.a].passages.append(p); regions_database[p.b].passages.append(p)
		if not routes.has(p.a): routes[p.a] = []
		if not routes.has(p.b): routes[p.b] = []
		routes[p.a].append({"to": p.b, "passage": p}); routes[p.b].append({"to": p.a, "passage": p})

## Grande région (une des 21) contenant le point.
func region_at(p: Vector2) -> String:
	for id in regions_database:
		if (regions_database[id].rect as Rect2).has_point(p): return id
	return ""

## zoneAt de jeu3d : première zone de la liste qui contient le point (sous-zones avant les grandes régions).
func zone_at(p: Vector2) -> Dictionary:
	for z in D.zones:
		if p.x >= float(z.x0) and p.x < float(z.x1) and p.y >= float(z.y0) and p.y < float(z.y1): return z
	for z in godot_zones:
		if p.x >= float(z.x0) and p.x < float(z.x1) and p.y >= float(z.y0) and p.y < float(z.y1): return z
	return {}

## safeZoneAt de jeu3d (rectangles et cercles) + zones sûres propres à Godot.
func safe_zone_at(p: Vector2) -> Dictionary:
	for r in extra_safe:
		if (r.rect as Rect2).has_point(p): return {"id": r.id, "n": r.n}
	for s in D.safe_zones:
		if s.has("rect"):
			if p.x >= float(s.rect[0]) and p.x < float(s.rect[2]) and p.y >= float(s.rect[1]) and p.y < float(s.rect[3]): return s
		elif p.distance_to(Vector2(s.c[0], s.c[1])) < float(s.r): return s
	return {}

## Régions déjà construites dans Godot (vide = toutes) : la bande de seuil d'un passage reste dans la région actuelle.
var built: Array = []

func check_player_position(pos: Vector2) -> void:
	var r := region_at(pos)
	var unbuilt := not built.is_empty() and not (r in built)
	if unbuilt: r = current_region_id
	if r != current_region_id and r != "":
		current_region_id = r; region_changed.emit(regions_database[r]); _pick_weather(true)
	var z := current_zone if unbuilt else zone_at(pos)
	if z.get("name", "") != current_zone.get("name", ""):
		current_zone = z; zone_changed.emit(z)
	var s := safe_zone_at(pos)
	var inside := not s.is_empty()
	if inside != _is_safe or (inside and str(s.get("n", "")) != _safe_name):
		_is_safe = inside; _safe_name = str(s.get("n", "")) if inside else ""
		safe_zone_state_changed.emit(inside, _safe_name)

func is_player_safe() -> bool: return _is_safe

## Plus court chemin entre deux régions dans le graphe des passages (portes fermées exclues si need_open).
func route(from_id: String, to_id: String, gate_open := false) -> Array:
	var prev := {from_id: ""}; var q := [from_id]
	while not q.is_empty():
		var c: String = q.pop_front()
		if c == to_id: break
		for e in routes.get(c, []):
			if e.passage.gate and not gate_open: continue
			if not prev.has(e.to): prev[e.to] = c; q.append(e.to)
	if not prev.has(to_id): return []
	var path := [to_id]
	while path[0] != from_id: path.push_front(prev[path[0]])
	return path

## Passage dont le seuil contient le point (bande de 3 m de part et d'autre de la frontière).
func passage_at(p: Vector2) -> Dictionary:
	for ps in D.passages:
		if ps.axis == "x" and absf(p.x - float(ps.at)) < 1.5 and p.y >= float(ps.from) and p.y <= float(ps.to): return ps
		if ps.axis == "y" and absf(p.y - float(ps.at)) < 1.5 and p.x >= float(ps.from) and p.x <= float(ps.to): return ps
	return {}

func request_transition(ps: Dictionary, from_id: String) -> void:
	var target: String = ps.b if ps.a == from_id else ps.a
	transition_requested.emit(ps, target)

func _pick_weather(force := false) -> void:
	var w: Dictionary = regions_database.get(current_region_id, {}).get("weather", {"clair": 1})
	var tot := 0
	for k in w: tot += int(w[k])
	var x := rng.randi_range(1, maxi(1, tot)); var st := "clair"
	for k in w:
		x -= int(w[k])
		if x <= 0: st = k; break
	if assist_weather: st = "clair"
	if st != weather or force: weather = st; weather_changed.emit(st)

func _process(dt: float) -> void:
	_wt += dt
	if _wt >= WEATHER_SECONDS: _wt = 0.0; _pick_weather()
