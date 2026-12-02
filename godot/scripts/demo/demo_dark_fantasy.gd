## Démo visuelle « dark fantasy » (créateur, 02/12/2026) : une clairière de forêt sombre, entièrement procédurale
## (aucun asset externe), pour juger du rendu possible sous Godot 4 (Forward+ : brume volumétrique, éclairage global,
## ombres, lueur, étalonnage). Références : Bellatores (forêt brumeuse, dragon dans la brume, mage à la lueur bleue).
## Ce n'est pas le jeu : scène autonome, rien du jeu n'est modifié.
class_name DemoDarkFantasy
extends Node3D

var rng := RandomNumberGenerator.new()
var n_big: NoiseTexture2D
var n_fine: NoiseTexture2D
var n_normal: NoiseTexture2D
var sol_mat: ShaderMaterial
var bark_mat: ShaderMaterial
var rock_mat: ShaderMaterial
var grass_mat: ShaderMaterial
var cam: Camera3D
var fires: Array[OmniLight3D] = []
var _t := 0.0
var galerie := false   # mode galerie : sol, ciel et lumière seulement
const HK := 0.8   # relief (doit suivre height_k du shader du sol)

func _ready() -> void:
	rng.seed = 6661
	_noises(); _env(); _ground()
	if galerie: return
	_trees(); _rocks(); _grass(); _ruins(); _fires(); _figures(); _dragon(); _dust()
	cam = Camera3D.new(); cam.fov = 58; cam.far = 400; add_child(cam); cam.current = true
	shot(0)

func _tex(freq: float, oct: int, normal := false, seed := 1) -> NoiseTexture2D:
	var n := FastNoiseLite.new(); n.seed = seed; n.frequency = freq; n.fractal_octaves = oct; n.noise_type = FastNoiseLite.TYPE_SIMPLEX_SMOOTH
	var t := NoiseTexture2D.new(); t.width = 512; t.height = 512; t.seamless = true; t.noise = n
	if normal: t.as_normal_map = true; t.bump_strength = 6.0
	return t

func _noises() -> void:
	n_big = _tex(0.004, 5, false, 3); n_fine = _tex(0.02, 6, false, 7); n_normal = _tex(0.03, 6, true, 11)
	sol_mat = _sm("res://shaders/demo/sol_foret.gdshader"); bark_mat = _sm("res://shaders/demo/ecorce.gdshader")
	rock_mat = _sm("res://shaders/demo/roche.gdshader"); grass_mat = _sm("res://shaders/demo/herbe.gdshader")

func _sm(path: String) -> ShaderMaterial:
	var m := ShaderMaterial.new(); m.shader = load(path)
	m.set_shader_parameter("n_big", n_big); m.set_shader_parameter("n_fine", n_fine); m.set_shader_parameter("n_normal", n_normal)
	return m

func ground_h(x: float, z: float) -> float:
	# même relief que le shader (approximation CPU pour poser les objets)
	var img_b := n_big.get_image(); var img_f := n_fine.get_image()
	if img_b == null or img_f == null: return 0.0
	var b := img_b.get_pixel(posmod(int(x * 0.006 * 512), 512), posmod(int(z * 0.006 * 512), 512)).r
	var f := img_f.get_pixel(posmod(int(x * 0.05 * 512), 512), posmod(int(z * 0.05 * 512), 512)).r
	return (b - 0.5) * HK * 4.0 + (f - 0.5) * 0.35

