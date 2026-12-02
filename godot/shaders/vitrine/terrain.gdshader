// Sol de la zone vitrine : matières PBR ambientCG (CC0) mélangées par couleurs de sommet.
// R = chemin (terre battue, pavés près du sanctuaire), G = roche (pentes), B = herbe ; le reste = sol de forêt moussu.
shader_type spatial;
render_mode diffuse_burley, specular_schlick_ggx;
uniform sampler2D foret_col : source_color, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D foret_nor : hint_normal, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D foret_rgh : hint_roughness_r, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D mousse_col : source_color, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D mousse_nor : hint_normal, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D chemin_col : source_color, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D chemin_nor : hint_normal, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D roche_col : source_color, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D roche_nor : hint_normal, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D herbe_col : source_color, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D herbe_nor : hint_normal, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D paves_col : source_color, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D paves_nor : hint_normal, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D bruit : repeat_enable;
uniform vec2 sanctuaire = vec2(0.0, -20.0);
uniform float teinte = 0.62;     // assombrit les photos (éclairage dark fantasy)
varying vec3 wpos; varying vec4 poids;
void vertex() { wpos = (MODEL_MATRIX * vec4(VERTEX, 1.0)).xyz; poids = COLOR; }
void fragment() {
	vec2 uv = wpos.xz * 0.25;
	vec2 uv2 = wpos.xz * 0.071 + vec2(0.37, 0.11);    // deuxième échelle : casse la répétition
	float n = texture(bruit, wpos.xz * 0.012).r;
	float n2 = texture(bruit, wpos.xz * 0.05 + 3.0).r;
	vec3 foret = mix(texture(foret_col, uv).rgb, texture(foret_col, uv2).rgb, 0.35);
	vec3 mousse = mix(texture(mousse_col, uv * 0.8).rgb, texture(mousse_col, uv2).rgb, 0.35);
	vec3 c = mix(foret, mousse, smoothstep(0.35, 0.65, n));
	vec3 nm = mix(texture(foret_nor, uv).rgb, texture(mousse_nor, uv * 0.8).rgb, smoothstep(0.35, 0.65, n));
	float herbe = clamp(poids.b * (0.6 + n2), 0.0, 1.0);
	c = mix(c, texture(herbe_col, uv * 1.4).rgb * 0.8, herbe); nm = mix(nm, texture(herbe_nor, uv * 1.4).rgb, herbe);
	float d_sanct = length(wpos.xz - sanctuaire);
	float paves = poids.r * (1.0 - smoothstep(9.0, 14.0, d_sanct));
	float chemin = poids.r * (1.0 - paves) * (0.75 + 0.25 * n2);
	c = mix(c, texture(chemin_col, uv * 0.9).rgb, chemin); nm = mix(nm, texture(chemin_nor, uv * 0.9).rgb, chemin);
	c = mix(c, texture(paves_col, wpos.xz * 0.35).rgb, paves); nm = mix(nm, texture(paves_nor, wpos.xz * 0.35).rgb, paves);
	float roche = poids.g;
	c = mix(c, texture(roche_col, uv * 0.6).rgb, roche); nm = mix(nm, texture(roche_nor, uv * 0.6).rgb, roche);
	ALBEDO = c * teinte;
	ROUGHNESS = mix(texture(foret_rgh, uv).r, 0.9, roche);
	NORMAL_MAP = nm; NORMAL_MAP_DEPTH = 1.3;
}
