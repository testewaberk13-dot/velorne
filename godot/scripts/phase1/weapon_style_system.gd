## Les 7 styles d'armes (P1-08). Données : fiches WeaponStyleData (combos, angle, allonge relative, technique)
## et arme de départ de chaque style (ItemData : dégâts, vitesse, portée, critique) — jeu3d gelé.
## Règles de frappe reprises de doAttackHit (js/player.js) : portée = portée de l'arme × 1,4 si lourde + 8 px,
## demi-angle = arc du style (π en lourde, 0,6 pour la lance), recul 110 (bouclier 220, faux 150, lourde 260),
## étourdissement 0,35 s (bouclier et lourdes), multiplicateur lourde 1,6 + charge × 1,4.
## Rythmes, fenêtres, garde et esquive propres à chaque style : paramètres de test (pas d'équilibrage définitif).
class_name WeaponStyleSystem
extends Node

signal style_changed(style_id: String)
signal swing(style_id: String, step: int, heavy: bool, hits: int)

const ORDER := ["katana", "epee", "arc", "faux", "bouclier", "dagues", "lance"]
## Paramètres de test par style : durée d'un coup (s, avant vitesse d'arme), avance (m), coût d'esquive (×),
## garde (× dégâts subis), fenêtre de parade (s), charge de la lourde.
const TUNE := {
	"epee":     {"dur": 0.42, "lunge": 70.0, "dodge_cost": 1.0, "guard": 0.3,  "parry": 0.2,  "charge": 0.5},
	"katana":   {"dur": 0.36, "lunge": 70.0, "dodge_cost": 0.9, "guard": 0.35, "parry": 0.25, "charge": 0.5},
	"arc":      {"dur": 0.45, "lunge": 0.0,  "dodge_cost": 1.0, "guard": 0.5,  "parry": 0.0,  "charge": 0.8},
	"faux":     {"dur": 0.55, "lunge": 70.0, "dodge_cost": 1.1, "guard": 0.35, "parry": 0.15, "charge": 0.6},
	"bouclier": {"dur": 0.45, "lunge": 70.0, "dodge_cost": 1.2, "guard": 0.15, "parry": 0.3,  "charge": 0.5},
	"dagues":   {"dur": 0.3,  "lunge": 90.0, "dodge_cost": 0.5, "guard": 0.4,  "parry": 0.2,  "charge": 0.4},
	"lance":    {"dur": 0.5,  "lunge": 70.0, "dodge_cost": 1.0, "guard": 0.3,  "parry": 0.2,  "charge": 0.6},
}
const COMBO_WINDOW := 0.6
const ATK_BASE := 18.0   # atk du héros hors arme (paramètre de test) ; atk = ATK_BASE + dégâts de l'arme

var hero: PlayerController3D
var bridge: P1CombatBridge
var styles := {}        # id → WeaponStyleData
var weapons := {}       # id → ItemData (arme de départ)
var current := "epee"
var combo := 0
var _combo_t := 0.0
var _busy := 0.0
var _queued := false
var _syn_cd := 0.0
var _mesh: Node3D

func _ready() -> void:
	var start: Dictionary = (JSON.parse_string(FileAccess.get_file_as_string("res://data/brut/objets.json")) as Dictionary).START_WEAPON
	for id in ORDER:
		styles[id] = load("res://data/res/styles/%s.tres" % id)
		weapons[id] = load("res://data/res/objets/%s.tres" % start[id])
	equip("epee")

func style() -> WeaponStyleData: return styles[current]
func weapon() -> ItemData: return weapons[current]
func tune() -> Dictionary: return TUNE[current]

func equip(id: String) -> void:
	current = id; combo = 0; _busy = 0.0
	var w := weapon()
	bridge.caster.base_atk = ATK_BASE + w.base_damage
	bridge.caster.crit = w.critical_chance; bridge.caster.crit_dmg = w.critical_damage
	_build_mesh()
	style_changed.emit(id)
	if hero: hero.message.emit("Arme : %s (%s)" % [style().display_name, w.display_name])

func next_style() -> void:
	equip(ORDER[(ORDER.find(current) + 1) % ORDER.size()])

## Durée d'un coup en secondes (vitesse de l'arme comprise).
func swing_time() -> float:
	return float(tune().dur) / max(0.3, weapon().attack_speed)

## Portée d'une frappe en mètres (règle du jeu web).
func reach_m(heavy: bool) -> float:
	return (weapon().attack_range * (1.4 if heavy else 1.0) + 8.0) / 32.0

