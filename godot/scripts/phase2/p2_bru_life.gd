## Vie de Brumeval (B-04) : les 25 animaux du village pilote (setupAnimals / updateCritters de js3d/brumevalLife.js),
## les 15 objets à examiner, les 7 secrets (doAction, discover), l'évolution du village (réparation de la maison des
## Vey, fête, bibliothèque d'Édran, statue de grenouille) et le journal des secrets. Textes de story.js mot pour mot.
class_name P2BruLife
extends Node

var w: BrumevalWorld
var v4: P2BrumevalV4
var crit: Array = []
var rng := RandomNumberGenerator.new()
var specials := {}
var bookcase_open := 0.0
var bookcase_target := 0.0
var bookcase_seg: CollisionShape3D
var bookcase_home: Vector3
var prev_h := 0.0
const BOOKS := ["Chroniques du Zénith", "Traité de l'Aube", "Contes du Crépuscule", "Herbier des Brumes", "Annales de la Lune"]
const BOOK_ORDER := [1, 0, 2]
const ITEM_NAMES := {"registre": "Registre de Brumeval", "carte": "Fragment de carte", "cle_aube": "Clé de l'aube", "pendentif": "Pendentif d'argent « Pour Ilya »", "lettre_torven": "Lettre scellée « À mon frère Torven »"}
const STORY := ["ab_lettre", "ab_berceau", "ab_portrait", "ab_journal"]

func setup(world: BrumevalWorld) -> void:
	w = world; v4 = w.v4; name = "VieDeBrumeval"; rng.seed = 20261124
	var ev: Node3D = (load(P2BrumevalV4.DIR + "brumeval_v4_evolution.glb") as PackedScene).instantiate()
	ev.name = "Evolution"; v4.add_child(ev)
	for c in ev.get_children():
		specials[str(c.name)] = c
		c.visible = bool(v4.D.evolution.get(str(c.name), {}).get("visible", true))
	if specials.has("bibliotheque"): bookcase_home = specials.bibliotheque.position
	for cs in v4.col_root.get_children():
		if cs.has_meta("kind") and cs.get_meta("kind") == "bibliothèque": bookcase_seg = cs
	_relocate_outside()
	_setup_animals()
	prev_h = w.day.h
	apply_evolution()

# ------------------------------------------------------------------ animaux
func _setup_animals() -> void:
	var AN: Dictionary = w.villagers.V.animals
	var coop: Dictionary = v4.D.coop; var pen: Dictionary = v4.D.pen
	for i in 6:
		_add("poule", {"x": lerpf(coop.x0, coop.x1, rng.randf()), "z": lerpf(coop.z0, coop.z1, rng.randf()), "area": coop, "beh": "peck", "speed": 0.9}.merged({"tint": "#c8905a"} if i % 3 == 0 else {}), AN)
	for i in 5:
		_add("mouton", {"x": lerpf(float(pen.x0) + 1, float(pen.x1) - 1, rng.randf()), "z": lerpf(float(pen.z0) + 1, float(pen.z1) - 1, rng.randf()), "area": pen, "beh": "graze", "speed": 0.55, "scale": 0.9 + rng.randf() * 0.25}.merged({"tint": "#8a8078"} if i == 3 else {}), AN)
	var eb: Dictionary = v4.D.pois.ecurie_box
	_add("cheval", {"x": eb.x, "z": eb.z, "beh": "horse", "home": eb}, AN)
	for i in 3:
		_add("canard", {"beh": "duck", "ang": i * 0.5, "rad": 2.2, "speed": 0.25, "swim": true}.merged({"tint": "#e0d8c8"} if i == 2 else {}), AN)
	for i in 7:
		var a := rng.randf() * 6.28; var r := 3.6 + rng.randf() * 2.8
		_add("oiseau", {"x": cos(a) * r, "z": sin(a) * r, "beh": "bird", "hx": cos(a) * r, "hz": sin(a) * r}, AN)
	var ab: Dictionary = v4.buildings.auberge
	var c := v4.l2w(ab, 2.4, float(ab.d) / 2.0 + 0.9)
	_add("chat", {"x": c.x, "z": c.y, "beh": "cat", "home": {"x": c.x, "z": c.y}, "speed": 1.1, "tint": "#ffffff"}, AN).id = "mousse"
	_add("chien", {"x": 2, "z": -4, "beh": "dog", "speed": 2.4}, AN).id = "pataud"
	var fox := _add("renard", {"x": 39, "z": 1.5, "beh": "fox", "speed": 3.4, "wp": [[39, 1.5], [43.5, 5.5], [42.5, 10.5], [41.5, 13.7]], "wi": 0}, AN)
	fox.id = "renard"