func _env() -> void:
	var we := WorldEnvironment.new(); var e := Environment.new(); we.environment = e; add_child(we)
	var sky := Sky.new(); var sm := ProceduralSkyMaterial.new()
	sm.sky_top_color = Color(0.16, 0.2, 0.24); sm.sky_horizon_color = Color(0.42, 0.45, 0.46)
	sm.ground_horizon_color = Color(0.2, 0.21, 0.2); sm.ground_bottom_color = Color(0.05, 0.05, 0.05)
	sm.sun_angle_max = 20.0; sm.sky_energy_multiplier = 0.9
	sky.sky_material = sm; e.sky = sky; e.background_mode = Environment.BG_SKY
	e.ambient_light_source = Environment.AMBIENT_SOURCE_SKY; e.ambient_light_energy = 0.55
	e.tonemap_mode = Environment.TONE_MAPPER_ACES; e.tonemap_exposure = 1.05; e.tonemap_white = 6.0
	e.glow_enabled = true; e.glow_intensity = 0.7; e.glow_bloom = 0.08; e.glow_hdr_threshold = 1.2
	e.ssao_enabled = true; e.ssao_radius = 1.6; e.ssao_intensity = 2.2
	e.ssil_enabled = true
	e.sdfgi_enabled = true; e.sdfgi_use_occlusion = true; e.sdfgi_energy = 1.2
	e.volumetric_fog_enabled = true; e.volumetric_fog_density = 0.028; e.volumetric_fog_albedo = Color(0.72, 0.76, 0.74)
	e.volumetric_fog_anisotropy = 0.6; e.volumetric_fog_length = 90.0; e.volumetric_fog_ambient_inject = 0.35
	e.fog_enabled = true; e.fog_light_color = Color(0.32, 0.36, 0.36); e.fog_density = 0.006; e.fog_aerial_perspective = 0.4
	e.adjustment_enabled = true; e.adjustment_saturation = 0.78; e.adjustment_contrast = 1.12
	var sun := DirectionalLight3D.new(); sun.rotation_degrees = Vector3(-28, -38, 0); sun.light_energy = 2.4
	sun.light_color = Color(1.0, 0.9, 0.75); sun.shadow_enabled = true; sun.light_volumetric_fog_energy = 3.5
	sun.directional_shadow_max_distance = 120.0; add_child(sun)

func _ground() -> void:
	sol_mat.set_shader_parameter("height_k", HK)
	var pm := PlaneMesh.new(); pm.size = Vector2(160, 160); pm.subdivide_width = 320; pm.subdivide_depth = 320
	var mi := MeshInstance3D.new(); mi.mesh = pm; mi.material_override = sol_mat; add_child(mi)

## Arbre : tronc effilé et branches récursives (arbres morts et chênes tordus), maillé en un seul morceau.
func _tree_mesh(height: float, dead: bool) -> ArrayMesh:
	var st := SurfaceTool.new(); st.begin(Mesh.PRIMITIVE_TRIANGLES)
	_branch(st, Vector3.ZERO, Vector3.UP, height, height * 0.035, 0, dead)
	st.generate_normals(); return st.commit()

func _branch(st: SurfaceTool, base: Vector3, dir: Vector3, length: float, r: float, depth: int, dead: bool) -> void:
	var segs := 4
	var p := base; var d := dir
	for i in segs:
		var nd := (d + Vector3(rng.randf_range(-0.18, 0.18), 0.0, rng.randf_range(-0.18, 0.18)) * (1.0 + depth * 0.5)).normalized()
		if depth > 0: nd = (nd + Vector3(0, 0.15 if not dead else -0.05, 0)).normalized()
		var q := p + nd * length / segs
		var r0 := r * (1.0 - float(i) / segs * 0.55); var r1 := r * (1.0 - float(i + 1) / segs * 0.55)
		_cyl(st, p, q, r0, r1)
		# départs de branches
		if depth < 3 and i >= (2 if depth == 0 else 1) and rng.randf() < (0.75 if depth == 0 else 0.55):
			for k in (2 if depth == 0 else 1):
				var side := Vector3(rng.randf_range(-1, 1), rng.randf_range(0.1, 0.7), rng.randf_range(-1, 1)).normalized()
				_branch(st, q, (nd * 0.4 + side).normalized(), length * rng.randf_range(0.35, 0.55), r1 * 0.6, depth + 1, dead)
		p = q; d = nd

