## Une région de jeu3d chargée dans Godot (P6) : sol, décors kit3d (bibliothèque commune), objets, eau, collisions
## (relief + cases bloquées de rectBlocked, murs entre régions compris), monstres, PNJ, coffres, boss.
## Données : data/regions/<id>/ (tools/export_jeu3d/export_regions_monde.mjs, lecture de jeu3d.html en cours
## d'exécution). Coordonnées : mètres du monde, comme Brumeval.
class_name RegionNode
extends Node3D

const DIR := "res://data/regions/"
const WATER_COLORS := {"def": Color(0.16, 0.36, 0.46, 0.85), "murky": Color(0.2, 0.26, 0.14, 0.88), "lava": Color(1.0, 0.36, 0.08, 0.95),
	"dark": Color(0.12, 0.07, 0.2, 0.88), "ice": Color(0.45, 0.62, 0.72, 0.85)}
static var _kit_meshes := {}
## P8 : distance d'affichage des décors selon la qualité (performance / standard / qualité).
const VIS_RANGE := {"performance": 80.0, "standard": 140.0, "qualite": 220.0}

var rid := ""
var R: Dictionary
var rect: Rect2
var x0 := 0.0
var z0 := 0.0
var step := 0.5
var nx := 0
var nz := 0
var H := PackedFloat32Array()
var blk := PackedByteArray()
var wat := PackedByteArray()
var reach := PackedByteArray()
var enemies: Array = []
var npcs: Array = []
var chests: Array = []
var boss: P1Enemy
var w   # monde (BrumevalWorld)
var instances := 0
var timing := {}

static func available(id: String) -> bool: return FileAccess.file_exists(DIR + id + "/region.json")

func load_region(id: String, world) -> RegionNode:
	rid = id; w = world; name = "Region_" + id
	R = JSON.parse_string(FileAccess.get_file_as_string(DIR + id + "/region.json"))
	rect = Rect2(R.rect[0], R.rect[1], R.rect[2] - R.rect[0], R.rect[3] - R.rect[1])
	x0 = float(R.x0); z0 = float(R.z0); step = float(R.step); nx = int(R.nx); nz = int(R.nz)
	H.resize(nx * nz)
	for j in nz:
		var row: Array = R.heights[j]
		for i in nx: H[j * nx + i] = float(row[i])
	R.erase("heights")
	blk = Marshalls.base64_to_raw(R.blocked_b64); wat = Marshalls.base64_to_raw(R.water_b64); reach = Marshalls.base64_to_raw(R.reach_b64)
	# emprise du village pilote qui déborde dans cette région (maison abandonnée, CHOIX 24/48) : règles du village pilote
	if w and w.v4:
		for k in blk.size():
			if blk[k] == 1 and w.v4.in_v4(x0 + (k % nx) * step - w.v4.OX, z0 + (k / nx) * step - w.v4.OZ): blk[k] = 0
	var t0 := Time.get_ticks_msec(); _visuals(); var t1 := Time.get_ticks_msec(); _collisions()
	timing = {"visuels": t1 - t0, "collisions": Time.get_ticks_msec() - t1}
	return self

func _cell(x: float, z: float) -> int:
	var i := int(round((x - x0) / step)); var j := int(round((z - z0) / step))
	if i < 0 or j < 0 or i >= nx or j >= nz: return -1
	return j * nx + i

func covers(x: float, z: float) -> bool: return rect.has_point(Vector2(x, z))

func height(x: float, z: float) -> float:
	var fx := clampf((x - x0) / step, 0.0, nx - 1.001); var fz := clampf((z - z0) / step, 0.0, nz - 1.001)
	var i := int(fx); var j := int(fz); var tx := fx - i; var tz := fz - j
	return lerpf(lerpf(H[j * nx + i], H[j * nx + i + 1], tx), lerpf(H[(j + 1) * nx + i], H[(j + 1) * nx + i + 1], tx), tz)

func is_blocked(x: float, z: float) -> bool:
	var c := _cell(x, z); return c < 0 or blk[c] == 1
func is_water(x: float, z: float) -> bool:
	var c := _cell(x, z); return c >= 0 and wat[c] == 1
func is_reachable(x: float, z: float) -> bool:
	var c := _cell(x, z); return c >= 0 and reach[c] == 1

## Case atteignable la plus proche, avec un filtre (spirale sur la grille).
func nearest_reachable(x: float, z: float, max_r: float, ok := Callable()) -> Vector2:
	var r := 0.0
	while r <= max_r:
		var n := maxi(1, int(r * 6.0))
		for k in n:
			var a := TAU * k / n; var px := x + cos(a) * r; var pz := z + sin(a) * r
			if is_reachable(px, pz) and covers(px, pz) and (not ok.is_valid() or ok.call(px, pz)): return Vector2(px, pz)
		r += step
	return Vector2.INF

