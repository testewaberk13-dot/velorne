## Monde continu (P6) : charge les régions voisines quand le héros s'en approche et les décharge quand il s'éloigne.
## Les régions partagent les coordonnées du monde de jeu3d ; Brumeval (forêt) reste toujours chargé.
## Passages : le mur provisoire de la forêt (P2) est désactivé dès que la région voisine est chargée.
class_name RegionStreamer
extends Node

const LOAD_D := 30.0
const UNLOAD_D := 70.0
const CHECK_S := 0.5
var w
var loaded := {}       # id → RegionNode
var _t := 0.0
var rng := RandomNumberGenerator.new()
var enabled := true
signal region_loaded(id: String, r: RegionNode)

func setup(world) -> void:
	w = world; name = "Regions"; rng.seed = 9061
	w.v4.outside_query = query

func rect_of(id: String) -> Rect2: return w.regions.regions_database[id].rect

func region_node_at(x: float, z: float) -> RegionNode:
	for id in loaded:
		if (loaded[id] as RegionNode).covers(x, z): return loaded[id]
	return null

## Réponse de blocage pour un point hors de la forêt.
func query(x: float, z: float) -> String:
	var r := region_node_at(x, z)
	if r == null: return "bord"
	return "monde" if r.is_blocked(x, z) else ""

func height(x: float, z: float) -> float:
	var r := region_node_at(x, z)
	return r.height(x, z) if r else NAN

func load_region(id: String) -> RegionNode:
	if loaded.has(id): return loaded[id]
	if not RegionNode.available(id): return null
	var t0 := Time.get_ticks_msec()
	var r := RegionNode.new(); w.add_child(r); r.load_region(id, w); r.populate(rng)
	loaded[id] = r
	if not (id in w.regions.built): w.regions.built.append(id)
	w.v4.set_region_open(id, true)
	r.set_meta("load_ms", Time.get_ticks_msec() - t0)
	region_loaded.emit(id, r)
	if id == "marais":
		w.swamp = SwampSystem.new(); r.add_child(w.swamp); w.swamp.setup(w, r)
		if w.has_meta("swamp_save"): w.swamp.from_dict(w.get_meta("swamp_save"))
	return r

func unload_region(id: String) -> void:
	if not loaded.has(id): return
	if id == "marais" and w.swamp: w.set_meta("swamp_save", w.swamp.to_dict()); w.swamp = null
	(loaded[id] as RegionNode).unload(); loaded.erase(id)
	w.regions.built.erase(id)
	w.v4.set_region_open(id, false)

func _process(dt: float) -> void:
	if not enabled or w == null or w.hero == null: return
	_t -= dt
	if _t > 0.0: return
	_t = CHECK_S
	var hp := Vector2(w.hero.global_position.x, w.hero.global_position.z)
	for id in w.regions.regions_database:
		if id == "forest": continue
		var rc := rect_of(id); var d := _dist(rc, hp)
		# dans le village (zone du garde), on ne charge qu'à l'approche de la sortie (3 m) : démarrage léger
		var near: bool = d < (3.0 if w.village.has_point(hp) else LOAD_D)
		if near and not loaded.has(id): load_region(id)
		elif d > UNLOAD_D and loaded.has(id): unload_region(id)

static func _dist(r: Rect2, p: Vector2) -> float:
	var dx := maxf(maxf(r.position.x - p.x, 0.0), p.x - r.end.x); var dz := maxf(maxf(r.position.y - p.y, 0.0), p.y - r.end.y)
	return sqrt(dx * dx + dz * dz)
