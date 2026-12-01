## Brumeval v4 (B-01) : le village pilote de jeu3d (assets/demo/v4, exporté par tools/export_jeu3d/export_brumeval_v4.mjs)
## reconstruit dans Godot : terrain sculpté, rivière, étang, cascade, grotte, 12 bâtiments, décors et végétation,
## collisions du village pilote (cercles, segments, rivière, étang, bord du monde), hauteurs walkH (pont en arc compris).
## Repère : ce nœud est placé en (OX, 0, OZ) = (48, 0, 58) ; ses enfants sont en coordonnées LOCALES du village pilote.
class_name P2BrumevalV4
extends Node3D

const DIR := "res://data/brumeval_v4/"
var D: Dictionary                 # brumeval_v4.json
var OX := 48.0
var OZ := 58.0
var _h: PackedFloat32Array        # hauteurs walkH, grille n × n
var _hx0 := -75.0
var _hz0 := -75.0
var _hstep := 0.5
var _hn := 301
var roofs := {}                   # id du bâtiment → Node3D (toit + étage, masqués quand on est dedans)
var buildings := {}               # id → données du bâtiment (json)
var col_root: StaticBody3D        # collisions de décor (calque 2)
var door_bodies := {}             # id du bâtiment → CollisionShape3D de la porte (fermée la nuit, B-02)
var water_mat: StandardMaterial3D
## Monde du jeu autour du village pilote (export_brumeval_monde.mjs) : hauteurs groundH de jeu3d (Brumeval compris)
## et masque de blocage hors du village pilote, grille de 0,5 m en coordonnées MONDE.
var M: Dictionary
var _mh: PackedFloat32Array
var _mblk: PackedByteArray
var _mx0 := -22.0
var _mz0 := -12.0
var _mstep := 0.5
var _mnx := 281
var _mnz := 281
var _reach: PackedByteArray
var lights_data: Array = []

func load_data() -> void:
	if not D.is_empty(): return
	D = JSON.parse_string(FileAccess.get_file_as_string(DIR + "brumeval_v4.json"))
	OX = float(D.OX); OZ = float(D.OZ)
	var H: Dictionary = D.heights
	_hx0 = float(H.x0); _hz0 = float(H.z0); _hstep = float(H.step); _hn = int(H.n)
	_h = PackedFloat32Array(); _h.resize(_hn * _hn)
	var j := 0
	for row in H.rows:
		var i := 0
		for v in row: _h[j * _hn + i] = float(v); i += 1
		j += 1
	for b in D.buildings: buildings[b.id] = b
	if FileAccess.file_exists(DIR + "monde/monde.json"):
		M = JSON.parse_string(FileAccess.get_file_as_string(DIR + "monde/monde.json"))
		_mx0 = float(M.x0); _mz0 = float(M.z0); _mstep = float(M.step); _mnx = int(M.nx); _mnz = int(M.nz)
		_mh = PackedFloat32Array(); _mh.resize(_mnx * _mnz)
		var jj := 0
		for row in M.heights:
			var ii := 0
			for v in row: _mh[jj * _mnx + ii] = float(v); ii += 1
			jj += 1
		_mblk = Marshalls.base64_to_raw(M.blocked_b64)
		if M.has("reach_b64"): _reach = Marshalls.base64_to_raw(M.reach_b64)

## Hauteur du sol (groundH de jeu3d : walkH du village pilote dedans, monde du jeu autour), coordonnées LOCALES.
func walk_h(lx: float, lz: float) -> float:
	if not M.is_empty():
		var fx := clampf((lx + OX - _mx0) / _mstep, 0.0, _mnx - 1.001); var fz := clampf((lz + OZ - _mz0) / _mstep, 0.0, _mnz - 1.001)
		var i := int(fx); var j := int(fz); var tx := fx - i; var tz := fz - j
		return lerpf(lerpf(_mh[j * _mnx + i], _mh[j * _mnx + i + 1], tx), lerpf(_mh[(j + 1) * _mnx + i], _mh[(j + 1) * _mnx + i + 1], tx), tz)
	return v4_walk_h(lx, lz)