func _visuals() -> void:
	if R.get("procedural", false): _visuals_procedural(); _water(); return
	for f in ["sol", "objets"]:
		var n: Node3D = (load(DIR + rid + "/%s.glb" % f) as PackedScene).instantiate(); n.name = f; add_child(n)
	if _kit_meshes.is_empty():
		var lib: Node = (load(DIR + "kits.glb") as PackedScene).instantiate()
		for mi in lib.find_children("*", "MeshInstance3D", true, false): _kit_meshes[str(mi.name)] = (mi as MeshInstance3D).mesh
		lib.free()
	var data = JSON.parse_string(FileAccess.get_file_as_string(DIR + rid + "/instances.json"))
	var groups := {}
	for it in data.instances:
		var k := "%s|%s" % [it.mesh, it.colors != null]
		if not groups.has(k): groups[k] = {"mesh": it.mesh, "xf": [], "cols": [], "colors": it.colors != null}
		groups[k].xf.append_array(it.xf)
		if it.colors != null: groups[k].cols.append_array(it.colors)
	for k in groups:
		var g: Dictionary = groups[k]
		if not _kit_meshes.has(g.mesh): continue
		var mm := MultiMesh.new(); mm.transform_format = MultiMesh.TRANSFORM_3D; mm.use_colors = g.colors; mm.mesh = _kit_meshes[g.mesh]; mm.instance_count = g.xf.size()
		for i in g.xf.size():
			var e: Array = g.xf[i]
			mm.set_instance_transform(i, Transform3D(Basis(Vector3(e[0], e[1], e[2]), Vector3(e[3], e[4], e[5]), Vector3(e[6], e[7], e[8])), Vector3(e[9], e[10], e[11])))
			if g.colors: var c: Array = g.cols[i]; mm.set_instance_color(i, Color(c[0], c[1], c[2]))
		var mmi := MultiMeshInstance3D.new(); mmi.multimesh = mm; mmi.visibility_range_end = VIS_RANGE.get(w.quality if w and w.get("quality") else "standard", 140.0); add_child(mmi); instances += g.xf.size()
	_water()

func _water() -> void:
	# eau : carreaux de 1 m sur les cases T_WATER, à la hauteur de l'eau de world3d.js (shader non porté : matériau simple)
	var col: Color = WATER_COLORS.get(str(R.water_kind), WATER_COLORS.def)
	var wm := StandardMaterial3D.new(); wm.albedo_color = col; wm.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA; wm.roughness = 0.4
	if str(R.water_kind) == "lava": wm.emission_enabled = true; wm.emission = Color(1, 0.35, 0.05); wm.emission_energy_multiplier = 1.6
	var st := SurfaceTool.new(); st.begin(Mesh.PRIMITIVE_TRIANGLES); var nq := 0
	var j := 0
	while j < nz - 1:
		var i := 0
		while i < nx - 1:
			if wat[j * nx + i] == 1:
				var x := x0 + i * step; var z := z0 + j * step; var y := -0.35
				for v in [Vector3(x - 0.5, y, z - 0.5), Vector3(x + 0.5, y, z - 0.5), Vector3(x + 0.5, y, z + 0.5), Vector3(x - 0.5, y, z - 0.5), Vector3(x + 0.5, y, z + 0.5), Vector3(x - 0.5, y, z + 0.5)]: st.add_vertex(v)
				nq += 1
			i += 2
		j += 2
	if nq > 0:
		var mi := MeshInstance3D.new(); mi.mesh = st.commit(); mi.material_override = wm; mi.name = "Eau_" + str(R.water_kind); add_child(mi)

## Régions propres à Godot (sans export jeu3d, ex. Monde des Dragons) : sol maillé depuis le relief, teinté par zones,
## décors en primitives (DragonDecor), dragons perchés ou en vol (DragonModel).
const GROUND_K := 0.32   # l'éclairage de Brumeval est réglé pour les textures sombres de jeu3d
func _visuals_procedural() -> void:
	var base := Color(R.sol_couleur[0], R.sol_couleur[1], R.sol_couleur[2]); var moss := Color(R.mousse_couleur[0], R.mousse_couleur[1], R.mousse_couleur[2])
	var st := SurfaceTool.new(); st.begin(Mesh.PRIMITIVE_TRIANGLES)
	var k := 2   # un sommet sur deux (1 m)
	var j := 0
	while j < nz - k:
		var i := 0
		while i < nx - k:
			for q in [[i, j], [i + k, j], [i + k, j + k], [i, j], [i + k, j + k], [i, j + k]]:
				var x: float = x0 + q[0] * step; var z: float = z0 + q[1] * step
				st.set_color(_ground_col(x, z, base, moss) * Color(GROUND_K, GROUND_K, GROUND_K, 1.0)); st.add_vertex(Vector3(x, H[q[1] * nx + q[0]], z))
			i += k
		j += k
	st.generate_normals()
	var mat := StandardMaterial3D.new(); mat.vertex_color_use_as_albedo = true; mat.vertex_color_is_srgb = true; mat.roughness = 0.95
	var mi := MeshInstance3D.new(); mi.name = "sol"; mi.mesh = st.commit(); mi.material_override = mat; add_child(mi)
	var deco := DragonDecor.new(); deco.name = "objets"; add_child(deco); instances = deco.build(R.get("decor", []), self)

