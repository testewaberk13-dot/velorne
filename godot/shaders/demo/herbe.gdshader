// Touffes d'herbe et fougères en cartes alpha, ondulation au vent.
shader_type spatial;
render_mode cull_disabled, diffuse_burley;
uniform sampler2D n_fine : repeat_enable;
uniform vec3 col_a = vec3(0.035, 0.045, 0.02);
uniform vec3 col_b = vec3(0.13, 0.12, 0.05);
void vertex() {
	vec3 w = (MODEL_MATRIX * vec4(VERTEX, 1.0)).xyz;
	VERTEX.x += sin(TIME * 1.3 + w.x * 0.7 + w.z * 0.4) * 0.08 * (1.0 - UV.y);
	NORMAL = vec3(0.0, 1.0, 0.0);
}
void fragment() {
	// brins : bandes verticales effilées
	float x = UV.x * 16.0; float blade = abs(fract(x) - 0.5) * 2.0;
	float h = texture(n_fine, vec2(floor(x) * 0.137, 0.3)).r;
	float t = 1.0 - UV.y;
	float alpha = step(blade, (1.0 - t / max(h, 0.3)) * 0.45);
	if (alpha < 0.5) discard;
	ALBEDO = mix(col_a, col_b, t * 0.8 + h * 0.3);
	ROUGHNESS = 0.9; BACKLIGHT = vec3(0.15, 0.18, 0.05);
}
