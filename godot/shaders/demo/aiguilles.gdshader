// Branches de conifère en cartes : aiguilles fines sur une tige centrale, bords irréguliers, retombant au vent.
shader_type spatial;
render_mode cull_disabled, diffuse_burley;
uniform sampler2D n_fine : repeat_enable;
uniform vec3 col_a = vec3(0.018, 0.03, 0.02);
uniform vec3 col_b = vec3(0.05, 0.075, 0.04);
void vertex() {
	vec3 w = (MODEL_MATRIX * vec4(VERTEX, 1.0)).xyz;
	VERTEX.y += sin(TIME * 0.9 + w.x * 0.3 + w.z * 0.2) * 0.04 * UV.x;
}
void fragment() {
	vec2 uv = UV; float x = uv.x; float y = abs(uv.y - 0.5) * 2.0;
	float width = (1.0 - x) * 0.95 + 0.05;                       // la branche s'affine vers le bout
	float needles = abs(fract(x * 38.0 + y * 6.0) - 0.5) * 2.0;     // aiguilles obliques
	float edge = texture(n_fine, uv * vec2(3.0, 1.0)).r * 0.35;
	float stem = 1.0 - smoothstep(0.02, 0.05, y);
	float a = max(stem, step(y, width - edge) * step(needles, 0.55));
	if (a < 0.5) discard;
	ALBEDO = mix(col_a, col_b, texture(n_fine, uv * 4.0).r) * (0.7 + 0.3 * x);
	ROUGHNESS = 0.85; BACKLIGHT = vec3(0.05, 0.08, 0.03);
}
