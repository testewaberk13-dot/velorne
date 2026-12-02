## Écran de création du personnage (zone vitrine) : corps, visage, teint, yeux, cheveux, tenue, puis départ dans la forêt.
class_name CreationPersonnage
extends Node3D

const SCENE_JEU := "res://scenes/vitrine/vitrine_brumeval.tscn"
var h: HumainReglable
var cam: Camera3D
var _yaw := 0.0
var _zoom := 0.0     # 0 = corps entier, 1 = visage
var _glisse := false
var ui: Control
var _curseurs := {}

func _ready() -> void:
	var we := WorldEnvironment.new(); var e := Environment.new(); e.background_mode = Environment.BG_COLOR; e.background_color = Color(0.05, 0.05, 0.06)
	e.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR; e.ambient_light_color = Color(0.55, 0.55, 0.6); e.ambient_light_energy = 0.5
	e.tonemap_mode = Environment.TONE_MAPPER_ACES; e.ssao_enabled = true; e.glow_enabled = true
	e.volumetric_fog_enabled = true; e.volumetric_fog_density = 0.02; e.volumetric_fog_albedo = Color(0.6, 0.6, 0.65)
	we.environment = e; add_child(we)
	var cle := DirectionalLight3D.new(); cle.rotation_degrees = Vector3(-25, -35, 0); cle.light_energy = 1.15; cle.light_color = Color(1.0, 0.88, 0.75); cle.shadow_enabled = true; add_child(cle)
	var contre := SpotLight3D.new(); contre.position = Vector3(1.5, 2.6, -2.0); contre.light_energy = 6.0; contre.spot_range = 8.0; contre.light_color = Color(0.55, 0.7, 1.0)
	add_child(contre); contre.look_at(Vector3(0, 1.2, 0))
	var feu := OmniLight3D.new(); feu.position = Vector3(-1.4, 0.4, 1.2); feu.light_color = Color(1.0, 0.55, 0.25); feu.light_energy = 1.5; feu.omni_range = 5.0; add_child(feu)
	var sol := MeshInstance3D.new(); var cm := CylinderMesh.new(); cm.top_radius = 1.6; cm.bottom_radius = 1.7; cm.height = 0.12; sol.mesh = cm
	var sm := StandardMaterial3D.new(); sm.albedo_texture = load("res://assets/externes/materiaux_pbr/ambientcg/materials/PavingStones138/PavingStones138_1K-JPG_Color.jpg")
	sm.normal_enabled = true; sm.normal_texture = load("res://assets/externes/materiaux_pbr/ambientcg/materials/PavingStones138/PavingStones138_1K-JPG_NormalGL.jpg"); sm.uv1_scale = Vector3(3, 3, 3); sm.albedo_color = Color(0.6, 0.6, 0.6)
	sol.material_override = sm; sol.position.y = -0.06; add_child(sol)
	h = HumainReglable.new(); add_child(h)
	if not HumainReglable.choisi.is_empty(): h.importer.call_deferred(HumainReglable.choisi)
	h.jouer("repos")
	cam = Camera3D.new(); cam.fov = 40; add_child(cam); cam.current = true
	_interface()
	_placer_camera()

func _placer_camera() -> void:
	var y_tete := 1.6
	if h and h.squelette:
		var hb := h.squelette.find_bone("Head")
		if hb >= 0: y_tete = (h.squelette.global_transform * h.squelette.get_bone_global_pose(hb)).origin.y + 0.08
	var cible := Vector3(0, lerpf(1.0, y_tete, _zoom), 0)
	var d := lerpf(3.6, 0.9, _zoom)
	cam.position = cible + Vector3(sin(_yaw) * d - lerpf(0.55, 0.15, _zoom), 0.05, cos(_yaw) * d)
	cam.look_at(cible - Vector3(lerpf(0.55, 0.15, _zoom), 0, 0))

