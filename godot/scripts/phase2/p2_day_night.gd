## Cycle jour / nuit de Brumeval (B-02), repris de assets/demo/v4/core.js (KEYS, DAY, dayState, applyDay) :
## un jour complet en 8 minutes, départ à 9 h 30 ; couleurs du soleil, de la lumière ambiante, du brouillard et du ciel
## interpolées entre les heures clés ; la lune remplace le soleil la nuit. Pilote les lanternes et les portes.
class_name P2DayNight
extends Node

signal hour_changed(h: float)
const KEYS := [
	{"h": 0.0, "sun": "#8fa8ff", "si": 0.5, "hemi": ["#4a5c9a", "#141826", 0.5], "fog": "#1c2438", "top": "#060a1c", "mid": "#18234a", "bot": "#2a3658", "night": 1.0, "d": 0.016},
	{"h": 5.5, "sun": "#ff9a6a", "si": 0.6, "hemi": ["#a090c0", "#2a2430", 0.5], "fog": "#9a8aa0", "top": "#3a4a88", "mid": "#c08aa0", "bot": "#ffb08a", "night": 0.4, "d": 0.016},
	{"h": 8.0, "sun": "#ffe2b4", "si": 2.3, "hemi": ["#d8e8ff", "#5a6038", 0.7], "fog": "#d4ddd4", "top": "#5a9ae0", "mid": "#a8d0f0", "bot": "#f6e0bc", "night": 0.0, "d": 0.011},
	{"h": 13.0, "sun": "#fff4dc", "si": 2.7, "hemi": ["#e2f0ff", "#5a6a38", 0.8], "fog": "#c8d8d0", "top": "#4f95e2", "mid": "#a9d3f0", "bot": "#efe6cc", "night": 0.0, "d": 0.0095},
	{"h": 18.0, "sun": "#ffb070", "si": 2.0, "hemi": ["#ffd0a8", "#4a3a30", 0.6], "fog": "#e8c0a0", "top": "#4a5ca8", "mid": "#e0a890", "bot": "#ffc080", "night": 0.05, "d": 0.012},
	{"h": 20.0, "sun": "#c070a0", "si": 0.5, "hemi": ["#7060a8", "#201c2c", 0.5], "fog": "#3a3458", "top": "#141a40", "mid": "#40386a", "bot": "#a06878", "night": 0.7, "d": 0.015},
	{"h": 24.0, "sun": "#8fa8ff", "si": 0.5, "hemi": ["#4a5c9a", "#141826", 0.5], "fog": "#1c2438", "top": "#060a1c", "mid": "#18234a", "bot": "#2a3658", "night": 1.0, "d": 0.016},
]
## Correspondance des intensités three.js → Godot (paramètre de rendu, PROPOSITION) : soleil 2,7 → 1,35.
const SUN_K := 0.5
const FOG_K := 0.35

var h := 9.5
var speed := 24.0 / 480.0          # heures de jeu par seconde réelle (jour de 8 min)
var auto := true
var night := 0.0
var sun: DirectionalLight3D
var env: Environment
var sky_mat: ProceduralSkyMaterial
var underwater := false        # P11-O : sous l'eau, le brouillard est celui de l'océan
var weather_fog := 1.0          # P2 : multiplicateur de brouillard selon la météo de la région

func setup(world: Node) -> void:
	name = "JourNuit"
	for c in world.get_children():
		if c is DirectionalLight3D and sun == null: sun = c
		if c is WorldEnvironment: env = c.environment
	if env and env.sky: sky_mat = env.sky.sky_material as ProceduralSkyMaterial
	apply()

static func smooth(t: float) -> float:
	t = clampf(t, 0.0, 1.0); return t * t * (3.0 - 2.0 * t)

func state() -> Dictionary:
	var i := 0
	while i < KEYS.size() - 2 and KEYS[i + 1].h <= h: i += 1
	var A: Dictionary = KEYS[i]; var B: Dictionary = KEYS[i + 1]
	var f := smooth((h - A.h) / (B.h - A.h))
	var C := func(k): return Color(A[k]).lerp(Color(B[k]), f)
	return {"sun": C.call("sun"), "si": lerpf(A.si, B.si, f), "hemiS": Color(A.hemi[0]).lerp(Color(B.hemi[0]), f), "hemiG": Color(A.hemi[1]).lerp(Color(B.hemi[1]), f),
		"hemiI": lerpf(A.hemi[2], B.hemi[2], f), "fog": C.call("fog"), "top": C.call("top"), "mid": C.call("mid"), "bot": C.call("bot"), "night": lerpf(A.night, B.night, f), "d": lerpf(A.d, B.d, f)}

func is_locked_hour() -> bool: return h >= 22.5 or h < 6.0

func apply() -> void:
	var S := state(); night = S.night
	if sun:
		var a := (h - 6.0) / 12.0 * PI
		var el := maxf(0.12, sin(a)); var az := cos(a)
		var dir := Vector3(az * 0.8 + 0.2, el * 1.2 + 0.15, 0.45).normalized()
		if night > 0.6: dir = Vector3(-0.4, 0.9, 0.3).normalized()   # lune
		sun.look_at_from_position(dir * 10.0, Vector3.ZERO, Vector3.UP if absf(dir.y) < 0.99 else Vector3.FORWARD)
		sun.light_color = S.sun; sun.light_energy = S.si * SUN_K
	if env:
		env.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
		env.ambient_light_color = S.hemiS.lerp(S.hemiG, 0.35); env.ambient_light_energy = S.hemiI
		if not underwater: env.fog_light_color = S.fog; env.fog_density = S.d * FOG_K * weather_fog
	if sky_mat:
		sky_mat.sky_top_color = S.top; sky_mat.sky_horizon_color = S.mid; sky_mat.ground_horizon_color = S.bot; sky_mat.ground_bottom_color = S.bot.darkened(0.5)

func _process(dt: float) -> void:
	if not auto: return
	h = fmod(h + dt * speed, 24.0)
	apply(); hour_changed.emit(h)

func set_hour(v: float) -> void:
	h = fposmod(v, 24.0); apply(); hour_changed.emit(h)

func clock() -> String:
	return "%02d h %02d" % [int(h), int(fmod(h, 1.0) * 60.0)]
