## Phase 2 — Brumeval jouable. Reprend tout le noyau validé de la Phase 1 (héros, caméra, combat, armes, sorts,
## lévitation, HUD, sauvegarde) et remplace le terrain de test par Brumeval, construit à partir des données de
## jeu3d gelé (godot/data/brumeval/brumeval.json : sol terre / herbe / eau, décors, PNJ, lieux, apparitions).
## Unités : 1 tuile du jeu web = 32 px = 1 m ; les positions 3D (x, z) sont celles du jeu web en mètres.
class_name BrumevalWorld
extends Phase1World

const DATA := "res://data/brumeval/brumeval.json"
## Ruisseau et pont : demandés par la directive de la Phase 2, absents de jeu3d → PROPOSITION (de la source de la
## forêt, tuile 23 ; 44, vers l'est), avec un pont sur le chemin du nord.
const STREAM_Z := 41.0
const STREAM_X0 := 23.0
const BRIDGE_X := 47.5
const BRIDGE_TOP := -0.12
const PASSAGES := [
	{"nom": "Forêt de Sylvemousse (nord)", "at": Vector3(48, 0, 23.2), "size": Vector3(5, 3, 1.2)},
	{"nom": "Camp gobelin (est)", "at": Vector3(80.8, 0, 34), "size": Vector3(1.2, 3, 5)},
	{"nom": "Marais de Grisebrume (sud)", "at": Vector3(48, 0, 73.8), "size": Vector3(5, 3, 1.2)},
]

var D: Dictionary
var zone: Rect2                    # limites de la zone (mètres, plan x / z)
var village: Rect2
var terrain_body: StaticBody3D
var pois := {}                     # points d'intérêt : nom → Vector3
var buildings := {}                # nom → { body, door: Vector3 }
var npcs: Array = []
var _noise := FastNoiseLite.new()

## B-01 : Brumeval v4 (village pilote de jeu3d). legacy_2d = true reconstruit l'ancienne version (couche 2D, Phase 2)
## pour comparaison ; elle n'est plus utilisée par défaut.
var legacy_2d := false
var v4: P2BrumevalV4
## Départ du héros comme dans jeu3d (js/player.js : x = 48 × 32 + 16, y = 66 × 32), décalé vers une case libre.
func hero_spawn() -> Vector3:
	if legacy_2d: return Vector3(48.5, 0.15, 62.0)
	_ensure_v4()
	var f := v4.nearest_free(48.5 - v4.OX, 66.0 - v4.OZ, 0.4)
	return v4.to_world(f.x, f.y, 0.15)

func _ensure_v4() -> void:
	if v4 == null: v4 = P2BrumevalV4.new(); v4.load_data()
func save_path() -> String: return "user://velorne_brumeval_save.json"

func _load_data() -> void:
	if D.is_empty():
		D = JSON.parse_string(FileAccess.get_file_as_string(DATA))
		var z: Dictionary = D.zone_tuiles
		zone = Rect2(z.x0, z.y0, z.x1 - z.x0, z.y1 - z.y0)
		var vb: Dictionary = D.village_bounds
		village = Rect2(vb.x0, vb.y0, vb.x1 - vb.x0, vb.y1 - vb.y0)
		_noise.seed = 1871; _noise.frequency = 0.06

func _build_level() -> void:
	_load_data()
	if not legacy_2d:
		_build_v4(); return
	_terrain_mesh()
	_stream_and_bridge()
	_props()
	_buildings()
	_boundaries()

func _build_extras() -> void:
	if not legacy_2d: return
	# l'étang ralentit à pied (comme l'eau peu profonde de la Phase 1)
	var a := Area3D.new(); a.collision_layer = 0; a.collision_mask = 1; a.position = Vector3(18, 0, 41)
	var cs := CollisionShape3D.new(); var b := BoxShape3D.new(); b.size = Vector3(10, 2, 9); cs.shape = b; a.add_child(cs); add_child(a)
	a.body_entered.connect(func(body): if body == hero: hero.status.apply("eau", 9999.0))
	a.body_exited.connect(func(body): if body == hero: hero.status.effects.erase("eau"))

func _spawn_actors() -> void:
	_load_families()
	_spawn_npcs()
	_spawn_wild()

# ------------------------------------------------------------------ terrain
## Code du sol au sommet (x, y) en tuiles : 0 terre, 1 herbe, 2 eau (données de jeu3d + ruisseau PROPOSITION).
func ground_code(x: int, y: int) -> int:
	var z: Dictionary = D.zone_tuiles
	var gx := clampi(x - int(z.x0), 0, D.v[0].size() - 1); var gy := clampi(y - int(z.y0), 0, D.v.size() - 1)
	var c := int(D.v[gy][gx])
	if _is_stream(float(x), float(y)): c = 2
	return c

func _is_stream(x: float, y: float) -> bool:
	return x >= STREAM_X0 and absf(y - (STREAM_Z + 0.5)) <= 0.9

## Hauteur du sol (m) au sommet (x, y) : collines douces hors du village, sol plat sur les chemins et la place,
## lit de l'eau creusé.
func height_at(x: float, y: float) -> float:
	if not legacy_2d and v4: return v4.ground_world(x, y)
	# abords du pont au niveau du tablier (pas de marche à franchir)
	if absf(x - BRIDGE_X) <= 2.5 and absf(y - (STREAM_Z + 0.5)) <= 3.5: return BRIDGE_TOP
	var c := ground_code(int(round(x)), int(round(y)))
	if c == 2: return -0.7
	var h := 0.0
	for hill in [[70.0, 26.0, 3.0, 6.0], [21.0, 27.0, 2.5, 5.0], [79.0, 62.0, 2.0, 4.5], [17.0, 66.0, 2.2, 4.5]]:
		var d := Vector2(x - hill[0], y - hill[1]).length()
		h += hill[2] * exp(-(d * d) / (2.0 * hill[3] * hill[3]))
	h += 0.45 * _noise.get_noise_2d(x, y)
	var inside_village := village.has_point(Vector2(x, y)) and y > 46.0
	if inside_village: h *= 0.15
	if c == 0: h *= 0.3
	if Vector2(x - 48.5, y - 59.5).length() < 9.0: h = 0.0   # place du village
	# berges : on redescend près de l'eau
	for dx in [-1, 0, 1]:
		for dy in [-1, 0, 1]:
			if ground_code(int(round(x)) + dx, int(round(y)) + dy) == 2: h = min(h, 0.0)
	return max(h, -0.2)

func _terrain_mesh() -> void:
	var z: Dictionary = D.zone_tuiles
	var w := int(z.x1 - z.x0) + 1; var d := int(z.y1 - z.y0) + 1
	var heights := PackedFloat32Array(); heights.resize(w * d)
	var st := SurfaceTool.new(); st.begin(Mesh.PRIMITIVE_TRIANGLES)
	var cols := {0: Color(0.55, 0.42, 0.28), 1: Color(0.3, 0.48, 0.24), 2: Color(0.18, 0.3, 0.38)}
	for j in d:
		for i in w:
			heights[j * w + i] = height_at(z.x0 + i, z.y0 + j)
	for j in d - 1:
		for i in w - 1:
			var quad := [Vector2i(i, j), Vector2i(i + 1, j), Vector2i(i + 1, j + 1), Vector2i(i, j + 1)]
			for tri in [[0, 1, 2], [0, 2, 3]]:
				for k in tri:
					var q: Vector2i = quad[k]
					var x := float(z.x0 + q.x); var y := float(z.y0 + q.y)
					var c: Color = cols[ground_code(int(x), int(y))]
					c = c.lightened(0.04 * _noise.get_noise_2d(x * 3.0, y * 3.0))
					st.set_color(c); st.add_vertex(Vector3(x, heights[q.y * w + q.x], y))
	st.generate_normals()
	var mesh := st.commit()
	var mat := StandardMaterial3D.new(); mat.vertex_color_use_as_albedo = true; mat.roughness = 0.95
	var mi := MeshInstance3D.new(); mi.mesh = mesh; mi.material_override = mat; mi.name = "Sol"
	terrain_body = StaticBody3D.new(); terrain_body.name = "Terrain"; terrain_body.collision_layer = 1; terrain_body.collision_mask = 0
	var shape := HeightMapShape3D.new(); shape.map_width = w; shape.map_depth = d; shape.map_data = heights
	var cs := CollisionShape3D.new(); cs.shape = shape
	cs.position = Vector3(z.x0 + (w - 1) / 2.0, 0, z.y0 + (d - 1) / 2.0)
	terrain_body.add_child(cs); terrain_body.add_child(mi); add_child(terrain_body)
	# surface de l'eau (étang et ruisseau)
	var water := P1Mats.glow(Color(0.25, 0.5, 0.75), 0.35, 0.6)
	for j in d - 1:
		for i in w - 1:
			if ground_code(int(z.x0) + i, int(z.y0) + j) == 2:
				add_child(P1Mats.box(Vector3(1.02, 0.02, 1.02), water, Vector3(z.x0 + i + 0.5, -0.25, z.y0 + j + 0.5)))

## Hauteur du sol à une position quelconque (interpolation : utile pour poser décors et PNJ).
func ground_y(x: float, y: float) -> float:
	if not legacy_2d and v4:
		if streamer and not v4.in_region(x - v4.OX, y - v4.OZ) and not v4.in_v4(x - v4.OX, y - v4.OZ):
			var h: float = streamer.height(x, y)
			if not is_nan(h): return h
		return v4.ground_world(x, y)
	var x0 := floorf(x); var y0 := floorf(y); var fx := x - x0; var fy := y - y0
	var a := height_at(x0, y0); var b := height_at(x0 + 1, y0); var c := height_at(x0, y0 + 1); var e := height_at(x0 + 1, y0 + 1)
	return lerpf(lerpf(a, b, fx), lerpf(c, e, fx), fy)