func _add(k: String, opts: Dictionary, AN: Dictionary) -> P2Critter:
	var c := P2Critter.new(); c.setup(k, AN[k], opts, rng); v4.add_child(c); crit.append(c)
	c.position = Vector3(c.lx, v4.walk_h(c.lx, c.lz), c.lz)
	return c

func critter(id: String) -> P2Critter:
	for c in crit:
		if c.id == id: return c
	return null

func _step(c: P2Critter, tx: float, tz: float, sp: float, dt: float) -> Array:   # [arrivé, en mouvement]
	var dx := tx - c.lx; var dz := tz - c.lz; var d := sqrt(dx * dx + dz * dz)
	if d < 0.05: c.vx = 0; c.vz = 0; return [true, false]
	var s := minf(d, sp * dt); c.vx = dx / d; c.vz = dz / d; c.lx += dx / d * s; c.lz += dz / d * s
	return [false, true]

func _hero_local() -> Vector2: return Vector2(w.hero.global_position.x - v4.OX, w.hero.global_position.z - v4.OZ)
func _hero_face() -> float:
	var f := -w.hero.visual.global_transform.basis.z if "visual" in w.hero and w.hero.visual else Vector3(0, 0, -1)
	return atan2(f.x, f.z)

## updateCritters de brumevalLife.js.
func _update_critters(dt: float) -> void:
	var P := _hero_local(); var h := w.day.h
	for c in crit:
		c.t += dt; c.st -= dt
		if c.bubble_t > 0.0:
			c.bubble_t -= dt
			if c.bubble_t <= 0.0 and c.bubble: c.bubble.visible = false
		var pd := Vector2(c.lx, c.lz).distance_to(P)
		match c.beh:
			"peck", "graze":
				var ar: Dictionary = c.o.area
				if pd < 2.2 and c.beh == "peck":
					var a := atan2(c.lx - P.x, c.lz - P.y)
					c.tx = clampf(c.lx + sin(a) * 1.5, ar.x0 + 0.3, ar.x1 - 0.3); c.tz = clampf(c.lz + cos(a) * 1.5, ar.z0 + 0.3, ar.z1 - 0.3); c.state = "walk"; c.st = 1.0
				if c.st <= 0.0:
					if c.state == "walk" or rng.randf() < 0.4: c.state = "eat"; c.st = 1.5 + rng.randf() * 3.0
					else:
						c.state = "walk"; c.st = 4.0
						c.tx = clampf(c.lx + (rng.randf() - 0.5) * 3, ar.x0 + 0.3, ar.x1 - 0.3); c.tz = clampf(c.lz + (rng.randf() - 0.5) * 3, ar.z0 + 0.3, ar.z1 - 0.3)
					if c.beh == "graze" and rng.randf() < 0.08: c.say("Bêê…", 2.0)
					if c.beh == "peck" and rng.randf() < 0.05: c.say("Cot !", 1.5)
				if c.state == "walk":
					if _step(c, c.tx, c.tz, c.speed, dt)[0]: c.st = 0.0
					c.set_frame(int(c.t * 6) % 2)
				else:
					c.vx = 0; c.vz = 0; c.set_frame(2 if int(c.t * (3.0 if c.beh == "peck" else 0.8)) % 2 else 0)
			"horse":
				c.set_frame(int(c.t * 0.7) % 2)
				if c.st <= 0.0:
					c.st = 5.0 + rng.randf() * 6.0; c.tx = float(c.o.home.x) + (rng.randf() - 0.5) * 1.2; c.tz = float(c.o.home.z) + (rng.randf() - 0.5) * 0.6
				_step(c, c.tx if c.tx != null else c.lx, c.tz if c.tz != null else c.lz, 0.4, dt)
			"duck":
				var Pd: Dictionary = v4.D.water.POND
				c.o.ang = float(c.o.ang) + dt * c.speed * (1.0 + sin(c.t * 0.3) * 0.3)
				var r := float(c.o.rad) + sin(c.t * 0.21) * 0.6
				var nx := float(Pd.x) + cos(c.o.ang) * r; var nz := float(Pd.z) + sin(c.o.ang) * r * 0.85
				c.vx = nx - c.lx; c.vz = nz - c.lz; c.lx = nx; c.lz = nz; c.set_frame(int(c.t * 2) % 2)
				c.position = Vector3(c.lx, -0.68, c.lz); c.draw(w.cam.yaw); continue
			"bird":
				if c.state == "fly":
					c.fly += dt * 3.5; _step(c, c.o.fx, c.o.fz, 5.0, dt); c.set_frame(2)
					if c.st <= 0.0: c.state = "back"
				elif c.state == "back":
					c.fly = maxf(0.0, c.fly - dt * 2.5)
					if _step(c, c.o.hx, c.o.hz, 4.0, dt)[0] and c.fly <= 0.0: c.state = "idle"
					c.set_frame(2)
				else:
					c.fly = 0.0
					if pd < 3.2:
						c.state = "fly"; c.st = 10.0 + rng.randf() * 8.0
						var a := atan2(c.lx - P.x, c.lz - P.y) + (rng.randf() - 0.5)
						c.o.fx = c.lx + sin(a) * 25.0; c.o.fz = c.lz + cos(a) * 25.0
					else:
						if c.st <= 0.0:
							c.st = 0.6 + rng.randf() * 1.6; c.o.hop = rng.randf() < 0.5; c.tx = c.lx + (rng.randf() - 0.5) * 0.8; c.tz = c.lz + (rng.randf() - 0.5) * 0.8
						if c.o.get("hop", false): _step(c, c.tx, c.tz, 0.8, dt)
						c.set_frame(int(c.t * 4) % 2)
			"cat":
				var day := h > 8.0 and h < 19.0
				if float(c.o.get("follow", 0.0)) > 0.0:
					c.o.follow = float(c.o.follow) - dt
					if pd > 1.6:
						var hf := _hero_face()
						_step(c, P.x - sin(hf) * 1.0, P.y - cos(hf) * 1.0, minf(3.2, 1.0 + pd), dt); c.set_frame(int(c.t * 8) % 2)
					else: c.set_frame(3)
				elif day:
					if Vector2(c.lx - float(c.o.home.x), c.lz - float(c.o.home.z)).length() > 0.2:
						_step(c, c.o.home.x, c.o.home.z, c.speed, dt); c.set_frame(int(c.t * 7) % 2)
					else: c.set_frame(2)
				else:
					if c.st <= 0.0:
						c.st = 4.0 + rng.randf() * 6.0
						var a := rng.randf() * 6.28; var r := 2.0 + rng.randf() * 6.0
						var x := float(c.o.home.x) + cos(a) * r; var z := float(c.o.home.z) + sin(a) * r
						if w.villagers.walkable_at(x, z): c.tx = x; c.tz = z
					if c.tx != null and not _step(c, c.tx, c.tz, c.speed, dt)[0]: c.set_frame(int(c.t * 7) % 2)
					else: c.set_frame(3)
			"dog":
				var g: P2Npc = w.npc("hugues")
				if g == null: continue
				var gf := g.figure.face if g.figure else 0.0
				var dtx := g.lx - sin(gf) * 1.3 + 0.6; var dtz := g.lz - cos(gf) * 1.3
				var d := Vector2(dtx - c.lx, dtz - c.lz).length()
				if d > 0.4: _step(c, dtx, dtz, minf(4.0, 1.0 + d * 1.2), dt); c.set_frame(int(c.t * 9) % 2)
				else: c.set_frame(2)
				c.visible = g.shown
				if pd < 2.0 and rng.randf() < dt * 0.3: c.say("Waf !", 1.2)
			"fox":
				var night_ok := h >= 21.0 or h < 5.0
				var wp: Array = c.o.wp
				if not night_ok or w.bru.found.has("renard"):
					c.visible = false; c.lx = float(wp[0][0]); c.lz = float(wp[0][1]); c.o.wi = 0; continue
				var wi := int(c.o.wi)
				if wi >= wp.size(): c.visible = false; continue
				c.visible = true
				var at := Vector2(float(wp[wi][0]) - c.lx, float(wp[wi][1]) - c.lz).length() < 0.15
				if at:
					c.set_frame(2)
					if pd < 6.5:
						if wi < wp.size() - 1: c.o.wi = wi + 1
						else:
							w.bru.flags["renard"] = 1; c.visible = false; c.o.wi = wp.size()
							w.hero.message.emit("Le renard blanc a disparu près d’une souche creuse…")
				else:
					_step(c, float(wp[wi][0]), float(wp[wi][1]), c.speed, dt); c.set_frame(int(c.t * 10) % 2)
		c.position = Vector3(c.lx, v4.walk_h(c.lx, c.lz) + c.fly, c.lz)
		if c.o.get("swim", false): c.position.y = -0.68
		c.draw(w.cam.yaw)

