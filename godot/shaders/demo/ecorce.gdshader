// Écorce sombre et rugueuse (bruit étiré verticalement), mousse sur la face nord.
shader_type spatial;
uniform sampler2D n_fine : repeat_enable;
uniform sampler2D n_normal : hint_normal, repeat_enable;
uniform vec3 tint = vec3(0.03, 0.024, 0.02);
varying vec3 wpos; varying vec3 wnorm;
void vertex() { wpos = (MODEL_MATRIX * vec4(VERTEX, 1.0)).xyz; wnorm = normalize((MODEL_MATRIX * vec4(NORMAL, 0.0)).xyz); }
void fragment() {
	vec2 uv = vec2(atan(wnorm.x, wnorm.z) * 0.6 + wpos.x * 0.3, wpos.y * 0.25);
	float g = texture(n_fine, uv * vec2(3.0, 0.4)).r;
	float m = texture(n_fine, uv * 1.3 + 4.0).r;
	vec3 c = tint * (0.6 + 0.8 * g);
	float moss = smoothstep(0.2, 0.8, -wnorm.z) * smoothstep(0.5, 0.75, m) * (1.0 - smoothstep(1.0, 5.0, wpos.y));
	c = mix(c, vec3(0.05, 0.08, 0.03), moss);
	ALBEDO = c; ROUGHNESS = 0.95;
	NORMAL_MAP = texture(n_normal, uv * vec2(4.0, 0.6)).rgb; NORMAL_MAP_DEPTH = 2.5;
}