func _cyl(st: SurfaceTool, a: Vector3, b: Vector3, ra: float, rb: float) -> void:
	var ax := (b - a).normalized()
	var u := ax.cross(Vector3.RIGHT if absf(ax.dot(Vector3.RIGHT)) < 0.9 else Vector3.FORWARD).normalized(); var v := ax.cross(u)
	var n := 7
	for i in n:
		var a0 := TAU * i / n; var a1 := TAU * (i + 1) / n
		var p0 := a + (u * cos(a0) + v * sin(a0)) * ra; var p1 := a + (u * cos(a1) + v * sin(a1)) * ra
		var q0 := b + (u * cos(a0) + v * sin(a0)) * rb; var q1 := b + (u * cos(a1) + v * sin(a1)) * rb
		for vert in [p0, q1, q0, p0, p1, q1]: st.add_vertex(vert)

## Conifère : tronc + étages de branches en cartes d'aiguilles (shader alpha), plus réaliste que des cônes.
var needle_mat: ShaderMaterial
var _branch_mm := {}   # une seule MultiMesh pour toutes les branches
var _branch_xf: Array[Transform3D] = []
func _conifer(at: Vector3, h: float) -> void:
	var trunk := MeshInstance3D.new(); var cm := CylinderMesh.new(); cm.top_radius = 0.04; cm.bottom_radius = 0.28 * h / 14.0; cm.height = h
	trunk.mesh = cm; trunk.material_override = bark_mat; trunk.position = at + Vector3(0, h * 0.5, 0); add_child(trunk)
	var tiers := int(h * 2.2)
	for i in tiers:
		var t := float(i) / tiers
		var y := h * (0.18 + t * 0.8); var reach := lerpf(3.2, 0.5, t) * h / 16.0
		var n := 6 + int((1.0 - t) * 5)
		for k in n:
			var a := TAU * k / n + rng.randf() * 0.6
			var droop := -0.35 - t * 0.1 + rng.randf_range(-0.1, 0.1)
			var b := Basis(Vector3.UP, a) * Basis(Vector3.FORWARD, droop)
			b = b.scaled(Vector3(reach, reach * 0.55, 1.0))
			_branch_xf.append(Transform3D(b, at + Vector3(0, y, 0)))
			# seconde carte croisée (rotation autour de la branche) : volume vu de côté
			var b2 := Basis(Vector3.UP, a) * Basis(Vector3.FORWARD, droop) * Basis(Vector3.RIGHT, PI * 0.5)
			_branch_xf.append(Transform3D(b2.scaled(Vector3(reach, 1.0, reach * 0.4)), at + Vector3(0, y, 0)))

func _flush_branches() -> void:
	needle_mat = _sm("res://shaders/demo/aiguilles.gdshader")
	var q := QuadMesh.new(); q.size = Vector2(1.0, 1.0); q.center_offset = Vector3(0.5, 0, 0); q.orientation = PlaneMesh.FACE_Y
	var mm := MultiMesh.new(); mm.transform_format = MultiMesh.TRANSFORM_3D; mm.mesh = q; mm.instance_count = _branch_xf.size()
	for i in _branch_xf.size(): mm.set_instance_transform(i, _branch_xf[i])
	var mmi := MultiMeshInstance3D.new(); mmi.multimesh = mm; mmi.material_override = needle_mat; add_child(mmi)

func _trees() -> void:
	var dead_meshes: Array[ArrayMesh] = []
	for i in 6: dead_meshes.append(_tree_mesh(rng.randf_range(9.0, 15.0), true))
	for i in 190:
		var x := rng.randf_range(-70, 70); var z := rng.randf_range(-70, 70)
		if absf(z - (x * -0.116 + sin(x * 0.08) * 5.0)) < 6.0 and absf(x) < 60: continue   # le chemin reste libre
		if Vector2(x, z).distance_to(Vector2(2, 2)) < 9.0: continue   # clairière
		if absf(x - 2.0) < 7.0 and z < 0 and z > -60: continue   # trouée vers le dragon
		var y := ground_h(x, z) - 0.3
		if rng.randf() < 0.45:
			var mi := MeshInstance3D.new(); mi.mesh = dead_meshes[i % dead_meshes.size()]; mi.material_override = bark_mat
			mi.position = Vector3(x, y, z); mi.rotation.y = rng.randf() * TAU; var s := rng.randf_range(0.8, 1.4); mi.scale = Vector3(s, s, s); add_child(mi)
		else: _conifer(Vector3(x, y, z), rng.randf_range(12.0, 22.0))
	_flush_branches()

