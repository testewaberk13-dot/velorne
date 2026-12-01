## Habitants de Brumeval (B-03) : les 8 habitants du village pilote et leurs routines horaires (js3d/brumevalLife.js
## NPC_DEFS, assets/demo/v4/life.js updateNpcs), chemins A* sur la grille de déplacement de jeu3d (GRID), conversations
## entre habitants (bulles de story.js CHAT). Les habitants « réunis » (MERGE) sont les PNJ du jeu correspondants.
class_name P2Villagers
extends Node

var w: BrumevalWorld
var V: Dictionary              # vie.json
var pois := {}                 # points d'intérêt (coordonnées locales)
var list: Array = []           # P2Npc pilotés par une routine
var astar := AStarGrid2D.new()
var gx0 := 0.0
var gz0 := 0.0
var cell := 0.3
var gn := 0
var walk: PackedByteArray
var rng := RandomNumberGenerator.new()

func setup(world: BrumevalWorld) -> void:
	w = world; name = "Habitants"; rng.seed = 1124
	V = JSON.parse_string(FileAccess.get_file_as_string(P2Figure.DIR + "vie.json"))
	var G: Dictionary = V.grid
	gx0 = float(G.x0); gz0 = float(G.z0); cell = float(G.cell); gn = int(G.n)
	walk = Marshalls.base64_to_raw(G.walk_b64)
	astar.region = Rect2i(0, 0, gn, gn); astar.cell_size = Vector2(1, 1)
	astar.diagonal_mode = AStarGrid2D.DIAGONAL_MODE_ONLY_IF_NO_OBSTACLES
	astar.default_compute_heuristic = AStarGrid2D.HEURISTIC_OCTILE; astar.default_estimate_heuristic = AStarGrid2D.HEURISTIC_OCTILE
	astar.update()
	for j in gn:
		for i in gn:
			if walk[j * gn + i] == 0: astar.set_point_solid(Vector2i(i, j), true)
	for k in w.v4.D.pois: pois[k] = w.v4.D.pois[k]
	for k in V.extra_pois: pois[k] = V.extra_pois[k]

func walkable_at(x: float, z: float) -> bool:
	var c := _cell(x, z); return walk[c.y * gn + c.x] == 1

func _cell(x: float, z: float) -> Vector2i:
	return Vector2i(clampi(int(floor((x - gx0) / cell)), 0, gn - 1), clampi(int(floor((z - gz0) / cell)), 0, gn - 1))
func _center(c: Vector2i) -> Vector2: return Vector2(gx0 + (c.x + 0.5) * cell, gz0 + (c.y + 0.5) * cell)

func _nearest_walk(c: Vector2i) -> Vector2i:
	if walk[c.y * gn + c.x] == 1: return c
	for r in range(1, 10):
		for dj in range(-r, r + 1):
			for di in range(-r, r + 1):
				var a := c.x + di; var b := c.y + dj
				if a >= 0 and b >= 0 and a < gn and b < gn and walk[b * gn + a] == 1: return Vector2i(a, b)
	return Vector2i(-1, -1)

func _line_free(p: Vector2, q: Vector2) -> bool:
	var d := p.distance_to(q); var st := int(ceil(d / (cell * 0.5)))
	for s in st + 1:
		var c := _cell(lerpf(p.x, q.x, float(s) / maxf(st, 1)), lerpf(p.y, q.y, float(s) / maxf(st, 1)))
		if walk[c.y * gn + c.x] == 0: return false
	return true

## findPath de life.js : A* (8 voisins, pas de coin coupé), lissé tant que la ligne droite reste libre.
func find_path(x0: float, z0: float, x1: float, z1: float) -> PackedVector2Array:
	var s := _nearest_walk(_cell(x0, z0)); var e := _nearest_walk(_cell(x1, z1))
	if s.x < 0 or e.x < 0: return PackedVector2Array()
	var cells := astar.get_id_path(s, e)
	if cells.is_empty() and s != e: return PackedVector2Array()
	var pts: Array[Vector2] = []
	for c in cells: pts.append(_center(c))
	if pts.is_empty(): pts.append(_center(s))
	var out := PackedVector2Array([pts[0]]); var a := 0
	for b in range(2, pts.size()):
		if not _line_free(pts[a], pts[b]): out.append(pts[b - 1]); a = b - 1
	out.append(pts[pts.size() - 1]); out.append(Vector2(x1, z1))
	return out

## schedFor de brumevalLife.js : Torven travaille à la maison des Vey pendant la réparation ; soirs de fête sur la place.
func sched_for(def: Dictionary) -> Array:
	var s: Array = def.sched
	if str(def.id) == "torven" and int(w.bru.repair) >= 1 and int(w.bru.repair) < 2:
		s = s.map(func(e): return [e[0], "ab_atelier", "work"] if str(e[2]) == "work" else e)
	if w.bru.fete:
		var spots := ["fontaine_0", "fontaine_1", "fontaine_2", "fontaine_3", "place_e", "place_o", "place_c", "place_s"]
		var idx := 0
		for k in V.npcs.size():
			if V.npcs[k].id == def.id: idx = k
		s = s.map(func(e): return [e[0], spots[idx], "chat"] if (float(e[0]) >= 17 and float(e[0]) < 21 and str(e[2]) != "sleep" and str(def.id) != "gwenna") else e)
	return s

func refresh_scheds() -> void:
	for n in list: n.vdef = n.vdef.duplicate(); n.vdef["sched_now"] = sched_for(n.vdef); n.entry = null