## walkH du village pilote seul (grille exportée de assets/demo/v4).
func v4_walk_h(lx: float, lz: float) -> float:
	var fx := clampf((lx - _hx0) / _hstep, 0.0, _hn - 1.001); var fz := clampf((lz - _hz0) / _hstep, 0.0, _hn - 1.001)
	var i := int(fx); var j := int(fz); var tx := fx - i; var tz := fz - j
	var a := _h[j * _hn + i]; var b := _h[j * _hn + i + 1]; var c := _h[(j + 1) * _hn + i]; var d := _h[(j + 1) * _hn + i + 1]
	return lerpf(lerpf(a, b, tx), lerpf(c, d, tx), tz)

## Idem en coordonnées du MONDE (mètres du jeu).
func ground_world(x: float, z: float) -> float: return walk_h(x - OX, z - OZ)
func to_world(lx: float, lz: float, dy := 0.0) -> Vector3: return Vector3(lx + OX, walk_h(lx, lz) + dy, lz + OZ)

## Rectangle « dedans » du village pilote (js3d/brumeval3d.js inLocal), coordonnées locales.
func in_local(lx: float, lz: float) -> bool:
	return lx > -44 and lx < 37 and lz > -44 and lz < 14 and not (lx > 16 and lz < -12) and not (lx < -17 and lz < -33)

## Zone où valent les règles du village pilote : son rectangle, plus l'emprise des bâtiments qui en débordent (la maison
## abandonnée, z > 14). Dans jeu3d, la collision du monde du jeu y bloque l'entrée de la maison abandonnée : on la rend
## accessible ici (voir CHOIX_A_VALIDER.md n° 23).
func in_v4(lx: float, lz: float) -> bool:
	if in_local(lx, lz): return true
	for id in buildings:
		var b: Dictionary = buildings[id]
		var c := cos(float(b.rot)); var s := sin(float(b.rot)); var dx := lx - float(b.x); var dz := lz - float(b.z)
		if absf(dx * c - dz * s) < float(b.w) / 2.0 + 1.0 and absf(dx * s + dz * c) < float(b.d) / 2.0 + 1.6: return true
	return false

## Intérieur d'un bâtiment (sans marge).
func building_body(lx: float, lz: float) -> bool:
	for id in buildings:
		var b: Dictionary = buildings[id]
		var c := cos(float(b.rot)); var s := sin(float(b.rot)); var dx := lx - float(b.x); var dz := lz - float(b.z)
		if absf(dx * c - dz * s) < float(b.w) / 2.0 and absf(dx * s + dz * c) < float(b.d) / 2.0: return true
	return false

## Case atteignable à pied depuis le départ du héros (masque calculé à l'export sur les collisions et les pentes de jeu3d).
func reachable(lx: float, lz: float) -> bool:
	if _reach.is_empty(): return blocked(lx, lz) == ""
	var i := int(round((lx + OX - _mx0) / _mstep)); var j := int(round((lz + OZ - _mz0) / _mstep))
	if i < 0 or j < 0 or i >= _mnx or j >= _mnz: return false
	return _reach[j * _mnx + i] == 1

## Case atteignable la plus proche (anneaux de 0,5 m), avec un filtre facultatif ; Vector2.INF si aucune.
func nearest_reachable(lx: float, lz: float, max_r := 30.0, ok := Callable()) -> Vector2:
	if reachable(lx, lz) and (not ok.is_valid() or ok.call(lx, lz)): return Vector2(lx, lz)
	var rad := 0.5
	while rad <= max_r:
		var n := maxi(8, int(rad * 6.0))
		for k in n:
			var a := k * TAU / n; var x := lx + cos(a) * rad; var z := lz + sin(a) * rad
			if reachable(x, z) and (not ok.is_valid() or ok.call(x, z)): return Vector2(x, z)
		rad += 0.5
	return Vector2.INF

func river_x(z: float) -> float: return 31.0 + sin(z * 0.055) * 5.0 + sin(z * 0.13) * 1.2
func on_bridge(lx: float, lz: float) -> bool:
	var B: Dictionary = D.water.BRIDGE
	return absf(lz - float(B.z)) < float(B.w) and lx > float(B.x0) and lx < float(B.x1)