func half_arc(heavy: bool) -> float:
	if heavy: return 0.6 if current == "lance" else PI
	return style().arc

func knockback(heavy: bool) -> float:
	if heavy: return 260.0
	return 220.0 if current == "bouclier" else (150.0 if current == "faux" else 110.0)

func stun(heavy: bool) -> float:
	return 0.35 if (current == "bouclier" or heavy) else 0.0

func physics(dt: float) -> void:
	_busy = max(0.0, _busy - dt); _combo_t = max(0.0, _combo_t - dt); _syn_cd = max(0.0, _syn_cd - dt)
	if _combo_t <= 0.0 and _busy <= 0.0: combo = 0
	if _queued and _busy <= 0.0: _queued = false; attack(false)

## Coup léger (enchaîne le combo) ou lourd. Renvoie le nombre d'ennemis touchés (flèches : 0, elles touchent en vol).
func attack(heavy: bool) -> int:
	if _busy > 0.0:
		if not heavy and _busy < swing_time() * 0.5: _queued = true   # mémoire tampon pour enchaîner
		return 0
	var st := style()
	var step: int = 0 if heavy else combo % max(1, st.combos.size())
	if not heavy: combo = (combo + 1) % max(1, st.combos.size())
	_busy = swing_time() * (1.6 if heavy else 1.0); _combo_t = _busy + COMBO_WINDOW
	var a := hero.aim_angle()
	hero.facing = -a - PI / 2.0
	_animate(heavy, step)
	var hits := 0
	if st.ranged:
		_shoot(a, heavy)
	elif current == "katana" and heavy:
		hits = _iai(a)
	else:
		var lunge_v := float(tune().lunge) / 32.0 * (160.0 / 70.0 if heavy else 1.0)
		hero.velocity += Vector3(cos(a), 0, sin(a)) * lunge_v
		var mult := (1.6 + float(tune().charge) * 1.4) if heavy else 1.0
		hits = melee_hit(a, heavy, mult)
	swing.emit(current, step, heavy, hits)
	return hits

func melee_hit(a: float, heavy: bool, mult: float) -> int:
	var c := bridge.caster; c.pos = Vector2(hero.global_position.x, hero.global_position.z)
	var hits := 0
	for e in bridge.enemies:
		if not e.is_alive(): continue
		var d := e.target.pos - c.pos
		var dist := d.length()
		if dist > reach_m(heavy) + e.target.radius_m * 0.6: continue
		var da := absf(wrapf(atan2(d.y, d.x) - a, -PI, PI))
		if da > half_arc(heavy) and dist > 14.0 / 32.0: continue
		bridge.world.strike(e.target, mult, false, "physique", knockback(heavy), stun(heavy))
		e.freeze_t = P1CombatBridge.HITSTOP * (1.5 if heavy else 1.0)
		hits += 1
		if heavy: _synergy_heavy(e)
	if hits > 0:
		hero.hitstop = P1CombatBridge.HITSTOP * (1.5 if heavy else 1.0); hero.cam.shake(0.25 if heavy else 0.12)
	return hits

## Synergie arme × magie (SynergyData) : Épée + Feu « Lame ardente », les lourdes enflamment (brûlure 3 s).
func _synergy_heavy(e: P1Enemy) -> void:
	var key := current + ":feu"
	if not FileAccess.file_exists("res://data/res/synergies/%s.tres" % key.replace(":", "__")): return
	var sy: SynergyData = load("res://data/res/synergies/%s.tres" % key.replace(":", "__"))
	if sy.trigger != "heavy" or _syn_cd > 0.0 or bridge.caster.mp < sy.mana_cost: return
	bridge.caster.mp -= sy.mana_cost; _syn_cd = sy.internal_cooldown_s
	bridge.world.apply_status(e.target, "burn")
	hero.message.emit("Synergie : " + sy.display_name)

## Katana, technique « iai » (lourde) : ruée fulgurante de 4 m, invulnérable, qui tranche tout sur le trajet.
func _iai(a: float) -> int:
	var c := bridge.caster; c.pos = Vector2(hero.global_position.x, hero.global_position.z)
	var dir := Vector2(cos(a), sin(a)); var L := 4.0
	var hits := 0
	for e in bridge.enemies:
		if not e.is_alive(): continue
		var rel := e.target.pos - c.pos
		var along := rel.dot(dir); var side := absf(rel.cross(dir))
		if along >= 0.0 and along <= L + 0.5 and side <= 0.9:
			bridge.world.strike(e.target, 1.6 + float(tune().charge) * 1.4, false, "physique", 260.0, 0.35); hits += 1
	hero.dodge_dir = Vector3(dir.x, 0, dir.y); hero.dodge_t = L / hero.dodge_speed; hero.iframes = max(hero.iframes, 0.4)
	return hits