# ------------------------------------------------------------------ objets, secrets, évolution
## Objets du village pilote posés hors de la région jouable ou sur une case bloquée (panneau d'entrée au sud, souche du
## renard à l'est, dans une collision du monde du jeu) :
## déplacés sur la case atteignable la plus proche dans la région, avec un modèle visible (CHOIX 49). Les objets de la
## maison abandonnée restent à leur place (la maison est jouable).
var relocated := {}
func _relocate_outside() -> void:
	for it in v4.D.interact:
		var lx := float(it.x); var lz := float(it.z)
		if v4.in_v4(lx, lz) or (v4.in_region(lx, lz) and v4.blocked(lx, lz, 0.3) == ""): continue
		var ok := func(x: float, z: float) -> bool: return v4.in_region(x, z) and v4.blocked(x, z, 0.4) == ""
		var q: Vector2 = v4.nearest_reachable(lx, lz, 10.0, ok)
		if q == Vector2.INF: continue
		relocated[str(it.id)] = [Vector2(lx, lz), q]
		it.x = q.x; it.z = q.y
		if str(it.id) == "panneau" and not P1Mats.headless():
			var n := Node3D.new(); n.name = "PanneauBrumeval"; v4.add_child(n); n.position = Vector3(q.x + 0.9, v4.walk_h(q.x + 0.9, q.y), q.y)
			n.add_child(P1Mats.box(Vector3(0.12, 1.8, 0.12), P1Mats.flat(Color(0.4, 0.28, 0.18)), Vector3(0, 0.9, 0)))
			n.add_child(P1Mats.box(Vector3(1.1, 0.5, 0.06), P1Mats.flat(Color(0.55, 0.41, 0.26)), Vector3(0, 1.55, 0)))

