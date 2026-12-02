// Roche : déformation du maillage par le bruit, matière triplanaire avec lichen.
shader_type spatial;
uniform sampler2D n_fine : repeat_enable;
uniform sampler2D n_normal : hint_normal, repeat_enable;
varying vec3 wpos; varying vec3 wn;
void vertex() {
	vec3 w = (MODEL_MATRIX * vec4(VERTEX, 1.0)).xyz;
	float d = texture(n_fine, w.xz * 0.35 + w.y * 0.2).r;
	VERTEX += NORMAL * (d - 0.5) * 0.55;
	wpos = (MODEL_MATRIX * vec4(VERTEX, 1.0)).xyz; wn = normalize((MODEL_MATRIX * vec4(NORMAL, 0.0)).xyz);
}
void fragment() {
	vec3 b = pow(abs(wn), vec3(4.0)); b /= (b.x + b.y + b.z);
	float g = texture(n_fine, wpos.yz * 0.8).r * b.x + texture(n_fine, wpos.xz * 0.8).r * b.y + texture(n_fine, wpos.xy * 0.8).r * b.z;
	vec3 c = mix(vec3(0.04, 0.04, 0.042), vec3(0.1, 0.098, 0.092), g);
	float lichen = smoothstep(0.55, 0.85, wn.y) * smoothstep(0.45, 0.7, texture(n_fine, wpos.xz * 0.5 + 9.0).r);
	c = mix(c, vec3(0.08, 0.1, 0.05), lichen);
	ALBEDO = c; ROUGHNESS = 0.9;
	NORMAL_MAP = texture(n_normal, wpos.xz * 0.9 + wpos.y * 0.3).rgb; NORMAL_MAP_DEPTH = 2.0;
}