## Arc : flèche (330 px/s, 0,9 s) ; lourde = tir chargé perforant (420 px/s).
func _shoot(a: float, heavy: bool) -> void:
	var f := P1Arrow.new()
	f.pos = Vector2(hero.global_position.x, hero.global_position.z) + Vector2(cos(a), sin(a)) * (12.0 / 32.0)
	f.vel = Vector2(cos(a), sin(a)) * ((420.0 if heavy else 330.0) / 32.0)
	f.pierce = heavy; f.mult = (1.6 + float(tune().charge) * 1.2) if heavy else 1.0
	f.life = 0.9; f.skill_id = "fleche"
	bridge.world.add_spell(f)

func guard_mult() -> float: return float(tune().guard)
func parry_window() -> float: return float(tune().parry)
func dodge_cost_mult() -> float: return float(tune().dodge_cost)

# ---------------------------------------------------------------- visuel provisoire de l'arme
func _build_mesh() -> void:
	if _mesh: _mesh.queue_free()
	_mesh = Node3D.new(); _mesh.name = "WeaponMesh"
	var steel := P1Mats.flat(Color(0.85, 0.88, 0.95), 0.2, 0.6)
	var wood := P1Mats.flat(Color(0.45, 0.3, 0.18))
	match current:
		"epee": _mesh.add_child(P1Mats.box(Vector3(0.07, 0.07, 1.0), steel, Vector3(0, 0, -0.5)))
		"katana": _mesh.add_child(P1Mats.box(Vector3(0.04, 0.06, 1.25), steel, Vector3(0, 0, -0.62)))
		"arc":
			var t := TorusMesh.new(); t.inner_radius = 0.55; t.outer_radius = 0.6
			var bow := P1Mats.mesh(t, wood); bow.scale = Vector3(1, 1, 0.35); bow.rotation_degrees = Vector3(0, 0, 90); _mesh.add_child(bow)
		"faux":
			_mesh.add_child(P1Mats.box(Vector3(0.06, 0.06, 1.6), wood, Vector3(0, 0, -0.6)))
			_mesh.add_child(P1Mats.box(Vector3(0.9, 0.04, 0.12), steel, Vector3(0.4, 0, -1.35)))
		"bouclier":
			_mesh.add_child(P1Mats.cyl(0.42, 0.08, P1Mats.flat(Color(0.5, 0.35, 0.2)), Vector3(-0.85, 0.1, -0.1)))
			_mesh.add_child(P1Mats.box(Vector3(0.06, 0.06, 0.6), steel, Vector3(0, 0, -0.3)))
		"dagues":
			_mesh.add_child(P1Mats.box(Vector3(0.05, 0.05, 0.45), steel, Vector3(0, 0, -0.22)))
			_mesh.add_child(P1Mats.box(Vector3(0.05, 0.05, 0.45), steel, Vector3(-0.9, 0, -0.22)))
		"lance":
			_mesh.add_child(P1Mats.box(Vector3(0.05, 0.05, 2.2), wood, Vector3(0, 0, -0.9)))
			_mesh.add_child(P1Mats.box(Vector3(0.1, 0.1, 0.3), steel, Vector3(0, 0, -2.1)))
	_mesh.position = Vector3(0.45, 0.85, 0.0)
	var old := hero.visual.get_node_or_null("Weapon")
	if old: old.visible = false
	hero.visual.add_child(_mesh)

func _animate(heavy: bool, step: int) -> void:
	if _mesh == null: return
	var tw := hero.create_tween()
	var t := swing_time() * (1.6 if heavy else 1.0)
	if style().ranged:
		tw.tween_property(_mesh, "position:z", 0.25, t * 0.4); tw.tween_property(_mesh, "position:z", 0.0, t * 0.3)
	elif current == "lance" or (style().combos.size() > step and style().combos[step] == "thrust"):
		tw.tween_property(_mesh, "position:z", -0.6, t * 0.35); tw.tween_property(_mesh, "position:z", 0.0, t * 0.4)
	else:
		var side := -1.0 if step % 2 == 0 else 1.0
		var arc := half_arc(heavy)
		tw.tween_property(_mesh, "rotation:y", side * arc, t * 0.15); tw.tween_property(_mesh, "rotation:y", -side * arc, t * 0.35); tw.tween_property(_mesh, "rotation:y", 0.0, t * 0.3)