## nearestAction de brumevalLife.js (hors PNJ) : chat (1,3 m), objets (rayon propre, intérieur requis), portes.
func nearest_action() -> Dictionary:
	var P := _hero_local(); var best := {}; var bd := 1e9
	var inB := w.inside_building
	var cat := critter("mousse")
	if cat and cat.visible:
		var d := Vector2(cat.lx, cat.lz).distance_to(P)
		if d < 1.3 and d < bd: bd = d; best = {"type": "cat", "label": "Caresser le chat", "d": d}
	for it in v4.D.interact:
		var ins = it.get("inside")
		if ins != null and str(ins) != inB: continue
		var d := Vector2(float(it.x), float(it.z)).distance_to(P)
		if d < float(it.r) and d < bd + 0.3: bd = d; best = {"type": "it", "it": it, "label": str(it.label), "d": d}
	return best

func discover(id: String) -> void:
	if w.bru.found.has(id): return
	w.bru.found[id] = Time.get_unix_time_from_system()
	var s: Dictionary = v4.D.secrets[id]
	w.hero.message.emit("Secret découvert — %s (niveau %d : %s)" % [s.name, int(s.lvl), v4.D.levels[int(s.lvl)]])
	check_evolution()

func _say(lines: Array, then := Callable(), choices := []) -> void:
	_say_i(lines, 0, then, choices)

func _say_i(lines: Array, i: int, then: Callable, choices: Array) -> void:
	var title := "Brumeval"
	var last := i >= lines.size() - 1
	if last and not choices.is_empty():
		var opts := []
		for k in choices.size(): opts.append([str(choices[k]), (func(kk): if then.is_valid(): then.call(kk)).bind(k)])
		w.ui.show_dialog(title, str(lines[i]), opts)
	elif last: w.ui.show_dialog(title, str(lines[i]), [["Fermer", func(): if then.is_valid(): then.call(-1)]])
	else: w.ui.show_dialog(title, str(lines[i]), [["Suite", func(): _say_i(lines, i + 1, then, choices)]])

