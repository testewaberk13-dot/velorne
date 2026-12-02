## Zone vitrine « forêt de Brumeval » (créateur, 02/12/2026) : une seule zone, la plus complète possible, pour juger
## si le jeu peut ressembler à ce qu'il veut. Scène autonome (le jeu n'est pas modifié), non canonique.
## Contenu : relief avec collisions, sol en matières PBR ambientCG, forêt dense (sapins, arbres morts), rochers et bois mort
## Poly Haven, plantes, sanctuaire en ruine, lanternes, feu de camp, brume volumétrique et brume au sol ;
## héros jouable, garde Aldric (dialogue), loup-garou (combat), dragon (Grab3D) qui se révèle et s'envole.
class_name VitrineBrumeval
extends Node3D

const AMB := "res://assets/externes/materiaux_pbr/ambientcg/materials/%s/%s_1K-JPG_%s.jpg"
const PH := "res://assets/externes/nature_realiste/polyhaven/"
const DEMI := 100.0          # terrain de 200 × 200 m
const PAS := 1.0
const CHEMIN := [Vector2(0, 88), Vector2(5, 66), Vector2(-2, 46), Vector2(3, 28), Vector2(0, 10), Vector2(-3, -6), Vector2(0, -22), Vector2(-5, -42), Vector2(0, -62), Vector2(0, -74)]
const CAMP := Vector2(9, 24)
const SANCTUAIRE := Vector2(0, -22)
const FALAISE := Vector2(0, -66)
const DRAGON_AT := Vector2(0, -88)

var rng := RandomNumberGenerator.new()
var bruit := FastNoiseLite.new()
var bruit_tex: NoiseTexture2D
var n_fine: NoiseTexture2D
var n_normal: NoiseTexture2D
var H := PackedFloat32Array()
var N := 0
var heros: VitrineHeros
var loup: VitrineLoupGarou
var aldric: Node3D
var dragon: Node3D
var hud: VitrineHud
var etape := 0            # 0 parler, 1 sanctuaire, 2 combat, 3 falaise, 4 retour, 5 fin
var _dialogue: Array = []
var _dialogue_fin: Callable
var feux: Array[OmniLight3D] = []
var _t := 0.0
var _dragon_t := -1.0
var _secousse := 0.0
var mats := {}
var sans_rendu := false   # tests : pas d'herbe ni de particules lourdes

func _ready() -> void:
	rng.seed = 2412
	bruit.seed = 77; bruit.frequency = 0.012; bruit.fractal_octaves = 5
	_textures(); _relief(); _environnement(); _sol(); _foret(); _rochers(); _plantes(); _sanctuaire(); _camp(); _lanternes(); _brume_sol()
	_heros(); _aldric(); _loup(); _dragon(); _hud()
	set_etape(0)

# ------------------------------------------------------------------ ressources
func _tex(path: String) -> Texture2D: return load(path) if ResourceLoader.exists(path) else null
func _amb(nom: String, canal: String) -> Texture2D: return _tex(AMB % [nom, nom, canal])

func _mat_pbr(nom: String, teinte := Color(1, 1, 1), echelle := 1.0, triplanar := true) -> StandardMaterial3D:
	var m := StandardMaterial3D.new()
	m.albedo_texture = _amb(nom, "Color"); m.albedo_color = teinte
	m.normal_enabled = true; m.normal_texture = _amb(nom, "NormalGL"); m.normal_scale = 1.2
	m.roughness_texture = _amb(nom, "Roughness"); m.roughness = 1.0
	var ao := _amb(nom, "AmbientOcclusion")
	if ao: m.ao_enabled = true; m.ao_texture = ao
	if triplanar: m.uv1_triplanar = true; m.uv1_world_triplanar = true; m.uv1_scale = Vector3.ONE * echelle
	return m

func _bruit_tex(f: float, o: int, nm := false) -> NoiseTexture2D:
	var nz := FastNoiseLite.new(); nz.seed = 5; nz.frequency = f; nz.fractal_octaves = o; nz.noise_type = FastNoiseLite.TYPE_SIMPLEX_SMOOTH
	var tx := NoiseTexture2D.new(); tx.width = 512; tx.height = 512; tx.seamless = true; tx.noise = nz
	if nm: tx.as_normal_map = true; tx.bump_strength = 6.0
	return tx

func _textures() -> void:
	bruit_tex = _bruit_tex(0.01, 4); n_fine = _bruit_tex(0.02, 6); n_normal = _bruit_tex(0.03, 6, true)
	mats.ruine = _mat_pbr("Bricks102", Color(0.55, 0.55, 0.55), 0.6)
	mats.bois = _mat_pbr("Wood051", Color(0.6, 0.55, 0.5), 1.2)
	mats.roche = _mat_pbr("Rock051", Color(0.6, 0.6, 0.6), 0.4)
	mats.drap = _mat_pbr("Fabric066", Color(0.18, 0.2, 0.24), 3.0)
	mats.cuir = _mat_pbr("Leather026", Color(0.9, 0.85, 0.8), 3.0)
	mats.metal = _mat_pbr("Metal046B", Color(1.1, 1.1, 1.15), 3.0); mats.metal.metallic = 0.9; mats.metal.roughness = 0.6
	var ec := ShaderMaterial.new(); ec.shader = load("res://shaders/demo/ecorce.gdshader"); ec.set_shader_parameter("n_fine", n_fine); ec.set_shader_parameter("n_normal", n_normal); mats.ecorce = ec
	var ai := ShaderMaterial.new(); ai.shader = load("res://shaders/demo/aiguilles.gdshader"); ai.set_shader_parameter("n_fine", n_fine); mats.aiguilles = ai
	var he := ShaderMaterial.new(); he.shader = load("res://shaders/demo/herbe.gdshader"); he.set_shader_parameter("n_fine", n_fine); mats.herbe = he

