# Captures : écran de création, puis le personnage dans la forêt.
extends SceneTree
func _shot(out: String, nom: String, n := 40) -> void:
	for k in n: await process_frame
	root.get_viewport().get_texture().get_image().save_png(out + nom + ".png"); print("capture ", nom)
func _initialize() -> void:
	var out: String = OS.get_cmdline_user_args()[0].trim_suffix("/") + "/"
	var c: CreationPersonnage = load("res://scenes/vitrine/creation_personnage.tscn").instantiate(); root.add_child(c)
	await _shot(out, "c1_creation_homme", 40)
	c.h.r.genre = 0.0; c.h.r.muscle = 0.45; c.h.teint = HumainReglable.TEINTS[2]; c.h.couleur_cheveux = HumainReglable.CHEVEUX[5]; c.h.tenue = "mage"; c.h.coiffure = "long01"; c.h.appliquer(); c._synchro()
	await _shot(out, "c2_creation_femme", 25)
	c._zoom = 1.0; c._placer_camera()
	await _shot(out, "c3_visage", 25)
	c._zoom = 0.0; c._placer_camera()
	HumainReglable.choisi = c.h.exporter(); HumainReglable.choisi.r.genre = 1.0; HumainReglable.choisi.tenue = "voyageur"; HumainReglable.choisi.teint = HumainReglable.TEINTS[1]; HumainReglable.choisi.cheveux = HumainReglable.CHEVEUX[1]; HumainReglable.choisi.cheveux_visibles = true; HumainReglable.choisi.coiffure = "short04"
	c.queue_free()
	var V: VitrineBrumeval = VitrineBrumeval.new(); root.add_child(V)
	for k in 10: await process_frame
	var p := V.CAMP + Vector2(-1, 6)
	V.heros.global_position = Vector3(p.x, V.hauteur(p.x, p.y) + 0.2, p.y); V.heros.cam_yaw = 2.6; V.heros.cam_pitch = -0.12; V.heros.bras.spring_length = 3.2; V.heros.corps.rotation.y = 2.6 + PI
	await _shot(out, "c4_heros_feu_de_camp", 60)
	print("c4 ok")
	V.heros.entree_test = Vector2(0, -1); V.heros.cam_yaw = 0.0
	await _shot(out, "c5_heros_marche", 40)
	V.heros.entree_test = Vector2.ZERO; V.heros.frapper()
	await _shot(out, "c6_heros_attaque", 6)
	quit(0)