## blocked() de jeu3d (core.js), en coordonnées locales : bord, eau, cercles, segments. Renvoie le type ou "".
## P2 : la scène couvre la région « Forêt de Sylvemousse » de jeu3d (cases 0-96 × 0-72) et les seuils de ses passages.
const REGION_RECT := Rect2(0, 0, 97.5, 73.5)
## P6 : hors de la forêt, la région voisine chargée répond ("" libre, "monde" bloqué, "bord" pas chargée).
var outside_query := Callable()
var region_walls := {"desert": [], "marais": []}
func set_region_open(id: String, open: bool) -> void:
	for cs in region_walls.get(id, []): (cs as CollisionShape3D).set_deferred("disabled", open)
func in_region(lx: float, lz: float) -> bool: return REGION_RECT.has_point(Vector2(lx + OX, lz + OZ))

func blocked(lx: float, lz: float, r := 0.32) -> String:
	if M.is_empty():
		if Vector2(lx, lz).length() > float(D.bord): return "bord"
	elif not in_region(lx, lz) and not in_v4(lx, lz):   # la maison abandonnée déborde au sud (CHOIX 48)
		return outside_query.call(lx + OX, lz + OZ) if outside_query.is_valid() else "bord"   # P6 : région voisine chargée
	if not M.is_empty() and not in_v4(lx, lz):   # monde du jeu autour du village pilote : rectBlocked de jeu3d
		var i := clampi(int(round((lx + OX - _mx0) / _mstep)), 0, _mnx - 1); var j := clampi(int(round((lz + OZ - _mz0) / _mstep)), 0, _mnz - 1)
		return "monde" if _mblk[j * _mnx + i] == 1 else ""
	if not on_bridge(lx, lz) and absf(lx - river_x(lz)) < float(D.water.river_block): return "eau"
	var P: Dictionary = D.water.POND
	if Vector2(lx - float(P.x), lz - float(P.z)).length() < float(P.r) - 0.4: return "eau"
	for c in D.col.circles:
		if c.off: continue
		if Vector2(float(c.x) - lx, float(c.z) - lz).length() < float(c.r) + r: return c.kind
	for s in D.col.segs:
		if s.off: continue
		if Geometry2D.get_closest_point_to_segment(Vector2(lx, lz), Vector2(s.ax, s.az), Vector2(s.bx, s.bz)).distance_to(Vector2(lx, lz)) < r + float(s.th): return s.kind
	return ""

## nearestFree de js3d/brumeval3d.js (coordonnées locales).
func nearest_free(lx: float, lz: float, r := 0.32) -> Vector2:
	if blocked(lx, lz, r) == "": return Vector2(lx, lz)
	var rad := 0.5
	while rad < 9.0:
		for k in 16:
			var a := k / 16.0 * TAU; var x := lx + cos(a) * rad; var z := lz + sin(a) * rad
			if in_local(x, z) and blocked(x, z, r) == "": return Vector2(x, z)
		rad += 0.5
	return Vector2(lx, lz)

func build(quality := "standard") -> void:
	load_data()
	position = Vector3(OX, 0, OZ); name = "BrumevalV4"
	_add_glb("terrain", "Terrain")
	_add_glb("village", "Village")
	var t := _add_glb("toits", "Toits")
	for c in t.get_children():
		roofs[str(c.name).trim_prefix("toit_")] = c
	_water()
	_instances(quality)
	_monde(quality)
	_terrain_collision()
	_collisions()
	lights_data = D.lights

func _add_glb(f: String, nom: String) -> Node3D:
	var n: Node3D = (load(DIR + "brumeval_v4_%s.glb" % f) as PackedScene).instantiate()
	n.name = nom; add_child(n)
	for mi in n.find_children("*", "MeshInstance3D", true, false):
		(mi as MeshInstance3D).cast_shadow = GeometryInstance3D.SHADOW_CASTING_SETTING_ON if f != "terrain" else GeometryInstance3D.SHADOW_CASTING_SETTING_OFF
	return n