func _ground_col(x: float, z: float, base: Color, moss: Color) -> Color:
	var n := sin(x * 0.37 + z * 0.21) * 0.5 + sin(x * 0.13 - z * 0.29) * 0.5
	var c := base.lerp(moss, clampf(0.45 + n * 0.5, 0.0, 1.0) * 0.6)
	for t in R.get("teintes", []):
		var d := Vector2(x - float(t.x), z - float(t.z)).length()
		if d < float(t.r): c = c.lerp(Color(t.col[0], t.col[1], t.col[2]), (1.0 - d / float(t.r)) * 0.8)
	if blk[_cell(x, z)] == 1: c = c.darkened(0.25)
	return c

func _collisions() -> void:
	var body := StaticBody3D.new(); body.name = "Sol"; body.collision_layer = 1; body.collision_mask = 0
	var hs := HeightMapShape3D.new(); hs.map_width = nx; hs.map_depth = nz; hs.map_data = H
	var cs := CollisionShape3D.new(); cs.shape = hs; cs.scale = Vector3(step, 1, step)
	cs.position = Vector3(x0 + (nx - 1) * step * 0.5, 0, z0 + (nz - 1) * step * 0.5)
	body.add_child(cs); add_child(body)
	_collisions_walls_only()

## Cases bloquées (reconstruites quand un système de région modifie le masque, par ex. la boue du marais).
func _collisions_walls_only() -> void:
	# cases bloquées (dans le rectangle de la région seulement), boîtes fusionnées par ligne ; calque 2
	var walls := StaticBody3D.new(); walls.name = "Collisions"; walls.collision_layer = 2; walls.collision_mask = 0; add_child(walls)
	for j in nz:
		var z := z0 + j * step
		if z < rect.position.y or z > rect.end.y: continue
		var i := 0
		while i < nx:
			var x := x0 + i * step
			if blk[j * nx + i] == 1 and x >= rect.position.x and x <= rect.end.x:
				var i0 := i
				while i < nx and blk[j * nx + i] == 1 and x0 + i * step <= rect.end.x: i += 1
				var xa := x0 + i0 * step - step * 0.5; var xb := x0 + i * step - step * 0.5
				var bs := BoxShape3D.new(); bs.size = Vector3(xb - xa, 3.0, step)
				var bc := CollisionShape3D.new(); bc.shape = bs; bc.position = Vector3((xa + xb) * 0.5, height((xa + xb) * 0.5, z) + 1.2, z); walls.add_child(bc)
			else: i += 1

