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
	# une sauvegarde laissée par une session précédente afficherait le menu Continuer / Nouvelle partie
	# (jeu en pause) : le pilote part d'une partie neuve.
	if FileAccess.file_exists("user://velorne_phase1_save.json"): DirAccess.remove_absolute(ProjectSettings.globalize_path("user://velorne_phase1_save.json"))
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
		"controleur":
			W.hero.global_position = Vector3(0, 0.05, 6); await frames(10)
			W.hero.toggle_lock(); await frames(40); await shot("p1_04_verrouillage")
			Input.action_press("p1_aim"); await frames(40); await shot("p1_04_visee_trajectoire"); Input.action_release("p1_aim")
			await frames(20); W.hero.jump(); await frames(10); await shot("p1_04_saut")
			await frames(40); W.hero.dodge(); await frames(6); await shot("p1_04_esquive")
			print("journal : verrou=%s, visée testée, saut, esquive" % W.lock.current.name)
		"jauges":
			await frames(20)
			W.hero.cast(4); W.hero.health.damage(35)
			Input.action_press("p1_forward"); Input.action_press("p1_sprint"); await frames(90)
			Input.action_release("p1_forward"); Input.action_release("p1_sprint")
			W.hero.jump(); await frames(4)
			print("jauges : PV %.0f, mana %.0f, endurance %.0f" % [W.hero.hp, W.bridge.caster.mp, W.hero.stamina])
			await shot("p1_05_jauges_en_usage")
		"levitation":
			W.hero.global_position = Vector3(22, 0.05, 27); W.cam.yaw = 0.0; W.cam.pitch = -0.25; await frames(20)
			W.hero.stamina_c.max_value = 200; W.hero.stamina = 200
			W.hero.levitation.try_takeoff(); await frames(30); await shot("p1_06_decollage")
			Input.action_press("p1_jump"); await frames(120); Input.action_release("p1_jump")
			Input.action_press("p1_forward"); await frames(70); await shot("p1_06_au_dessus_de_la_tour"); await frames(80); Input.action_release("p1_forward")
			print("lévitation : y = %.2f, z = %.2f, état %s" % [W.hero.global_position.y, W.hero.global_position.z, W.hero.state_name])
			W.hero.levitation.toggle(); await frames(60); await shot("p1_06_descente_planee")
		"degats":
			await frames(20)
			for spec in [[Vector3(-3, 0, 4), DamageSystem.RED], [Vector3(0, 0, 3), DamageSystem.YELLOW], [Vector3(3, 0, 4), DamageSystem.BLUE]]:
				W.add_child(DamageSystem.AreaEffect.new(W.hero, spec[0], 1.6, 2.0, {"dmg": 10, "color": spec[1]}))
			await frames(50); await shot("p1_07_telegraphes_rouge_jaune_bleu")
			W.hero.guarding = true; W.hero.guard_pressed_at = Time.get_ticks_msec() / 1000.0
			var r := DamageSystem.hit_hero(W.hero, {"dmg": 20, "color": DamageSystem.YELLOW, "attacker": W.mobs[1], "from": W.hero.global_position + Vector3(0, 0, -2)})
			await frames(8); await shot("p1_07_parade"); W.hero.guarding = false
			print("parade : ", r.result)
			W.hero.global_position = W.mobs[1].global_position + Vector3(0, 0, 1.6); await frames(10)
			W.hero.lock.current = W.mobs[1]; W.hero.attack(); await frames(4); await shot("p1_07_coup_arme_recul")
		"armes":
			W.hero.global_position = Vector3(0, 0.05, -1.0); await frames(15)
			W.hero.lock.current = W.dummies[1]; W.cam.pitch = -0.3
			for id in W.hero.weapons.ORDER:
				W.hero.weapons.equip(id); await frames(8)
				W.hero.weapons._busy = 0.0
				var n := W.hero.weapons.attack(id == "katana")
				await frames(4 if id != "arc" else 12)
				await shot("p1_08_%s" % id)
				print("arme %s : touches %d, durée d'un coup %.2f s, allonge %.2f m" % [id, n, W.hero.weapons.swing_time(), W.hero.weapons.reach_m(false)])
				await frames(40)
				W.hero.global_position = Vector3(0, 0.05, -1.0)
		"ennemis":
			W.hero.health.max_value = 9999; W.hero.health.value = 9999; W.cam.pitch = -0.5
			for e in W.fighters:
				W.hero.global_position = e.global_position + Vector3(0, 0, 3.5); W.cam.yaw = 0.0
				for i in 400:
					await frames(1)
					W.hero.global_position = e.global_position + Vector3(0, 0, 3.5 if e.ai.combat.kind != "melee" else 1.6)
					if e.ai.state == EnemyAI.S.ATTACK and e.ai._t > e.ai.combat.windup * 0.5: break
				await shot("p1_09_telegraphe_%s" % e.name.to_lower())
				await frames(60)
				print("%s : état %s, attaques %d, PV héros perdus %d" % [e.name, e.ai.NAMES[e.ai.state], e.ai.attacks_done, int(9999 - W.hero.hp)])
		"boss":
			var B: P1Enemy = W.boss
			W.hero.health.max_value = 99999; W.hero.health.value = 99999; W.cam.pitch = -0.45
			var shots := {}
			for p in [1, 2, 3]:
				B.target.hp = B.target.max_hp * [0.9, 0.5, 0.2][p - 1]
				for i in 500:
					await frames(1)
					W.hero.global_position = B.global_position + Vector3(0, 0, 6.0); W.cam.yaw = 0.0
					var ai: BossAI = B.ai
					if ai.state == BossAI.S.ATTACK and ai._t > 0.5 and not shots.has(ai._attack) and shots.size() < 5:
						shots[ai._attack] = true; await shot("p1_10_phase%d_%s" % [ai.phase, ai._attack])
			print("boss : attaques vues ", (B.ai as BossAI).attacks_log, " phase finale ", (B.ai as BossAI).phase)
			W.bridge.world.damage(B.target, 99999, false, Vector2.ZERO, 0, 0, "feu"); await frames(10); await shot("p1_10_vaincu")
		"hud":
			W.hero.global_position = Vector3(0, 0.05, 2); await frames(15)
			W.hero.toggle_lock(); W.hero.cast(0); W.hero.cast(2); W.hero.cast(4)
			await frames(30); W.hero.weapons.equip("lance"); W.hero.global_position = Vector3(0, 0.05, -0.6)
			await frames(10); W.hero.weapons._busy = 0.0; W.hero.weapons.attack(false); await frames(20)
			await shot("p1_11_hud_combat")
		"touch":
			W.touch.visible = true; await frames(10); await shot("p1_11_tactile")
		"menu":
			W.save_sys.path = "user://capture_menu_save.json"; W.save_sys.save()
			var menu := SaveSystem.StartMenu.new(W.save_sys); W.add_child(menu)
			await process_frame; await process_frame; await shot("p1_12_continuer_nouvelle_partie")
			menu._choose(true); await frames(5); await shot("p1_12_partie_chargee")
			W.save_sys.delete_save()
		_:
			if W.has_method("capture_" + mode): await W.call("capture_" + mode, self)
	quit(0)