func _rocks() -> void:
	for i in 70:
		var x := rng.randf_range(-60, 60); var z := rng.randf_range(-60, 60)
		var mi := MeshInstance3D.new(); var sp := SphereMesh.new(); sp.radial_segments = 24; sp.rings = 12
		var s := rng.randf_range(0.3, 2.2) * (1.0 if rng.randf() < 0.85 else 2.2)
		sp.radius = s; sp.height = s * rng.randf_range(1.0, 1.6); mi.mesh = sp; mi.material_override = rock_mat
		mi.position = Vector3(x, ground_h(x, z) - s * 0.35, z); mi.rotation = Vector3(rng.randf(), rng.randf() * TAU, rng.randf()) ; add_child(mi)

func _grass() -> void:
	var q := QuadMesh.new(); q.size = Vector2(1.1, 0.7); q.center_offset = Vector3(0, 0.35, 0)
	var mm := MultiMesh.new(); mm.transform_format = MultiMesh.TRANSFORM_3D; mm.mesh = q; mm.instance_count = 22000
	for i in mm.instance_count:
		var x := rng.randf_range(-45, 45); var z := rng.randf_range(-45, 45)
		var s := rng.randf_range(0.6, 1.5)
		var b := Basis(Vector3.UP, rng.randf() * TAU).scaled(Vector3(s, s * rng.randf_range(0.7, 1.5), s))
		mm.set_instance_transform(i, Transform3D(b, Vector3(x, ground_h(x, z) - 0.05, z)))
	var mmi := MultiMeshInstance3D.new(); mmi.multimesh = mm; mmi.material_override = grass_mat; mmi.cast_shadow = GeometryInstance3D.SHADOW_CASTING_SETTING_OFF; add_child(mmi)

## Ruines : arche de pierre effondrée et colonnes (décor dark fantasy).
func _ruins() -> void:
	var base := Vector3(-8, 0, -10)
	for k in 5:
		var x := base.x + k * 2.6; var z := base.z + sin(k) * 0.8
		var h := rng.randf_range(1.5, 5.5) if k != 2 else 6.0
		var c := MeshInstance3D.new(); var bm := BoxMesh.new(); bm.size = Vector3(1.1, h, 1.1); c.mesh = bm; c.material_override = rock_mat
		c.position = Vector3(x, ground_h(x, z) + h * 0.5 - 0.3, z); c.rotation.z = rng.randf_range(-0.08, 0.08); add_child(c)
	var lin := MeshInstance3D.new(); var lb := BoxMesh.new(); lb.size = Vector3(6.5, 0.9, 1.2); lin.mesh = lb; lin.material_override = rock_mat
	lin.position = base + Vector3(3.9, ground_h(base.x + 3.9, base.z) + 6.2, 0.2); lin.rotation.z = 0.12; add_child(lin)

