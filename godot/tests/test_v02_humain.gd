# Personnage humain réglable (MakeHuman CC0 + motion capture CMU) et écran de création.
extends GutTest

func test_humain_reglable():
	var h := HumainReglable.new(); add_child_autofree(h); await wait_frames(2)
	assert_not_null(h.squelette); assert_eq(h.squelette.get_bone_count(), 31)
	assert_gt(h.corps.mesh.get_blend_shape_count(), 80, "formes de réglage")
	for a in ["marche", "course", "repos", "attaque", "attaque2"]: assert_true(h.anim.has_animation(a), "animation " + a)
	var tete := func(): return h.squelette.get_bone_global_rest(h.squelette.find_bone("Head")).origin.y
	h.r.taille = 0.0; h.appliquer(); var petit: float = tete.call()
	h.r.taille = 1.0; h.appliquer(); var grand: float = tete.call()
	assert_gt(grand - petit, 0.1, "le squelette suit la taille (%.2f → %.2f m)" % [petit, grand])
	assert_between(grand, 1.5, 2.2, "taille plausible")
	h.r.genre = 0.0; h.appliquer()
	assert_gt(h.corps.get_blend_shape_value(h._formes["macro_female_young_averagemuscle_averageweight"]), 0.1, "corps féminin")
	var d := h.exporter(); var h2 := HumainReglable.new(); add_child_autofree(h2); await wait_frames(2); h2.importer(d)
	assert_eq(h2.r.genre, 0.0, "réglages transmis")

func test_ecran_de_creation():
	var c: CreationPersonnage = load("res://scenes/vitrine/creation_personnage.tscn").instantiate()
	add_child_autofree(c); await wait_frames(3)
	assert_not_null(c.h); assert_gt(c._curseurs.size(), 20, "curseurs de réglage")
	(c._curseurs.genre as HSlider).value = 0.2
	assert_almost_eq(float(c.h.r.genre), 0.2, 0.001)
	HumainReglable.choisi = c.h.exporter()
	assert_false(HumainReglable.choisi.is_empty())