## Eau (rivière, bassin, cascade) : géométrie de jeu3d, matériau Godot simple (le shader de jeu3d n'est pas porté).
func _water() -> void:
	var w := _add_glb("eau", "Eau")
	water_mat = StandardMaterial3D.new(); water_mat.albedo_color = Color(0.22, 0.48, 0.62, 0.78)
	water_mat.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA; water_mat.roughness = 0.08; water_mat.metallic = 0.2
	water_mat.cull_mode = BaseMaterial3D.CULL_DISABLED
	for mi in w.find_children("*", "MeshInstance3D", true, false):
		(mi as MeshInstance3D).material_override = water_mat; (mi as MeshInstance3D).cast_shadow = GeometryInstance3D.SHADOW_CASTING_SETTING_OFF

## Végétation et décors répétés : MultiMesh (mêmes transformations et couleurs que les InstancedMesh de jeu3d).
## Qualité « performance » : herbe et détails de proximité (LOD) retirés.
var multimesh_count := 0
var instance_total := 0
func _instances(quality: String) -> void:
	var lib: Node = (load(DIR + "brumeval_v4_instances.glb") as PackedScene).instantiate()
	var meshes := {}
	for mi in lib.find_children("*", "MeshInstance3D", true, false): meshes[str(mi.name)] = (mi as MeshInstance3D).mesh
	var data = JSON.parse_string(FileAccess.get_file_as_string(DIR + "brumeval_v4_instances.json"))
	# regroupement par maillage partagé (et par catégorie)
	var groups := {}
	for it in data.instances:
		if quality == "performance" and (it.grass or it.lod): continue
		var k := "%s|%s|%s|%s" % [it.mesh, it.grass, it.lod, it.colors != null]
		if not groups.has(k): groups[k] = {"mesh": it.mesh, "xf": [], "cols": [], "grass": it.grass, "colors": it.colors != null}
		groups[k].xf.append_array(it.xf)
		if it.colors != null: groups[k].cols.append_array(it.colors)
	var root := Node3D.new(); root.name = "Instances"; add_child(root)
	for k in groups:
		var g: Dictionary = groups[k]
		var mm := MultiMesh.new(); mm.transform_format = MultiMesh.TRANSFORM_3D; mm.use_colors = g.colors
		mm.mesh = meshes[g.mesh]; mm.instance_count = g.xf.size()
		for i in g.xf.size():
			var e: Array = g.xf[i]
			mm.set_instance_transform(i, Transform3D(Basis(Vector3(e[0], e[1], e[2]), Vector3(e[3], e[4], e[5]), Vector3(e[6], e[7], e[8])), Vector3(e[9], e[10], e[11])))
			if g.colors: var c: Array = g.cols[i]; mm.set_instance_color(i, Color(c[0], c[1], c[2]))
		var mmi := MultiMeshInstance3D.new(); mmi.multimesh = mm; mmi.name = g.mesh
		mmi.cast_shadow = GeometryInstance3D.SHADOW_CASTING_SETTING_OFF if g.grass else GeometryInstance3D.SHADOW_CASTING_SETTING_ON
		if g.grass: mmi.visibility_range_end = 45.0
		root.add_child(mmi); multimesh_count += 1; instance_total += g.xf.size()
	lib.free()

## Sol : HeightMapShape3D tiré de groundH de jeu3d (walkH du village pilote, pont en arc compris ; monde autour), calque 1.
func _terrain_collision() -> void:
	var body := StaticBody3D.new(); body.name = "Sol"; body.collision_layer = 1; body.collision_mask = 0
	var hs := HeightMapShape3D.new(); var cs := CollisionShape3D.new()
	if not M.is_empty():
		hs.map_width = _mnx; hs.map_depth = _mnz; hs.map_data = _mh; cs.shape = hs; cs.scale = Vector3(_mstep, 1, _mstep)
		cs.position = Vector3(_mx0 - OX + (_mnx - 1) * _mstep * 0.5, 0, _mz0 - OZ + (_mnz - 1) * _mstep * 0.5)
	else:
		hs.map_width = _hn; hs.map_depth = _hn; hs.map_data = _h; cs.shape = hs; cs.scale = Vector3(_hstep, 1, _hstep)
		cs.position = Vector3(_hx0 + (_hn - 1) * _hstep * 0.5, 0, _hz0 + (_hn - 1) * _hstep * 0.5)
	body.add_child(cs); add_child(body)