func _unhandled_input(ev: InputEvent) -> void:
	if ev is InputEventMouseButton:
		if ev.button_index == MOUSE_BUTTON_LEFT: _glisse = ev.pressed
		if ev.button_index == MOUSE_BUTTON_WHEEL_UP and ev.pressed: _zoom = clampf(_zoom + 0.1, 0, 1); _placer_camera()
		if ev.button_index == MOUSE_BUTTON_WHEEL_DOWN and ev.pressed: _zoom = clampf(_zoom - 0.1, 0, 1); _placer_camera()
	if ev is InputEventMouseMotion and _glisse: _yaw -= ev.relative.x * 0.01; _placer_camera()

# ------------------------------------------------------------------ interface
func _interface() -> void:
	var cl := CanvasLayer.new(); add_child(cl)
	ui = Control.new(); ui.set_anchors_preset(Control.PRESET_FULL_RECT); ui.mouse_filter = Control.MOUSE_FILTER_IGNORE; cl.add_child(ui)
	var theme := Theme.new()
	theme.set_color("font_color", "Label", Color(0.92, 0.86, 0.74)); theme.set_font_size("font_size", "Label", 16)
	theme.set_font_size("font_size", "Button", 16)
	ui.theme = theme
	var panneau := PanelContainer.new(); panneau.position = Vector2(24, 24); panneau.custom_minimum_size = Vector2(380, 0)
	var sb := StyleBoxFlat.new(); sb.bg_color = Color(0.04, 0.04, 0.05, 0.82); sb.border_color = Color(0.55, 0.45, 0.28); sb.set_border_width_all(2); sb.set_corner_radius_all(6); sb.set_content_margin_all(14)
	panneau.add_theme_stylebox_override("panel", sb); ui.add_child(panneau)
	var defil := ScrollContainer.new(); defil.custom_minimum_size = Vector2(370, 640); defil.horizontal_scroll_mode = ScrollContainer.SCROLL_MODE_DISABLED; panneau.add_child(defil)
	var v := VBoxContainer.new(); v.custom_minimum_size = Vector2(350, 0); v.add_theme_constant_override("separation", 6); defil.add_child(v)
	var titre := Label.new(); titre.text = "Création du personnage"; titre.add_theme_font_size_override("font_size", 24); titre.add_theme_color_override("font_color", Color(0.95, 0.8, 0.5)); v.add_child(titre)
	_section(v, "Corps")
	_curseur(v, "Genre (femme ← → homme)", "genre", 0.0, 1.0)
	_curseur(v, "Âge (25 → 90 ans)", "age", 0.5, 1.0)
	_curseur(v, "Muscles", "muscle", 0.0, 1.0)
	_curseur(v, "Corpulence", "poids", 0.0, 1.0)
	_curseur(v, "Taille", "taille", 0.0, 1.0)
	_section(v, "Origine")
	_curseur(v, "Traits africains", "africain", 0.0, 1.0)
	_curseur(v, "Traits asiatiques", "asiatique", 0.0, 1.0)
	_curseur(v, "Traits européens", "europeen", 0.0, 1.0)
	_section(v, "Visage")
	var noms := {"nez_largeur": "Largeur du nez", "nez_longueur": "Longueur du nez", "nez_bosse": "Bosse du nez", "nez_pointe": "Pointe du nez", "menton_largeur": "Largeur du menton",
		"menton_avance": "Menton avancé", "machoire": "Mâchoire", "sourcils_hauteur": "Hauteur des sourcils", "sourcils_angle": "Angle des sourcils", "tete_ronde": "Visage rond",
		"tete_age": "Visage marqué", "bouche_largeur": "Largeur de la bouche", "levres_volume": "Lèvres", "joues_os": "Pommettes"}
	for k in HumainReglable.VISAGE:
		if h.corps == null or true: _curseur(v, noms.get(k, k), k, -1.0, 1.0, true)
	_section(v, "Teint")
	_nuancier(v, HumainReglable.TEINTS, func(c): h.teint = c; h.appliquer())
	_section(v, "Yeux")
	_nuancier(v, HumainReglable.YEUX, func(c): h.couleur_yeux = c; h.appliquer())
	_section(v, "Cheveux")
	_nuancier(v, HumainReglable.CHEVEUX, func(c): h.couleur_cheveux = c; h.cheveux_visibles = true; h.appliquer())
	var noms_c := {"short02": "Court", "short04": "Très court", "bob01": "Carré", "bob02": "Carré court", "long01": "Longs", "ponytail01": "Queue", "braid01": "Tresse", "afro01": "Afro", "aucune": "Rasé"}
	var grille := GridContainer.new(); grille.columns = 3; v.add_child(grille)
	for c in HumainReglable.COIFFURES:
		var bc := Button.new(); bc.text = noms_c.get(c, c)
		bc.pressed.connect(func(): h.coiffure = c; h.cheveux_visibles = c != "aucune"; h.appliquer()); grille.add_child(bc)
	_section(v, "Tenue")
	var ht := HBoxContainer.new(); v.add_child(ht)
	for t in HumainReglable.TENUES:
		var b := Button.new(); b.text = t.capitalize(); b.pressed.connect(func(): h.tenue = t; h.appliquer()); ht.add_child(b)
	# bas de l'écran
	var bas := HBoxContainer.new(); bas.position = Vector2(24, 0); bas.anchor_top = 1.0; bas.anchor_bottom = 1.0; bas.offset_top = -64; bas.add_theme_constant_override("separation", 12); ui.add_child(bas)
	var alea := Button.new(); alea.text = "  Aléatoire  "; alea.pressed.connect(func(): h.hasard(); _synchro()); bas.add_child(alea)
	var go := Button.new(); go.text = "  Commencer l'aventure  "; go.add_theme_color_override("font_color", Color(1, 0.85, 0.5)); go.pressed.connect(commencer); bas.add_child(go)
	var aide := Label.new(); aide.text = "Glisser pour tourner · molette pour approcher du visage"; aide.anchor_left = 1.0; aide.anchor_right = 1.0; aide.anchor_top = 1.0; aide.anchor_bottom = 1.0
	aide.offset_left = -470; aide.offset_top = -48; aide.add_theme_color_override("font_color", Color(0.7, 0.66, 0.58)); ui.add_child(aide)

