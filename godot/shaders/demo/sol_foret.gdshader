// Sol de forêt dark fantasy : mousse, terre, feuilles mortes, cailloux, chemin de terre battue (procédural, sans texture).
shader_type spatial;
render_mode diffuse_burley, specular_schlick_ggx;
uniform sampler2D n_big : repeat_enable;
uniform sampler2D n_fine : repeat_enable;
uniform sampler2D n_normal : hint_normal, repeat_enable;
uniform float height_k = 2.2;
uniform vec2 path_a = vec2(-60.0, 8.0);
uniform vec2 path_b = vec2(60.0, -6.0);
varying vec3 wpos;
varying float pathm;
float path_mask(vec2 p) {
	vec2 ab = path_b - path_a; float t = clamp(dot(p - path_a, ab) / dot(ab, ab), 0.0, 1.0);
	vec2 q = path_a + ab * t; q.y += sin(p.x * 0.08) * 5.0;
	return 1.0 - smoothstep(1.4, 3.2, length(p - q));
}
void vertex() {
	vec3 w = (MODEL_MATRIX * vec4(VERTEX, 1.0)).xyz;
	float h = (texture(n_big, w.xz * 0.006).r - 0.5) * height_k * 4.0 + (texture(n_fine, w.xz * 0.05).r - 0.5) * 0.35;
	float pm = path_mask(w.xz);
	VERTEX.y += h * (1.0 - pm * 0.7) - pm * 0.12;
	wpos = (MODEL_MATRIX * vec4(VERTEX, 1.0)).xyz; pathm = pm;
}
void fragment() {
	vec2 p = wpos.xz;
	float big = texture(n_big, p * 0.02).r;
	float fine = texture(n_fine, p * 0.35).r;
	float micro = texture(n_fine, p * 1.7).r;
	vec3 moss = mix(vec3(0.025, 0.04, 0.018), vec3(0.055, 0.075, 0.03), fine);
	vec3 dirt = mix(vec3(0.035, 0.028, 0.022), vec3(0.065, 0.05, 0.035), micro);
	vec3 leaves = mix(vec3(0.06, 0.035, 0.018), vec3(0.11, 0.065, 0.03), micro);
	vec3 stone = mix(vec3(0.12, 0.12, 0.115), vec3(0.2, 0.2, 0.19), micro);
	float leaf_m = smoothstep(0.45, 0.7, texture(n_big, p * 0.07 + 3.1).r);
	float stone_m = smoothstep(0.72, 0.8, texture(n_fine, p * 0.22 + 7.0).r);
	vec3 c = mix(moss, dirt, smoothstep(0.35, 0.65, big));
	c = mix(c, leaves, leaf_m * 0.75);
	c = mix(c, dirt * 1.15, pathm);
	c = mix(c, stone, stone_m * (0.5 + pathm * 0.5));
	ALBEDO = c * (0.8 + 0.4 * micro);
	ROUGHNESS = mix(0.95, 0.75, stone_m);
	NORMAL_MAP = texture(n_normal, p * 0.6).rgb;
	NORMAL_MAP_DEPTH = 1.4;
	AO = 0.6 + 0.4 * fine;
}
