// Œil : sclère, iris coloré à rayons, pupille, reflet (UV de l'œil MakeHuman centrées).
shader_type spatial;
uniform vec3 iris : source_color = vec3(0.25, 0.4, 0.5);
// les deux yeux ont chacun un petit îlot dans l'atlas UV du corps MakeHuman : centre de l'iris de chaque îlot
uniform vec2 centre_g = vec2(0.7663, 0.0497);
uniform vec2 centre_d = vec2(0.8071, 0.0497);
uniform float rayon = 0.0021;
void fragment() {
	vec2 centre = UV.x < 0.787 ? centre_g : centre_d;
	vec2 d = UV - centre; float r = length(d) / rayon; float a = atan(d.y, d.x);
	vec3 sclere = vec3(0.86, 0.84, 0.8) - vec3(0.0, 0.08, 0.08) * smoothstep(1.6, 2.6, r);
	vec3 ir = iris * (0.65 + 0.35 * sin(a * 40.0) * 0.5 + 0.35 * (1.0 - r));
	vec3 c = mix(ir, sclere, smoothstep(0.92, 1.02, r));
	c = mix(vec3(0.01), c, smoothstep(0.32, 0.38, r));
	ALBEDO = c; ROUGHNESS = 0.08; SPECULAR = 0.9; CLEARCOAT = 1.0; CLEARCOAT_ROUGHNESS = 0.05;
}
