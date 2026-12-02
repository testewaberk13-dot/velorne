# Captures de la démo dark fantasy (Forward+ / Vulkan logiciel sous Xvfb).
# xvfb-run godot --path godot --rendering-driver vulkan -s res://tools/capture_dark.gd -- <dossier>
extends SceneTree
func _initialize() -> void:
	var out: String = OS.get_cmdline_user_args()[0].trim_suffix("/") + "/"
	var d := DemoDarkFantasy.new(); root.add_child(d)
	for k in 5: await process_frame
	for i in DemoDarkFantasy.SHOTS.size():
		d.shot(i)
		for k in 40: await process_frame
		root.get_viewport().get_texture().get_image().save_png(out + "dark_%d.png" % (i + 1)); print("capture ", i + 1)
	quit(0)
