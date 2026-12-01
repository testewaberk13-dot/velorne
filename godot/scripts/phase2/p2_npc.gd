## PNJ de Brumeval (P2-04) : position et rôle tirés de jeu3d, silhouette provisoire, nom au-dessus, se tourne vers
## le héros quand on lui parle. Les dialogues sont fournis par P2Dialogues.
class_name P2Npc
extends StaticBody3D

var npc_name := ""
var short_name := ""
var role := ""
var key := ""          # identifiant court (theobald, orvael, kaelen…)
var marker: MeshInstance3D

const COLORS := {"quest": Color(0.55, 0.45, 0.3), "archmage": Color(0.45, 0.3, 0.75), "master": Color(0.7, 0.25, 0.2),
	"smith": Color(0.35, 0.3, 0.28), "shop": Color(0.3, 0.55, 0.45), "mage": Color(0.3, 0.45, 0.8), "guard": Color(0.5, 0.5, 0.55)}

func setup(n: Dictionary, at: Vector3, k: String) -> void:
	npc_name = n.name; role = n.role; key = k; short_name = npc_name.split(",")[0]
	name = k; position = at; collision_layer = 1; collision_mask = 0
	var sh := CollisionShape3D.new(); var cap := CapsuleShape3D.new(); cap.radius = 0.35; cap.height = 1.7; sh.shape = cap; sh.position.y = 0.85; add_child(sh)
	var col: Color = COLORS.get(role, Color(0.5, 0.45, 0.4))
	var c := CapsuleMesh.new(); c.radius = 0.32; c.height = 1.15
	add_child(P1Mats.mesh(c, P1Mats.flat(col, 0.7, 0.3), Vector3(0, 0.85, 0)))
	add_child(P1Mats.sphere(0.24, P1Mats.flat(Color(0.92, 0.76, 0.62)), Vector3(0, 1.62, 0)))
	if role == "archmage":
		add_child(P1Mats.cyl(0.32, 0.5, P1Mats.flat(col.darkened(0.3)), Vector3(0, 1.95, 0), 0.02))
	if role == "quest":
		add_child(P1Mats.sphere(0.27, P1Mats.flat(Color(0.9, 0.9, 0.88)), Vector3(0, 1.55, -0.12)))   # barbe de l'Ancien
	marker = P1Mats.sphere(0.13, P1Mats.glow(Color(1, 0.85, 0.3), 3.0), Vector3(0, 2.35, 0)); marker.visible = false; add_child(marker)
	if not P1Mats.headless():
		var l := Label3D.new(); l.text = npc_name; l.position = Vector3(0, 2.1, 0); l.billboard = BaseMaterial3D.BILLBOARD_ENABLED
		l.fixed_size = true; l.pixel_size = 0.0011; l.font_size = 32; l.outline_size = 8; add_child(l)

func face(p: Vector3) -> void:
	var to := p - global_position; to.y = 0
	if to.length() > 0.05: look_at(global_position + to, Vector3.UP)

## Repère de quête (losange doré au-dessus de la tête).
func set_marker(on: bool) -> void:
	marker.visible = on
