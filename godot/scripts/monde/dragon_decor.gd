## Décors du Monde des Dragons (région propre à Godot) : primitives stylisées posées sur le relief.
## Types : falaise, rocher, menhir, nid, grotte, stele, pilier, os, gradin, fresque, cristal, dragon (perché), vol (dragon qui tourne).
class_name DragonDecor
extends Node3D

var flyers: Array = []   # [{node, cx, cz, r, h, a, v}]
var _mats := {}

func _m(k: String, c: Color, glow := false) -> Material:
	# teintes assombries : l'éclairage de Brumeval est réglé pour les textures de jeu3d (sinon tout paraît blanc)
	if not _mats.has(k): _mats[k] = P1Mats.glow(c, 2.0) if glow else P1Mats.flat(c.darkened(0.7), 0.9, 0.0)
	return _mats[k]

func build(list: Array, rn) -> int:
	var basalt := _m("basalte", Color(0.22, 0.21, 0.25)); var stone := _m("pierre", Color(0.45, 0.43, 0.46))
	var ochre := _m("ocre", Color(0.55, 0.42, 0.28)); var bone := _m("os", Color(0.86, 0.82, 0.7))
	var n := 0
	for d in list:
		var x := float(d.x); var z := float(d.z); var s := float(d.get("s", 1.0)); var y: float = rn.height(x, z)
		var node := Node3D.new(); node.position = Vector3(x, y, z); node.rotation.y = float(d.get("rot", 0.0)); add_child(node); n += 1
		match str(d.type):
			"falaise":
				node.add_child(P1Mats.cyl(1.6 * s, 6.0 * s, basalt, Vector3(0, 3.0 * s, 0), 0.9 * s))
				node.add_child(P1Mats.cyl(1.0 * s, 3.5 * s, basalt, Vector3(0.9 * s, 1.7 * s, 0.6 * s), 0.5 * s))
			"rocher":
				var r := P1Mats.sphere(0.9 * s, stone, Vector3(0, 0.45 * s, 0)); r.scale = Vector3(1.2, 0.8, 1.0); node.add_child(r)
			"menhir":
				node.add_child(P1Mats.box(Vector3(0.6, 2.4, 0.4) * s, stone, Vector3(0, 1.2 * s, 0)))
				var g: Array = d.get("glow", [0.6, 0.8, 1.0])
				node.add_child(P1Mats.box(Vector3(0.62, 0.18, 0.42) * s, _m("lueur_%s" % str(g), Color(g[0], g[1], g[2]), true), Vector3(0, 1.7 * s, 0)))
			"nid":
				for k in 9:
					var a := TAU * k / 9.0
					node.add_child(P1Mats.sphere(0.32 * s, ochre, Vector3(cos(a) * 1.0 * s, 0.2 * s, sin(a) * 1.0 * s)))
				for k in int(d.get("oeufs", 2)):
					var e := P1Mats.sphere(0.25 * s, _m("oeuf", Color(0.75, 0.7, 0.85)), Vector3((k - 1) * 0.35 * s, 0.35 * s, 0)); e.scale = Vector3(1, 1.3, 1); node.add_child(e)
			"grotte":
				node.add_child(P1Mats.sphere(2.4 * s, basalt, Vector3(0, 1.0 * s, 0)))
				node.add_child(P1Mats.box(Vector3(1.4, 1.6, 0.2) * s, _m("noir", Color(0.03, 0.03, 0.05)), Vector3(0, 0.8 * s, 2.3 * s)))
			"stele":
				node.add_child(P1Mats.box(Vector3(1.0, 2.8, 0.35) * s, stone, Vector3(0, 1.4 * s, 0)))
				node.add_child(P1Mats.box(Vector3(0.7, 1.2, 0.05) * s, _m("gravure", Color(0.9, 0.75, 0.4), true), Vector3(0, 1.6 * s, 0.19 * s)))
			"pilier":
				node.add_child(P1Mats.cyl(0.7 * s, 4.5 * s, stone, Vector3(0, 2.25 * s, 0), 0.55 * s))
				node.add_child(P1Mats.cyl(1.1 * s, 0.3 * s, stone, Vector3(0, 4.6 * s, 0)))
			"os":
				for k in 4:
					var c := P1Mats.cyl(0.08 * s, 1.6 * s, bone, Vector3(0, 0.7 * s, (k - 1.5) * 0.45 * s), 0.05 * s); c.rotation.x = 0.0; c.rotation.z = 0.5; node.add_child(c)
				var sk := P1Mats.box(Vector3(0.8, 0.5, 1.1) * s, bone, Vector3(0.9 * s, 0.25 * s, 0)); node.add_child(sk)
			"gradin":
				node.add_child(P1Mats.box(Vector3(2.4, 0.5, 1.0) * s, stone, Vector3(0, 0.25 * s, 0)))
			"fresque":
				node.add_child(P1Mats.box(Vector3(4.5, 3.2, 0.5) * s, stone, Vector3(0, 1.6 * s, 0)))
				for sx in [-1.0, 1.0]:   # deux puissances qui tendent les mains au-dessus d'un monde en formation (Bible 16.56)
					node.add_child(P1Mats.box(Vector3(0.5, 1.6, 0.06) * s, _m("fresque_%d" % int(sx), Color(0.95, 0.8, 0.45) if sx < 0 else Color(0.55, 0.45, 0.9), true), Vector3(1.2 * s * sx, 1.8 * s, 0.27 * s)))
				node.add_child(P1Mats.sphere(0.45 * s, _m("monde", Color(0.5, 0.75, 0.65), true), Vector3(0, 1.1 * s, 0.3 * s)))
			"cristal":
				var g: Array = d.get("glow", [0.6, 0.4, 1.0])
				var cr := P1Mats.cyl(0.35 * s, 1.8 * s, _m("cristal_%s" % str(g), Color(g[0], g[1], g[2]), true), Vector3(0, 0.9 * s, 0), 0.0); cr.rotation.z = 0.15; node.add_child(cr)
			"dragon":
				var dc: Array = d.get("col", [0.4, 0.35, 0.45])
				node.add_child(DragonModel.new().build(Color(dc[0], dc[1], dc[2]), s))
			"vol":
				var dc: Array = d.get("col", [0.4, 0.35, 0.45])
				var dm := DragonModel.new().build(Color(dc[0], dc[1], dc[2]), s, true); node.add_child(dm)
				flyers.append({"node": node, "cx": x, "cz": z, "r": float(d.r), "h": y + float(d.h), "a": float(d.get("rot", 0.0)), "v": 0.12 + 0.03 * flyers.size()})
	return n

func _process(dt: float) -> void:
	for f in flyers:
		f.a += dt * f.v
		var n: Node3D = f.node
		n.position = Vector3(f.cx + cos(f.a) * f.r, f.h + sin(f.a * 2.0) * 1.5, f.cz + sin(f.a) * f.r)
		n.rotation.y = -f.a   # tangent au cercle