# ------------------------------------------------------------------ relief
func dist_chemin(p: Vector2) -> float:
	var best := INF
	for i in CHEMIN.size() - 1:
		var a: Vector2 = CHEMIN[i]; var b: Vector2 = CHEMIN[i + 1]; var ab := b - a
		var t := clampf((p - a).dot(ab) / ab.length_squared(), 0.0, 1.0)
		best = minf(best, p.distance_to(a + ab * t))
	return best

func _h_brut(x: float, z: float) -> float:
	var p := Vector2(x, z)
	var h := bruit.get_noise_2d(x, z) * 7.0 + bruit.get_noise_2d(x * 3.1, z * 3.1) * 0.8
	var plat := minf(1.0, dist_chemin(p) / 9.0)
	for c in [CAMP, SANCTUAIRE, FALAISE]: plat = minf(plat, maxf(0.0, (p.distance_to(c) - 10.0) / 8.0))
	h *= smoothstep(0.0, 1.0, plat)
	# bords de la cuvette : collines qui ferment la zone
	var r := maxf(absf(x), absf(z))
	h += smoothstep(78.0, 98.0, r) * 22.0
	# éperon rocheux du dragon au nord
	var d := p.distance_to(DRAGON_AT)
	h += (1.0 - smoothstep(6.0, 22.0, d)) * 11.0
	return h

func _relief() -> void:
	N = int(DEMI * 2.0 / PAS) + 1
	H.resize(N * N)
	for j in N:
		for i in N: H[j * N + i] = _h_brut(-DEMI + i * PAS, -DEMI + j * PAS)

func hauteur(x: float, z: float) -> float:
	var fx := clampf((x + DEMI) / PAS, 0.0, N - 1.001); var fz := clampf((z + DEMI) / PAS, 0.0, N - 1.001)
	var i := int(fx); var j := int(fz); var tx := fx - i; var tz := fz - j
	return lerpf(lerpf(H[j * N + i], H[j * N + i + 1], tx), lerpf(H[(j + 1) * N + i], H[(j + 1) * N + i + 1], tx), tz)

func _sol() -> void:
	var st := SurfaceTool.new(); st.begin(Mesh.PRIMITIVE_TRIANGLES)
	for j in N:
		for i in N:
			var x := -DEMI + i * PAS; var z := -DEMI + j * PAS; var p := Vector2(x, z)
			var hx := hauteur(x + 1, z) - hauteur(x - 1, z); var hz := hauteur(x, z + 1) - hauteur(x, z - 1)
			var pente := Vector2(hx, hz).length() * 0.5
			var chemin := 1.0 - smoothstep(2.2, 3.6, dist_chemin(p))
			var roche := smoothstep(0.45, 0.85, pente)
			var herbe := (1.0 - smoothstep(10.0, 18.0, minf(dist_chemin(p) * 2.0, minf(p.distance_to(CAMP), p.distance_to(FALAISE))))) * (1.0 - chemin)
			st.set_color(Color(chemin, roche, herbe, 1.0))
			st.add_vertex(Vector3(x, H[j * N + i], z))
	for j in N - 1:
		for i in N - 1:
			var a := j * N + i; var b := a + 1; var c := a + N; var d := c + 1
			for k in [a, b, d, a, d, c]: st.add_index(k)
	st.generate_normals()
	var sm := ShaderMaterial.new(); sm.shader = load("res://shaders/vitrine/terrain.gdshader")
	var pairs := {"foret": "Ground037", "mousse": "Ground068", "chemin": "Ground103", "roche": "Rock051", "herbe": "Grass004", "paves": "PavingStones138"}
	for k in pairs:
		sm.set_shader_parameter(k + "_col", _amb(pairs[k], "Color")); sm.set_shader_parameter(k + "_nor", _amb(pairs[k], "NormalGL"))
	sm.set_shader_parameter("foret_rgh", _amb("Ground037", "Roughness")); sm.set_shader_parameter("bruit", bruit_tex); sm.set_shader_parameter("sanctuaire", SANCTUAIRE)
	var mi := MeshInstance3D.new(); mi.name = "Sol"; mi.mesh = st.commit(); mi.material_override = sm; add_child(mi)
	var body := StaticBody3D.new(); body.name = "SolCollision"; body.collision_layer = 1; add_child(body)
	var hs := HeightMapShape3D.new(); hs.map_width = N; hs.map_depth = N; hs.map_data = H
	var cs := CollisionShape3D.new(); cs.shape = hs; cs.scale = Vector3(PAS, 1, PAS); body.add_child(cs)