## Monde du jeu autour du village pilote (comme jeu3d) : sol et décors kit3d de world3d.js, eau, collisions rectBlocked.
var monde_instances := 0
func _monde(quality: String) -> void:
	if M.is_empty(): return
	var root := Node3D.new(); root.name = "Monde"; root.position = Vector3(-OX, 0, -OZ); add_child(root)   # coordonnées monde
	for f in ["monde_sol", "monde_objets"]:
		var n: Node3D = (load(DIR + "monde/%s.glb" % f) as PackedScene).instantiate(); n.name = f; root.add_child(n)
	var lib: Node = (load(DIR + "monde/monde_decors.glb") as PackedScene).instantiate()
	var meshes := {}
	for mi in lib.find_children("*", "MeshInstance3D", true, false): meshes[str(mi.name)] = (mi as MeshInstance3D).mesh
	var data = JSON.parse_string(FileAccess.get_file_as_string(DIR + "monde/monde_instances.json"))
	var groups := {}
	for it in data.instances:
		var k := "%s|%s" % [it.mesh, it.colors != null]
		if not groups.has(k): groups[k] = {"mesh": it.mesh, "xf": [], "cols": [], "colors": it.colors != null}
		groups[k].xf.append_array(it.xf)
		if it.colors != null: groups[k].cols.append_array(it.colors)
	for k in groups:
		var g: Dictionary = groups[k]
		var mm := MultiMesh.new(); mm.transform_format = MultiMesh.TRANSFORM_3D; mm.use_colors = g.colors; mm.mesh = meshes[g.mesh]; mm.instance_count = g.xf.size()
		for i in g.xf.size():
			var e: Array = g.xf[i]
			mm.set_instance_transform(i, Transform3D(Basis(Vector3(e[0], e[1], e[2]), Vector3(e[3], e[4], e[5]), Vector3(e[6], e[7], e[8])), Vector3(e[9], e[10], e[11])))
			if g.colors: var c: Array = g.cols[i]; mm.set_instance_color(i, Color(c[0], c[1], c[2]))
		var mmi := MultiMeshInstance3D.new(); mmi.multimesh = mm; root.add_child(mmi); monde_instances += g.xf.size()
	lib.free()
	# eau du monde (le shader d'eau de world3d.js n'est pas porté) : carreaux de 2 m là où le sol est creusé, hors du village pilote
	var wm := StandardMaterial3D.new(); wm.albedo_color = Color(0.16, 0.36, 0.46, 0.85); wm.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA; wm.roughness = 0.45
	var st := SurfaceTool.new(); st.begin(Mesh.PRIMITIVE_TRIANGLES); var nq := 0
	var x := -70.0
	while x < 70.0:
		var z := -70.0
		while z < 70.0:
			if not in_local(x + 1.0, z + 1.0) and Vector2(x + 1, z + 1).length() < 70.0 and walk_h(x + 1.0, z + 1.0) < -0.45:
				for v in [Vector3(x, 0, z), Vector3(x + 2, 0, z), Vector3(x + 2, 0, z + 2), Vector3(x, 0, z), Vector3(x + 2, 0, z + 2), Vector3(x, 0, z + 2)]:
					st.add_vertex(v + Vector3(0, -0.35, 0))
				nq += 1
			z += 2.0
		x += 2.0
	if nq > 0:
		var mi := MeshInstance3D.new(); mi.mesh = st.commit(); mi.material_override = wm; mi.name = "EauMonde"; add_child(mi)

