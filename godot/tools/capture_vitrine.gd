# Captures de la zone vitrine (Forward+, Vulkan logiciel sous Xvfb).
extends SceneTree
var V: VitrineBrumeval
func _vue(nom: String, out: String, pos: Vector2, yaw: float, pitch: float, dist: float, frames := 50) -> void:
	V.heros.global_position = Vector3(pos.x, V.hauteur(pos.x, pos.y) + 0.2, pos.y); V.heros.velocity = Vector3.ZERO
	V.heros.cam_yaw = yaw; V.heros.cam_pitch = pitch; V.heros.bras.spring_length = dist; V.heros.corps.rotation.y = yaw
	for k in frames: await process_frame
	root.get_viewport().get_texture().get_image().save_png(out + nom + ".png"); print("capture ", nom)
func _initialize() -> void:
	var out: String = OS.get_cmdline_user_args()[0].trim_suffix("/") + "/"
	V = VitrineBrumeval.new(); root.add_child(V)
	for k in 10: await process_frame
	await _vue("v1_depart_chemin", out, Vector2(0, 84), 0.0, -0.12, 4.2)
	await _vue("v2_feu_de_camp_aldric", out, V.CAMP + Vector2(-1, 6), 0.35, -0.2, 4.5)
	V.set_etape(1)
	await _vue("v3_sanctuaire_loup_garou", out, V.SANCTUAIRE + Vector2(2, 7), 0.1, -0.15, 5.0, 90)
	V.loup.blesser(9999.0, V.heros.global_position); V.set_etape(3)
	V.heros.global_position = Vector3(V.FALAISE.x, V.hauteur(V.FALAISE.x, V.FALAISE.y) + 0.2, V.FALAISE.y)
	for k in 30: await process_frame
	await _vue("v4_falaise_dragon", out, V.FALAISE + Vector2(0, 8), 0.0, 0.22, 6.0, 40)
	await _vue("v5_foret_vue_haute", out, Vector2(-6, 46), 0.4, -0.55, 7.0)
	quit(0)
