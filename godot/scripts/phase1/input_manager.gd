## Gestionnaire d'entrées de la Phase 1 : enregistre les actions (P1Input), détecte le dernier appareil
## utilisé (clavier/souris, manette, tactile) et fusionne le joystick tactile avec les axes classiques.
class_name InputManager
extends Node

signal device_changed(device: String)

var device := "clavier"
## Vecteur du joystick tactile (x droite, y bas), prioritaire quand il est actif.
var touch_move := Vector2.ZERO
var touch_look := Vector2.ZERO

func _ready() -> void:
	P1Input.setup()

func _input(ev: InputEvent) -> void:
	var d := device
	if ev is InputEventJoypadButton or (ev is InputEventJoypadMotion and absf(ev.axis_value) > 0.3): d = "manette"
	elif ev is InputEventScreenTouch or ev is InputEventScreenDrag: d = "tactile"
	elif ev is InputEventKey or ev is InputEventMouseButton: d = "clavier"
	if d != device: device = d; device_changed.emit(d)

func move_vector() -> Vector2:
	if touch_move.length() > 0.05: return touch_move.limit_length(1.0)
	return Input.get_vector("p1_left", "p1_right", "p1_forward", "p1_back")
