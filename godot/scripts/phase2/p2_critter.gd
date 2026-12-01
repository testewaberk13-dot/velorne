## Animal du village pilote (Critter de assets/demo/v4/life.js) : bande d'images en pixel art dessinée par jeu3d,
## panneau tourné vers la caméra, retourné à gauche ou à droite selon le déplacement vu de la caméra.
class_name P2Critter
extends Node3D

var kind := ""
var id := ""
var A: Dictionary
var spr: Sprite3D
var lx := 0.0
var lz := 0.0
var vx := 0.0
var vz := 0.0
var face := 1.0
var t := 0.0
var st := 0.0
var state := "idle"
var fly := 0.0
var speed := 1.0
var beh := ""
var o := {}                # paramètres propres (zone, maison, points de passage…)
var tx = null
var tz = null
var bubble: Label3D
var bubble_t := 0.0

func setup(k: String, anim: Dictionary, opts: Dictionary, rng: RandomNumberGenerator) -> void:
	kind = k; A = anim; o = opts; name = "Animal_" + k
	beh = str(opts.get("beh", "")); speed = float(opts.get("speed", 1.0))
	lx = float(opts.get("x", 0.0)); lz = float(opts.get("z", 0.0)); t = rng.randf() * 10.0
	var sc := float(opts.get("scale", 1.0))
	spr = Sprite3D.new(); spr.texture = load(P2Figure.DIR + "animal_" + k + ".png"); spr.hframes = int(A.n)
	spr.pixel_size = float(A.s) * sc; spr.position.y = float(A.h) * float(A.s) * sc / 2.0
	spr.billboard = BaseMaterial3D.BILLBOARD_FIXED_Y; spr.shaded = true; spr.double_sided = true
	spr.alpha_cut = SpriteBase3D.ALPHA_CUT_DISCARD; spr.alpha_scissor_threshold = 0.5
	spr.texture_filter = BaseMaterial3D.TEXTURE_FILTER_NEAREST
	if opts.has("tint"): spr.modulate = Color(str(opts.tint))
	add_child(spr)
	if not P1Mats.headless():
		bubble = Label3D.new(); bubble.position.y = 1.0; bubble.billboard = BaseMaterial3D.BILLBOARD_ENABLED; bubble.fixed_size = true
		bubble.pixel_size = 0.0011; bubble.font_size = 26; bubble.modulate = Color(0.23, 0.16, 0.1); bubble.visible = false; add_child(bubble)

func set_frame(f: int) -> void: spr.frame = clampi(f, 0, int(A.n) - 1)

func say(txt: String, d: float) -> void:
	bubble_t = d
	if bubble: bubble.text = " " + txt + " "; bubble.visible = true

## draw() de life.js : orientation gauche / droite selon le déplacement vu depuis la caméra.
func draw(cam_yaw: float) -> void:
	var sp := vx * cos(cam_yaw) + vz * -sin(cam_yaw)
	if absf(sp) > 0.05: face = 1.0 if sp > 0 else -1.0
	spr.flip_h = face < 0