## Collisions du village pilote : cercles (arbres, rochers, bancs…), segments (murs, clôtures, portes),
## rive de la rivière (sauf le pont), étang, bord du monde (rayon 70 m, au pied des montagnes). Calque 2.
func _collisions() -> void:
	col_root = StaticBody3D.new(); col_root.name = "Collisions"; col_root.collision_layer = 2; col_root.collision_mask = 0; add_child(col_root)
	for c in D.col.circles:
		if not in_v4(float(c.x), float(c.z)): continue   # hors du village pilote : collisions du monde du jeu
		var sh := CylinderShape3D.new(); sh.radius = float(c.r); sh.height = 3.0
		var cs := CollisionShape3D.new(); cs.shape = sh; cs.position = Vector3(c.x, walk_h(c.x, c.z) + 1.4, c.z)
		cs.disabled = bool(c.off); col_root.add_child(cs)
	for s in D.col.segs:
		if s.kind == "porte": continue
		if not in_v4((float(s.ax) + float(s.bx)) / 2.0, (float(s.az) + float(s.bz)) / 2.0): continue   # verrous de nuit : recréés par bâtiment ci-dessous (B-02)
		var cs := _seg(Vector2(s.ax, s.az), Vector2(s.bx, s.bz), float(s.th), 3.2)
		cs.disabled = bool(s.off); cs.set_meta("kind", str(s.kind))
	# verrous de porte (js3d/brumeval3d.js : segment de L2W(b, -0,7, d/2) à L2W(b, 0,7, d/2)), ouverts de jour
	for d in D.doors:
		if d.fake: continue
		var b: Dictionary = buildings[d.b]
		var cs := _seg(l2w(b, -0.7, float(b.d) / 2.0), l2w(b, 0.7, float(b.d) / 2.0), 0.12, 3.0)
		cs.name = "Verrou_" + str(d.b); cs.disabled = true; door_bodies[d.b] = cs
		_door_ramp(b)
	# rivière : deux rives à ± 3,1 m de l'axe, interrompues au pont
	var B: Dictionary = D.water.BRIDGE
	for side in [-1.0, 1.0]:
		var z := -75.0
		while z < 75.0:
			var z2 := z + 2.0
			var rb := float(D.water.river_block)
			if not (z2 > float(B.z) - float(B.w) and z < float(B.z) + float(B.w)) and in_local(river_x(z) + side * rb, z + 1.0):
				_seg(Vector2(river_x(z) + side * rb, z), Vector2(river_x(z2) + side * rb, z2), 0.12, 4.0)
			z = z2
	# garde-fous du pont (la rivière n'est franchissable que par le tablier)
	for zz in [float(B.z) - float(B.w), float(B.z) + float(B.w)]:
		_seg(Vector2(float(B.x0), zz), Vector2(float(B.x1), zz), 0.08, 2.0)
	# étang
	var P: Dictionary = D.water.POND
	var sp := CylinderShape3D.new(); sp.radius = float(P.r) - 0.4; sp.height = 4.0
	var cp := CollisionShape3D.new(); cp.shape = sp; cp.position = Vector3(P.x, -0.5, P.z); col_root.add_child(cp)
	# monde du jeu hors du village pilote : cases bloquées de rectBlocked (arbres, rochers, eau), boîtes fusionnées par ligne
	if not M.is_empty():
		for j in _mnz:
			var i := 0
			while i < _mnx:
				if _mblk[j * _mnx + i] == 1 and not in_v4(_mx0 + i * _mstep - OX, _mz0 + j * _mstep - OZ):
					var i0 := i
					while i < _mnx and _mblk[j * _mnx + i] == 1 and not in_v4(_mx0 + i * _mstep - OX, _mz0 + j * _mstep - OZ): i += 1
					var xa := _mx0 + i0 * _mstep - OX - _mstep * 0.5; var xb := _mx0 + (i - 1) * _mstep - OX + _mstep * 0.5; var zz := _mz0 + j * _mstep - OZ
					if true:
						var bs := BoxShape3D.new(); bs.size = Vector3(xb - xa, 3.0, _mstep)
						var bc := CollisionShape3D.new(); bc.shape = bs; bc.position = Vector3((xa + xb) * 0.5, walk_h((xa + xb) * 0.5, zz) + 1.2, zz); col_root.add_child(bc)
				else: i += 1
	# P2 : bords de la région (bords de la carte et murs entre régions : dans le masque du monde) ; au-delà des seuils
	# des deux passages de la forêt (vers le désert d'Arkhan et le marais de Grisebrume), arrêt tant que ces régions
	# ne sont pas construites (transition gérée par RegionManager)
	if M.is_empty():
		var n := 48
		for k in n:
			var a0 := k * TAU / n; var a1 := (k + 1) * TAU / n
			_seg(Vector2(cos(a0), sin(a0)) * float(D.bord), Vector2(cos(a1), sin(a1)) * float(D.bord), 0.5, 40.0)
	else:
		region_walls.desert.append(_seg(Vector2(REGION_RECT.end.x - OX, 0 - OZ), Vector2(REGION_RECT.end.x - OX, REGION_RECT.end.y - OZ), 0.3, 8.0))
		# limite sud : interrompue là où un bâtiment du village pilote la chevauche (maison abandonnée) ; ses murs ferment
		var zl: float = REGION_RECT.end.y - OZ; var x0 := -1e9; var xx := 0.0
		while xx <= REGION_RECT.end.x + 0.01:
			var lx := xx - OX; var inside := building_body(lx, zl)
			if not inside and x0 < -1e8: x0 = lx
			if (inside or xx + 0.5 > REGION_RECT.end.x + 0.01) and x0 > -1e8:
				region_walls.marais.append(_seg(Vector2(x0, zl), Vector2(lx, zl), 0.3, 8.0)); x0 = -1e9
			xx += 0.5