func _stream_and_bridge() -> void:
	# lit du ruisseau infranchissable à pied (calque 1 : bloque la marche, pas les sorts ni le vol)
	var z1: float = float(D.zone_tuiles.x1)
	for seg in [[STREAM_X0, BRIDGE_X - 2.2], [BRIDGE_X + 2.2, z1]]:
		var len: float = seg[1] - seg[0]
		var b := StaticBody3D.new(); b.collision_layer = 1; b.collision_mask = 0; b.name = "LitRuisseau"
		b.position = Vector3(seg[0] + len / 2.0, -0.2, STREAM_Z + 0.5)
		var cs := CollisionShape3D.new(); var sh := BoxShape3D.new(); sh.size = Vector3(len, 1.0, 1.6); cs.shape = sh; b.add_child(cs); add_child(b)
	# pont de bois sur le chemin du nord
	var wood := P1Mats.flat(Color(0.5, 0.34, 0.2)); var dark := P1Mats.flat(Color(0.35, 0.23, 0.14))
	var br := StaticBody3D.new(); br.name = "Pont"; br.collision_layer = 1; br.position = Vector3(BRIDGE_X, BRIDGE_TOP - 0.12, STREAM_Z + 0.5)  # tablier au niveau du sol : pas de marche à franchir
	var cs2 := CollisionShape3D.new(); var sh2 := BoxShape3D.new(); sh2.size = Vector3(3.6, 0.24, 4.2); cs2.shape = sh2; br.add_child(cs2)
	br.add_child(P1Mats.box(Vector3(3.6, 0.24, 4.2), wood))
	for s in [-1, 1]:
		br.add_child(P1Mats.box(Vector3(0.12, 0.8, 4.2), dark, Vector3(1.8 * s, 0.5, 0)))
		var rail := StaticBody3D.new(); rail.collision_layer = 2; rail.position = Vector3(1.8 * s, 0.5, 0)
		var rcs := CollisionShape3D.new(); var rsh := BoxShape3D.new(); rsh.size = Vector3(0.15, 1.0, 4.2); rcs.shape = rsh; rail.add_child(rcs); br.add_child(rail)
	add_child(br)
	pois["Pont du ruisseau"] = br.position

# ------------------------------------------------------------------ décors (props de jeu3d)
func _at(px: float, py: float, dy := 0.0) -> Vector3:
	var x := px / 32.0; var y := py / 32.0
	return Vector3(x, ground_y(x, y) + dy, y)

func _solid(shape: Shape3D, at: Vector3, layer: int, mesh: Node3D = null) -> StaticBody3D:
	var b := StaticBody3D.new(); b.position = at; b.collision_layer = layer; b.collision_mask = 0
	var cs := CollisionShape3D.new(); cs.shape = shape; b.add_child(cs)
	if mesh: b.add_child(mesh)
	add_child(b); return b

func _tree(p: Dictionary, kind: String) -> void:
	var at := _at(p.x, p.y)
	var trunk_h := 1.6 if kind != "pine" else 1.2
	var node := Node3D.new()
	node.add_child(P1Mats.cyl(0.18, trunk_h, P1Mats.flat(Color(0.38, 0.26, 0.16)), Vector3(0, trunk_h / 2.0, 0)))
	var hue := absf(fmod(p.x * 0.37 + p.y * 0.11, 1.0))
	match kind:
		"pine":
			for k in 3: node.add_child(P1Mats.cyl(1.3 - 0.35 * k, 1.4, P1Mats.flat(Color(0.12, 0.32 + 0.05 * hue, 0.2)), Vector3(0, trunk_h + 0.6 + 0.9 * k, 0), 0.05))
		"dark":
			node.add_child(P1Mats.sphere(1.3, P1Mats.flat(Color(0.14, 0.24, 0.18)), Vector3(0, trunk_h + 1.0, 0)))
		"dead":
			node.add_child(P1Mats.cyl(0.08, 1.2, P1Mats.flat(Color(0.3, 0.24, 0.18)), Vector3(0.3, trunk_h + 0.3, 0)))
		_:
			node.add_child(P1Mats.sphere(1.45, P1Mats.flat(Color(0.22 + 0.06 * hue, 0.45 + 0.06 * hue, 0.2)), Vector3(0, trunk_h + 1.1, 0)))
			node.add_child(P1Mats.sphere(1.0, P1Mats.flat(Color(0.26, 0.52, 0.24)), Vector3(0.6, trunk_h + 1.7, 0.3)))
	var sh := CylinderShape3D.new(); sh.radius = 0.35; sh.height = 3.0
	var b := _solid(sh, at, 2, node)
	b.get_child(0).position.y = 1.5

func _props(list: Array = []) -> void:
	var n := 0
	for p in (list if not list.is_empty() else D.props):
		var t: String = p.type
		if t.begins_with("oak") or t == "conifer" or t == "mangrove": _tree(p, "oak")
		elif t.begins_with("pine"): _tree(p, "pine")
		elif t.begins_with("dark"): _tree(p, "dark")
		elif t == "deadtree" or t == "oldwood" or t == "lore_dead": _tree(p, "dead")
		elif t.begins_with("bush") or t == "bigfern" or t == "fern":
			add_child(P1Mats.sphere(0.5, P1Mats.flat(Color(0.25, 0.45, 0.22)), _at(p.x, p.y, 0.3)))
		elif t.begins_with("rock") or t == "ore_iron" or t == "lore_rock":
			var r := 0.7 if t != "ore_iron" else 0.45
			var sh := SphereShape3D.new(); sh.radius = r
			_solid(sh, _at(p.x, p.y, r * 0.5), 2, P1Mats.sphere(r, P1Mats.flat(Color(0.5, 0.48, 0.46) if t != "ore_iron" else Color(0.45, 0.4, 0.42))))
		elif t.begins_with("wall"):
			var bx: Dictionary = p.box
			var size := Vector3(bx.w / 32.0, 2.2, max(0.5, bx.h / 32.0))
			var c := Vector3((bx.x + bx.w / 2.0) / 32.0, 0, (bx.y + bx.h / 2.0) / 32.0)
			c.y = ground_y(c.x, c.z) + 1.1
			var sh := BoxShape3D.new(); sh.size = size
			_solid(sh, c, 2, P1Mats.box(size, P1Mats.flat(Color(0.5, 0.38, 0.25))))
		elif t == "lamp" or t == "lore_lamp":
			var l := Node3D.new()
			l.add_child(P1Mats.cyl(0.06, 2.2, P1Mats.flat(Color(0.2, 0.2, 0.22)), Vector3(0, 1.1, 0)))
			l.add_child(P1Mats.sphere(0.16, P1Mats.glow(Color(1, 0.8, 0.45), 2.5), Vector3(0, 2.3, 0)))
			var sh := CylinderShape3D.new(); sh.radius = 0.12; sh.height = 2.2
			var b := _solid(sh, _at(p.x, p.y), 2, l); b.get_child(0).position.y = 1.1
		elif t in ["barrel", "barrel2", "crate", "crates", "stash", "chest", "anvil"]:
			var s := Vector3(0.7, 0.8, 0.7) if t != "crates" else Vector3(1.4, 0.9, 0.9)
			var col := Color(0.45, 0.3, 0.18) if t != "anvil" else Color(0.25, 0.25, 0.28)
			var sh := BoxShape3D.new(); sh.size = s
			_solid(sh, _at(p.x, p.y, s.y / 2.0), 2, P1Mats.box(s, P1Mats.flat(col)))
			if t == "anvil": pois["Forge de Borin (enclume)"] = _at(p.x, p.y)
			if t == "chest": pois["Coffre de la forêt"] = _at(p.x, p.y)
		elif t == "fountain":
			var f := Node3D.new()
			f.add_child(P1Mats.cyl(1.4, 0.6, P1Mats.flat(Color(0.6, 0.6, 0.62)), Vector3(0, 0.3, 0)))
			f.add_child(P1Mats.cyl(1.2, 0.05, P1Mats.glow(Color(0.35, 0.6, 0.85), 0.6, 0.8), Vector3(0, 0.6, 0)))
			f.add_child(P1Mats.cyl(0.25, 1.6, P1Mats.flat(Color(0.65, 0.65, 0.68)), Vector3(0, 1.0, 0)))
			var sh := CylinderShape3D.new(); sh.radius = 1.4; sh.height = 1.2
			_solid(sh, _at(p.x, p.y, 0.6), 2, f).get_child(1).position.y = -0.6
			pois["Fontaine (place du village)"] = _at(p.x, p.y)
		elif t == "arcane_circle":
			var c := Node3D.new()
			var tor := TorusMesh.new(); tor.inner_radius = 2.6; tor.outer_radius = 2.8
			c.add_child(P1Mats.mesh(tor, P1Mats.glow(Color(0.6, 0.45, 1.0), 2.0, 0.7), Vector3(0, 0.05, 0)))
			c.position = _at(p.x, p.y); add_child(c)
			pois["Cercle des Arcanes"] = c.position
		elif t == "sanctuary" or t == "altar":
			var s := Vector3(1.6, 1.2, 0.8)
			var sh := BoxShape3D.new(); sh.size = s
			_solid(sh, _at(p.x, p.y, 0.6), 2, P1Mats.box(s, P1Mats.flat(Color(0.7, 0.68, 0.6))))
			pois["Sanctuaire des lames" if t == "sanctuary" else "Autel de l'Exception"] = _at(p.x, p.y)
		elif t == "tent":
			var s := Vector3(3.2, 2.0, 2.0)
			var sh := BoxShape3D.new(); sh.size = s
			_solid(sh, _at(p.x, p.y - 32, 1.0), 2, P1Mats.cyl(1.8, 2.2, P1Mats.flat(Color(0.55, 0.42, 0.3)), Vector3.ZERO, 0.05))
		elif t == "campfire" or t == "lore_fire":
			add_child(P1Mats.cyl(0.4, 0.3, P1Mats.glow(Color(1, 0.5, 0.15), 2.5, 0.9), _at(p.x, p.y, 0.15)))
		else:
			continue
		n += 1
	print("Brumeval : %d décors posés" % n) if not P1Mats.headless() else null

