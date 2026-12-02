## Alphas des meutes (P12) : place chaque alpha dans son territoire quand sa région (ou son volume) est chargée.
## Terrestres : Gorrak le Hurle-Pierre (Monts de Fer), Mère Grisebrume (Marais), Chef Taupe-Fer (salle d'alpha des
## Mines de Mithral), Grand Cerf Cendré (Sylvemousse, hors de la zone de Brumeval). Marin : Roi des Récifs (Cimetière
## des Coques, modèle des autres). Repaires : case atteignable la plus éloignée des zones sûres, dans un rayon donné.
class_name AlphaManager
extends Node

const LAIRS := {"gorrak": {"region": "monts", "near": Vector2(220, 270)}, "mere_grisebrume": {"region": "marais", "near": Vector2(30, 125)},
	"cerf_cendre": {"region": "forest", "near": Vector2(14, 40)}}
const TERRITORY := 30.0
var w
var alphas := {}     # id → PackAlpha

func setup(world) -> void: w = world; name = "Alphas"

func on_region_loaded(id: String, r: RegionNode) -> void:
	for aid in LAIRS:
		if LAIRS[aid].region == id and not alphas.has(aid): spawn_surface(aid, r)

func spawn_surface(aid: String, r: RegionNode) -> PackAlpha:
	var near: Vector2 = LAIRS[aid].near
	var q := r.nearest_reachable(near.x, near.y, 20.0, func(px, pz): return not w.in_safe_zone(Vector3(px, 0, pz)) and w.regions.safe_zone_at(Vector2(px, pz)).is_empty()) if r else Vector2.INF
	if r == null:   # Sylvemousse : case de monstre de Brumeval (atteignable, hors du village et de la zone sûre)
		q = w._wild_spot(near.x, near.y)
		return _spawn(aid, q, w, w.ground_y)
	if q == Vector2.INF: q = near
	return _spawn(aid, q, r, r.height)

func spawn_at(aid: String, at: Vector3, parent: Node) -> PackAlpha:
	var hf := func(_x, _z): return at.y
	return _spawn(aid, Vector2(at.x, at.z), parent, hf)

func _spawn(aid: String, q: Vector2, parent: Node, hf: Callable) -> PackAlpha:
	var rect := Rect2(q - Vector2(TERRITORY, TERRITORY) * 0.5, Vector2(TERRITORY, TERRITORY))
	var reg: String = w.regions.region_at(q)   # le territoire reste dans la région de l'alpha
	if reg != "": rect = rect.intersection(w.regions.regions_database[reg].rect.grow(-1.0))
	var a := PackAlpha.new().setup(w, aid, rect, q); add_child(a)
	a.spawn(parent, hf)
	alphas[aid] = a
	if a.D.hidden != "" and w.get("hidden") and not PackAlpha.defeated(w, aid):
		w.hidden.place_spot_at(a.D.hidden, Vector3(q.x + 2.0, float(hf.call(q.x, q.y)), q.y + 2.0))
	return a

func step(dt: float) -> void:
	for id in alphas: (alphas[id] as PackAlpha).step(dt)
