# B-02 : intérieurs en coupe des 6 bâtiments où l'on entre, cycle jour / nuit (jour de 8 min, couleurs de jeu3d),
# portes fermées la nuit sauf l'auberge et la chapelle, lanternes, voûte de la grotte, sauvegarde de l'heure.
extends GutTest

var W: BrumevalWorld
const PATH := "user://test_b02_save.json"

func before_each():
	W = load("res://scenes/phase2/brumeval.tscn").instantiate()
	add_child_autofree(W)
	await wait_physics_frames(20)
	W.day.auto = false
	W.quest.step = P2IntroQuest.DONE   # la maison abandonnée déborde de la zone du garde (comme dans jeu3d)

func after_each():
	Input.action_release("p1_forward")
	if FileAccess.file_exists(PATH): DirAccess.remove_absolute(ProjectSettings.globalize_path(PATH))

func _door(id: String) -> Dictionary:
	for d in W.v4.D.doors: if d.b == id: return d
	return {}

func _walk_through(id: String) -> void:
	var d := _door(id)
	var o := W.v4.to_world(float(d.out.x), float(d.out.z), 0.3); var i := W.v4.to_world(float(d["in"].x), float(d["in"].z), 0.3)
	var dir := (i - o); dir.y = 0; dir = dir.normalized()
	W.hero.global_position = o - dir * 1.2; W.hero.velocity = Vector3.ZERO
	W.cam.yaw = atan2(-dir.x, -dir.z)
	await wait_physics_frames(5)
	Input.action_press("p1_forward"); await wait_physics_frames(70); Input.action_release("p1_forward")
	await wait_physics_frames(3)

func test_cycle_jour_nuit():
	assert_eq(W.day.speed, 24.0 / 480.0, "un jour complet en 8 minutes (DAY.speed de jeu3d)")
	assert_almost_eq(W.day.h, 9.5, 0.2, "départ à 9 h 30")
	W.day.auto = true; var h0 := W.day.h
	await wait_seconds(1.0)
	assert_almost_eq(W.day.h - h0, 0.05, 0.03, "1 s réelle = 0,05 h de jeu")
	W.day.auto = false
	W.day.set_hour(13.0); assert_eq(W.day.night, 0.0); assert_almost_eq(W.day.sun.light_energy, 2.7 * P2DayNight.SUN_K, 0.01)
	W.day.set_hour(0.0); assert_eq(W.day.night, 1.0, "nuit")
	W.day.set_hour(19.0); assert_between(W.day.night, 0.05, 0.7, "crépuscule interpolé")

func test_portes_fermees_la_nuit():
	W.day.set_hour(12.0)
	for id in ["echoppe", "edran", "liora", "abandon"]: assert_false(W.door_locked(id), id + " ouverte le jour")
	W.day.set_hour(23.0)
	for id in ["echoppe", "edran", "liora", "abandon"]: assert_true(W.door_locked(id), id + " verrouillée la nuit")
	for id in ["auberge", "chapelle"]: assert_false(W.door_locked(id), id + " reste ouverte la nuit")
	W.day.set_hour(6.5); assert_false(W.door_locked("echoppe"), "rouverte au matin")

func test_entrer_le_jour_bloque_la_nuit():
	W.day.set_hour(12.0)
	await _walk_through("echoppe")
	assert_eq(W.inside_building, "echoppe", "on entre dans l'échoppe de Maëlle le jour")
	assert_false(W.v4.roofs["echoppe"].visible, "toit masqué (intérieur en coupe)")
	W.day.set_hour(23.0); await wait_physics_frames(3)
	assert_false(W.door_locked("echoppe"), "la porte du bâtiment où l'on se trouve ne se verrouille pas")
	await _walk_through("edran")
	assert_ne(W.inside_building, "edran", "maison d'Édran verrouillée la nuit")
	assert_true(W.v4.roofs["edran"].visible)

func test_les_six_interieurs_accessibles():
	W.day.set_hour(12.0)
	for id in ["auberge", "echoppe", "edran", "liora", "abandon", "chapelle"]:
		await _walk_through(id)
		assert_eq(W.inside_building, id, "entrée dans " + id)
		assert_false(W.v4.roofs[id].visible, "toit de %s masqué" % id)
	W.hero.global_position = Vector3(48, 0.3, 66); await wait_physics_frames(4)
	await wait_process_frames(3)   # P6 : un chargement de région peut regrouper plusieurs pas physiques dans une image
	for id in W.v4.roofs: if id != "grotte": assert_true(W.v4.roofs[id].visible, "toit de %s visible dehors" % id)

func test_textes_des_portes():
	W.day.set_hour(23.0); await wait_physics_frames(3)
	for n in W.npcs: n.set_shown(false)   # B-03 : un habitant qui passe près de la porte serait plus proche
	var d := _door("edran")
	W.hero.global_position = W.v4.to_world(float(d.out.x), float(d.out.z), 0.3); await wait_physics_frames(3)
	assert_true(W.interact()); assert_eq(W.ui.last_text, "La porte est verrouillée : on dort, à l'intérieur.")
	W.ui.close()
	var f := _door("famA")
	W.hero.global_position = W.v4.to_world(float(f.out.x), float(f.out.z), 0.3); await wait_physics_frames(3)
	assert_true(W.interact()); assert_eq(W.ui.last_text, "La porte est fermée à clé.")
	W.ui.close()

func test_lanternes_et_feu():
	W.day.set_hour(12.0)
	var lamps := W.lanterns.filter(func(l): return l.name.begins_with("Lanterne"))
	var fire := W.lanterns.filter(func(l): return l.name.begins_with("Feu"))
	assert_gt(lamps.size(), 0); assert_gt(fire.size(), 0)
	for l in lamps: assert_eq(l.light_energy, 0.0, "lanterne éteinte le jour")
	for l in fire: assert_gt(l.light_energy, 0.0, "feu de forge allumé")
	W.day.set_hour(23.0)
	for l in lamps: assert_gt(l.light_energy, 1.0, "lanterne allumée la nuit")

func test_voute_de_la_grotte():
	W.quest.step = P2IntroQuest.DONE
	var C: Dictionary = W.v4.D.water.CAVE
	W.hero.global_position = W.v4.to_world((float(C.x0) + float(C.x1)) / 2.0, (float(C.z0) + float(C.z1)) / 2.0, 0.3)
	await wait_physics_frames(4)
	assert_true(W.in_cave); assert_false(W.v4.roofs["grotte"].visible, "voûte masquée dans la grotte")

func test_heure_sauvegardee():
	W.save_sys.path = PATH
	W.day.set_hour(21.25); W.save_sys.save()
	W.day.set_hour(8.0)
	W.save_sys.load_save()
	assert_almost_eq(W.day.h, 21.25, 0.01)