# ------------------------------------------------------------------ lumière et ambiance
func _environnement() -> void:
	var we := WorldEnvironment.new(); var e := Environment.new(); we.environment = e; add_child(we)
	var sky := Sky.new(); var sm := ProceduralSkyMaterial.new()
	sm.sky_top_color = Color(0.12, 0.15, 0.2); sm.sky_horizon_color = Color(0.5, 0.44, 0.38)
	sm.ground_horizon_color = Color(0.22, 0.2, 0.18); sm.ground_bottom_color = Color(0.04, 0.04, 0.04); sm.sun_angle_max = 25.0
	sky.sky_material = sm; e.sky = sky; e.background_mode = Environment.BG_SKY
	e.ambient_light_source = Environment.AMBIENT_SOURCE_SKY; e.ambient_light_energy = 0.5
	e.tonemap_mode = Environment.TONE_MAPPER_ACES; e.tonemap_exposure = 0.95; e.tonemap_white = 6.0
	e.glow_enabled = true; e.glow_intensity = 0.8; e.glow_bloom = 0.1; e.glow_hdr_threshold = 1.1
	e.ssao_enabled = true; e.ssao_radius = 1.4; e.ssao_intensity = 2.0
	e.ssil_enabled = true
	e.sdfgi_enabled = true; e.sdfgi_use_occlusion = true; e.sdfgi_energy = 1.1
	e.volumetric_fog_enabled = true; e.volumetric_fog_density = 0.017; e.volumetric_fog_albedo = Color(0.75, 0.76, 0.74)
	e.volumetric_fog_anisotropy = 0.65; e.volumetric_fog_length = 110.0; e.volumetric_fog_ambient_inject = 0.3
	e.fog_enabled = true; e.fog_light_color = Color(0.34, 0.36, 0.36); e.fog_density = 0.004; e.fog_aerial_perspective = 0.5
	e.adjustment_enabled = true; e.adjustment_saturation = 0.82; e.adjustment_contrast = 1.1
	var sun := DirectionalLight3D.new(); sun.name = "Soleil"; sun.rotation_degrees = Vector3(-20, -115, 0)   # soleil bas, à l'ouest : rayons en travers de la forêt
	sun.light_energy = 2.3; sun.light_color = Color(1.0, 0.82, 0.62); sun.shadow_enabled = true; sun.light_volumetric_fog_energy = 1.6
	sun.directional_shadow_max_distance = 140.0; sun.directional_shadow_mode = DirectionalLight3D.SHADOW_PARALLEL_4_SPLITS; add_child(sun)
	var vp := get_viewport()
	if vp and not P1Mats.headless(): vp.msaa_3d = Viewport.MSAA_2X; vp.screen_space_aa = Viewport.SCREEN_SPACE_AA_FXAA

## Brume au sol : volumes de brouillard bas le long du chemin et dans les creux.
func _brume_sol() -> void:
	for k in 14:
		var p: Vector2 = CHEMIN[rng.randi_range(0, CHEMIN.size() - 1)] + Vector2(rng.randf_range(-25, 25), rng.randf_range(-10, 10))
		var fv := FogVolume.new(); fv.size = Vector3(rng.randf_range(18, 34), 2.2, rng.randf_range(14, 26)); fv.shape = RenderingServer.FOG_VOLUME_SHAPE_ELLIPSOID
		var fm := FogMaterial.new(); fm.density = 0.12; fm.albedo = Color(0.8, 0.82, 0.8); fm.edge_fade = 0.6; fv.material = fm
		fv.position = Vector3(p.x, hauteur(p.x, p.y) + 0.6, p.y); add_child(fv)

# ------------------------------------------------------------------ végétation
func _libre(p: Vector2, marge := 5.0) -> bool:
	if dist_chemin(p) < marge: return false
	for c in [CAMP, SANCTUAIRE, FALAISE]: if p.distance_to(c) < 12.0: return false
	return p.distance_to(DRAGON_AT) > 16.0

var _branches: Array[Transform3D] = []
func _sapin(at: Vector3, h: float) -> void:
	var tr := MeshInstance3D.new(); var cm := CylinderMesh.new(); cm.top_radius = 0.04; cm.bottom_radius = 0.3 * h / 14.0; cm.height = h
	tr.mesh = cm; tr.material_override = mats.ecorce; tr.position = at + Vector3(0, h * 0.5, 0); add_child(tr)
	var etages := int(h * 2.0)
	for i in etages:
		var t := float(i) / etages; var y := h * (0.2 + t * 0.78); var r := lerpf(3.2, 0.45, t) * h / 16.0
		var n := 6 + int((1.0 - t) * 5)
		for k in n:
			var a := TAU * k / n + rng.randf() * 0.6; var penche := -0.35 - t * 0.1 + rng.randf_range(-0.1, 0.1)
			var b := Basis(Vector3.UP, a) * Basis(Vector3.FORWARD, penche)
			_branches.append(Transform3D(b.scaled(Vector3(r, r * 0.55, 1.0)), at + Vector3(0, y, 0)))
			var b2 := b * Basis(Vector3.RIGHT, PI * 0.5)
			_branches.append(Transform3D(b2.scaled(Vector3(r, 1.0, r * 0.4)), at + Vector3(0, y, 0)))
	_tronc_collision(at, 0.35 * h / 14.0 + 0.15)

func _tronc_collision(at: Vector3, r: float) -> void:
	var sb := StaticBody3D.new(); sb.collision_layer = 1; sb.position = at + Vector3(0, 2, 0)
	var cs := CollisionShape3D.new(); var c := CylinderShape3D.new(); c.radius = r; c.height = 4.0; cs.shape = c; sb.add_child(cs); add_child(sb)

