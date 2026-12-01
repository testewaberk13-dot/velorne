## Caméra orbitale à l'épaule (D-004) : souris ou stick droit, ressort anti-murs, zoom progressif en visée,
## recentrage doux vers la cible verrouillée.
class_name CameraController3D
extends Node3D

@export var sensitivity := 0.0035
@export var pad_speed := 2.6
@export var distance := 5.2
@export var aim_distance := 2.6
@export var shoulder := 0.55
@export var fov := 70.0
@export var aim_fov := 52.0

var yaw := 0.0
var pitch := -0.35
var aiming := false
var lock_target: Node3D
var pivot: Node3D
var arm: SpringArm3D
var cam: Camera3D

func _ready() -> void:
	top_level = true
	pivot = Node3D.new(); add_child(pivot)
	arm = SpringArm3D.new(); arm.spring_length = distance; arm.collision_mask = 1 | 2; arm.margin = 0.2
	var sh := SphereShape3D.new(); sh.radius = 0.25; arm.shape = sh
	pivot.add_child(arm)
	cam = Camera3D.new(); cam.fov = fov; cam.current = true; arm.add_child(cam)

## Le ressort ne doit pas buter sur le corps du héros lui-même.
func exclude(body: CollisionObject3D) -> void:
	arm.add_excluded_object(body.get_rid())

func follow(target_pos: Vector3, dt: float) -> void:
	global_position = global_position.lerp(target_pos + Vector3(0, 1.55, 0), min(1.0, dt * 14.0)) if dt > 0.0 else target_pos + Vector3(0, 1.55, 0)
	var stick := Input.get_vector("p1_cam_left", "p1_cam_right", "p1_cam_up", "p1_cam_down")
	yaw -= stick.x * pad_speed * dt; pitch -= stick.y * pad_speed * 0.7 * dt
	if lock_target and is_instance_valid(lock_target):
		var to := lock_target.global_position - global_position
		var want := atan2(-to.x, -to.z)
		yaw = lerp_angle(yaw, want, min(1.0, dt * 6.0))
	pitch = clamp(pitch, -1.2, 0.5)
	rotation = Vector3(0, yaw, 0); pivot.rotation = Vector3(pitch, 0, 0)
	var want_len := aim_distance if aiming else distance
	arm.spring_length = lerp(arm.spring_length, want_len, min(1.0, dt * 8.0))
	arm.position.x = lerp(arm.position.x, shoulder * (1.6 if aiming else 1.0), min(1.0, dt * 8.0))
	cam.fov = lerp(cam.fov, aim_fov if aiming else fov, min(1.0, dt * 8.0))

var _shake := 0.0
func shake(amount: float) -> void:
	_shake = max(_shake, amount)

func _process(dt: float) -> void:
	if cam == null: return
	if _shake > 0.0:
		_shake = max(0.0, _shake - dt * 2.5)
		cam.h_offset = randf_range(-1, 1) * _shake * 0.15; cam.v_offset = randf_range(-1, 1) * _shake * 0.15
	else:
		cam.h_offset = 0.0; cam.v_offset = 0.0

func mouse_look(rel: Vector2) -> void:
	yaw -= rel.x * sensitivity; pitch -= rel.y * sensitivity

## Direction « devant la caméra » projetée sur le sol.
func flat_forward() -> Vector3:
	return Vector3(-sin(yaw), 0, -cos(yaw))

func flat_right() -> Vector3:
	return Vector3(cos(yaw), 0, -sin(yaw))