## Perron invisible (B-02) : là où le seuil de la porte domine le terrain de plus de 0,25 m (chapelle, sur sa butte),
## une rampe de collision permet d'entrer, comme dans jeu3d où le héros suit la hauteur sans contrôle de pente.
var ramps := []
func _door_ramp(b: Dictionary) -> void:
	# haut de la rampe : bord extérieur du seuil de village.js (d/2 + 0,95), bas : 1,8 m plus loin sur le terrain
	var A := l2w(b, 0.0, float(b.d) / 2.0 + 0.85)
	var n := (l2w(b, 0.0, float(b.d) / 2.0 + 1.85) - A).normalized()
	var hA := walk_h(A.x, A.y)
	var L := 1.8
	var B := A + n * L
	var hB := walk_h(B.x, B.y)
	if hA - walk_h(A.x + n.x * 0.5, A.y + n.y * 0.5) < 0.25: return
	var body := StaticBody3D.new(); body.collision_layer = 1; body.collision_mask = 0; body.name = "Perron_" + str(b.id)
	var sh := BoxShape3D.new(); var len3 := sqrt(L * L + (hA - hB) * (hA - hB)); sh.size = Vector3(1.4, 0.12, len3)
	var cs := CollisionShape3D.new(); cs.shape = sh; body.add_child(cs)
	var mid := (A + B) * 0.5
	body.position = Vector3(mid.x, (hA + hB) * 0.5 - 0.06, mid.y)
	body.rotation = Vector3(atan2(hA - hB, L), atan2(n.x, n.y), 0)
	add_child(body); ramps.append(body)

func _seg(a: Vector2, b: Vector2, th: float, h: float) -> CollisionShape3D:
	var mid := (a + b) * 0.5; var l := a.distance_to(b)
	var sh := BoxShape3D.new(); sh.size = Vector3(maxf(l, 0.05), h, maxf(th * 2.0, 0.1))
	var cs := CollisionShape3D.new(); cs.shape = sh
	cs.position = Vector3(mid.x, walk_h(mid.x, mid.y) + h * 0.5 - 0.3, mid.y)
	cs.rotation.y = -atan2(b.y - a.y, b.x - a.x)
	col_root.add_child(cs)
	return cs

## L2W de village.js : point local au bâtiment → coordonnées locales du village.
func l2w(b: Dictionary, lx: float, lz: float) -> Vector2:
	var r := float(b.rot)
	return Vector2(float(b.x) + lx * cos(r) + lz * sin(r), float(b.z) - lx * sin(r) + lz * cos(r))

func in_cave(lx: float, lz: float) -> bool:
	var C: Dictionary = D.water.CAVE
	return lx > float(C.x0) and lx < float(C.x1) and lz > float(C.z0) and lz < float(C.z1)

## Intérieurs en coupe (B-02) : le toit et l'étage du bâtiment où se trouve le héros sont masqués.
func building_at(lx: float, lz: float) -> String:
	for id in buildings:
		var b: Dictionary = buildings[id]
		if not b.enter: continue
		var c := cos(float(b.rot)); var s := sin(float(b.rot))
		var dx := lx - float(b.x); var dz := lz - float(b.z)
		var bx := dx * c - dz * s; var bz := dx * s + dz * c
		if absf(bx) < float(b.w) / 2.0 - 0.05 and absf(bz) < float(b.d) / 2.0 - 0.05: return id
	return ""
