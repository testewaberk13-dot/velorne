// Peau du personnage : teinte réglable, diffusion sous la surface, pores, lèvres et joues (masques UV de MakeHuman, CC0).
shader_type spatial;
render_mode diffuse_burley, specular_schlick_ggx;
uniform vec3 teint : source_color = vec3(0.78, 0.6, 0.5);
uniform vec3 levres : source_color = vec3(0.6, 0.32, 0.3);
uniform float rougeur = 0.25;
uniform float salete = 0.15;      // poussière, ambiance dark fantasy
uniform sampler2D masque_levres : hint_default_black;
uniform sampler2D masque_visage : hint_default_black;
uniform sampler2D bruit : repeat_enable;
uniform sampler2D bruit_n : hint_normal, repeat_enable;
void fragment() {
	float l = texture(masque_levres, UV).r;
	float v = texture(masque_visage, UV).r;
	float n = texture(bruit, UV * 18.0).r;
	float n2 = texture(bruit, UV * 3.0).r;
	vec3 c = teint * (0.92 + 0.16 * n);
	c = mix(c, c * vec3(1.08, 0.86, 0.84), rougeur * v * (0.6 + 0.4 * n2));
	c = mix(c, levres, l * 0.85);
	c = mix(c, c * vec3(0.7, 0.66, 0.6), salete * (1.0 - v) * n2);
	ALBEDO = c * 0.82;   // peau moins éclatante sous la lumière directe
	ROUGHNESS = mix(0.55, 0.35, l);
	SPECULAR = 0.4;
	SSS_STRENGTH = 0.3;
	NORMAL_MAP = texture(bruit_n, UV * 40.0).rgb; NORMAL_MAP_DEPTH = 0.25;
}