## doAction de brumevalLife.js (chat et objets).
func do_action(a: Dictionary) -> void:
	var T: Dictionary = v4.D.text; var S: Dictionary = w.bru
	if a.type == "cat":
		var c := critter("mousse"); c.o.follow = 45.0; c.say("Rrrr… rrr…", 3.0)
		if not S.found.has("chat"): _say(["Le chat s'étire, ronronne bruyamment et se frotte contre vos jambes.", "Sur son collier, un petit médaillon : « Mousse ». Il semble décidé à vous suivre un moment."], func(_k): discover("chat"))
		return
	var id := str(a.it.id)
	match id:
		"initiales": _say(T.initiales_re if S.found.has("initiales") else T.initiales, func(_k): discover("initiales"))
		"puits": _say(T.puits)
		"panneau": _say(T.panneau)
		"note_edran": S.flags["note"] = 1; S.flags["hint_bibliotheque"] = 1; _say(T.note_edran)
		"livres":
			if S.found.has("bibliotheque") or bookcase_target > 0.0: _say(["La bibliothèque reste écartée. Derrière, la petite pièce d'Édran."]); return
			_say(T.livres_intro, func(_k): _book(0))
		"coffre_edran":
			if bookcase_target <= 0.0: return
			if not S.items.has("registre"): S.items["registre"] = 1; _say(T.coffre_edran)
			else: _say(["Le coffre ne contient plus que de la poussière."])
		"grotte_runes": _say(T.grotte_runes)
		"grotte_coffre":
			if not S.items.has("carte"): S.items["carte"] = 1; _say(T.grotte_coffre, func(_k): discover("grotte"))
			else: _say(T.grotte_vide)
		"grenouille":
			var dawn := w.day.h >= 5.0 and w.day.h < 7.2
			if S.items.has("cle_aube"): _say(T.grenouille_vu)
			elif dawn: S.items["cle_aube"] = 1; apply_evolution(); _say(T.grenouille_aube, func(_k): discover("grenouille"))
			else: _say(T.grenouille_jour)
		"souche_renard":
			if S.items.has("pendentif"): _say(T.souche_vide)
			elif S.flags.has("renard"): S.items["pendentif"] = 1; _say(T.souche_renard, func(_k): discover("renard"))
			else: _say(T.souche_jour)
		"ab_lettre", "ab_berceau", "ab_portrait", "ab_journal":
			var before := STORY.filter(func(k): return S.story.has(k)).size()
			S.story[id] = 1; S.flags["hint_maison"] = 1
			var after := STORY.filter(func(k): return S.story.has(k)).size()
			if after == 4 and before < 4: _say(T[id], func(_k): _say(T.ab_trace_toutes))
			else: _say(T[id])
		"ab_plancher":
			var all := STORY.all(func(k): return S.story.has(k))
			if not all: _say(T.ab_plancher_tot)
			elif S.items.has("lettre_torven"): _say(T.ab_plancher_vide)
			elif not S.items.has("cle_aube"): _say(T.ab_plancher_ferme)
			else: S.items["lettre_torven"] = 1; _say(T.ab_plancher_ok, func(_k): discover("maison"))

## Énigme de la bibliothèque d'Édran : trois livres à enfoncer dans l'ordre (Traité de l'Aube, Chroniques du Zénith,
## Contes du Crépuscule), comme dans jeu3d.
func _book(k: int) -> void:
	var q: String = ["Quel livre enfoncer en premier ?", "Le livre s’enfonce avec un léger déclic. Et ensuite ?", "Un deuxième déclic. Le dernier ?"][k]
	_say([q], func(c):
		if c != BOOK_ORDER[k]: _say(v4.D.text.livres_ko); return
		if k < 2: _book(k + 1); return
		bookcase_target = 1.0
		if bookcase_seg: bookcase_seg.set_deferred("disabled", true)
		_say(v4.D.text.livres_ok, func(_k): discover("bibliotheque")), BOOKS)

