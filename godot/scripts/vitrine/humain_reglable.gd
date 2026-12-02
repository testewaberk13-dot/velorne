## Personnage humain réglable de Vélorne (corps MakeHuman CC0, mouvements de motion capture CMU).
## Réglages : genre, âge, muscles, corpulence, taille, origine, visage, teint, yeux, cheveux, tenue.
## Le mélange des formes reprend la logique « macro » de MakeHuman (genre × âge × muscles × corpulence),
## et le squelette est recalé sur la nouvelle morphologie (articulations, poses de liaison de la peau).
class_name HumainReglable
extends Node3D

const GLB := "res://assets/humain/humain.glb"
const META := "res://assets/humain/humain_meta.json"
const REGLAGES := {"genre": 1.0, "age": 0.55, "muscle": 0.6, "poids": 0.5, "taille": 0.55, "africain": 0.0, "asiatique": 0.0, "europeen": 1.0}
const VISAGE := ["nez_largeur", "nez_longueur", "nez_bosse", "nez_pointe", "menton_largeur", "menton_avance", "machoire", "sourcils_hauteur", "sourcils_angle", "tete_ronde", "tete_age", "bouche_largeur", "levres_volume", "joues_os"]
const TEINTS := [Color(0.93, 0.78, 0.68), Color(0.82, 0.64, 0.52), Color(0.68, 0.5, 0.38), Color(0.5, 0.35, 0.25), Color(0.34, 0.23, 0.17)]
const CHEVEUX := [Color(0.1, 0.07, 0.05), Color(0.28, 0.17, 0.09), Color(0.55, 0.38, 0.2), Color(0.75, 0.62, 0.42), Color(0.6, 0.6, 0.6), Color(0.35, 0.08, 0.05)]
const YEUX := [Color(0.3, 0.22, 0.12), Color(0.25, 0.4, 0.5), Color(0.3, 0.45, 0.3), Color(0.4, 0.42, 0.45), Color(0.55, 0.42, 0.2)]
const TENUES := {
	"voyageur": {"tunique": Color(0.2, 0.22, 0.24), "manches": Color(0.2, 0.22, 0.24), "pantalon": Color(0.16, 0.13, 0.1), "bottes": Color(0.12, 0.08, 0.05), "gants": Color(0.14, 0.1, 0.07)},
	"chevalier": {"tunique": Color(0.45, 0.46, 0.5), "manches": Color(0.4, 0.4, 0.44), "pantalon": Color(0.2, 0.2, 0.22), "bottes": Color(0.25, 0.25, 0.28), "gants": Color(0.35, 0.35, 0.38)},
	"mage": {"tunique": Color(0.12, 0.1, 0.22), "manches": Color(0.12, 0.1, 0.22), "pantalon": Color(0.1, 0.08, 0.14), "bottes": Color(0.1, 0.07, 0.06), "gants": Color(0.1, 0.07, 0.06)},
	"rodeur": {"tunique": Color(0.18, 0.24, 0.14), "manches": Color(0.15, 0.13, 0.1), "pantalon": Color(0.14, 0.12, 0.09), "bottes": Color(0.11, 0.08, 0.05), "gants": Color(0.11, 0.08, 0.05)},
}

## Personnage choisi à l'écran de création (gardé entre les scènes).
static var choisi := {}

var r := REGLAGES.duplicate()
var visage := {}
var teint := TEINTS[1]
var couleur_cheveux := CHEVEUX[0]
var couleur_yeux := YEUX[1]
var tenue := "voyageur"
var cheveux_visibles := true
var modele: Node3D
var squelette: Skeleton3D
var corps: MeshInstance3D
var anim: AnimationPlayer
var meta: Dictionary
var _formes := {}
var _mats := {}

