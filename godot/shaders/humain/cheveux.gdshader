// Cheveux courts / rasés sur la coque de la tête (helper-hair de MakeHuman) : mèches, reflet anisotrope.
shader_type spatial;
render_mode cull_disabled;
uniform vec3 couleur : source_color = vec3(0.12, 0.08, 0.05);
uniform sampler2D bruit : repeat_enable;
uniform float densite = 0.9;
void fragment() {
	float m = texture(bruit, vec2(UV.x * 60.0, UV.y * 6.0)).r;
	float m2 = texture(bruit, UV * 9.0).r;
	if (m2 > densite + 0.25) discard;
	ALBEDO = couleur * (0.55 + 0.9 * m);
	ROUGHNESS = 0.45; SPECULAR = 0.35;
	ANISOTROPY = 0.7; ANISOTROPY_FLOW = vec2(0.0, 1.0);
}