func _fires() -> void:
	for p in [Vector3(4, 0, 6), Vector3(-3, 0, 9), Vector3(10, 0, -2), Vector3(-14, 0, 4)]:
		var y := ground_h(p.x, p.z)
		var pole := MeshInstance3D.new(); var cm := CylinderMesh.new(); cm.top_radius = 0.06; cm.bottom_radius = 0.08; cm.height = 1.6
		pole.mesh = cm; pole.material_override = bark_mat; pole.position = Vector3(p.x, y + 0.8, p.z); add_child(pole)
		var fl := OmniLight3D.new(); fl.light_color = Color(1.0, 0.55, 0.2); fl.light_energy = 3.5; fl.omni_range = 9.0
		fl.shadow_enabled = true; fl.light_volumetric_fog_energy = 2.0; fl.position = Vector3(p.x, y + 1.85, p.z); add_child(fl); fires.append(fl)
		var flame := GPUParticles3D.new(); flame.amount = 60; flame.lifetime = 0.8; flame.position = Vector3(p.x, y + 1.65, p.z)
		var pp := ParticleProcessMaterial.new(); pp.direction = Vector3.UP; pp.spread = 12; pp.initial_velocity_min = 0.6; pp.initial_velocity_max = 1.4
		pp.gravity = Vector3(0, 1.0, 0); pp.scale_min = 0.5; pp.scale_max = 1.0
		var grad := Gradient.new(); grad.set_color(0, Color(1.0, 0.85, 0.4, 1)); grad.set_color(1, Color(0.8, 0.15, 0.02, 0)); var gt := GradientTexture1D.new(); gt.gradient = grad
		pp.color_ramp = gt; flame.process_material = pp
		var dm := QuadMesh.new(); dm.size = Vector2(0.22, 0.22); var fm := StandardMaterial3D.new(); fm.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
		fm.albedo_texture = _soft_tex()
		fm.billboard_mode = BaseMaterial3D.BILLBOARD_PARTICLES; fm.vertex_color_use_as_albedo = true; fm.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA
		fm.blend_mode = BaseMaterial3D.BLEND_MODE_ADD; dm.material = fm; flame.draw_pass_1 = dm; add_child(flame)

## Silhouettes : un mage encapuchonné au bâton lumineux et des guerriers (formes simples, lisibles dans la brume).
func _figures() -> void:
	var cloth := StandardMaterial3D.new(); cloth.albedo_color = Color(0.05, 0.06, 0.09); cloth.roughness = 0.9
	var metal := StandardMaterial3D.new(); metal.albedo_color = Color(0.35, 0.35, 0.37); metal.metallic = 0.9; metal.roughness = 0.35
	var spots := [[Vector3(1, 0, 3), true]]
	for s in spots:
		var p: Vector3 = s[0]; var n := Node3D.new(); n.position = Vector3(p.x, ground_h(p.x, p.z), p.z); add_child(n)
		var robe := MeshInstance3D.new(); var cm := CylinderMesh.new(); cm.top_radius = 0.22; cm.bottom_radius = 0.5; cm.height = 1.5
		robe.mesh = cm; robe.material_override = cloth if s[1] else metal; robe.position.y = 0.75; n.add_child(robe)
		var hood := MeshInstance3D.new(); var sp := SphereMesh.new(); sp.radius = 0.22; sp.height = 0.5; hood.mesh = sp; hood.material_override = cloth; hood.position.y = 1.68; n.add_child(hood)
		if s[1]:
			var staff := MeshInstance3D.new(); var sc := CylinderMesh.new(); sc.top_radius = 0.03; sc.bottom_radius = 0.035; sc.height = 1.9
			staff.mesh = sc; staff.material_override = cloth; staff.position = Vector3(0.45, 0.95, 0); n.add_child(staff)
			var orb := MeshInstance3D.new(); var om := SphereMesh.new(); om.radius = 0.12; om.height = 0.24; orb.mesh = om
			var gm := StandardMaterial3D.new(); gm.emission_enabled = true; gm.emission = Color(0.4, 0.7, 1.0); gm.emission_energy_multiplier = 8.0; gm.albedo_color = Color(0.6, 0.85, 1.0)
			orb.material_override = gm; orb.position = Vector3(0.45, 1.95, 0); n.add_child(orb)
			var ol := OmniLight3D.new(); ol.light_color = Color(0.45, 0.7, 1.0); ol.light_energy = 2.5; ol.omni_range = 6.0; ol.light_volumetric_fog_energy = 3.0
			ol.position = orb.position; n.add_child(ol)
		else:
			var sw := MeshInstance3D.new(); var bm := BoxMesh.new(); bm.size = Vector3(0.06, 1.1, 0.12); sw.mesh = bm; sw.material_override = metal
			sw.position = Vector3(0.4, 1.0, 0.1); sw.rotation.z = -0.4; n.add_child(sw)

