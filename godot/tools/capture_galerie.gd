# Galerie des ressources installées (créatures Grab3D, nature Poly Haven) dans l'ambiance dark fantasy.
# xvfb-run godot --path godot --rendering-driver vulkan -s res://tools/capture_galerie.gd -- <dossier>
extends SceneTree
const G3 := "res://assets/externes/creatures/grab3d/files/grab3d/%s/preview.glb"
func _place(parent: Node3D, path: String, at: Vector3, size: float, yaw := 0.6) -> Node3D:
	if not ResourceLoader.exists(path): print("absent ", path); return null
	var n: Node3D = (load(path) as PackedScene).instantiate(); parent.add_child(n)
	var ab := AABB(); var first := true
	for mi in n.find_children("*", "MeshInstance3D", true, false):
		var a: AABB = (mi as MeshInstance3D).global_transform * (mi as MeshInstance3D).get_aabb()
		ab = a if first else ab.merge(a); first = false
	var k := size / maxf(0.01, maxf(ab.size.x, maxf(ab.size.y, ab.size.z)))
	n.scale = Vector3.ONE * k; n.rotation.y = yaw
	n.position = at - Vector3(ab.get_center().x * k, ab.position.y * k, ab.get_center().z * k)
	return n
func _initialize() -> void:
	var out: String = OS.get_cmdline_user_args()[0].trim_suffix("/") + "/"
	var d := DemoDarkFantasy.new(); d.galerie = true; root.add_child(d)
	for k in 5: await process_frame
	var g := Node3D.new(); root.add_child(g)
	var dragons := ["dragon", "wyvern", "chinese-dragon", "crystal-dragon", "hydra", "phoenix"]
	var betes := ["griffin", "gargoyle", "werewolf", "stone-golem", "yeti", "kraken", "spirit-stag", "kitsune-fox", "horror-monster", "mimic-chest"]
	for i in dragons.size(): _place(g, G3 % dragons[i], Vector3(-15 + i * 6.0, d.ground_h(-15 + i * 6.0, -6), -6), 5.0, 0.4)
	for i in betes.size(): _place(g, G3 % betes[i], Vector3(-18 + i * 4.0, d.ground_h(-18 + i * 4.0, 4), 4), 2.6, 0.5)
	var P := "res://assets/externes/nature_realiste/polyhaven/"
	_place(g, P + "nature/boulder_01/boulder_01.gltf", Vector3(-8, d.ground_h(-8, 12), 12), 2.5)
	_place(g, P + "nature/bark_debris_01/bark_debris_01.gltf", Vector3(-3, d.ground_h(-3, 12), 12), 2.5)
	_place(g, P + "nature/coast_rocks_01/coast_rocks_01.gltf", Vector3(3, d.ground_h(3, 12), 12), 4.0)
	_place(g, P + "props/Lantern_01/Lantern_01.gltf", Vector3(7, d.ground_h(7, 12), 12), 0.8)
	_place(g, P + "props/antique_katana_01/antique_katana_01.gltf", Vector3(9, d.ground_h(9, 12) + 0.3, 12), 1.2)
	var cam := Camera3D.new(); cam.fov = 55; root.add_child(cam); cam.current = true
	for s in [["galerie_dragons", Vector3(0, 6, 14), Vector3(0, 2, -6)], ["galerie_creatures", Vector3(-1, 3.5, 13), Vector3(-1, 1, 4)], ["galerie_nature", Vector3(0, 2.6, 18), Vector3(0, 0.8, 12)]]:
		cam.position = s[1]; cam.look_at(s[2])
		for k in 40: await process_frame
		root.get_viewport().get_texture().get_image().save_png(out + s[0] + ".png"); print("capture ", s[0])
	quit(0)
