## Matériaux de la Phase 1 — style « stylisé 3D HD » provisoire (aplats, rim light, émissifs pour la magie).
class_name P1Mats
extends RefCounted

static var _cache := {}

## Rendu factice (--headless : tests GUT) : Label3D y produit des erreurs internes de Godot 4.3
## (« Parameter "m" is null ») sans rapport avec la scène, comme CPUParticles3D ; on n'en crée donc pas dans ce mode.
static func headless() -> bool:
	return DisplayServer.get_name() == "headless"

static func flat(col: Color, rough := 0.85, rim := 0.25) -> StandardMaterial3D:
	var key := "f%s%.2f%.2f" % [col.to_html(), rough, rim]
	if _cache.has(key): return _cache[key]
	var m := StandardMaterial3D.new()
	m.albedo_color = col; m.roughness = rough
	m.rim_enabled = rim > 0.0; m.rim = rim; m.rim_tint = 0.4
	_cache[key] = m
	return m

static func glow(col: Color, energy := 2.0, alpha := 1.0) -> StandardMaterial3D:
	var key := "g%s%.2f%.2f" % [col.to_html(), energy, alpha]
	if _cache.has(key): return _cache[key]
	var m := StandardMaterial3D.new()
	m.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	m.albedo_color = Color(col.r, col.g, col.b, alpha)
	m.emission_enabled = true; m.emission = col; m.emission_energy_multiplier = energy
	if alpha < 1.0:
		m.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA
		m.cull_mode = BaseMaterial3D.CULL_DISABLED
	_cache[key] = m
	return m

static func mesh(m: Mesh, mat: Material, at := Vector3.ZERO) -> MeshInstance3D:
	var mi := MeshInstance3D.new(); mi.mesh = m; mi.material_override = mat; mi.position = at
	return mi

static func sphere(r: float, mat: Material, at := Vector3.ZERO) -> MeshInstance3D:
	var s := SphereMesh.new(); s.radius = r; s.height = r * 2.0; s.radial_segments = 16; s.rings = 8
	return mesh(s, mat, at)

static func box(size: Vector3, mat: Material, at := Vector3.ZERO) -> MeshInstance3D:
	var b := BoxMesh.new(); b.size = size
	return mesh(b, mat, at)

static func cyl(r: float, h: float, mat: Material, at := Vector3.ZERO, top := -1.0) -> MeshInstance3D:
	var c := CylinderMesh.new(); c.bottom_radius = r; c.top_radius = r if top < 0.0 else top; c.height = h; c.radial_segments = 20
	return mesh(c, mat, at)