func add(n: P2Npc, def: Dictionary) -> void:
	n.vdef = def.duplicate(); n.vdef["sched_now"] = def.sched; n.speed = float(def.get("speed", 1.35))
	var st: Array = def.start
	n.lx = float(st[0]); n.lz = float(st[1])
	list.append(n); _place(n)

func _place(n: P2Npc) -> void:
	n.global_position = w.v4.to_world(n.lx, n.lz)

func go_to(n: P2Npc, x: float, z: float) -> void:
	n.path = find_path(n.lx, n.lz, x, z); n.pi = 1
	if n.path.is_empty(): n.path = PackedVector2Array([Vector2(n.lx, n.lz), Vector2(x, z)])

static func current_entry(sched: Array, h: float):
	var e = sched[sched.size() - 1]
	for s in sched:
		if h >= float(s[0]): e = s
	return e

func _process(dt: float) -> void:
	if w == null or w.day == null: return
	var h := w.day.h
	var hero_l := Vector2(w.hero.global_position.x - w.v4.OX, w.hero.global_position.z - w.v4.OZ)
	for n in list:
		if n.bubble_t > 0.0:
			n.bubble_t -= dt
			if n.bubble_t <= 0.0 and n.bubble: n.bubble.visible = false
		var e = current_entry(n.vdef.sched_now, h)
		if e != n.entry:
			n.entry = e; n.act = str(e[2]); n.arrived = false; n.set_shown(true); n.patrol_i = 0; n.wander_t = 0.0
			var p = pois.get(str(e[1]))
			if p != null: go_to(n, float(p.x), float(p.z))
		if n.talking:
			n.face(w.hero.global_position)
			if n.figure: n.figure.animate(dt, false, n.act, n.arrived, w.cam.yaw)
			continue
		var moving := false
		if n.pi < n.path.size():
			var t: Vector2 = n.path[n.pi]; var d := t - Vector2(n.lx, n.lz); var dist := d.length()
			var pd := hero_l - Vector2(n.lx, n.lz)
			var blocked_by_player := pd.length() < 0.75 and pd.dot(d) > 0.0   # laisse passer le joueur
			if dist < 0.08: n.pi += 1
			elif not blocked_by_player:
				var sp := minf(dist, n.speed * dt); n.lx += d.x / dist * sp; n.lz += d.y / dist * sp
				if n.figure: n.figure.face = lerp_angle(n.figure.face, atan2(d.x, d.y), minf(1.0, dt * 10.0))
				moving = true
			if n.pi >= n.path.size(): n.path = PackedVector2Array(); n.arrived = true
		elif n.entry != null:
			var p = pois.get(str(n.entry[1]))
			if n.act == "patrol" and n.entry.size() > 3:
				n.wait -= dt
				if n.wait <= 0.0:
					var route: Array = n.entry[3]; n.patrol_i = (n.patrol_i + 1) % route.size()
					var q = pois.get(str(route[n.patrol_i]))
					if q != null: go_to(n, float(q.x), float(q.z))
					n.wait = 3.0 + rng.randf() * 3.0
			elif n.act == "wander" or n.act == "gather":
				n.wander_t -= dt
				if n.wander_t <= 0.0 and p != null:
					var a := rng.randf() * TAU; var r := rng.randf() * (float(n.entry[3]) if n.entry.size() > 3 else 3.0)
					var x := float(p.x) + cos(a) * r; var z := float(p.z) + sin(a) * r
					if walkable_at(x, z): go_to(n, x, z)
					n.wander_t = 4.0 + rng.randf() * 6.0
			elif p != null and p.face != null and n.chat_with == null and n.figure:
				n.figure.face = lerp_angle(n.figure.face, float(p.face), minf(1.0, dt * 4.0))
			if n.act == "sleep" and n.arrived and n.shown: n.set_shown(false)
		_place(n)
		if n.figure: n.figure.animate(dt, moving, n.act, n.arrived, w.cam.yaw)
	_chats(dt)

## Conversations entre habitants arrivés à des points voisins en mode « chat » (bulles CHAT de story.js).
func _chats(dt: float) -> void:
	for a in list:
		if a.act != "chat" or not a.arrived or a.talking: continue
		for b in list:
			if b == a or b.act != "chat" or not b.arrived or b.talking: continue
			if Vector2(a.lx - b.lx, a.lz - b.lz).length() < 4.8:
				a.chat_with = b; b.chat_with = a
				a.face(b.global_position); b.face(a.global_position)
	for a in list:
		if a.chat_with == null: continue
		if a.act != "chat" or a.chat_with.act != "chat": a.chat_with = null; continue
		a.chat_t = (a.chat_t if a.chat_t > 0.0 else rng.randf() * 3.0) - dt
		if a.chat_t <= 0.0 and a.chat_with.bubble_t <= 0.0 and not a.talking:
			a.say(chat_line(a), 3.6); a.chat_t = 6.0 + rng.randf() * 4.0

func chat_line(a: P2Npc) -> String:
	var C: Dictionary = w.v4.D.chat
	if w.bru.fete and w.day.h > 17.0: return _pick(C.fete)
	var own = C.get(str(a.vdef.id))
	return _pick(own) if (own != null and rng.randf() < 0.5) else _pick(C.any)

func _pick(arr: Array) -> String: return str(arr[rng.randi_range(0, arr.size() - 1)])