# ------------------------------------------------------------------ bâtiments du village (P2-03)
## Rôles des 4 maisons de jeu3d (house_a/b/c) : la forge est la maison voisine de Borin et de l'enclume ;
## l'auberge n'existe pas dans jeu3d → PROPOSITION (directive de la Phase 2) ; les deux autres sont des habitations.
const BUILDING_ROLES := {
	"36,56": {"nom": "Auberge du Brouillard (PROPOSITION)", "role": "auberge", "toit": Color(0.55, 0.22, 0.18)},
	"60,55": {"nom": "Forge de Borin", "role": "forge", "toit": Color(0.3, 0.3, 0.34)},
	"37,68": {"nom": "Maison de Brumeval (sud-ouest)", "role": "maison", "toit": Color(0.45, 0.32, 0.2)},
	"61,68": {"nom": "Maison de Brumeval (sud-est)", "role": "maison", "toit": Color(0.45, 0.32, 0.2)},
}
signal door_entered(building: String, role: String)
var last_door := ""

func _buildings() -> void:
	for p in D.props:
		var t: String = p.type
		if not t.begins_with("house_"): continue
		var key := "%d,%d" % [int(p.x / 32), int(p.y / 32)]
		var info: Dictionary = BUILDING_ROLES.get(key, {"nom": "Maison de Brumeval", "role": "maison", "toit": Color(0.45, 0.32, 0.2)})
		var bx: Dictionary = p.box
		var w: float = bx.w / 32.0 + 1.0
		var depth := 5.0
		var front: float = (bx.y + bx.h) / 32.0
		var cx: float = (bx.x + bx.w / 2.0) / 32.0
		var cz := front - depth / 2.0
		var gy := ground_y(cx, front)
		var hgt := 3.0
		var b := StaticBody3D.new(); b.name = info.nom; b.collision_layer = 2; b.collision_mask = 0
		b.position = Vector3(cx, gy, cz)
		var cs := CollisionShape3D.new(); var sh := BoxShape3D.new(); sh.size = Vector3(w, hgt + 1.6, depth); cs.shape = sh; cs.position.y = (hgt + 1.6) / 2.0; b.add_child(cs)
		b.add_child(P1Mats.box(Vector3(w, hgt, depth), P1Mats.flat(Color(0.86, 0.8, 0.68)), Vector3(0, hgt / 2.0, 0)))
		for sx in [-1, 1]:
			b.add_child(P1Mats.box(Vector3(0.25, hgt, depth + 0.05), P1Mats.flat(Color(0.42, 0.28, 0.17)), Vector3(sx * (w / 2.0 - 0.1), hgt / 2.0, 0)))
		var roof := CylinderMesh.new(); roof.radial_segments = 3; roof.top_radius = depth * 0.62; roof.bottom_radius = depth * 0.62; roof.height = w + 0.6
		var rm := P1Mats.mesh(roof, P1Mats.flat(info.toit), Vector3(0, hgt + 0.95, 0))
		rm.rotation_degrees = Vector3(0, 0, 90); rm.rotation.x = PI / 2.0; rm.scale = Vector3(1, 1, 0.55)
		b.add_child(rm)
		# porte et fenêtres sur la façade sud (côté rue)
		b.add_child(P1Mats.box(Vector3(1.1, 2.0, 0.1), P1Mats.flat(Color(0.32, 0.2, 0.12)), Vector3(0, 1.0, depth / 2.0 + 0.03)))
		for sx in [-1, 1]:
			b.add_child(P1Mats.box(Vector3(0.8, 0.7, 0.08), P1Mats.glow(Color(1, 0.85, 0.5), 0.8), Vector3(sx * w * 0.28, 1.8, depth / 2.0 + 0.03)))
		if not P1Mats.headless():
			var l := Label3D.new(); l.text = info.nom; l.position = Vector3(0, hgt + 2.4, depth / 2.0); l.billboard = BaseMaterial3D.BILLBOARD_ENABLED
			l.fixed_size = true; l.pixel_size = 0.0011; l.font_size = 36; l.outline_size = 8; b.add_child(l)
		add_child(b)
		var door := Vector3(cx, gy, front + 0.9)
		buildings[info.nom] = {"body": b, "door": door, "role": info.role}
		pois[info.nom] = door
		_door_zone(info.nom, info.role, door)

func _on_door(body: Node, nom: String, role: String) -> void:
	if body != hero: return
	last_door = nom; door_entered.emit(nom, role)
	match role:
		"auberge":
			hero.health.value = hero.health.max_value; bridge.caster.mp = bridge.caster.max_mp
			hero.message.emit("%s : tu te reposes — PV et Mana restaurés" % nom)
		"forge":
			hero.message.emit("%s : la forge est chaude (améliorations : phase suivante)" % nom)
		_:
			hero.message.emit("%s : porte fermée" % nom)

## Zone d'accès devant chaque porte : message, et repos à l'auberge (PV et Mana restaurés).
func _door_zone(nom: String, role: String, at: Vector3) -> void:
	var a := Area3D.new(); a.name = "Porte"; a.collision_layer = 0; a.collision_mask = 1; a.position = at
	var cs := CollisionShape3D.new(); var sh := BoxShape3D.new(); sh.size = Vector3(1.8, 2.5, 1.4); cs.shape = sh; cs.position.y = 1.2; a.add_child(cs)
	a.body_entered.connect(_on_door.bind(nom, role))
	add_child(a)
	if not P1Mats.headless():
		add_child(P1Mats.box(Vector3(1.6, 0.03, 1.2), P1Mats.glow(Color(1, 0.85, 0.4), 1.0, 0.35), at + Vector3(0, 0.03, 0)))

# ------------------------------------------------------------------ limites et passages
func _boundaries() -> void:
	var z: Dictionary = D.zone_tuiles
	var x0 := float(z.x0); var x1 := float(z.x1); var y0 := float(z.y0); var y1 := float(z.y1)
	for spec in [[Vector3((x0 + x1) / 2, 2, y0 - 0.5), Vector3(x1 - x0 + 2, 6, 1)], [Vector3((x0 + x1) / 2, 2, y1 + 0.5), Vector3(x1 - x0 + 2, 6, 1)],
			[Vector3(x0 - 0.5, 2, (y0 + y1) / 2), Vector3(1, 6, y1 - y0 + 2)], [Vector3(x1 + 0.5, 2, (y0 + y1) / 2), Vector3(1, 6, y1 - y0 + 2)]]:
		var sh := BoxShape3D.new(); sh.size = spec[1]
		var b := _solid(sh, spec[0], 1 | 2)
		b.name = "LimiteZone"
	for p in PASSAGES:
		var at: Vector3 = p.at; at.y = ground_y(at.x, at.z)
		var arch := Node3D.new(); arch.position = at; arch.name = "Passage"
		var sz: Vector3 = p.size
		arch.add_child(P1Mats.box(Vector3(sz.x, 0.05, sz.z), P1Mats.glow(Color(1, 0.85, 0.4), 1.5, 0.5), Vector3(0, 0.05, 0)))
		var a := Area3D.new(); a.collision_layer = 0; a.collision_mask = 1
		var cs := CollisionShape3D.new(); var sh := BoxShape3D.new(); sh.size = sz + Vector3(1, 0, 1); cs.shape = sh; cs.position.y = 1.5; a.add_child(cs)
		var nom: String = p.nom
		a.body_entered.connect(func(body): if body == hero: hero.message.emit("Passage vers %s : disponible dans une prochaine phase" % nom))
		arch.add_child(a); add_child(arch)
		pois["Passage — " + nom] = at

# ------------------------------------------------------------------ PNJ, dialogues, quête (P2-04 / P2-05)
## PNJ d'introduction retenus (clé courte → début du nom dans brumeval.json). Positions et rôles : jeu3d.
const INTRO_NPCS := {"theobald": "Ancien Théobald", "orvael": "Orvael", "kaelen": "Kaelen", "borin": "Borin",
	"maelle": "Maëlle", "isolde": "Isolde", "aldric": "Garde Aldric"}
const TALK_RANGE := 2.6
var hero_name := "Voyageur"          # PROPOSITION : la création de personnage n'existe pas encore en 3D
var magic := ""                      # magie innée révélée par le Magic Spin (vide avant le rituel)
var magic_tier := 0
var main_quest_accepted := false
var spin_rules := SpinRules.new()
var families := {}                   # id → FamilyData
var families_by_tier := {}           # rareté → [id]
var ui: P2DialogueUI
var dialogues: P2Dialogues
var quest: P2IntroQuest
var qhud: P2QuestHud
var _inside_village := true

func _load_families() -> void:
	var dir := DirAccess.open("res://data/res/familles")
	for f in dir.get_files():
		var fn := f.trim_suffix(".remap")
		if not fn.ends_with(".tres"): continue
		var fd: FamilyData = load("res://data/res/familles/" + fn)
		families[fd.id] = fd
		if not families_by_tier.has(fd.tier): families_by_tier[fd.tier] = []
		families_by_tier[fd.tier].append(fd.id)

## Postes des PNJ dans le village pilote (js3d/brumeval3d.js POSTS, coordonnées locales). Sans poste : position du
## jeu décalée vers une case libre (placeEntity / nearestFree), comme dans jeu3d.
const V4_POSTS := {"Ancien Théobald": [-2.5, 2.2], "Borin le forgeron": [11, -3.4], "Maëlle la marchande": [7.6, 3.6],
	"Isolde la mage": [3.2, -12.5], "Garde Aldric": [0, -25], "Maëlys l'artisane": [14.2, 2.4], "Eldrin l'alchimiste": [-16.5, 1.5],
	"Thalor, maître runique": [-5, 4.8], "Séraphine, spécialiste des reliques": [-6.5, 7.6]}

## Position d'une entité du jeu (pixels du jeu web) dans Brumeval v4, en mètres du monde (placeEntity de jeu3d).
func v4_place(px: float, py: float, post = null) -> Vector2:
	var lx := px / 32.0 - v4.OX; var lz := py / 32.0 - v4.OZ
	if post != null:
		var f := v4.nearest_free(float(post[0]), float(post[1])); return Vector2(f.x + v4.OX, f.y + v4.OZ)
	if not v4.in_local(lx, lz): return Vector2(px / 32.0, py / 32.0)
	var g := v4.nearest_free(lx, lz); return Vector2(g.x + v4.OX, g.y + v4.OZ)

