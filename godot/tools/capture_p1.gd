# Captures de la scène Phase 1 en rendu réel (OpenGL sous Xvfb) : vues fixes pour les rapports.
# Usage : xvfb-run godot --path godot --rendering-driver opengl3 -s res://tools/capture_p1.gd -- <dossier> <mode>
extends SceneTree
var W: Phase1World
var out := ""
func frames(n: int) -> void:
	for i in n: await physics_frame
func shot(name: String) -> void:
	await process_frame; await process_frame
	root.get_viewport().get_texture().get_image().save_png(out + name + ".png"); print("capture ", name)
func _initialize() -> void:
	var a := OS.get_cmdline_user_args()
	out = a[0].trim_suffix("/") + "/"; var mode: String = a[1] if a.size() > 1 else "scene"
	W = load("res://scenes/phase1/phase1_core.tscn").instantiate(); root.add_child(W)
	await frames(30)
	for m in W.mobs: m.chase = false
	match mode:
		"scene":
			await shot("p1_03_vue_depart")
			W.cam.yaw = PI * 0.75; W.cam.pitch = -0.5; await frames(30); await shot("p1_03_vue_terrain")
			W.hero.global_position = Vector3(7, 0.05, -2); W.cam.yaw = 0.0; W.cam.pitch = -0.3; await frames(10)
			Input.action_press("p1_right"); await frames(120); Input.action_release("p1_right")
			print("x contre le mur : %.2f" % W.hero.global_position.x)
			await shot("p1_03_contre_le_mur")
		_:
			if W.has_method("capture_" + mode): await W.call("capture_" + mode, self)
	quit(0)
