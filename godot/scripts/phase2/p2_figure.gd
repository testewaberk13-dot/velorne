## Personnage en panneau 8 directions (Sprite8 de assets/demo/v4/life.js) : planche LPC recomposée en 8 lignes
## (S, SE, E, NE, N, NO, O, SO) × colonnes d'animation, panneau de 2 m tourné vers la caméra, découpe alpha 0,5.
class_name P2Figure
extends Node3D

const DIR := "res://data/brumeval_v4/vie/"
const FRAME := 64
var sheets := {}        # nom court (walk, slash) → {tex, cols}
var cur := "walk"
var spr: Sprite3D
var face := 0.0          # angle monde (atan2(dx, dz)), comme dans jeu3d
var walk_t := 0.0
var work_t := 0.0

static func cols_of(sheet: String) -> int:
	var tex: Texture2D = load(DIR + sheet + ".png")
	return int(tex.get_width() / FRAME)

func setup(walk: String, extra := {}) -> void:
	name = "Figure"
	for k in ({"walk": walk}.merged(extra)):
		var sheet: String = ({"walk": walk}.merged(extra))[k]
		var tex: Texture2D = load(DIR + sheet + ".png")
		sheets[k] = {"tex": tex, "cols": int(tex.get_width() / FRAME)}
	spr = Sprite3D.new(); spr.pixel_size = 2.0 / FRAME; spr.position.y = 0.94
	spr.billboard = BaseMaterial3D.BILLBOARD_FIXED_Y; spr.shaded = true; spr.double_sided = true
	spr.alpha_cut = SpriteBase3D.ALPHA_CUT_DISCARD; spr.alpha_scissor_threshold = 0.5
	spr.texture_filter = BaseMaterial3D.TEXTURE_FILTER_NEAREST
	add_child(spr); _use("walk")

func _use(k: String) -> void:
	if not sheets.has(k): k = "walk"
	cur = k; spr.texture = sheets[k].tex; spr.hframes = sheets[k].cols; spr.vframes = 8

## sectorOf de life.js : secteur 0..7 de l'angle monde vu depuis la caméra (lacet cam_yaw).
static func sector_of(world_ang: float, cam_yaw: float) -> int:
	var f := Vector2(sin(world_ang), cos(world_ang)); var r := Vector2(cos(cam_yaw), -sin(cam_yaw)); var t := Vector2(sin(cam_yaw), cos(cam_yaw))
	var a := atan2(f.dot(r), f.dot(t))
	return ((int(round(a / (PI / 4.0))) % 8) + 8) % 8

## animate() de life.js : marche (images 1 à 8), travail (frappe ou alternance), cueillette (image 5), sinon immobile.
func animate(dt: float, moving: bool, act: String, arrived: bool, cam_yaw: float) -> void:
	var sheet := "walk"; var frame := 0
	if moving:
		walk_t += dt * 9.0; frame = 1 + (int(walk_t) % 8)
	elif act == "work" and arrived:
		work_t += dt
		if sheets.has("slash"): sheet = "slash"; frame = int(work_t * 7.0) % int(sheets.slash.cols)
		else: frame = 0 if (int(work_t * 2.5) % 2) else 2
	elif act == "gather" and arrived:
		frame = 5
	if sheet != cur: _use(sheet)
	frame = mini(frame, int(sheets[cur].cols) - 1)
	spr.frame = sector_of(face, cam_yaw) * int(sheets[cur].cols) + frame