## checkEvolution de brumevalLife.js : réparation de la maison des Vey (un jour de jeu), fête après 4 secrets.
func check_evolution() -> void:
	var S: Dictionary = w.bru; var now := float(S.day) + w.day.h / 24.0
	if S.flags.has("torven_lettre") and int(S.repair) == 0:
		S.repair = 1; S.repairAt = now; w.hero.message.emit("Torven commence à réparer la maison des Vey."); w.villagers.refresh_scheds()
	if int(S.repair) == 1 and now - float(S.repairAt) >= 1.0:
		S.repair = 2; w.hero.message.emit("La maison des Vey est réparée."); w.villagers.refresh_scheds()
	if S.found.size() >= 4 and not S.fete:
		S.fete = 1; w.hero.message.emit("Brumeval prépare une fête : rendez-vous sur la place, le soir venu !"); w.villagers.refresh_scheds()
	apply_evolution()

func apply_evolution() -> void:
	var S: Dictionary = w.bru; var rep := int(S.repair)
	if specials.has("ab_echafaudage"): specials.ab_echafaudage.visible = rep == 1
	if specials.has("ab_toit_repare"): specials.ab_toit_repare.visible = rep == 2 and w.inside_building != "abandon"
	for k in ["ab_toit_ancien", "ab_toit_ancien_bord"]:
		if specials.has(k): specials[k].visible = rep != 2 and w.inside_building != "abandon"
	if specials.has("ab_planches"): specials.ab_planches.visible = rep != 2
	if specials.has("fete"): specials.fete.visible = bool(S.fete) and (w.day.h >= 16.0 or w.day.h < 1.0)
	if S.found.has("bibliotheque") and bookcase_target <= 0.0:
		bookcase_target = 1.0
		if bookcase_seg: bookcase_seg.set_deferred("disabled", true)
	if specials.has("statue_yeux"):
		var on: bool = S.items.has("cle_aube")
		for mi in specials.statue_yeux.find_children("*", "MeshInstance3D", true, false):
			var m := StandardMaterial3D.new(); m.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
			m.albedo_color = Color("#7aff9a") if on else Color("#3a4a38"); (mi as MeshInstance3D).material_override = m

func statue_awake() -> bool: return w.bru.items.has("cle_aube")

func _process(dt: float) -> void:
	if w == null or w.day == null: return
	_update_critters(dt)
	# bibliothèque qui coulisse (axe z local du bâtiment, 1,25 m)
	bookcase_open = lerpf(bookcase_open, bookcase_target, minf(1.0, dt * 1.5))
	if specials.has("bibliotheque"):
		var b: Dictionary = v4.buildings[str(v4.D.bookcase.building)]
		var dir := Vector3(sin(float(b.rot)), 0, cos(float(b.rot)))
		specials.bibliotheque.position = bookcase_home + dir * bookcase_open * float(v4.D.bookcase.slide)
	# changement de jour et d'heure
	var h := w.day.h
	if h < prev_h - 12.0: w.bru.day = int(w.bru.day) + 1; check_evolution()
	elif int(h) != int(prev_h): check_evolution()
	prev_h = h

## bruJournal de brumevalLife.js : secrets par niveau (✔ trouvé, … indice, ??? inconnu), objets, maison, village.
func journal_bbcode() -> String:
	var S: Dictionary = w.bru; var SE: Dictionary = v4.D.secrets
	var ids := SE.keys(); var n := ids.filter(func(i): return S.found.has(i)).size()
	var s := "[b]Journal de Brumeval[/b]\nSecrets : %d / %d\n" % [n, ids.size()]
	for lvl in [1, 2, 3, 4, 5]:
		for id in ids:
			if int(SE[id].lvl) != lvl: continue
			var line: String = ("✔ " + str(SE[id].name)) if S.found.has(id) else (("… " + str(SE[id].hint)) if S.flags.has("hint_" + id) else "???")
			s += "[font_size=13]Niv. %d · %s[/font_size] — %s\n" % [lvl, v4.D.levels[lvl], line]
	var objs := []
	for k in S.items: objs.append(ITEM_NAMES.get(k, k))
	s += "Objets : " + (", ".join(objs) if not objs.is_empty() else "—") + "\n"
	var tr := STORY.filter(func(k): return S.story.has(k)).size()
	if tr > 0: s += "Maison abandonnée : %d/4 indices.\n" % tr
	if int(S.repair) == 2: s += "La maison des Vey est réparée. "
	elif int(S.repair) == 1: s += "Torven répare la maison des Vey. "
	if S.fete: s += "La fête de Brumeval a lieu chaque soir sur la place."
	return s