func _spawn_npcs() -> void:
	for key in INTRO_NPCS:
		for n in D.npcs:
			if str(n.name).begins_with(INTRO_NPCS[key]):
				var x: float = float(n.x) / 32.0; var z: float = float(n.y) / 32.0
				if not legacy_2d:
					var q := v4_place(float(n.x), float(n.y), V4_POSTS.get(str(n.name)))
					x = q.x; z = q.y
				var npc := P2Npc.new()
				if legacy_2d: npc.setup(n, Vector3(x, ground_y(x, z), z), key)
				else:
					var look := str(n.get("look", "")) + "_walk"
					var extra := {"slash": str(n.look) + "_slash"} if ResourceLoader.exists(P2Figure.DIR + str(n.get("look", "")) + "_slash.png") else {}
					npc.setup(n, Vector3(x, ground_y(x, z), z), key, look, extra)
				add_child(npc); npcs.append(npc)
				break
	if not legacy_2d: _spawn_villagers()

# ------------------------------------------------------------------ habitants du village pilote (B-03)
## État du village (G.flags.bru de jeu3d) : secrets trouvés, objets, drapeaux, histoire, réparation, fête, jour.
var bru := {"found": {}, "items": {}, "flags": {}, "story": {}, "repair": 0, "repairAt": 0, "fete": 0, "day": 1}
var villagers: P2Villagers
var bru_life: P2BruLife
var narr: P2Narr
var saga: NarrSaga   # N1 : moteur narratif de la saga (17 arcs)
var inventory := {}         # objets du héros (herbes, potions, récompenses de mission)
## Habitants du jeu qui SONT des habitants du village pilote (js3d/brumevalLife.js MERGE) : ils suivent la routine.
const INTRO_MERGE := {"borin": "borin", "maelle": "maelys"}

func _spawn_villagers() -> void:
	villagers = P2Villagers.new(); add_child(villagers); villagers.setup(self)
	var merge: Dictionary = villagers.V.merge
	for def in villagers.V.npcs:
		var n: P2Npc = null
		for k in INTRO_MERGE:
			if INTRO_MERGE[k] == def.id: n = npc(k)
		if n == null:
			# habitant du jeu réuni (Édran, Torven, Liora) : nom du jeu ; sinon habitant propre au village pilote
			var game_name := ""
			for gname in merge:
				if merge[gname] == def.id: game_name = gname
			var data := {"name": game_name if game_name != "" else "%s, %s" % [def.name, def.title], "role": "bru"}
			n = P2Npc.new(); n.setup(data, Vector3.ZERO, str(def.id), str(def.sheet), {"slash": str(def.slash)} if def.has("slash") else {})
			add_child(n); npcs.append(n)
		else:
			# le PNJ du jeu prend l'apparence et la routine de l'habitant du village pilote
			for c in n.get_children():
				if c is MeshInstance3D and c != n.marker: c.queue_free()
			if n.figure == null:
				n.figure = P2Figure.new(); n.figure.setup(str(def.sheet), {}); n.add_child(n.figure)
		villagers.add(n, def)

## markHints de brumevalLife.js : parler à certains habitants révèle l'indice d'un secret dans le journal.
func mark_hints(n: P2Npc) -> void:
	var m := {"edran": "initiales", "gwenna": "chat", "liora": "grotte", "anselme": "grenouille", "hugues": "renard"}
	var id := str(n.vdef.get("id", ""))
	if m.has(id): bru.flags["hint_" + m[id]] = 1
	if id == "gwenna": bru.flags["hint_bibliotheque"] = 1

func bru_context() -> Dictionary:
	return {"h": day.h if day else 12.0, "found": bru.found, "items": bru.items, "flags": bru.flags, "fete": bool(bru.fete), "repair": int(bru.repair)}

func npc(key: String) -> P2Npc:
	for n in npcs:
		if n.key == key: return n
	return null

func npc_pos(key: String) -> Vector3:
	var n := npc(key)
	return n.global_position if n else Vector3.INF

func _after_ready() -> void:
	if not InputMap.has_action("p1_interact"):
		InputMap.add_action("p1_interact", 0.2)
		for k in [KEY_G, KEY_ENTER]:
			var e := InputEventKey.new(); e.physical_keycode = k; InputMap.action_add_event("p1_interact", e)
		var j := InputEventJoypadButton.new(); j.button_index = JOY_BUTTON_BACK; InputMap.action_add_event("p1_interact", j)
	if not InputMap.has_action("p1_retour"):
		InputMap.add_action("p1_retour", 0.2)
		var eb := InputEventKey.new(); eb.physical_keycode = KEY_BACKSPACE; InputMap.action_add_event("p1_retour", eb)
	if not InputMap.has_action("p1_carte"):
		InputMap.add_action("p1_carte", 0.2)
		var em := InputEventKey.new(); em.physical_keycode = KEY_M; InputMap.action_add_event("p1_carte", em)
	if not InputMap.has_action("p1_journal"):
		InputMap.add_action("p1_journal", 0.2)
		var e2 := InputEventKey.new(); e2.physical_keycode = KEY_J; InputMap.action_add_event("p1_journal", e2)
	ui = P2DialogueUI.new(); ui.name = "Dialogue"; ui.hero = hero; add_child(ui)
	dialogues = P2Dialogues.new(self)
	quest = P2IntroQuest.new(self); add_child(quest)
	quest.changed.connect(_update_markers)
	qhud = P2QuestHud.new(); add_child(qhud); qhud.setup(self)
	save_sys.title = "Vélorne — Brumeval"
	if not legacy_2d:
		day = P2DayNight.new(); add_child(day); day.setup(self); day.hour_changed.connect(_on_hour); _on_hour(day.h)
		bru_life = P2BruLife.new(); add_child(bru_life); bru_life.setup(self)
		narr = P2Narr.new(); add_child(narr); narr.setup(self)
		saga = NarrSaga.new(); add_child(saga); saga.setup(self)
		_setup_regions()
		_setup_roads()
		_setup_hazards()
		streamer = RegionStreamer.new(); add_child(streamer); streamer.setup(self)
		rquests = RegionQuests.new(); add_child(rquests); rquests.setup(self)
		hidden = HiddenWeaponSystem.new(); add_child(hidden); hidden.setup(self)
		streamer.region_loaded.connect(_on_region_loaded)
		mine_mgr = MineManager.new(); add_child(mine_mgr); mine_mgr.setup(self)
		streamer.region_loaded.connect(mine_mgr.on_region_loaded)
		ocean = OceanSystem.new(); add_child(ocean); ocean.setup(self)
		alpha_mgr = AlphaManager.new(); add_child(alpha_mgr); alpha_mgr.setup(self)
		streamer.region_loaded.connect(alpha_mgr.on_region_loaded)
		streamer.region_loaded.connect(_on_sea_region)
		relics = RelicEffects.new(); add_child(relics); relics.setup(self)
		alpha_mgr.spawn_surface("cerf_cendre", null)
	_update_markers()

func _unhandled_input(ev: InputEvent) -> void:
	super(ev)
	if ev.is_action_pressed("p1_interact") and not ui.is_open: interact()
	elif ev.is_action_pressed("p1_journal"): qhud.toggle_journal()
	elif ev.is_action_pressed("p1_carte") and world_map: world_map.toggle()
	elif ev.is_action_pressed("p1_retour") and ocean and ocean.site != "": ocean.surface(); hero.swim = false
	elif ev.is_action_pressed("p1_retour") and ocean and ocean.on_boat: ocean.on_boat = false; hero.collision_mask = 1 | 2 | 4; hero.global_position = ocean.last_port
	elif ev.is_action_pressed("p1_retour") and swamp: swamp.return_to_safe()

func nearest_npc() -> P2Npc:
	var best: P2Npc = null; var bd := TALK_RANGE
	for n in npcs:
		if not n.shown: continue   # habitant endormi chez lui : on ne lui parle pas
		var d: float = n.global_position.distance_to(hero.global_position)
		if d < bd: bd = d; best = n
	return best

## Parler au PNJ le plus proche (touche G / Entrée, bouton Sélection, bouton tactile « Parler »).
func interact() -> bool:
	if ui.is_open: return false
	var n := nearest_npc()
	# B-04 / B-05 : chat, objets à examiner, lieux de mission, herbes (le plus proche l'emporte, comme nearestAction de jeu3d)
	if bru_life:
		var a := bru_life.nearest_action()
		if narr:
			var b := narr.nearest_action(Vector2(hero.global_position.x - v4.OX, hero.global_position.z - v4.OZ))
			if not b.is_empty() and (a.is_empty() or float(b.d) < float(a.d)): a = b; a["narr"] = true
		if not a.is_empty() and a.get("narr", false) and (n == null or float(a.d) < n.global_position.distance_to(hero.global_position)):
			narr.do_action(a); return true
		if not a.is_empty() and (n == null or float(a.d) < n.global_position.distance_to(hero.global_position)):
			bru_life.do_action(a); return true
	if swamp and swamp.action(): return true
	if mine_mgr and mine_mgr.action(): return true
	if _ocean_action(): return true
	if hidden and hidden.near_spot() != "":
		var hid := hidden.near_spot()
		if not hidden.try_take(hid) and not hidden.recovered.has(hid): hero.message.emit("Quelque chose brille, hors d'atteinte pour l'instant…")
		return true
	var chn := near_chest()
	if chn: open_chest(chn); return true
	if near_board() and (n == null or bounty.board.global_position.distance_to(hero.global_position) < n.global_position.distance_to(hero.global_position)):
		bounty.open_board(); return true
	if n == null:
		var d := near_closed_door()
		if d.is_empty(): return false
		var t: Array = v4.D.text.porte_fermee if d.fake else v4.D.text.porte_nuit
		ui.show_dialog(v4.D.village_name if v4.D.has("village_name") and v4.D.village_name != null else "Brumeval", str(t[0]), [["Fermer", null]])
		return true
	talk_to(n)
	return true