func _arbre_mort_mesh(h: float) -> ArrayMesh:
	var st := SurfaceTool.new(); st.begin(Mesh.PRIMITIVE_TRIANGLES)
	_branche(st, Vector3.ZERO, Vector3.UP, h, h * 0.035, 0)
	st.generate_normals(); return st.commit()

func _branche(st: SurfaceTool, base: Vector3, dir: Vector3, l: float, r: float, prof: int) -> void:
	var p := base; var d := dir
	for i in 4:
		var nd := (d + Vector3(rng.randf_range(-0.18, 0.18), 0, rng.randf_range(-0.18, 0.18)) * (1.0 + prof * 0.5)).normalized()
		var q := p + nd * l / 4.0
		var r0 := r * (1.0 - i / 4.0 * 0.55); var r1 := r * (1.0 - (i + 1) / 4.0 * 0.55)
		_cyl(st, p, q, r0, r1)
		if prof < 3 and i >= (2 if prof == 0 else 1) and rng.randf() < (0.75 if prof == 0 else 0.55):
			for k in (2 if prof == 0 else 1):
				var side := Vector3(rng.randf_range(-1, 1), rng.randf_range(0.1, 0.7), rng.randf_range(-1, 1)).normalized()
				_branche(st, q, (nd * 0.4 + side).normalized(), l * rng.randf_range(0.35, 0.55), r1 * 0.6, prof + 1)
		p = q; d = nd

func _cyl(st: SurfaceTool, a: Vector3, b: Vector3, ra: float, rb: float) -> void:
	var ax := (b - a).normalized(); var u := ax.cross(Vector3.RIGHT if absf(ax.dot(Vector3.RIGHT)) < 0.9 else Vector3.FORWARD).normalized(); var v := ax.cross(u)
	for i in 7:
		var a0 := TAU * i / 7.0; var a1 := TAU * (i + 1) / 7.0
		var p0 := a + (u * cos(a0) + v * sin(a0)) * ra; var p1 := a + (u * cos(a1) + v * sin(a1)) * ra
		var q0 := b + (u * cos(a0) + v * sin(a0)) * rb; var q1 := b + (u * cos(a1) + v * sin(a1)) * rb
		for vert in [p0, q1, q0, p0, p1, q1]: st.add_vertex(vert)

func _foret() -> void:
	var morts: Array[ArrayMesh] = []
	for i in 6: morts.append(_arbre_mort_mesh(rng.randf_range(9.0, 15.0)))
	var n := 0; var essais := 0
	while n < 330 and essais < 4000:
		essais += 1
		var p := Vector2(rng.randf_range(-92, 92), rng.randf_range(-92, 92))
		if not _libre(p, 6.0): continue
		var at := Vector3(p.x, hauteur(p.x, p.y) - 0.3, p.y)
		if rng.randf() < 0.3:
			var mi := MeshInstance3D.new(); mi.mesh = morts[n % morts.size()]; mi.material_override = mats.ecorce; mi.position = at
			mi.rotation.y = rng.randf() * TAU; var s := rng.randf_range(0.8, 1.4); mi.scale = Vector3(s, s, s); add_child(mi)
			_tronc_collision(at, 0.4 * s)
		else: _sapin(at, rng.randf_range(12.0, 24.0))
		n += 1
	var q := QuadMesh.new(); q.size = Vector2.ONE; q.center_offset = Vector3(0.5, 0, 0); q.orientation = PlaneMesh.FACE_Y
	var mm := MultiMesh.new(); mm.transform_format = MultiMesh.TRANSFORM_3D; mm.mesh = q; mm.instance_count = _branches.size()
	for i in _branches.size(): mm.set_instance_transform(i, _branches[i])
	var mmi := MultiMeshInstance3D.new(); mmi.name = "Branches"; mmi.multimesh = mm; mmi.material_override = mats.aiguilles; add_child(mmi)

func _herbe() -> void:
	var q := QuadMesh.new(); q.size = Vector2(0.8, 0.45); q.center_offset = Vector3(0, 0.22, 0)
	var mm := MultiMesh.new(); mm.transform_format = MultiMesh.TRANSFORM_3D; mm.mesh = q; mm.instance_count = 0
	var xf: Array[Transform3D] = []
	while xf.size() < 40000:
		var p := Vector2(rng.randf_range(-80, 80), rng.randf_range(-80, 80))
		var dc := dist_chemin(p)
		if dc < 2.6 or (dc > 22.0 and rng.randf() < 0.85): continue
		var s := rng.randf_range(0.6, 1.4)
		xf.append(Transform3D(Basis(Vector3.UP, rng.randf() * TAU).scaled(Vector3(s, s * rng.randf_range(0.7, 1.5), s)), Vector3(p.x, hauteur(p.x, p.y) - 0.05, p.y)))
	mm.instance_count = xf.size()
	for i in xf.size(): mm.set_instance_transform(i, xf[i])
	var mmi := MultiMeshInstance3D.new(); mmi.name = "Herbe"; mmi.multimesh = mm; mmi.material_override = mats.herbe
	mmi.cast_shadow = GeometryInstance3D.SHADOW_CASTING_SETTING_OFF; mmi.visibility_range_end = 70.0; add_child(mmi)