func _ready() -> void:
	modele = (load(GLB) as PackedScene).instantiate(); add_child(modele)
	squelette = modele.find_children("*", "Skeleton3D", true, false)[0]
	corps = modele.find_children("*", "MeshInstance3D", true, false)[0]
	var aps := modele.find_children("*", "AnimationPlayer", true, false)
	if not aps.is_empty():
		anim = aps[0]
		for n in anim.get_animation_list(): anim.get_animation(n).loop_mode = Animation.LOOP_LINEAR if n in ["marche", "course", "repos", "garde"] else Animation.LOOP_NONE
		if anim.has_signal("mixer_applied"): anim.mixer_applied.connect(_hanche_animee)
	meta = JSON.parse_string(FileAccess.get_file_as_string(META))
	for i in corps.mesh.get_blend_shape_count(): _formes[str(corps.mesh.get_blend_shape_name(i))] = i
	if corps.skin: corps.skin = corps.skin.duplicate()
	_materiaux()
	appliquer()
	if _anim_attente != "": jouer(_anim_attente)

func _bruit(f: float, nm := false) -> NoiseTexture2D:
	var nz := FastNoiseLite.new(); nz.frequency = f; nz.fractal_octaves = 4
	var t := NoiseTexture2D.new(); t.width = 512; t.height = 512; t.seamless = true; t.noise = nz
	if nm: t.as_normal_map = true; t.bump_strength = 4.0
	return t

func _materiaux() -> void:
	var b := _bruit(0.05); var bn := _bruit(0.08, true)
	var peau := ShaderMaterial.new(); peau.shader = load("res://shaders/humain/peau.gdshader")
	peau.set_shader_parameter("masque_levres", load("res://assets/humain/textures/mpfb_lips.jpg")); peau.set_shader_parameter("masque_visage", load("res://assets/humain/textures/mpfb_face.jpg"))
	peau.set_shader_parameter("bruit", b); peau.set_shader_parameter("bruit_n", bn); _mats.peau = peau
	var oeil := ShaderMaterial.new(); oeil.shader = load("res://shaders/humain/oeil.gdshader"); _mats.yeux = oeil
	var ch := ShaderMaterial.new(); ch.shader = load("res://shaders/humain/cheveux.gdshader"); ch.set_shader_parameter("bruit", b); _mats.cheveux = ch
	var cils := StandardMaterial3D.new(); cils.albedo_color = Color(0.03, 0.02, 0.02); cils.cull_mode = BaseMaterial3D.CULL_DISABLED; _mats.cils = cils
	var bouche := StandardMaterial3D.new(); bouche.albedo_color = Color(0.5, 0.25, 0.25); _mats.bouche = bouche
	var tissu := load("res://assets/externes/materiaux_pbr/ambientcg/materials/Fabric066/Fabric066_1K-JPG_NormalGL.jpg")
	var cuir := load("res://assets/externes/materiaux_pbr/ambientcg/materials/Leather026/Leather026_1K-JPG_NormalGL.jpg")
	var D := "res://assets/externes/materiaux_pbr/ambientcg/materials/"
	var tissu_c := load(D + "Fabric066/Fabric066_1K-JPG_Color.jpg"); var cuir_c := load(D + "Leather026/Leather026_1K-JPG_Color.jpg")
	for v in ["tunique", "manches", "pantalon", "bottes", "gants", "collant"]:
		var est_tissu: bool = v in ["tunique", "manches", "pantalon", "collant"]
		var m := StandardMaterial3D.new(); m.roughness = 0.9 if est_tissu else 0.55
		m.albedo_texture = tissu_c if est_tissu else cuir_c   # trame du tissu / grain du cuir, teintés par la tenue
		m.normal_enabled = true; m.normal_texture = tissu if est_tissu else cuir; m.uv1_scale = Vector3(8, 8, 8); m.normal_scale = 1.0
		m.ao_light_affect = 0.3
		_mats[v] = m
	for i in corps.mesh.get_surface_count():
		var nom := str(corps.mesh.surface_get_material(i).resource_name) if corps.mesh.surface_get_material(i) else ""
		if _mats.has(nom): corps.set_surface_override_material(i, _mats[nom])

