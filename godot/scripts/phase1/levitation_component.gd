## Lévitation limitée (P1-06) : décollage depuis le sol, vol stationnaire, montée, descente, déplacement aérien ;
## consomme l'Endurance (15/s) ; jauge vide → descente planée ; plafond au-dessus du sol ; zones interdites.
## Pas d'exploitation infinie : décollage seulement depuis le sol, une fois par appui au sol, endurance ≥ 25 %.
class_name LevitationComponent
extends Node

signal state_changed(state: String)

enum State { GROUND, TAKEOFF, HOVER, GLIDE }
const NAMES := ["au sol", "décollage", "lévitation", "descente planée"]

@export var takeoff_height := 2.0      # hauteur atteinte au décollage
@export var ceiling := 7.0             # hauteur maximale au-dessus du sol (la tour de test fait 6 m)
@export var climb_speed := 3.0
@export var air_speed := 5.0
@export var glide_fall := 2.0          # vitesse de chute en descente planée
@export var min_stamina_ratio := 0.25
@export var takeoff_time := 0.45

var hero: PlayerController3D
var state := State.GROUND
var forbidden := false                 # dans une zone d'interdiction de vol
var _t := 0.0
var _takeoff_y := 0.0
var _visual: Node3D

func active() -> bool:
	return state != State.GROUND

func toggle() -> void:
	if state == State.GROUND: try_takeoff()
	elif state == State.HOVER or state == State.TAKEOFF: _set_state(State.GLIDE)

func try_takeoff() -> bool:
	if state != State.GROUND: return false
	if not hero.is_on_floor(): hero.message.emit("Lévitation : il faut partir du sol"); return false
	if forbidden: hero.message.emit("Lévitation impossible ici"); return false
	var s := hero.stamina_c
	if s.exhausted_state or s.value < s.max_value * min_stamina_ratio: hero.message.emit("Pas assez d'endurance pour léviter"); return false
	_takeoff_y = hero.global_position.y; _t = 0.0; _set_state(State.TAKEOFF)
	return true

func _set_state(st: State) -> void:
	if st == state: return
	state = st; state_changed.emit(NAMES[st])
	if hero: hero.message.emit("Vol : " + NAMES[st])
	if _visual: _visual.visible = st != State.GROUND

func _ready() -> void:
	_visual = Node3D.new()
	var ring := TorusMesh.new(); ring.inner_radius = 0.5; ring.outer_radius = 0.62
	_visual.add_child(P1Mats.mesh(ring, P1Mats.glow(Color(0.6, 0.85, 1.0), 2.5, 0.6), Vector3(0, 0.05, 0)))
	_visual.visible = false
	hero.add_child(_visual)

## Hauteur du sol sous le héros (rayon vers le bas, calques sol et murs).
func ground_height() -> float:
	var from := hero.global_position + Vector3(0, 0.5, 0)
	var q := PhysicsRayQueryParameters3D.create(from, from + Vector3(0, -50, 0), 1 | 2, [hero.get_rid()])
	var r := hero.get_world_3d().direct_space_state.intersect_ray(q)
	return r.position.y if r else 0.0

## Vitesse verticale du héros pendant le vol ; appelée par le contrôleur à chaque pas physique.
func vertical_velocity(dt: float, up: bool, down: bool) -> float:
	var s := hero.stamina_c
	var alt := hero.global_position.y - ground_height()
	match state:
		State.TAKEOFF:
			_t += dt
			if not s.drain(Gauges.StaminaComponent.COST_FLIGHT, dt) or forbidden: _set_state(State.GLIDE); return -glide_fall
			if _t >= takeoff_time or hero.global_position.y >= _takeoff_y + takeoff_height: _set_state(State.HOVER); return 0.0
			return takeoff_height / takeoff_time
		State.HOVER:
			if forbidden: hero.message.emit("Zone interdite au vol : descente"); _set_state(State.GLIDE); return -glide_fall
			if not s.drain(Gauges.StaminaComponent.COST_FLIGHT, dt): _set_state(State.GLIDE); return -glide_fall
			var v := 0.0
			if up and alt < ceiling: v = climb_speed
			elif down: v = -climb_speed
			if alt >= ceiling and v > 0.0: v = 0.0
			return v + sin(Time.get_ticks_msec() / 300.0) * 0.15
		State.GLIDE:
			if hero.is_on_floor(): _land(); return 0.0
			return -glide_fall
	return 0.0

func _land() -> void:
	_set_state(State.GROUND)
	var v := hero.visual
	var tw := hero.create_tween(); tw.tween_property(v, "scale", Vector3(1.15, 0.8, 1.15), 0.08); tw.tween_property(v, "scale", Vector3.ONE, 0.15)

func physics_update() -> void:
	if state == State.HOVER and hero.is_on_floor() and Input.is_action_pressed("p1_descend"): _land()
	if state == State.GLIDE and hero.is_on_floor(): _land()
	# inclinaison du corps en vol (animation provisoire)
	if hero.visual:
		var hv := Vector2(hero.velocity.x, hero.velocity.z).length()
		var tilt: float = -0.25 * clamp(hv / air_speed, 0.0, 1.0) if active() else 0.0
		hero.visual.rotation.x = lerp(hero.visual.rotation.x, tilt, 0.15)