# ------------------------------------------------------------------ modèles Poly Haven
func poser(path: String, at: Vector3, taille: float, yaw := 0.0, collision := false) -> Node3D:
	if not ResourceLoader.exists(path): return null
	var n: Node3D = (load(path) as PackedScene).instantiate(); add_child(n)
	var ab := _aabb(n)
	var k := taille / maxf(0.01, maxf(ab.size.x, maxf(ab.size.y, ab.size.z)))
	n.scale = Vector3.ONE * k; n.rotation.y = yaw
	n.position = at - Vector3(0, ab.position.y * k, 0)
	if collision:
		var sb := StaticBody3D.new(); sb.collision_layer = 1; sb.position = at + Vector3(0, ab.size.y * k * 0.5, 0)
		var cs := CollisionShape3D.new(); var bs := BoxShape3D.new(); bs.size = ab.size * k * Vector3(0.8, 1.0, 0.8); cs.shape = bs; sb.rotation.y = yaw; sb.add_child(cs); add_child(sb)
	return n

func _aabb(n: Node) -> AABB:
	var ab := AABB(); var first := true
	for mi in n.find_children("*", "MeshInstance3D", true, false):
		var m := mi as MeshInstance3D; if m.mesh == null: continue
		var a: AABB = m.transform * m.get_aabb()
		var p := m.get_parent()
		while p != n and p is Node3D: a = (p as Node3D).transform * a; p = p.get_parent()
		ab = a if first else ab.merge(a); first = false
	return ab

func _rochers() -> void:
	var gros := [PH + "nature/coast_rocks_01/coast_rocks_01.gltf", PH + "nature/coast_rocks_03/coast_rocks_03.gltf", PH + "nature/boulder_01/boulder_01.gltf"]
	var n := 0; var essais := 0
	while n < 46 and essais < 900:
		essais += 1
		var p := Vector2(rng.randf_range(-85, 85), rng.randf_range(-85, 85))
		if not _libre(p, 4.5): continue
		var big := rng.randf() < 0.3
		poser(gros[rng.randi_range(0, 2)], Vector3(p.x, hauteur(p.x, p.y) - 0.3, p.y), rng.randf_range(4.0, 9.0) if big else rng.randf_range(1.0, 2.6), rng.randf() * TAU, true)
		n += 1
	# éperon du dragon : gros rochers empilés
	for k in 7:
		var a := TAU * k / 7.0; var p := DRAGON_AT + Vector2(cos(a), sin(a)) * 7.0
		poser(gros[k % 2], Vector3(p.x, hauteur(p.x, p.y) - 2.0, p.y), rng.randf_range(10.0, 14.0), a, true)
	# bois mort le long du chemin
	for i in 24:
		var c: Vector2 = CHEMIN[rng.randi_range(0, CHEMIN.size() - 2)] + Vector2(rng.randf_range(-12, 12), rng.randf_range(-12, 12))
		if dist_chemin(c) < 3.2: continue
		poser(PH + "nature/bark_debris_01/bark_debris_01.gltf", Vector3(c.x, hauteur(c.x, c.y), c.y), rng.randf_range(1.5, 3.5), rng.randf() * TAU)

func _plantes() -> void:
	if not sans_rendu: _herbe()
	for i in 60:
		var c: Vector2 = CHEMIN[rng.randi_range(0, CHEMIN.size() - 1)] + Vector2(rng.randf_range(-9, 9), rng.randf_range(-9, 9))
		if dist_chemin(c) < 2.8: continue
		poser(PH + "nature/celandine_01/celandine_01.gltf", Vector3(c.x, hauteur(c.x, c.y), c.y), rng.randf_range(0.35, 0.7), rng.randf() * TAU)

# ------------------------------------------------------------------ lieux
func _bloc(at: Vector3, taille: Vector3, m: Material, rot := Vector3.ZERO) -> MeshInstance3D:
	var mi := MeshInstance3D.new(); var bm := BoxMesh.new(); bm.size = taille; mi.mesh = bm; mi.material_override = m; mi.position = at; mi.rotation = rot; add_child(mi)
	var sb := StaticBody3D.new(); sb.collision_layer = 1; sb.position = at; sb.rotation = rot
	var cs := CollisionShape3D.new(); var bs := BoxShape3D.new(); bs.size = taille; cs.shape = bs; sb.add_child(cs); add_child(sb)
	return mi

func _sanctuaire() -> void:
	var c := SANCTUAIRE; var y := hauteur(c.x, c.y)
	for k in 9:
		var a := TAU * k / 9.0 + 0.2; var p := c + Vector2(cos(a), sin(a)) * 8.5
		var h := rng.randf_range(1.2, 5.5) if k % 3 != 0 else 6.0
		_bloc(Vector3(p.x, hauteur(p.x, p.y) + h * 0.5 - 0.2, p.y), Vector3(1.1, h, 1.1), mats.ruine, Vector3(rng.randf_range(-0.06, 0.06), a, rng.randf_range(-0.06, 0.06)))
	_bloc(Vector3(c.x, y + 0.5, c.y), Vector3(2.4, 1.0, 1.4), mats.ruine)                                   # autel
	_bloc(Vector3(c.x - 3.0, y + 3.2, c.y - 8.6), Vector3(1.0, 6.4, 1.0), mats.ruine)
	_bloc(Vector3(c.x + 3.0, y + 3.2, c.y - 8.6), Vector3(1.0, 6.4, 1.0), mats.ruine)
	_bloc(Vector3(c.x, y + 6.7, c.y - 8.6), Vector3(7.4, 0.9, 1.2), mats.ruine, Vector3(0, 0, 0.04))      # arche
	_bloc(Vector3(c.x + 5.0, y + 0.3, c.y + 3.0), Vector3(3.0, 0.6, 0.8), mats.ruine, Vector3(0, 0.7, 0.3)) # colonne tombée
	_feu(Vector3(c.x - 1.2, y + 1.05, c.y), 0.6, Color(0.45, 0.65, 1.0))                                    # flamme bleue sur l'autel

