## Silhouette de dragon stylisée, construite en primitives (aucun modèle 3D de dragon n'existe encore dans le projet).
## Sert aux dragons du Monde des Dragons (PNJ, dragons perchés ou en vol) et aux trois dragons légendaires.
## Corps, cou, tête cornue, queue en segments, quatre pattes, deux ailes qui battent. Longueur ≈ 4 × taille.
class_name DragonModel
extends Node3D

var col := Color(0.35, 0.3, 0.4)
var size := 1.0
var flap_speed := 1.2
var flying := false
var _t := 0.0
var wing_l: Node3D
var wing_r: Node3D

func build(c: Color, s := 1.0, fly := false) -> DragonModel:
	col = c.darkened(0.6); size = s; flying = fly; name = "Dragon"
	var body := P1Mats.flat(col, 0.7, 0.0)
	var belly := P1Mats.flat(col.lightened(0.25), 0.8, 0.0)
	var horn := P1Mats.flat(Color(0.9, 0.85, 0.7), 0.6, 0.2)
	var eye := P1Mats.glow(Color(1.0, 0.8, 0.3), 3.0)
	var root := Node3D.new(); root.name = "Corps"; add_child(root)
	root.position.y = (1.1 if not fly else 0.0) * s
	# tronc (capsule couchée vers -Z = l'avant)
	var tr := P1Mats.mesh(_cap(0.55 * s, 2.2 * s), body); tr.rotation.x = PI / 2.0; root.add_child(tr)
	var bl := P1Mats.mesh(_cap(0.42 * s, 1.7 * s), belly, Vector3(0, -0.2 * s, 0)); bl.rotation.x = PI / 2.0; root.add_child(bl)
	# cou et tête
	var neck := P1Mats.cyl(0.28 * s, 1.3 * s, body, Vector3(0, 0.55 * s, -1.25 * s), 0.2 * s); neck.rotation.x = -0.7; root.add_child(neck)
	var head := Node3D.new(); head.name = "Tete"; head.position = Vector3(0, 1.1 * s, -1.75 * s); root.add_child(head)
	head.add_child(P1Mats.box(Vector3(0.5, 0.42, 0.7) * s, body))
	head.add_child(P1Mats.box(Vector3(0.36, 0.26, 0.5) * s, body, Vector3(0, -0.06 * s, -0.5 * s)))   # museau
	for sx in [-1.0, 1.0]:
		var h := P1Mats.cyl(0.07 * s, 0.6 * s, horn, Vector3(0.17 * s * sx, 0.3 * s, 0.25 * s), 0.0); h.rotation.x = 0.9; head.add_child(h)
		head.add_child(P1Mats.sphere(0.06 * s, eye, Vector3(0.2 * s * sx, 0.08 * s, -0.25 * s)))
	# queue : segments de plus en plus fins
	var prev := Vector3(0, 0, 1.1 * s)
	for i in 5:
		var r := (0.32 - i * 0.055) * s
		var seg := P1Mats.cyl(r, 0.65 * s, body, prev + Vector3(0, -0.05 * s * i, 0.3 * s), maxf(0.02, r - 0.05 * s))
		seg.rotation.x = PI / 2.0 - 0.12 * i; root.add_child(seg)
		prev += Vector3(0, -0.06 * s, 0.58 * s)
	# pattes (au sol seulement)
	if not fly:
		for p in [Vector3(-0.4, -0.65, -0.7), Vector3(0.4, -0.65, -0.7), Vector3(-0.45, -0.65, 0.7), Vector3(0.45, -0.65, 0.7)]:
			root.add_child(P1Mats.cyl(0.13 * s, 0.9 * s, body, p * s, 0.1 * s))
	# ailes : membrane fine sur une armature, pivot à l'épaule
	var memb := P1Mats.flat(col.darkened(0.25), 0.9, 0.1)
	memb.cull_mode = BaseMaterial3D.CULL_DISABLED
	for sx in [-1.0, 1.0]:
		var piv := Node3D.new(); piv.name = "Aile_" + ("g" if sx < 0 else "d"); piv.position = Vector3(0.45 * s * sx, 0.35 * s, -0.35 * s); root.add_child(piv)
		piv.add_child(P1Mats.box(Vector3(2.4 * s, 0.04 * s, 1.5 * s), memb, Vector3(1.2 * s * sx, 0, 0.35 * s)))
		piv.add_child(P1Mats.cyl(0.06 * s, 2.4 * s, body, Vector3(1.2 * s * sx, 0.04 * s, -0.4 * s), 0.03 * s))
		piv.get_child(-1).rotation.z = PI / 2.0
		if sx < 0: wing_l = piv
		else: wing_r = piv
	return self

func _cap(r: float, h: float) -> CapsuleMesh:
	var c := CapsuleMesh.new(); c.radius = r; c.height = h; return c

func _process(dt: float) -> void:
	_t += dt * flap_speed * (2.2 if flying else 1.0)
	var a := sin(_t) * (0.55 if flying else 0.12) + (0.0 if flying else 0.5)
	if wing_l: wing_l.rotation.z = a
	if wing_r: wing_r.rotation.z = -a