func talk_to(n: P2Npc) -> void:
	dialogues.talk(n)

func _update_markers() -> void:
	var k := quest.target_key() if quest else ""
	for n in npcs: n.set_marker(n.key == k)

func quest_target_pos() -> Vector3:
	var k := quest.target_key()
	if k == "": return Vector3.INF
	if k == "mannequins":
		for d in quest.dummies:
			if is_instance_valid(d) and d.is_alive(): return d.global_position
		return npc_pos("kaelen")
	if k == "orvael" and quest.step == 1: return pois.get("Cercle des Arcanes", npc_pos("orvael"))
	return npc_pos(k)

# ---- magie innée (Magic Spin)
func set_magic(id: String, tier: int) -> void:
	magic = id; magic_tier = tier
	if bridge and id != "": bridge.set_family(id)   # P7 : les compétences de la magie innée sont équipées
func magic_name() -> String: return families[magic].display_name if families.has(magic) else magic
func magic_tier_name() -> String: return SpinRules.TIER_NAMES.get(magic_tier, "?")
func magic_desc() -> String: return families[magic].description if families.has(magic) else ""
func style_desc(id: String) -> String:
	var sd: WeaponStyleData = load("res://data/res/styles/%s.tres" % id)
	return sd.description

func ritual_fx() -> void:
	var at: Vector3 = pois.get("Cercle des Arcanes", hero.global_position)
	var col: Color = families[magic].color if families.has(magic) else Color(0.7, 0.5, 1)
	var ring := P1Mats.cyl(3.2, 0.05, P1Mats.glow(col, 3.0, 0.6), at + Vector3(0, 0.08, 0))
	ring.name = "RitualRing"; add_child(ring)
	var tw := create_tween(); tw.tween_property(ring, "scale", Vector3(1.6, 1, 1.6), 1.2); tw.tween_callback(ring.queue_free)

## Mannequins d'initiation (données dummy.tres de jeu3d), près de Kaelen.
func spawn_trial_dummies(q: P2IntroQuest) -> Array:
	var dd: EnemyData = (load("res://data/res/ennemis/dummy.tres") as EnemyData).duplicate()
	dd.display_name = "Mannequin d'initiation"
	var base := npc_pos("kaelen")
	var out := []
	for i in 3:
		var at := base + Vector3(-2.5 + i * 2.5, 0, 3.0)
		at.y = ground_y(at.x, at.z) + 0.05
		var d := P1Enemy.new(); d.name = "MannequinInit%d" % i; add_child(d)
		d.setup(dd, at, Color(0.8, 0.68, 0.45), false); d.respawn_s = 2.0; d.immovable = true
		bridge.register_enemy(d); out.append(d)
		d.died.connect(q.on_dummy_destroyed)
	return out

## Le garde Aldric : personne ne quitte le village sans formation (js/menus.js).
var _bord_t := 0.0
func _physics_process(_dt: float) -> void:
	if quest == null: return
	# P2 : région, zone, zone sûre, passages vers les régions voisines
	if regions:
		_bord_t -= _dt
		var hp := Vector2(hero.global_position.x, hero.global_position.z)
		regions.check_player_position(hp)
		var ps := regions.passage_at(hp)
		if not ps.is_empty():
			var leaving: bool = (ps.axis == "x" and hp.x > float(ps.at) + 0.6) or (ps.axis == "y" and hp.y > float(ps.at) + 0.6)
			var key := "%s-%s" % [ps.a, ps.b]
			if leaving and (_bord_t <= 0.0 or key != _last_ps): _bord_t = 5.0; _last_ps = key; regions.request_transition(ps, "forest")
	var p := Vector2(hero.global_position.x, hero.global_position.z)
	var inside := village.grow(0.5).has_point(p)
	if not inside and not quest.has_style():
		var back := Vector2(clampf(p.x, village.position.x + 1.0, village.end.x - 1.0), clampf(p.y, village.position.y + 1.0, village.end.y - 1.0))
		hero.global_position = Vector3(back.x, maxf(hero.global_position.y, ground_y(back.x, back.y) + 0.1), back.y); hero.velocity = Vector3.ZERO
		if _inside_village:
			# texte de jeu3d (js/story.js storyGate)
			hero.message.emit("Garde Aldric : « Sans formation au combat, la forêt te dévorerait. " + ("Va voir Kaelen au terrain d'entraînement." if magic != "" else "Va d'abord voir le Maître Mage Orvael.") + " »")
		_inside_village = false
	else:
		_inside_village = true

# ------------------------------------------------------------------ ennemis autour du village (P2-06)
## Zone sûre canon de jeu3d (js/phaseA.js SAFE_ZONES « brumeval », tuiles [26, 48, 72, 72]) : les monstres
## ordinaires n'y entrent pas et n'y attaquent pas.
const SAFE_RECT := Rect2(26, 48, 46, 24)
## Profils d'IA par type (comportements de test ; dégâts, PV, vitesses = données de jeu3d).
const WILD_PROFILES := {
	"slime": {"kind": "melee", "color": "jaune", "detect": 7.0},
	"bee": {"kind": "charge", "color": "bleu", "detect": 8.0},
	"snake": {"kind": "melee", "color": "jaune", "detect": 7.0},
	"goblin_rogue": {"kind": "melee", "color": "jaune", "flee": 0.25, "detect": 9.0},
	"orc_warrior": {"kind": "slam", "color": "rouge", "windup_k": 2.0, "detect": 9.0},
	"lizard_spearman": {"kind": "melee", "color": "rouge", "windup_k": 1.8, "detect": 9.0},
	"dark_mage": {"kind": "shoot", "color": "bleu", "keep": 4.0, "detect": 11.0},
	"eyeball": {"kind": "melee", "color": "jaune", "detect": 8.0},
}
const WILD_COLORS := {"slime": Color(0.45, 0.75, 0.35), "bee": Color(0.95, 0.8, 0.2), "snake": Color(0.35, 0.55, 0.25),
	"goblin_rogue": Color(0.4, 0.6, 0.3), "orc_warrior": Color(0.35, 0.5, 0.3), "lizard_spearman": Color(0.3, 0.55, 0.5),
	"dark_mage": Color(0.35, 0.2, 0.5), "eyeball": Color(0.85, 0.75, 0.8)}
const WILD_RESPAWN_S := 20.0         # paramètre de test (réapparition)
var wild: Array[P1Enemy] = []

## Décision 4 du créateur : dans Godot, aucun monstre n'apparaît ni ne poursuit entre le village et le poste du garde.
## La zone sûre Godot couvre donc la zone surveillée par le garde ([21, 31, 72, 72]), qui contient la zone sûre de
## jeu3d ([26, 48, 72, 72]). jeu3d reste inchangé.
func in_safe_zone(p: Vector3) -> bool:
	if not legacy_2d:
		if village.grow(0.5).has_point(Vector2(p.x, p.z)): return true
		# P6 : zones sûres des autres régions (safeZoneAt de jeu3d : villages, camps, refuges)
		if mine_mgr and mine_mgr.in_refuge(p): return true   # P10 : refuge à l'entrée de chaque mine
		return regions != null and not regions.safe_zone_at(Vector2(p.x, p.z)).is_empty()
	return SAFE_RECT.has_point(Vector2(p.x, p.z))

## Point d'apparition dans Brumeval v4 : hors de la zone sûre Godot, sur une case libre (settleEnemies de jeu3d),
## à l'intérieur du bord du monde.
func _wild_spot(x: float, z: float) -> Vector2:
	var q := v4.nearest_reachable(x - v4.OX, z - v4.OZ, 70.0, _walkable)
	if q == Vector2.INF: return Vector2(x, z)
	return Vector2(q.x + v4.OX, q.y + v4.OZ)

## Case où un monstre peut apparaître : atteignable par le héros, hors de la zone sûre Godot (décision 4), hors du
## village pilote habité, hors de la grotte secrète, loin du bord.
func _walkable(lx: float, lz: float) -> bool:
	if Vector2(lx, lz).length() > 64.0: return false
	if v4.in_v4(lx, lz): return false
	if village.grow(2.5).has_point(Vector2(lx + v4.OX, lz + v4.OZ)): return false
	var C: Dictionary = v4.D.water.CAVE
	if lx > float(C.x0) - 3.0 and lx < float(C.x1) + 3.0 and lz > float(C.z0) - 3.0 and lz < float(C.z1) + 3.0: return false
	return true

func _spawn_wild() -> void:
	var rng := RandomNumberGenerator.new(); rng.seed = 2208
	for sp in D.spawns:
		var kind: String = sp.kind
		var path := "res://data/res/ennemis/%s.tres" % kind
		if not ResourceLoader.exists(path): continue
		var ed: EnemyData = load(path)
		for i in int(sp.n):
			var a := rng.randf() * TAU; var r := rng.randf() * float(sp.r) / 32.0
			var x := float(sp.x) / 32.0 + cos(a) * r; var z := float(sp.y) / 32.0 + sin(a) * r
			if not legacy_2d:
				var q := _wild_spot(x, z); x = q.x; z = q.y
			var e := P1Enemy.new(); e.name = "%s_%d" % [kind, wild.size()]; add_child(e)
			e.setup(ed, Vector3(x, ground_y(x, z) + 0.05, z), WILD_COLORS.get(kind, Color(0.5, 0.5, 0.5)), false)
			e.hero = hero; e.respawn_s = WILD_RESPAWN_S
			bridge.register_enemy(e)
			var ai := EnemyAI.new(); ai.name = "IA"; e.add_child(ai); ai.setup(e, hero, WILD_PROFILES.get(kind, {"kind": "melee"}))
			ai.aggro.safe_zone = in_safe_zone
			wild.append(e)

# ------------------------------------------------------------------ sauvegarde (P2-07)
## Champs ajoutés à la sauvegarde de la Phase 1 (format vel_td_save_v1) : magie innée réelle (null avant le rituel,
## comme jeu3d), quêtes au format web (G.quests : intro 0 / 1 / 2 / 5, main) et état exact de la quête en Godot.
func intro_stage_web() -> int:
	if not quest.accepted: return 0
	if quest.is_done(): return 5
	return 1 if quest.step <= 2 else 2