func _feu(at: Vector3, force: float, couleur := Color(1.0, 0.55, 0.2)) -> void:
	var fl := OmniLight3D.new(); fl.light_color = couleur; fl.light_energy = 4.0 * force; fl.omni_range = 11.0 * force + 3.0
	fl.shadow_enabled = true; fl.light_volumetric_fog_energy = 2.5; fl.position = at + Vector3(0, 0.5, 0); add_child(fl); feux.append(fl)
	if sans_rendu: return
	var p := GPUParticles3D.new(); p.amount = int(80 * force) + 20; p.lifetime = 0.9; p.position = at
	var pm := ParticleProcessMaterial.new(); pm.direction = Vector3.UP; pm.spread = 14; pm.initial_velocity_min = 0.7; pm.initial_velocity_max = 1.6
	pm.gravity = Vector3(0, 1.2, 0); pm.scale_min = 0.6; pm.scale_max = 1.2; pm.emission_shape = ParticleProcessMaterial.EMISSION_SHAPE_SPHERE; pm.emission_sphere_radius = 0.2 * force
	var g := Gradient.new(); g.set_color(0, Color(couleur.lightened(0.5), 1)); g.set_color(1, Color(couleur.darkened(0.5), 0)); var gt := GradientTexture1D.new(); gt.gradient = g
	pm.color_ramp = gt; p.process_material = pm
	var q := QuadMesh.new(); q.size = Vector2(0.35, 0.35) * maxf(0.6, force); var m := StandardMaterial3D.new(); m.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	m.billboard_mode = BaseMaterial3D.BILLBOARD_PARTICLES; m.vertex_color_use_as_albedo = true; m.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA; m.blend_mode = BaseMaterial3D.BLEND_MODE_ADD
	m.albedo_texture = _doux(); q.material = m; p.draw_pass_1 = q; add_child(p)

func _doux() -> GradientTexture2D:
	var g := Gradient.new(); g.set_color(0, Color(1, 1, 1, 1)); g.set_color(1, Color(1, 1, 1, 0))
	var t := GradientTexture2D.new(); t.gradient = g; t.fill = GradientTexture2D.FILL_RADIAL; t.fill_from = Vector2(0.5, 0.5); t.fill_to = Vector2(1.0, 0.5); return t

func _camp() -> void:
	var c := CAMP; var y := hauteur(c.x, c.y)
	for k in 6:   # bûches du feu
		var a := TAU * k / 6.0
		_bloc(Vector3(c.x + cos(a) * 0.45, y + 0.12, c.y + sin(a) * 0.45), Vector3(0.9, 0.16, 0.16), mats.bois, Vector3(0, a, 0.25))
	for k in 8:   # cercle de pierres
		var a := TAU * k / 8.0
		poser(PH + "nature/boulder_01/boulder_01.gltf", Vector3(c.x + cos(a) * 1.1, y - 0.1, c.y + sin(a) * 1.1), 0.45, a)
	_feu(Vector3(c.x, y + 0.15, c.y), 1.2)
	_bloc(Vector3(c.x - 3.0, y + 0.25, c.y + 1.5), Vector3(2.6, 0.45, 0.5), mats.bois, Vector3(0, 0.3, 0))   # banc
	poser(PH + "props/antique_katana_01/antique_katana_01.gltf", Vector3(c.x + 2.4, y + 0.02, c.y - 1.0), 1.0, 1.2)
	if not sans_rendu:   # lucioles
		var p := GPUParticles3D.new(); p.amount = 140; p.lifetime = 8.0; p.preprocess = 8.0; p.position = Vector3(c.x, y + 1.6, c.y)
		var pm := ParticleProcessMaterial.new(); pm.emission_shape = ParticleProcessMaterial.EMISSION_SHAPE_BOX; pm.emission_box_extents = Vector3(14, 1.5, 14)
		pm.gravity = Vector3.ZERO; pm.initial_velocity_min = 0.05; pm.initial_velocity_max = 0.3; pm.turbulence_enabled = true; pm.turbulence_noise_strength = 1.5
		p.process_material = pm
		var q := QuadMesh.new(); q.size = Vector2(0.06, 0.06); var m := StandardMaterial3D.new(); m.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
		m.billboard_mode = BaseMaterial3D.BILLBOARD_PARTICLES; m.albedo_color = Color(0.95, 1.0, 0.55); m.albedo_texture = _doux(); m.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA
		m.blend_mode = BaseMaterial3D.BLEND_MODE_ADD; q.material = m; p.draw_pass_1 = q; add_child(p)

