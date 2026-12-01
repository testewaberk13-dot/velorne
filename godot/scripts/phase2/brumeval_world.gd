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

func hero_spawn() -> Vector3: return Vector3(48.5, 0.15, 62.0)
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
	_terrain_mesh()
	_stream_and_bridge()
	_props()
	_buildings()
	_boundaries()

func _build_extras() -> void:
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

func _props() -> void:
	var n := 0
	for p in D.props:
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

func _spawn_npcs() -> void:
	for key in INTRO_NPCS:
		for n in D.npcs:
			if str(n.name).begins_with(INTRO_NPCS[key]):
				var x: float = float(n.x) / 32.0; var z: float = float(n.y) / 32.0
				var npc := P2Npc.new(); npc.setup(n, Vector3(x, ground_y(x, z), z), key); add_child(npc); npcs.append(npc)
				break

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
	if not InputMap.has_action("p1_journal"):
		InputMap.add_action("p1_journal", 0.2)
		var e2 := InputEventKey.new(); e2.physical_keycode = KEY_J; InputMap.action_add_event("p1_journal", e2)
	ui = P2DialogueUI.new(); ui.name = "Dialogue"; ui.hero = hero; add_child(ui)
	dialogues = P2Dialogues.new(self)
	quest = P2IntroQuest.new(self); add_child(quest)
	quest.changed.connect(_update_markers)
	qhud = P2QuestHud.new(); add_child(qhud); qhud.setup(self)
	save_sys.title = "Vélorne — Brumeval"
	_update_markers()

func _unhandled_input(ev: InputEvent) -> void:
	super(ev)
	if ev.is_action_pressed("p1_interact") and not ui.is_open: interact()
	elif ev.is_action_pressed("p1_journal"): qhud.toggle_journal()

func nearest_npc() -> P2Npc:
	var best: P2Npc = null; var bd := TALK_RANGE
	for n in npcs:
		var d: float = n.global_position.distance_to(hero.global_position)
		if d < bd: bd = d; best = n
	return best

## Parler au PNJ le plus proche (touche G / Entrée, bouton Sélection, bouton tactile « Parler »).
func interact() -> bool:
	if ui.is_open: return false
	var n := nearest_npc()
	if n == null: return false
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
func _physics_process(_dt: float) -> void:
	if quest == null: return
	var p := Vector2(hero.global_position.x, hero.global_position.z)
	var inside := village.grow(0.5).has_point(p)
	if not inside and not quest.has_style():
		var back := Vector2(clampf(p.x, village.position.x + 1.0, village.end.x - 1.0), clampf(p.y, village.position.y + 1.0, village.end.y - 1.0))
		hero.global_position = Vector3(back.x, maxf(hero.global_position.y, ground_y(back.x, back.y) + 0.1), back.y); hero.velocity = Vector3.ZERO
		if _inside_village:
			hero.message.emit("Garde Aldric : « Halte ! Personne ne quitte Brumeval sans formation. »")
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

func in_safe_zone(p: Vector3) -> bool:
	return SAFE_RECT.has_point(Vector2(p.x, p.z))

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
	_update_markers()