## Poids des formes selon la logique « macro » de MakeHuman (adulte : âge de 25 à 90 ans).
func poids_formes() -> Dictionary:
	var w := {}
	var gs := {"female": 1.0 - r.genre, "male": r.genre}
	var a := clampf((r.age - 0.5) / 0.5, 0.0, 1.0); var ags := {"young": 1.0 - a, "old": a}
	var ms := _trois(r.muscle, "minmuscle", "averagemuscle", "maxmuscle"); var ws := _trois(r.poids, "minweight", "averageweight", "maxweight")
	for g in gs:
		for ag in ags:
			for m in ms:
				for p in ws: w["macro_%s_%s_%s_%s" % [g, ag, m, p]] = gs[g] * ags[ag] * ms[m] * ws[p]
			var h: float = lerpf(0.25, 0.75, r.taille)   # plage de taille limitée à des adultes plausibles
			w["taille_%s_%s_minheight" % [g, ag]] = gs[g] * ags[ag] * maxf(0.0, (0.5 - h) / 0.5)
			w["taille_%s_%s_maxheight" % [g, ag]] = gs[g] * ags[ag] * maxf(0.0, (h - 0.5) / 0.5)
			var tot: float = maxf(0.001, r.africain + r.asiatique + r.europeen)
			for e in {"african": r.africain, "asian": r.asiatique, "caucasian": r.europeen}.keys():
				var val: float = {"african": r.africain, "asian": r.asiatique, "caucasian": r.europeen}[e] / tot
				w["origine_%s_%s_%s" % [e, g, ag]] = gs[g] * ags[ag] * val
	for k in VISAGE:
		var v: float = visage.get(k, 0.0)
		w[k + "_moins"] = maxf(0.0, -v); w[k + "_plus"] = maxf(0.0, v)
	return w

func _trois(v: float, lo: String, mi: String, hi: String) -> Dictionary:
	if v < 0.5: return {lo: 1.0 - v / 0.5, mi: v / 0.5, hi: 0.0}
	return {lo: 0.0, mi: 1.0 - (v - 0.5) / 0.5, hi: (v - 0.5) / 0.5}

func appliquer() -> void:
	if corps == null: return   # pas encore prêt : _ready() appliquera les réglages
	var w := poids_formes()
	for k in _formes: corps.set_blend_shape_value(_formes[k], w.get(k, 0.0))
	_recaler(w)
	_mats.peau.set_shader_parameter("teint", Vector3(teint.r, teint.g, teint.b))
	_mats.peau.set_shader_parameter("levres", Vector3(teint.r * 0.75, teint.g * 0.45, teint.b * 0.45))
	_mats.cheveux.set_shader_parameter("couleur", Vector3(couleur_cheveux.r, couleur_cheveux.g, couleur_cheveux.b))
	_mats.yeux.set_shader_parameter("iris", Vector3(couleur_yeux.r, couleur_yeux.g, couleur_yeux.b))
	var t: Dictionary = TENUES[tenue]
	for v in t:
		var m: StandardMaterial3D = _mats[v]
		# les textures sont claires : on renforce la teinte pour garder des couleurs sombres et sales
		m.albedo_color = (t[v] as Color) * 1.6
		var armure: bool = tenue == "chevalier" and v in ["tunique", "manches", "gants", "bottes"]
		m.metallic = 0.75 if armure else 0.0; m.roughness = 0.45 if armure else (0.9 if v in ["tunique", "manches", "pantalon"] else 0.55)
	(_mats.collant as StandardMaterial3D).albedo_color = t.pantalon
	for i in corps.mesh.get_surface_count():
		var m := corps.mesh.surface_get_material(i); var nom := str(m.resource_name) if m else ""
		if nom == "cheveux": corps.set_surface_override_material(i, _mats.cheveux if cheveux_visibles else _invisible())
		if nom == "collant": corps.set_surface_override_material(i, _invisible())

var _inv: StandardMaterial3D
func _invisible() -> Material:
	if _inv == null: _inv = StandardMaterial3D.new(); _inv.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA; _inv.albedo_color = Color(0, 0, 0, 0)
	return _inv