func _lanternes() -> void:
	var lant := PH + "props/Lantern_01/Lantern_01.gltf"
	for i in range(1, CHEMIN.size() - 1):
		var a: Vector2 = CHEMIN[i]; var b: Vector2 = CHEMIN[i + 1]
		var n := (b - a).normalized().orthogonal() * 2.6 * (1 if i % 2 == 0 else -1)
		var p := a + n; var y := hauteur(p.x, p.y)
		_bloc(Vector3(p.x, y + 1.1, p.y), Vector3(0.14, 2.2, 0.14), mats.bois)
		_bloc(Vector3(p.x + n.normalized().x * -0.25, y + 2.15, p.y + n.normalized().y * -0.25), Vector3(0.08, 0.08, 0.6), mats.bois, Vector3(0, atan2(n.x, n.y), 0))
		var l := poser(lant, Vector3(p.x - n.normalized().x * 0.5, y + 1.55, p.y - n.normalized().y * 0.5), 0.5)
		var ol := OmniLight3D.new(); ol.light_color = Color(1.0, 0.62, 0.3); ol.light_energy = 1.6; ol.omni_range = 7.0; ol.light_volumetric_fog_energy = 1.5
		ol.position = Vector3(p.x - n.normalized().x * 0.5, y + 1.75, p.y - n.normalized().y * 0.5); add_child(ol)

# ------------------------------------------------------------------ personnages
func _heros() -> void:
	heros = VitrineHeros.new(); heros.name = "Heros"; add_child(heros); heros.construire(mats)
	var s: Vector2 = CHEMIN[0] + Vector2(0, -2)
	heros.global_position = Vector3(s.x, hauteur(s.x, s.y) + 0.5, s.y); heros.cam_yaw = 0.0
	heros.attaque.connect(_on_attaque); heros.touche.connect(func(_d): hud.coup())

func _aldric() -> void:
	aldric = Node3D.new(); aldric.name = "Aldric"; add_child(aldric)
	var p := CAMP + Vector2(-2.2, -1.6); aldric.position = Vector3(p.x, hauteur(p.x, p.y), p.y)
	var armure: Material = mats.metal; var drap := _mat_pbr("Fabric061", Color(0.35, 0.12, 0.1), 3.0)
	var parts := [[Vector3(0, 0.42, 0), Vector3(0.36, 0.84, 0.26), mats.cuir], [Vector3(0, 1.15, 0), Vector3(0.5, 0.7, 0.32), armure], [Vector3(0, 0.95, 0.02), Vector3(0.52, 0.45, 0.34), drap],
		[Vector3(0.33, 1.15, 0), Vector3(0.14, 0.62, 0.14), armure], [Vector3(-0.33, 1.15, 0), Vector3(0.14, 0.62, 0.14), armure]]
	for pt in parts:
		var mi := MeshInstance3D.new(); var bm := BoxMesh.new(); bm.size = pt[1]; mi.mesh = bm; mi.material_override = pt[2]; mi.position = pt[0]; aldric.add_child(mi)
	var tete := MeshInstance3D.new(); var sm := SphereMesh.new(); sm.radius = 0.16; sm.height = 0.34; tete.mesh = sm; tete.material_override = armure; tete.position.y = 1.68; aldric.add_child(tete)
	var lance := MeshInstance3D.new(); var cm := CylinderMesh.new(); cm.top_radius = 0.025; cm.bottom_radius = 0.03; cm.height = 2.4; lance.mesh = cm; lance.material_override = mats.bois; lance.position = Vector3(0.45, 1.2, 0); aldric.add_child(lance)
	aldric.rotation.y = PI * 0.75

func _loup() -> void:
	var path := "res://assets/externes/creatures/vitrine/werewolf.glb"
	if not ResourceLoader.exists(path): return
	loup = VitrineLoupGarou.new(); loup.name = "LoupGarou"; add_child(loup); loup.construire(load(path), 2.6)
	loup.cible = heros; loup.visible = false
	var p := SANCTUAIRE + Vector2(-12, -14); loup.global_position = Vector3(p.x, hauteur(p.x, p.y) + 0.5, p.y)
	loup.frappe.connect(func(d): heros.blesser(d))
	loup.mort_loup.connect(_on_loup_mort)

func _dragon() -> void:
	var path := "res://assets/externes/creatures/grab3d/files/grab3d/dragon/preview.glb"
	var y := hauteur(DRAGON_AT.x, DRAGON_AT.y)
	dragon = poser(path, Vector3(DRAGON_AT.x, y + 1.0, DRAGON_AT.y), 18.0, 0.0)
	if dragon == null: return
	dragon.name = "Dragon"
	for sx in [-1.0, 1.0]:
		var oeil := OmniLight3D.new(); oeil.name = "Oeil"; oeil.light_color = Color(1.0, 0.3, 0.1); oeil.light_energy = 0.0; oeil.omni_range = 4.0; oeil.light_volumetric_fog_energy = 4.0
		oeil.position = Vector3(DRAGON_AT.x + sx * 0.8, y + 11.0, DRAGON_AT.y + 6.0); add_child(oeil); dragon.set_meta("oeil_g" if sx < 0 else "oeil_d", oeil)

func _hud() -> void:
	hud = VitrineHud.new(); hud.name = "Hud"; add_child(hud); hud.heros = heros

# ------------------------------------------------------------------ quête et dialogues (démonstration, non canonique)
func set_etape(e: int) -> void:
	etape = e
	hud.objectif = ["Parler au garde Aldric, près du feu de camp", "Rejoindre l'ancien sanctuaire, au nord", "Vaincre la bête", "Suivre le chemin jusqu'à la falaise",
		"Revenir voir Aldric", ""][e]

func dire(lignes: Array, fin := Callable()) -> void:
	_dialogue = lignes.duplicate(); _dialogue_fin = fin; heros.bloque = true; _suite()