func save_extra() -> Dictionary:
	return {
		"godot_phase": "P2", "zone": "brumeval",
		"magic": magic if magic != "" else null, "magic_tier": magic_tier, "name": hero_name,
		"style": hero.weapons.current if hero.weapons else "epee",
		"stylesKnown": {"epee": 1} if quest.has_style() else {},
		"quests": {"intro": intro_stage_web(), "main": 1 if main_quest_accepted else 0},
		"intro_quest": quest.to_dict(),
		"day_h": day.h if day else 9.5,
		# B-06 : état du village pilote (G.flags.bru) et des missions (G.flags.narr), comme jeu3d ; objets du héros
		"flags": {"bru": bru.duplicate(true), "narr": narr.N.duplicate(true) if narr else {}, "rep": factions.rep.duplicate(), "crim": bounty.to_dict() if bounty else {}, "rquests": rquests.to_dict() if rquests else {}, "hidden": hidden.to_dict() if hidden else {}, "mines": mine_mgr.to_dict() if mine_mgr else {}, "ocean": ocean.to_dict() if ocean else {}, "alphas": alphas_dead.duplicate(), "saga": saga.to_dict() if saga else {}, "swamp": swamp.to_dict() if swamp else (get_meta("swamp_save") if has_meta("swamp_save") else {})},
		"inv": inventory.duplicate(),
		"bru_godot": {"wi_renard": bru_life.critter("renard").o.get("wi", 0) if bru_life and bru_life.critter("renard") else 0},
	}

func load_extra(d: Dictionary) -> void:
	var m = d.get("magic")
	if m == null or str(m) == "" or not families.has(str(m)): magic = ""; magic_tier = 0
	else: set_magic(str(m), int(d.get("magic_tier", families[str(m)].tier)))
	var q: Dictionary = d.get("quests", {})
	main_quest_accepted = int(q.get("main", 0)) >= 1
	if d.has("intro_quest"): quest.from_dict(d.intro_quest)
	else:   # sauvegarde web sans état Godot : on reconstruit depuis G.quests.intro
		var st := int(q.get("intro", 0))
		quest.from_dict({"accepted": st >= 1, "step": [0, 1, 3, 3, 3, P2IntroQuest.DONE][clampi(st, 0, 5)]})
	if d.has("style") and hero.weapons: hero.weapons.equip(str(d.style))
	if day and d.has("day_h"): day.set_hour(float(d.day_h))
	# B-06 : village pilote et missions
	var F: Dictionary = d.get("flags", {})
	if F.has("bru"):
		var B: Dictionary = F.bru
		for k in bru.keys(): if B.has(k): bru[k] = B[k]
		bru.day = int(bru.day); bru.repair = int(bru.repair)
	if narr and F.has("narr") and F.narr is Dictionary and not (F.narr as Dictionary).is_empty():
		for k in narr.N.keys(): if F.narr.has(k): narr.N[k] = F.narr[k]
		narr.sync_places(); narr.sync_npcs()
	if d.has("inv"): inventory = (d.inv as Dictionary).duplicate()
	if F.has("rep") and F.rep is Dictionary: factions.rep = (F.rep as Dictionary).duplicate()   # P4 : G.flags.rep
	if bounty and F.has("crim") and F.crim is Dictionary: bounty.from_dict(F.crim)          # P5 : primes et Écus Noirs
	if rquests and F.has("rquests") and F.rquests is Dictionary: rquests.from_dict(F.rquests)
	if hidden and F.has("hidden") and F.hidden is Dictionary: hidden.from_dict(F.hidden)   # P9 : armes cachées récupérées
	if mine_mgr and F.has("mines") and F.mines is Dictionary: mine_mgr.from_dict(F.mines)   # P10
	if ocean and F.has("ocean") and F.ocean is Dictionary and not (F.ocean as Dictionary).is_empty(): ocean.from_dict(F.ocean); hero.swim = ocean.site != ""   # P11-O
	if F.has("alphas") and F.alphas is Dictionary: alphas_dead = (F.alphas as Dictionary).duplicate()   # P12
	if saga and F.has("saga") and F.saga is Dictionary: saga.from_dict(F.saga)   # N1
	if F.has("swamp") and F.swamp is Dictionary and not (F.swamp as Dictionary).is_empty():   # P11-M : marée, passerelle
		set_meta("swamp_save", F.swamp)
		if swamp: swamp.from_dict(F.swamp)
	if bru_life:
		if bru.found.has("bibliotheque"): bru_life.bookcase_target = 1.0; bru_life.bookcase_open = 1.0
		bru_life.apply_evolution()
	if villagers: villagers.refresh_scheds()
	_update_markers()

# ------------------------------------------------------------------ Brumeval v4 (B-01)
## Décors du jeu gardés dans la zone du village pilote (js3d/brumeval3d.js HOOK.keep) : ceux qui ont un rôle.
const V4_KEEP := "chest|ore|herb|stash|sanctuary|altar|arcane|circle|cache|lore|node|res_|mine|crystal_n"
var v4_kept := 0

func _build_v4() -> void:
	_ensure_v4()
	v4.build(quality); add_child(v4)
	var R := float(v4.D.bord)
	zone = Rect2(v4.OX - R, v4.OZ - R, R * 2.0, R * 2.0)
	terrain_body = v4.get_node("Sol")
	# bâtiments : portes (points d'intérêt de jeu3d « <id>_porte », sinon milieu de la façade)
	var roles := {"auberge": "auberge", "forge": "forge", "echoppe": "boutique", "chapelle": "chapelle", "abandon": "maison abandonnée"}
	for id in v4.buildings:
		var b: Dictionary = v4.buildings[id]
		var pd = v4.D.pois.get(id + "_porte")
		var door: Vector3
		if pd != null: door = v4.to_world(float(pd.x), float(pd.z))
		else:
			var c := cos(float(b.rot)); var s := sin(float(b.rot)); var lz := float(b.d) / 2.0 + 0.8
			door = v4.to_world(float(b.x) + lz * s, float(b.z) + lz * c)
		var role: String = roles.get(id, "maison")
		buildings[b.name] = {"body": v4.col_root, "door": door, "role": role, "id": id, "enter": b.enter}
		pois[b.name] = door
		if role == "auberge" or role == "forge": _door_zone(b.name, role, door)
	# lieux du village pilote
	var Pd: Dictionary = v4.D.water.POND; var Bd: Dictionary = v4.D.water.BRIDGE; var Cd: Dictionary = v4.D.water.CAVE
	pois["Fontaine (place du village)"] = v4.to_world(float(v4.D.pois.place_c.x), float(v4.D.pois.place_c.z))
	pois["Pont"] = v4.to_world((float(Bd.x0) + float(Bd.x1)) / 2.0, float(Bd.z))
	pois["Bassin de la cascade"] = v4.to_world(float(Pd.x), float(Pd.z))
	pois["Cascade"] = v4.to_world(float(v4.D.pois.cascade.x), float(v4.D.pois.cascade.z))
	pois["Grotte (crevasse derrière la cascade)"] = v4.to_world((float(Cd.x0) + float(Cd.x1)) / 2.0, (float(Cd.z0) + float(Cd.z1)) / 2.0)
	# décors du jeu qui ont un rôle (cercle des Arcanes, sanctuaire, autel, coffres, minerais…) : placés comme dans jeu3d
	var rx := RegEx.create_from_string(V4_KEEP)
	var kept: Array = []
	for p in D.props:
		if rx.search(str(p.type)) == null: continue
		var q: Dictionary = p.duplicate()
		var w := v4_place(float(p.x), float(p.y))
		q.x = w.x * 32.0; q.y = w.y * 32.0
		if Vector2(w.x - v4.OX, w.y - v4.OZ).length() > R - 4.0: continue   # au-delà du bord : non reconstruit
		kept.append(q)
	v4_kept = kept.size()
	_props(kept)
	# lumières (lanternes et feu de forge) : allumées selon l'heure (brumevalLights de jeu3d)
	for L in v4.lights_data:
		var ol := OmniLight3D.new(); ol.light_color = Color(str(L.color)); ol.omni_range = float(L.distance) if float(L.distance) > 0 else 8.0
		ol.light_energy = 0.0; ol.position = Vector3(float(L.x), float(L.y), float(L.z)); ol.name = "Feu" if float(L.intensity) > 0.0 else "Lanterne"; v4.add_child(ol)
		lanterns.append(ol)

## Toit masqué quand le héros est dans un bâtiment (intérieurs en coupe, js3d/brumeval3d.js updateBrumeval) ;
## voûte de la grotte masquée quand il y est.
var inside_building := ""
var in_cave := false
var lanterns: Array = []
var day: P2DayNight
func _process(_dt: float) -> void:
	if legacy_2d or v4 == null or hero == null: return
	_process_regions(_dt)
	var lx := hero.global_position.x - v4.OX; var lz := hero.global_position.z - v4.OZ
	var id := v4.building_at(lx, lz)
	if id != inside_building:
		if v4.roofs.has(inside_building): v4.roofs[inside_building].visible = true
		inside_building = id
		if v4.roofs.has(id): v4.roofs[id].visible = false
		update_doors()
		if bru_life: bru_life.apply_evolution()
	var c := v4.in_cave(lx, lz)
	if c != in_cave:
		in_cave = c
		if v4.roofs.has("grotte"): v4.roofs["grotte"].visible = not c

## Portes fermées la nuit (22 h 30 à 6 h), sauf l'auberge et la chapelle, et sauf celle du bâtiment où l'on se trouve.
func update_doors() -> void:
	if v4 == null or day == null: return
	var open_night: Array = v4.D.day.open_at_night
	for id in v4.door_bodies:
		var lock: bool = (not open_night.has(id)) and day.is_locked_hour() and inside_building != id
		door_lock[id] = lock
		(v4.door_bodies[id] as CollisionShape3D).set_deferred("disabled", not lock)

var door_lock := {}
func door_locked(id: String) -> bool:
	return bool(door_lock.get(id, false))

