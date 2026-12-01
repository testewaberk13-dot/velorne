## Niveaux de qualité graphique de la Phase 1 (P1-13) : « performance » (mode mobile), « standard », « qualité ».
## Agit sur les ombres, le brouillard, le glow, la distance d'ombre, les lumières et particules des effets,
## l'échelle de rendu 3D et l'anticrénelage.
class_name P1Quality
extends RefCounted

const LEVELS := ["performance", "standard", "qualite"]

static func apply(w: Phase1World, level: String) -> void:
	w.quality = level
	var env: WorldEnvironment = w.find_children("*", "WorldEnvironment", true, false)[0]
	var sun: DirectionalLight3D = w.find_children("*", "DirectionalLight3D", true, false)[0]
	var vp := w.get_viewport()
	match level:
		"performance":
			sun.shadow_enabled = false
			env.environment.fog_enabled = false; env.environment.glow_enabled = false
			vp.scaling_3d_scale = 0.75; vp.msaa_3d = Viewport.MSAA_DISABLED
			w.bridge.vfx.max_lights = 2; w.bridge.vfx.particles_k = 0.35
		"standard":
			sun.shadow_enabled = true; sun.directional_shadow_max_distance = 45.0
			env.environment.fog_enabled = true; env.environment.glow_enabled = true
			vp.scaling_3d_scale = 1.0; vp.msaa_3d = Viewport.MSAA_DISABLED
			w.bridge.vfx.max_lights = 6; w.bridge.vfx.particles_k = 1.0
		"qualite":
			sun.shadow_enabled = true; sun.directional_shadow_max_distance = 80.0
			env.environment.fog_enabled = true; env.environment.glow_enabled = true
			vp.scaling_3d_scale = 1.0; vp.msaa_3d = Viewport.MSAA_2X
			w.bridge.vfx.max_lights = 12; w.bridge.vfx.particles_k = 1.0