## Recale les articulations sur la morphologie (positions des cubes d'articulation de MakeHuman).
func _recaler(w: Dictionary) -> void:
	var A: Dictionary = meta.articulations
	var idx: Array = A.indices; var base: Array = A.base
	var pos := {}
	for k in idx.size(): pos[int(idx[k])] = Vector3(base[k][0], base[k][1], base[k][2])
	for f in A.ecarts:
		var wf: float = w.get(f, 0.0)
		if wf == 0.0: continue
		var e: Array = A.ecarts[f]
		for k in idx.size(): pos[int(idx[k])] += Vector3(e[k][0], e[k][1], e[k][2]) * wf
	var tete := {}
	for b in meta.os:
		var s := Vector3.ZERO; var l: Array = meta.tete[b]
		for i in l: s += pos[int(i)]
		tete[b] = s / l.size()
	for b in meta.os:
		var bi := squelette.find_bone(b); if bi < 0: continue
		var p = meta.parent[b]
		var loc: Vector3 = tete[b] - (tete[p] if p else Vector3.ZERO)
		squelette.set_bone_rest(bi, Transform3D(Basis(), loc))
		squelette.set_bone_pose_position(bi, loc)
	if corps.skin:
		for i in corps.skin.get_bind_count():
			var nom: String = corps.skin.get_bind_name(i); var b: String = nom if nom != "" else squelette.get_bone_name(corps.skin.get_bind_bone(i))
			if tete.has(b): corps.skin.set_bind_pose(i, Transform3D(Basis(), -tete[b]))
	_hanche = tete["Hips"]
	_pieds = {}
	for b in ["LeftFoot", "RightFoot", "LeftToeBase", "RightToeBase"]:
		if tete.has(b): _pieds[b] = (tete[b] as Vector3).y

var _hanche := Vector3.ZERO
var _pieds := {}
var _anim_attente := ""
var _hanche_orig := Vector3.INF
## Les animations portent la hauteur des hanches du corps d'origine : on la décale sur la morphologie réglée.
func _hanche_animee() -> void:
	var hi := squelette.find_bone("Hips")
	if _hanche_orig == Vector3.INF: _hanche_orig = _hanche_base()
	squelette.set_bone_pose_position(hi, squelette.get_bone_pose_position(hi) - _hanche_orig + _hanche)
	# appui au sol : le pied le plus bas reste posé (les clips de capture n'ont pas tous la même hauteur de bassin)
	var bas := INF
	for b in _pieds:
		var bi := squelette.find_bone(b)
		if bi >= 0: bas = minf(bas, squelette.get_bone_global_pose(bi).origin.y - _pieds[b])
	if bas != INF: squelette.set_bone_pose_position(hi, squelette.get_bone_pose_position(hi) - Vector3(0, bas, 0))

func _hanche_base() -> Vector3:
	var A: Dictionary = meta.articulations; var s := Vector3.ZERO; var l: Array = meta.tete["Hips"]
	for i in l: var k: int = (A.indices as Array).find(int(i)); s += Vector3(A.base[k][0], A.base[k][1], A.base[k][2])
	return s / l.size()
func jouer(nom: String, vitesse := 1.0, fondu := 0.2) -> void:
	_anim_attente = nom
	if anim == null or not anim.has_animation(nom): return
	if anim.current_animation != nom: anim.play(nom, fondu)
	anim.speed_scale = vitesse

func exporter() -> Dictionary:
	return {"r": r.duplicate(), "visage": visage.duplicate(), "teint": teint, "cheveux": couleur_cheveux, "yeux": couleur_yeux, "tenue": tenue, "cheveux_visibles": cheveux_visibles}

func importer(d: Dictionary) -> void:
	if d.is_empty(): return
	r = d.r.duplicate(); visage = d.visage.duplicate(); teint = d.teint; couleur_cheveux = d.cheveux; couleur_yeux = d.yeux; tenue = d.tenue; cheveux_visibles = d.cheveux_visibles
	appliquer()

func hasard() -> void:
	var rng := RandomNumberGenerator.new(); rng.randomize()
	r.genre = rng.randf(); r.age = rng.randf_range(0.5, 0.8); r.muscle = rng.randf_range(0.3, 0.9); r.poids = rng.randf_range(0.3, 0.7); r.taille = rng.randf_range(0.35, 0.75)
	for k in VISAGE: visage[k] = rng.randf_range(-0.6, 0.6)
	teint = TEINTS[rng.randi() % TEINTS.size()]; couleur_cheveux = CHEVEUX[rng.randi() % CHEVEUX.size()]; couleur_yeux = YEUX[rng.randi() % YEUX.size()]
	tenue = TENUES.keys()[rng.randi() % TENUES.size()]
	appliquer()