func _on_hour(h: float) -> void:
	update_doors()
	var lamp := clampf((day.night - 0.25) / 0.5, 0.0, 1.0)
	for L in lanterns:
		var k := (0.5 + lamp * 0.5) if L.name.begins_with("Feu") else lamp
		L.light_energy = 2.2 * k
		L.visible = k > 0.05

## Porte proche (point « out » de village.js, < 1,3 m) qui est factice ou verrouillée : texte de story.js.
func near_closed_door() -> Dictionary:
	if v4 == null: return {}
	var lx := hero.global_position.x - v4.OX; var lz := hero.global_position.z - v4.OZ
	for d in v4.D.doors:
		if d.out == null: continue
		if Vector2(float(d.out.x) - lx, float(d.out.z) - lz).length() < 1.3 and (d.fake or door_locked(str(d.b))): return d
	return {}

# ------------------------------------------------------------------ architecture du monde (P2)
var regions: RegionManager
var _last_ps := ""
var world_map: WorldMapUI
var zone_banner: Label
var _banner_t := 0.0
var weather_rain: GPUParticles3D

func _setup_regions() -> void:
	regions = RegionManager.new(); add_child(regions)
	regions.extra_safe.append({"id": "brumeval_garde", "n": "Brumeval", "rect": village})   # décision 4 (N4 : ajout, sans effacer les refuges propres à Godot)
	regions.built = ["forest"]
	regions.zone_changed.connect(_on_zone)
	regions.safe_zone_state_changed.connect(_on_safe)
	regions.transition_requested.connect(_on_transition)
	regions.weather_changed.connect(_on_weather)
	world_map = WorldMapUI.new(); add_child(world_map); world_map.setup(regions, hero)
	var cl := CanvasLayer.new(); cl.layer = 6; add_child(cl)
	zone_banner = Label.new(); zone_banner.set_anchors_preset(Control.PRESET_CENTER_TOP); zone_banner.position = Vector2(-300, 90); zone_banner.custom_minimum_size = Vector2(600, 0)
	zone_banner.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER; zone_banner.add_theme_font_size_override("font_size", 30)
	zone_banner.add_theme_color_override("font_outline_color", Color.BLACK); zone_banner.add_theme_constant_override("outline_size", 8); zone_banner.visible = false; cl.add_child(zone_banner)
	regions.check_player_position(Vector2(hero.global_position.x, hero.global_position.z))

## Bannière de zone (G.zoneBanner de jeu3d) à l'entrée d'une zone ou d'une région.
func _on_zone(z: Dictionary) -> void:
	if z.is_empty(): return
	zone_banner.text = str(z.name); zone_banner.visible = true; _banner_t = 2.5

## Bannière de zone sûre (js/phaseA.js), mots de jeu3d.
func _on_safe(is_safe: bool, n: String) -> void:
	hero.message.emit(("Zone sûre : %s — les monstres n'entrent pas ici" % n) if is_safe else "Tu quittes la zone sûre")

## Passage vers une région voisine : les autres régions seront construites une à une (phase P6).
func _on_transition(ps: Dictionary, target: String) -> void:
	if target in regions.built: return   # P6 : la région voisine est chargée, le passage est ouvert
	var r: Dictionary = regions.regions_database.get(target, {})
	var gate_txt := " (porte fermée)" if ps.gate else ""
	hero.message.emit("Passage vers %s%s : cette région n'est pas encore construite dans Godot." % [r.get("name", target), gate_txt])

## Météo (PROPOSITION) : brume plus dense, pluie, lumière plus grise. Option d'assistance : RegionManager.assist_weather.
func _on_weather(st: String) -> void:
	var env: Environment = null
	for c in get_children():
		if c is WorldEnvironment: env = c.environment
	if day: day.weather_fog = {"brume": 3.0, "pluie": 1.8, "orage": 2.0, "neige": 2.2, "blizzard": 4.0, "tempete": 2.5}.get(st, 1.0)
	if not P1Mats.headless():
		if weather_rain == null:
			weather_rain = GPUParticles3D.new(); weather_rain.amount = 900; weather_rain.lifetime = 1.2; weather_rain.visibility_aabb = AABB(Vector3(-15, -10, -15), Vector3(30, 25, 30))
			var pm := ParticleProcessMaterial.new(); pm.emission_shape = ParticleProcessMaterial.EMISSION_SHAPE_BOX; pm.emission_box_extents = Vector3(14, 0.5, 14)
			pm.direction = Vector3(0.1, -1, 0); pm.spread = 3.0; pm.initial_velocity_min = 14.0; pm.initial_velocity_max = 18.0; pm.gravity = Vector3(0, -9.8, 0)
			weather_rain.process_material = pm
			var qm := QuadMesh.new(); qm.size = Vector2(0.02, 0.5); var mm := StandardMaterial3D.new(); mm.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
			mm.albedo_color = Color(0.75, 0.82, 0.95, 0.5); mm.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA; mm.billboard_mode = BaseMaterial3D.BILLBOARD_FIXED_Y; qm.material = mm
			weather_rain.draw_pass_1 = qm; add_child(weather_rain)
		weather_rain.emitting = st in ["pluie", "orage", "tempete"]
	hero.message.emit("Météo : " + {"clair": "temps clair", "brume": "la brume se lève", "pluie": "il pleut", "orage": "l'orage gronde", "tempete": "tempête"}.get(st, st))

# ------------------------------------------------------------------ dangers de la route et factions (P4)
var hazards: TravelHazardManager
var streamer: RegionStreamer
var swamp: SwampSystem
var rquests: RegionQuests
var hidden: HiddenWeaponSystem
var alphas_dead := {}
var mine_mgr: MineManager
var ocean: OceanSystem
var alpha_mgr: AlphaManager
var relics: RelicEffects
var docks: Array = []          # P11-O : pontons des ports {pos, region}
var dive_marks: Dictionary = {} # site → Node3D (bulles en surface)

## P11-O : régions maritimes — ponton et bateau au port, bulles au-dessus des sites de plongée (sur l'eau de jeu3d).
func _on_sea_region(id: String, r: RegionNode) -> void:
	if not (id in ["cote", "fjord", "archipel"]): return
	var tr = r.R.travel
	var port := Vector2(tr.x, tr.y) if tr else r.rect.get_center()
	var best := Vector2.INF; var bd := INF
	for k in r.wat.size():
		if r.wat[k] != 1: continue
		var p := Vector2(r.x0 + (k % r.nx) * r.step, r.z0 + (k / r.nx) * r.step)
		if r.covers(p.x, p.y) and p.distance_to(port) < bd: bd = p.distance_to(port); best = p
	if best != Vector2.INF:
		var land := r.nearest_reachable(best.x, best.y, 8.0)
		docks.append({"water": best, "land": land if land != Vector2.INF else port, "region": id})
		if ocean.boat == null: ocean.spawn_boat(best)
	for sid in OceanSystem.SITES:
		var S: Dictionary = OceanSystem.SITES[sid]
		if S.region != id or dive_marks.has(sid): continue
		var e: Vector2 = ocean.entry(sid); var be := e; var bde := INF
		for k in r.wat.size():
			if r.wat[k] != 1: continue
			var p := Vector2(r.x0 + (k % r.nx) * r.step, r.z0 + (k / r.nx) * r.step)
			if r.covers(p.x, p.y) and p.distance_to(e) < bde: bde = p.distance_to(e); be = p
		ocean.entries[sid] = be   # entrée posée sur l'eau la plus proche (CHOIX 81)
		var m := Node3D.new(); m.name = "Bulles_" + sid; add_child(m); m.global_position = Vector3(be.x, OceanSurface.BASE_Y, be.y)
		m.add_child(P1Mats.sphere(0.3, P1Mats.glow(Color(0.85, 0.95, 1.0), 1.0, 0.5), Vector3(0, 0.1, 0)))
		dive_marks[sid] = m

func _ocean_action() -> bool:
	if ocean == null: return false
	var hp := Vector2(hero.global_position.x, hero.global_position.z)
	if ocean.site != "":
		var rw: Node3D = ocean.site_nodes[ocean.site].get_meta("reward_node")
		if is_instance_valid(rw) and rw.global_position.distance_to(hero.global_position) < 2.5: return ocean.take_reward(ocean.site)
		return false
	for sid in dive_marks:
		if hp.distance_to(ocean.entry(sid)) < 4.0 and (ocean.on_boat or ocean.state == OceanSystem.Swim.SURFACE_SWIM):
			if ocean.dive(sid): hero.swim = true; hero.collision_mask = 1 | 2 | 4; return true
	for d in docks:
		if not ocean.on_boat and hp.distance_to(d.land) < 3.0:
			ocean.spawn_boat(d.water); ocean.on_boat = true; hero.collision_mask = 1
			hero.message.emit("Tu embarques. Avancer : poussée ; gauche/droite : gouvernail. Retour arrière : dernier port."); return true
		if ocean.on_boat and hp.distance_to(d.water) < 4.0:
			ocean.on_boat = false; hero.collision_mask = 1 | 2 | 4
			hero.global_position = Vector3(d.land.x, ground_y(d.land.x, d.land.y) + 0.3, d.land.y); ocean.last_port = hero.global_position; return true
	return false

func _process_ocean(dt: float) -> void:
	if ocean == null: return
	ocean.t += dt
	if ocean.on_boat and ocean.boat:
		var th := Input.get_action_strength("p1_forward") - Input.get_action_strength("p1_back") if InputMap.has_action("p1_back") else Input.get_action_strength("p1_forward")
		var ru := (Input.get_action_strength("p1_right") - Input.get_action_strength("p1_left")) if InputMap.has_action("p1_left") else 0.0
		ocean.boat_step(dt, th, -ru)
		ocean.marine_event_due(dt)
	elif ocean.site != "":
		ocean.underwater_step(dt, hero.velocity.length() > 2.0)
		if ocean.site == "": hero.swim = false
	_apply_underwater_env()

