## PNJ de Brumeval (P2-04) : position et rôle tirés de jeu3d, silhouette provisoire, nom au-dessus, se tourne vers
## le héros quand on lui parle. Les dialogues sont fournis par P2Dialogues.
class_name P2Npc
extends StaticBody3D

var npc_name := ""
var short_name := ""
var role := ""
var key := ""          # identifiant court (theobald, orvael, kaelen…)
var marker: MeshInstance3D
var figure: P2Figure        # B-03 : panneau 8 directions de jeu3d (sinon silhouette provisoire)
var label: Label3D
var bubble: Label3D
# ---- habitant du village pilote (B-03) : routine horaire de js3d/brumevalLife.js
var narr := ""               # B-05 : personnage de l'arc (NARR_NPCS de jeu3d)
var narr_def := {}
var vdef := {}              # définition (id, name, title, sheet, home, start, speed, sched)
var entry = null
var act := "idle"
var path: PackedVector2Array = PackedVector2Array()   # chemin en coordonnées LOCALES du village pilote
var pi := 0
var arrived := false
var shown := true
var talking := false
var wait := 0.0
var patrol_i := 0
var wander_t := 0.0
var chat_with: P2Npc = null
var chat_t := 0.0
var bubble_t := 0.0
var speed := 1.35
var lx := 0.0
var lz := 0.0

const COLORS := {"quest": Color(0.55, 0.45, 0.3), "archmage": Color(0.45, 0.3, 0.75), "master": Color(0.7, 0.25, 0.2),
	"smith": Color(0.35, 0.3, 0.28), "shop": Color(0.3, 0.55, 0.45), "mage": Color(0.3, 0.45, 0.8), "guard": Color(0.5, 0.5, 0.55)}

func setup(n: Dictionary, at: Vector3, k: String, look := "", extra := {}) -> void:
	npc_name = n.name; role = n.role; key = k; short_name = npc_name.split(",")[0]
	name = k; position = at; collision_layer = 1; collision_mask = 0
	var sh := CollisionShape3D.new(); var cap := CapsuleShape3D.new(); cap.radius = 0.35; cap.height = 1.7; sh.shape = cap; sh.position.y = 0.85; add_child(sh)
	marker = P1Mats.sphere(0.13, P1Mats.glow(Color(1, 0.85, 0.3), 3.0), Vector3(0, 2.35, 0)); marker.visible = false
	if look != "" and ResourceLoader.exists(P2Figure.DIR + look + ".png"):
		figure = P2Figure.new(); figure.setup(look, extra); add_child(figure); add_child(marker)
		_labels(); return
	if role == "dragon":
		var dc: Array = n.get("dragon", [0.4, 0.35, 0.45]); var ts := float(n.get("taille", 1.0))
		var dm := DragonModel.new().build(Color(dc[0], dc[1], dc[2]), ts); add_child(dm)
		marker.position.y = 3.6 * ts; add_child(marker); _labels()
		if label: label.position.y = 3.3 * ts
		if bubble: bubble.position.y = 3.8 * ts
		return
	var col: Color = COLORS.get(role, Color(0.5, 0.45, 0.4))
	var c := CapsuleMesh.new(); c.radius = 0.32; c.height = 1.15
	add_child(P1Mats.mesh(c, P1Mats.flat(col, 0.7, 0.3), Vector3(0, 0.85, 0)))
	add_child(P1Mats.sphere(0.24, P1Mats.flat(Color(0.92, 0.76, 0.62)), Vector3(0, 1.62, 0)))
	if role == "archmage":
		add_child(P1Mats.cyl(0.32, 0.5, P1Mats.flat(col.darkened(0.3)), Vector3(0, 1.95, 0), 0.02))
	if role == "quest":
		add_child(P1Mats.sphere(0.27, P1Mats.flat(Color(0.9, 0.9, 0.88)), Vector3(0, 1.55, -0.12)))   # barbe de l'Ancien
	add_child(marker)
	_labels()

func _labels() -> void:
	if P1Mats.headless(): return
	label = Label3D.new(); label.text = npc_name; label.position = Vector3(0, 2.1, 0); label.billboard = BaseMaterial3D.BILLBOARD_ENABLED
	label.fixed_size = true; label.pixel_size = 0.0011; label.font_size = 32; label.outline_size = 8; add_child(label)
	bubble = Label3D.new(); bubble.position = Vector3(0, 2.45, 0); bubble.billboard = BaseMaterial3D.BILLBOARD_ENABLED; bubble.fixed_size = true
	bubble.pixel_size = 0.0011; bubble.font_size = 28; bubble.outline_size = 0; bubble.modulate = Color(0.23, 0.16, 0.1)
	bubble.visible = false; add_child(bubble)

func face(p: Vector3) -> void:
	var to := p - global_position; to.y = 0
	if to.length() < 0.05: return
	if figure: figure.face = atan2(to.x, to.z)
	else: look_at(global_position + to, Vector3.UP)

## Bulle de conversation (say de life.js).
func say(t: String, d := 4.0) -> void:
	bubble_t = d
	if bubble: bubble.text = "  " + t + "  "; bubble.visible = true

func set_shown(v: bool) -> void:
	shown = v; visible = v
	for c in get_children():
		if c is CollisionShape3D: (c as CollisionShape3D).set_deferred("disabled", not v)

## Repère de quête (losange doré au-dessus de la tête).
func set_marker(on: bool) -> void:
	marker.visible = on