## Contenu de jeu : monstres sur des cases atteignables hors zone sûre, PNJ, coffres, boss de la région.
func populate(rng: RandomNumberGenerator) -> void:
	for sp in R.spawns:
		var kind: String = sp.kind
		var path := "res://data/res/ennemis/%s.tres" % kind
		if not ResourceLoader.exists(path): continue
		var ed: EnemyData = load(path)
		var cnt := 1 if sp.boss else int(sp.n)
		for k in cnt:
			var a := rng.randf() * TAU; var rr := rng.randf() * float(sp.r)
			var q := nearest_reachable(float(sp.x) + cos(a) * rr, float(sp.y) + sin(a) * rr, 12.0, func(px, pz): return not w.in_safe_zone(Vector3(px, 0, pz)))
			if q == Vector2.INF: continue
			var e := P1Enemy.new(); e.name = "%s_%s_%d" % [rid, kind, enemies.size()]; add_child(e)
			e.setup(ed, Vector3(q.x, height(q.x, q.y) + 0.05, q.y), w.WILD_COLORS.get(kind, Color(0.5, 0.45, 0.4)) if not sp.boss else Color(0.7, 0.15, 0.2), false)
			e.hero = w.hero; e.respawn_s = 1e9 if sp.boss else 30.0
			w.bridge.register_enemy(e)
			var prof: Dictionary = w.WILD_PROFILES.get(kind, {"kind": "melee", "color": "jaune", "detect": 9.0})
			if sp.boss: prof = {"kind": "slam", "color": "rouge", "windup_k": 2.0, "detect": 14.0}
			var ai := EnemyAI.new(); ai.name = "IA"; e.add_child(ai); ai.setup(e, w.hero, prof)
			ai.aggro.safe_zone = w.in_safe_zone
			if sp.boss: boss = e
			else: enemies.append(e)
	# boss de la région absent des points d'apparition (archipel, Aether) : liste des boss de jeu3d (regions.json)
	if boss == null:
		for bo in w.regions.regions_database[rid].boss:
			var bk: String = str(bo.kind)
			if not ResourceLoader.exists("res://data/res/ennemis/%s.tres" % bk): continue
			var q := nearest_reachable(float(bo.x), float(bo.y), 30.0, func(px, pz): return not w.in_safe_zone(Vector3(px, 0, pz)))
			if q == Vector2.INF: q = Vector2(bo.x, bo.y)   # arène hors d'atteinte à pied (île : océan, P11-O)
			var e := P1Enemy.new(); e.name = "%s_%s_boss" % [rid, bk]; add_child(e)
			e.setup(load("res://data/res/ennemis/%s.tres" % bk), Vector3(q.x, height(q.x, q.y) + 0.05, q.y), Color(0.7, 0.15, 0.2), false)
			e.hero = w.hero; e.respawn_s = 1e9; w.bridge.register_enemy(e)
			var ai := EnemyAI.new(); ai.name = "IA"; e.add_child(ai); ai.setup(e, w.hero, {"kind": "slam", "color": "rouge", "windup_k": 2.0, "detect": 14.0})
			ai.aggro.safe_zone = w.in_safe_zone; boss = e; break
	var placed_npc: Array[Vector2] = []
	for n in R.npcs:
		# jeu3d empile parfois plusieurs PNJ sur la même case (Arène des Plaines d'Or, désert) : on les écarte d'au moins 1,5 m
		var q := nearest_reachable(float(n.x), float(n.y), 6.0, func(px, pz): return placed_npc.all(func(o: Vector2): return o.distance_to(Vector2(px, pz)) >= 1.5))
		if q == Vector2.INF: q = Vector2(n.x, n.y)
		placed_npc.append(q)
		var npc := P2Npc.new()
		if n.has("dragon"):   # PNJ dragon (Monde des Dragons) : silhouette de dragon, pas de figurine
			npc.setup({"name": n.name, "role": "dragon", "dragon": n.dragon, "taille": n.get("taille", 1.0)}, Vector3(q.x, height(q.x, q.y), q.y), "%s_%s" % [rid, str(n.name).to_snake_case().left(24)])
		else:
			npc.setup({"name": n.name, "role": "region"}, Vector3(q.x, height(q.x, q.y), q.y), "%s_%s" % [rid, str(n.name).to_snake_case().left(24)], str(n.look) + "_walk")
		npc.set_meta("region", rid); npc.set_meta("talk", _npc_talk.bind(npc, n))
		add_child(npc); w.npcs.append(npc); npcs.append(npc)
	for c in R.chests:
		var ch := Node3D.new(); ch.name = "Coffre_%d" % chests.size(); add_child(ch)
		ch.position = Vector3(c.x, height(c.x, c.y), c.y)
		ch.add_child(P1Mats.box(Vector3(0.9, 0.6, 0.6), P1Mats.flat(Color(0.55, 0.35, 0.15)), Vector3(0, 0.3, 0)))
		ch.set_meta("items", c.items); ch.set_meta("opened", false); chests.append(ch)

## PNJ de région : réplique générique (leurs dialogues de jeu3d seront portés région par région).
func _npc_talk(npc: P2Npc, n: Dictionary) -> void:
	var where: String = str(R.name)
	if str(n.name).begins_with("Gobo") and w.swamp: w.swamp.open_shop(); return
	if w.has_method("region_quest_talk") and w.region_quest_talk(str(n.name)): return
	if w.get("hidden"):   # P9 : indice d'arme cachée (rumeur), jamais de marqueur
		for wid in w.hidden.sources:
			var src: HiddenWeaponSource = w.hidden.sources[wid]
			if str(n.name) in src.hint_sources:
				w.hidden.hear_hint(wid); w.ui.show_dialog(str(n.name), src.hint_text, [["Merci", null]]); return
	w.ui.show_dialog(str(n.name), "Bienvenue à %s, voyageur." % (R.travel.n if R.travel else where), [["Au revoir", null]])

func unload() -> void:
	for n in npcs: w.npcs.erase(n)
	for e in enemies + ([boss] if boss else []):
		if is_instance_valid(e): w.bridge.unregister_enemy(e)
	queue_free()