## O-3 : brouillard et teinte sous l'eau (repli : brouillard seul, qui fonctionne avec tous les moteurs de rendu).
func _apply_underwater_env() -> void:
	var A := ocean.ambience()
	var env: Environment = null
	for c in get_children(): if c is WorldEnvironment: env = c.environment
	if env == null: return
	if A.fog:
		if day: day.underwater = true
		env.fog_enabled = true; env.fog_light_color = A.fog_color; env.fog_density = A.fog_density
		env.adjustment_enabled = true; env.adjustment_saturation = A.saturation
		set_meta("underwater", true)
	elif has_meta("underwater"):
		remove_meta("underwater"); env.adjustment_saturation = 1.0
		if day: day.underwater = false; day.set_hour(day.h)

## P9 : présentoirs des armes cachées de la région (les armes des mines et des sites sous-marins sont dans leurs volumes).
func _on_region_loaded(id: String, r: RegionNode) -> void:
	for wid in hidden.sources:
		var src: HiddenWeaponSource = hidden.sources[wid]
		if src.region_id == id and src.access_type in ["NIGHT_TIDE", "STORM"]: hidden.place_spot(wid)

## P9 : coffres des régions (contenu de jeu3d, armes cachées toujours exclues).
func open_chest(ch: Node3D) -> Array:
	if ch.get_meta("opened"): return []
	ch.set_meta("opened", true)
	var items: Array = HiddenWeaponSystem.filter_items(ch.get_meta("items"))
	for it in items:
		var s := str(it)
		if s.begins_with("gold:"): hero.gold += int(s.split(":")[1])
		else: inventory[s] = int(inventory.get(s, 0)) + 1
	hero.message.emit("Coffre : " + ", ".join(items.map(func(i): return str(i))))
	return items

func near_chest() -> Node3D:
	if streamer == null: return null
	for id in streamer.loaded:
		for ch in (streamer.loaded[id] as RegionNode).chests:
			if not ch.get_meta("opened") and ch.global_position.distance_to(hero.global_position) < 1.8: return ch
	return null

func region_quest_talk(npc_name: String) -> bool: return rquests != null and rquests.talk(npc_name)
var factions := Factions.new()
var bounty: BountyHuntSystem
const BOARD_RANGE := 2.2

## Tableau des primes (P5) près du poste du garde, au bord de la route du sud (CHOIX 50).
func _bounty_board() -> void:
	var q := v4.nearest_free(4.2 - 0.0, 12.0)
	var n := Node3D.new(); n.name = "TableauDesPrimes"; v4.add_child(n); n.position = Vector3(q.x, v4.walk_h(q.x, q.y), q.y)
	var wood := P1Mats.flat(Color(0.4, 0.28, 0.18))
	n.add_child(P1Mats.box(Vector3(0.12, 2.0, 0.12), wood, Vector3(-0.7, 1.0, 0))); n.add_child(P1Mats.box(Vector3(0.12, 2.0, 0.12), wood, Vector3(0.7, 1.0, 0)))
	n.add_child(P1Mats.box(Vector3(1.7, 1.0, 0.08), P1Mats.flat(Color(0.58, 0.44, 0.28)), Vector3(0, 1.45, 0)))
	for i in 3: n.add_child(P1Mats.box(Vector3(0.34, 0.44, 0.02), P1Mats.flat(Color(0.92, 0.88, 0.76)), Vector3(-0.5 + i * 0.5, 1.45, 0.05)))
	if not P1Mats.headless():
		var l := Label3D.new(); l.text = "Primes"; l.font_size = 40; l.pixel_size = 0.005; l.outline_size = 6; l.position = Vector3(0, 2.15, 0); l.billboard = BaseMaterial3D.BILLBOARD_ENABLED; n.add_child(l)
	bounty.board = n

func near_board() -> bool:
	return bounty != null and bounty.board != null and bounty.board.global_position.distance_to(hero.global_position) < BOARD_RANGE

func _setup_hazards() -> void:
	factions.toast.connect(func(t: String, _c: Color): hero.message.emit(t))
	hazards = TravelHazardManager.new(); add_child(hazards); hazards.setup(self)
	bounty = BountyHuntSystem.new(); add_child(bounty); bounty.setup(self)
	hazards.ambush_cleared.connect(bounty.on_ambush_cleared)
	_bounty_board()

# ------------------------------------------------------------------ routes (P3)
var roads: RoadNetwork
var signposts: Array = []
var named_routes: NamedRoutes
var milestones: Array = []
var current_route := ""
var _route_t := 0.0
var road_guide := false          # option d'assistance : indique la route la plus proche quand on s'en éloigne
var _guide_t := 0.0

func _setup_roads() -> void:
	roads = RoadNetwork.new().load_data(regions)
	named_routes = NamedRoutes.new().setup(regions, roads)
	world_map.roads = roads; world_map.named = named_routes
	_route_milestones()
	var area := Rect2(0, 0, 96, 72)
	for j in roads.junctions(area):
		var c: Vector2 = roads.pts[j]
		if Rect2(26, 48, 46, 24).has_point(c): continue   # place et rues du village (zone sûre canon de jeu3d)
		var signs := roads.signs_at(j)
		if signs.size() < 2: continue
		signposts.append(_signpost(c, signs))

## Poteau indicateur au bord du croisement : une planche par direction, nom du lieu et distance par la route.
func _signpost(c: Vector2, signs: Array) -> Node3D:
	# au bord du chemin : décalé de 2 m vers l'angle le plus libre entre les directions
	var acc := Vector2.ZERO
	for s in signs: acc += s.dir
	var off := (-acc).normalized() if acc.length() > 0.2 else Vector2(1, 0)
	var p := c + off * 2.0
	var n := Node3D.new(); n.name = "Poteau_%d_%d" % [int(c.x), int(c.y)]; add_child(n)
	n.global_position = Vector3(p.x, ground_y(p.x, p.y), p.y)
	var wood := P1Mats.flat(Color(0.42, 0.3, 0.19))
	n.add_child(P1Mats.box(Vector3(0.14, 2.2, 0.14), wood, Vector3(0, 1.1, 0)))
	var h := 1.9
	for s in signs:
		var board := Node3D.new(); n.add_child(board); board.position = Vector3(0, h, 0)
		board.rotation.y = atan2(-s.dir.y, s.dir.x)
		board.add_child(P1Mats.box(Vector3(1.25, 0.24, 0.05), P1Mats.flat(Color(0.55, 0.41, 0.26)), Vector3(0.62, 0, 0)))
		var l := Label3D.new(); l.text = "%s · %d m" % [s.name, int(round(s.dist))]; l.font_size = 30; l.pixel_size = 0.0045
		l.position = Vector3(0.62, 0, 0.04); l.modulate = Color(1, 0.95, 0.85); l.outline_size = 6; l.width = 260; l.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
		board.add_child(l)
		var l2: Label3D = l.duplicate(); l2.position.z = -0.04; l2.rotation.y = PI; board.add_child(l2)
		h -= 0.3
	n.set_meta("signs", signs)
	return n

## Borne d'une route nommée là où elle quitte la région construite (au sud de Brumeval, près du poste du garde pour la
## Grande Route Royale), au bord du chemin.
func _route_milestones() -> void:
	for id in named_routes.built:
		var b: Dictionary = named_routes.built[id]
		for leg in b.legs:
			if not leg.road: continue
			var path: PackedVector2Array = leg.path; var best := -1
			for i in range(1, path.size() - 1):
				if regions.region_at(path[i]) == "forest" and (regions.region_at(path[i + 1]) != "forest" or regions.region_at(path[i - 1]) != "forest"): best = i
			if best < 0: continue
			var q := path[best]
			var dir := (path[best + 1] - path[best - 1]).normalized(); var side := Vector2(-dir.y, dir.x)
			var p := q + side * 2.2 - dir * 1.5
			var n := Node3D.new(); n.name = "Borne_" + id; add_child(n); n.global_position = Vector3(p.x, ground_y(p.x, p.y), p.y)
			n.add_child(P1Mats.box(Vector3(0.45, 0.9, 0.3), P1Mats.flat(Color(0.62, 0.6, 0.55)), Vector3(0, 0.45, 0)))
			var l := Label3D.new(); l.text = str(b.name); l.font_size = 34; l.pixel_size = 0.005; l.outline_size = 6
			l.billboard = BaseMaterial3D.BILLBOARD_ENABLED; l.position = Vector3(0, 1.25, 0); n.add_child(l)
			n.set_meta("route", id); milestones.append(n)
			break

func _process_roads(dt: float) -> void:
	if named_routes:
		_route_t -= dt
		if _route_t <= 0.0:
			_route_t = 1.0
			var on: Array = named_routes.routes_at(Vector2(hero.global_position.x, hero.global_position.z))
			var r: String = on[0] if not on.is_empty() else ""
			if r != current_route:
				current_route = r
				if r != "": hero.message.emit("Tu es sur la " + str(named_routes.built[r].name) + ".")
	if not road_guide or roads == null: return
	_guide_t -= dt
	if _guide_t > 0.0: return
	_guide_t = 10.0
	var hp := Vector2(hero.global_position.x, hero.global_position.z)
	var q: Vector2 = roads.pts[roads.nearest_id(hp)]; var d := hp.distance_to(q)
	if d < 25.0: return
	var dirs := ["à l'est", "au sud-est", "au sud", "au sud-ouest", "à l'ouest", "au nord-ouest", "au nord", "au nord-est"]
	var a := fposmod((q - hp).angle(), TAU); var k := int(round(a / (TAU / 8.0))) % 8
	hero.message.emit("Route la plus proche : %d m %s" % [int(d), dirs[k]])

func _process_regions(dt: float) -> void:
	_process_roads(dt)
	if swamp: swamp.step(dt)
	if rquests: rquests.step(dt)
	if mine_mgr: mine_mgr.step(dt)
	_process_ocean(dt)
	if alpha_mgr: alpha_mgr.step(dt)
	if zone_banner and _banner_t > 0.0:
		_banner_t -= dt
		if _banner_t <= 0.0: zone_banner.visible = false
	if weather_rain: weather_rain.global_position = hero.global_position + Vector3(0, 12, 0)