func _section(v: VBoxContainer, t: String) -> void:
	var l := Label.new(); l.text = t; l.add_theme_font_size_override("font_size", 19); l.add_theme_color_override("font_color", Color(0.85, 0.65, 0.35)); v.add_child(l)

func _curseur(v: VBoxContainer, titre: String, cle: String, mini: float, maxi: float, du_visage := false) -> void:
	var l := Label.new(); l.text = titre; v.add_child(l)
	var s := HSlider.new(); s.min_value = mini; s.max_value = maxi; s.step = 0.01
	s.value = h.visage.get(cle, 0.0) if du_visage else h.r.get(cle, 0.5)
	s.value_changed.connect(func(x):
		if du_visage: h.visage[cle] = x
		else: h.r[cle] = x
		h.appliquer())
	v.add_child(s); _curseurs[cle] = s

func _nuancier(v: VBoxContainer, couleurs: Array, choix: Callable) -> void:
	var hb := HBoxContainer.new(); v.add_child(hb)
	for c in couleurs:
		var b := Button.new(); b.custom_minimum_size = Vector2(38, 30)
		var st := StyleBoxFlat.new(); st.bg_color = c; st.set_corner_radius_all(4); st.border_color = Color(0.6, 0.5, 0.3); st.set_border_width_all(1)
		b.add_theme_stylebox_override("normal", st); b.add_theme_stylebox_override("hover", st); b.add_theme_stylebox_override("pressed", st)
		b.pressed.connect(choix.bind(c)); hb.add_child(b)

func _synchro() -> void:
	for k in _curseurs:
		var s: HSlider = _curseurs[k]
		s.set_value_no_signal(h.visage.get(k, 0.0) if k in HumainReglable.VISAGE else h.r.get(k, 0.5))

func commencer() -> void:
	HumainReglable.choisi = h.exporter()
	get_tree().change_scene_to_file(SCENE_JEU)