func _suite() -> void:
	if _dialogue.is_empty():
		hud.dialogue_texte = ""; heros.bloque = false
		if _dialogue_fin.is_valid(): _dialogue_fin.call()
		return
	var l: Array = _dialogue.pop_front(); hud.dialogue_nom = l[0]; hud.dialogue_texte = l[1]

func interagir() -> void:
	if hud.dialogue_texte != "": _suite(); return
	if heros.global_position.distance_to(aldric.global_position) < 3.0:
		match etape:
			0: dire([["Garde Aldric", "Te voilà. La brume est plus épaisse que d'habitude, ce soir."],
					["Garde Aldric", "Quelque chose rôde autour de l'ancien sanctuaire, au nord. Les bûcherons n'y vont plus."],
					["Garde Aldric", "Va voir. Et si c'est ce que je crois, ne reste pas immobile : ça frappe fort, mais ça prévient avant."]], func(): set_etape(1))
			4: dire([["Garde Aldric", "Un dragon ? Si près de Brumeval…"], ["Garde Aldric", "Alors la brume n'était qu'un début. Rentrons prévenir l'Ancien."]], func(): set_etape(5); hud.fin = true)
			_: dire([["Garde Aldric", "Le sanctuaire est au nord. Suis les lanternes."]])

func _unhandled_input(e: InputEvent) -> void:
	if (e is InputEventKey and e.pressed and not e.echo and e.physical_keycode == KEY_E) or (e is InputEventJoypadButton and e.pressed and e.button_index == JOY_BUTTON_A):
		interagir()
	elif e is InputEventMouseButton and e.pressed and e.button_index == MOUSE_BUTTON_LEFT and hud.dialogue_texte != "":
		_suite()

func _on_attaque(centre: Vector3, rayon: float, degats: float) -> void:
	if loup and is_instance_valid(loup) and loup.visible and (loup.global_position + Vector3(0, 1.2, 0)).distance_to(centre) < rayon + 1.0:
		loup.blesser(degats, heros.global_position)

func _on_loup_mort() -> void:
	hud.vie_ennemi = -1.0; hud.message("La bête s'effondre."); set_etape(3)

func reveler_dragon() -> void:
	if _dragon_t >= 0.0: return
	_dragon_t = 0.0; hud.message("Sur l'éperon, quelque chose d'immense ouvre les yeux…", 5.0)

func _process(dt: float) -> void:
	_t += dt
	for i in feux.size(): feux[i].light_energy = feux[i].light_energy * 0.8 + (3.6 + sin(_t * 13.0 + i * 1.7) * 0.5 + sin(_t * 7.3 + i) * 0.35) * 0.2 * (1.2 if i == 0 else 1.0)
	var hp := heros.global_position; var h2 := Vector2(hp.x, hp.z)
	hud.invite = "[E] Parler à Aldric" if hp.distance_to(aldric.global_position) < 3.0 and hud.dialogue_texte == "" else ""
	if etape == 1 and h2.distance_to(SANCTUAIRE) < 9.0 and loup:
		loup.visible = true; loup.reveiller(); set_etape(2); hud.message("Un grognement dans la brume…"); hud.nom_ennemi = "Bête de la brume"
	if etape == 2 and loup and is_instance_valid(loup): hud.vie_ennemi = loup.pv / loup.pv_max
	if etape == 3 and h2.distance_to(FALAISE) < 8.0: reveler_dragon()
	if heros.mort: _relever()
	# dragon : respiration, yeux qui s'allument, puis envol
	if dragon:
		dragon.scale.y = dragon.scale.x * (1.0 + sin(_t * 0.9) * 0.008)
		if _dragon_t >= 0.0:
			_dragon_t += dt
			for k in ["oeil_g", "oeil_d"]: (dragon.get_meta(k) as OmniLight3D).light_energy = minf(8.0, _dragon_t * 4.0) if _dragon_t < 6.0 else 0.0
			if _dragon_t > 2.0 and _dragon_t < 3.2: _secousse = 0.5
			if _dragon_t > 3.0:
				var k := _dragon_t - 3.0
				dragon.position += Vector3(0, 3.5 + k * 2.0, -9.0 - k * 4.0) * dt
				dragon.rotation.x = lerpf(dragon.rotation.x, -0.25, dt)
			if _dragon_t > 9.0 and dragon.visible:
				dragon.visible = false; set_etape(4); hud.message("Le dragon disparaît vers le nord. Aldric doit savoir.")
	# secousse de caméra
	if _secousse > 0.0:
		_secousse = maxf(0.0, _secousse - dt)
		heros.cam.h_offset = randf_range(-1, 1) * _secousse * 0.15; heros.cam.v_offset = randf_range(-1, 1) * _secousse * 0.15
	else: heros.cam.h_offset = 0.0; heros.cam.v_offset = 0.0

func _relever() -> void:
	heros.mort = false; heros.pv = heros.pv_max; heros.endurance = 100.0
	var p := CAMP + Vector2(0, 4); heros.global_position = Vector3(p.x, hauteur(p.x, p.y) + 0.5, p.y); heros.velocity = Vector3.ZERO
	hud.message("Tu reprends connaissance près du feu.")
	if loup and is_instance_valid(loup) and etape == 2:
		loup.pv = loup.pv_max; loup.etat = VitrineLoupGarou.E.DORT; loup.visible = false
		var q := SANCTUAIRE + Vector2(-12, -14); loup.global_position = Vector3(q.x, hauteur(q.x, q.y) + 0.5, q.y); set_etape(1)