## Le dragon dans la brume (silhouette, œil rouge), comme la 1re image de référence.
func _dragon() -> void:
	var d := DragonModel.new().build(Color(0.03, 0.03, 0.035), 8.0); d.position = Vector3(3, ground_h(3, -52) + 4.0, -52); d.rotation.y = PI * 0.85; add_child(d)
	var eye := OmniLight3D.new(); eye.light_color = Color(1, 0.15, 0.1); eye.light_energy = 6.0; eye.omni_range = 6.0; eye.light_volumetric_fog_energy = 4.0
	eye.light_energy = 14.0; eye.omni_range = 9.0
	eye.position = d.position + Vector3(0, 9.6, -14.5).rotated(Vector3.UP, d.rotation.y); add_child(eye)

func _soft_tex() -> GradientTexture2D:
	var g := Gradient.new(); g.set_color(0, Color(1, 1, 1, 1)); g.set_color(1, Color(1, 1, 1, 0))
	var t := GradientTexture2D.new(); t.gradient = g; t.fill = GradientTexture2D.FILL_RADIAL; t.fill_from = Vector2(0.5, 0.5); t.fill_to = Vector2(1.0, 0.5); t.width = 64; t.height = 64
	return t

func _dust() -> void:
	var p := GPUParticles3D.new(); p.amount = 900; p.lifetime = 12.0; p.preprocess = 12.0; p.visibility_aabb = AABB(Vector3(-30, -2, -30), Vector3(60, 14, 60))
	var pm := ParticleProcessMaterial.new(); pm.emission_shape = ParticleProcessMaterial.EMISSION_SHAPE_BOX; pm.emission_box_extents = Vector3(28, 5, 28)
	pm.gravity = Vector3(0, -0.02, 0); pm.initial_velocity_min = 0.02; pm.initial_velocity_max = 0.12; pm.scale_min = 0.02; pm.scale_max = 0.05
	p.process_material = pm; p.position = Vector3(0, 4, 0)
	pm.scale_min = 1.0; pm.scale_max = 1.0
	var q := QuadMesh.new(); q.size = Vector2(0.035, 0.035); var m := StandardMaterial3D.new(); m.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	m.billboard_mode = BaseMaterial3D.BILLBOARD_PARTICLES; m.albedo_color = Color(1.0, 0.85, 0.6, 0.6); m.albedo_texture = _soft_tex(); m.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA; m.blend_mode = BaseMaterial3D.BLEND_MODE_ADD
	q.material = m; p.draw_pass_1 = q; add_child(p)

const SHOTS := [
	[Vector3(-1.5, 2.2, 10.5), Vector3(3, 2.4, -20)],     # derrière le mage, vers le dragon dans la brume
	[Vector3(-22, 3.0, 12), Vector3(6, 2.0, -2)],         # le chemin dans la forêt
	[Vector3(4, 1.4, 9), Vector3(-6, 3.0, -10)],          # ruines et feux
	[Vector3(18, 9.0, 22), Vector3(0, 0, 0)],             # vue haute de la clairière
]
func shot(i: int) -> void:
	var s: Array = SHOTS[i % SHOTS.size()]
	cam.position = s[0]; cam.position.y += ground_h(s[0].x, s[0].z); cam.look_at(s[1] + Vector3(0, ground_h(s[1].x, s[1].z), 0))

func _process(dt: float) -> void:
	_t += dt
	for i in fires.size(): fires[i].light_energy = 3.2 + sin(_t * 13.0 + i * 1.7) * 0.4 + sin(_t * 7.3 + i) * 0.3
