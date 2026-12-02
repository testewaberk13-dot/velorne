## Saga de Vélorne dans le monde Godot (socle N1) : relie le moteur narratif (état, quêtes, dialogues, événements)
## à BrumevalWorld. C'est le seul fichier du moteur qui connaît la scène.
##  - lit godot/data/narratif/saga.json (les 17 arcs, leurs conditions d'entrée et de sortie) ;
##  - fournit au moteur les « faits » du monde (missions de l'ancien moteur P2Narr, heure, objets, lieux découverts) ;
##  - exécute ses « actions » (lancer une ancienne mission, donner un objet, message) ;
##  - prend la parole quand un PNJ a une scène narrative, et lance les cinématiques par zones et par états ;
##  - sauvegarde son état dans flags.saga (format vel_td_save_v1 inchangé).
class_name NarrSaga
extends Node

const SAGA := "res://data/narratif/saga.json"

var w: BrumevalWorld
var state := NarrState.new()
var logic: NarrLogic
var quests: NarrQuests
var dialogues: NarrDialogues
var director: NarrDirector
var arcs: Array = []
var _scan_t := 0.0
var _fade: ColorRect

func setup(world: BrumevalWorld) -> void:
	w = world; name = "Saga"
	logic = NarrLogic.new(state, _fact, _act)
	quests = NarrQuests.new(state, logic); quests.load_dir("narr")
	dialogues = NarrDialogues.new(state, logic); dialogues.load_dir()
	director = NarrDirector.new(state, logic, dialogues); director.load_dir()
	director.present = _present; director.message = func(t): w.hero.message.emit(t)
	director.bubble = func(k, t): var n := w.npc(k); if n: n.say(t)
	director.fade = _do_fade
	var s = JSON.parse_string(FileAccess.get_file_as_string(SAGA))
	arcs = s.get("arcs", []) if s is Dictionary else []
	if s is Dictionary: _place_npcs(s.get("pnj_a_placer", []))
	if s is Dictionary: consequences = s.get("consequences_monde", [])
	if s is Dictionary: portals = s.get("portails", [])
	state.changed.connect(func(_k = null, _v = null): apply_world_consequences())
	apply_world_consequences()
	if w.bridge and w.bridge.has_signal("enemy_killed"): w.bridge.enemy_killed.connect(on_enemy_killed)
	if not P1Mats.headless():
		var cl := CanvasLayer.new(); cl.layer = 20; add_child(cl)
		_fade = ColorRect.new(); _fade.color = Color(0, 0, 0, 0); _fade.set_anchors_preset(Control.PRESET_FULL_RECT)
		_fade.mouse_filter = Control.MOUSE_FILTER_IGNORE; cl.add_child(_fade)

# ------------------------------------------------------------------ faits et actions du monde
func _fact(n: String, arg):
	match n:
		"narr_done": return w.narr != null and w.narr.narrDone(str(arg))
		"narr_active": return w.narr != null and w.narr.narrStep(str(arg)) >= 0
		"narr_clue": return w.narr != null and w.narr.narrClue(str(arg))
		"place_seen": return w.narr != null and w.narr.N.disc.has(str(arg))
		"hour": return w.day.h if w.day else 12.0
		"intro_done": return w.quest != null and w.quest.is_done()
		"main_accepted": return w.main_quest_accepted
		"item": return int(w.inventory.get(str(arg), 0))
		"arc": return current_arc()
		"item_gte": return int(w.inventory.get(str(arg[0]), 0)) >= int(arg[1])
		"jamais": return false
		"places_count_gte": return w.narr != null and w.narr.N.disc.size() >= int(arg)
	return null

func _act(n: String, arg) -> void:
	match n:
		"narr_start":
			if w.narr and w.narr.mission_avail(str(arg)): w.narr.start_mission(str(arg))
		"give":
			var k := str(arg[0]) if arg is Array else str(arg); var c := int(arg[1]) if arg is Array else 1
			w.inventory[k] = int(w.inventory.get(k, 0)) + c
		"message": w.hero.message.emit(str(arg))
		"reward":
			if w.narr and arg is Dictionary:
				var got: Array = w.narr.grant(arg)
				if not got.is_empty(): w.hero.message.emit("Récompense : " + ", ".join(got))
		_: push_warning("NarrSaga : action inconnue %s" % n)

func _present(who: String, text: String, opts: Array) -> void:
	w.ui.show_dialog(who, text, opts)

func _do_fade(t: float) -> void:
	if _fade == null: return
	var tw := create_tween(); tw.tween_property(_fade, "color:a", 1.0, t * 0.5); tw.tween_property(_fade, "color:a", 0.0, t * 0.5)

# ------------------------------------------------------------------ arcs
## Arc en cours : le dernier arc dont la condition d'entrée est vraie et la condition de sortie fausse.
func current_arc() -> int:
	var cur := 1
	for a in arcs:
		if logic.check(a.get("entree")) and not logic.check(a.get("sortie", {"flag": "__jamais__"})): cur = int(a.n)
	return cur

# ------------------------------------------------------------------ parole aux PNJ
func npc_ids(n: P2Npc) -> Array: return [n.key, n.npc_name]

## Priorité absolue, avant les dialogues habituels : étape « parler » ou « choix » d'une quête du nouveau moteur,
## puis scène narrative unique du PNJ.
func talk_scene(n: P2Npc) -> bool:
	var ids := npc_ids(n)
	var hit := quests.peek("talk", ids)
	if not hit.is_empty():
		var st: Dictionary = hit.step; var qid := str(hit.id)
		if str(st.get("dialogue", "")) != "" and dialogues.defs.has(str(st.dialogue)):
			dialogues.run(str(st.dialogue), _present, func(): quests.advance(qid))
		else:
			w.ui.show_dialog(n.npc_name, str(st.get("dit", "…")), [["Continuer", func(): quests.advance(qid)]])
		return true
	hit = quests.peek("choice", ids)
	if not hit.is_empty(): _choice(n, str(hit.id), hit.step); return true
	var id := dialogues.pick(n.key, ["scene"])
	if id == "": return false
	dialogues.run(id, _present)
	return true

func _choice(n: P2Npc, qid: String, st: Dictionary) -> void:
	var opts := []
	for o in st.get("options", []):
		var lab := str(o[0]); var val = o[1]; var txt := str(o[2]) if o.size() > 2 else ""
		opts.append([lab, func():
			state.choose(str(st.get("cle", qid)), val)
			state.log("choix", "%s — choix : « %s »." % [quests.def(qid).get("titre", qid), lab])
			w.ui.show_dialog(n.npc_name, txt, [["Terminer", func(): quests.advance(qid)]])])
	w.ui.show_dialog(n.npc_name, str(st.get("question", "")), opts)

## Offres de quêtes du nouveau moteur, puis répliques d'état : appelées si l'ancien moteur n'a rien à dire.
func talk_late(n: P2Npc) -> bool:
	var offers := quests.offers_for(npc_ids(n))
	if not offers.is_empty():
		var q: Dictionary = quests.def(offers[0])
		var dlg := str(q.get("dialogue_offre", ""))
		if dlg != "" and dialogues.defs.has(dlg): dialogues.run(dlg, _present)
		else:
			var extra := ("<br><br><small>%s · niveau conseillé %d</small>" % [q.get("titre", ""), int(q.niveau)]) if q.get("niveau") != null else ""
			w.ui.show_dialog(n.npc_name, str(q.get("offre", "")) + extra, [["Accepter", func(): quests.start(str(q.id))], ["Plus tard", null]])
		return true
	var r := dialogues.pick(n.key, ["repliques"])
	if r == "": return false
	dialogues.run(r, _present)
	return true

## Lieu examiné (appelé par P2Narr.read_place) : texte trouvé par une étape « inspect » du nouveau moteur.
func place_extra(place_id: String) -> String:
	var hit := quests.peek("inspect", place_id)
	return ("<br><br><i>%s</i>" % hit.step.trouve) if not hit.is_empty() and str(hit.step.get("trouve", "")) != "" else ""
func on_place_read(place_id: String) -> void:
	quests.notify("inspect", place_id)

## Ennemi vaincu (signal du pont de combat) : étapes « kill ».
func on_enemy_killed(e) -> void:
	if e == null or e.get("data") == null: return
	var k := str(e.data.id)
	if k.begins_with("boss_"): state.set_flag("tue_" + k)   # un boss vaincu le reste pour la saga
	quests.notify("kill", k)

## Étapes « visit » : le héros arrive près d'un lieu de lore (positions de P2Narr, coordonnées locales du village).
func _check_visits() -> void:
	if w.narr == null or w.ui.is_open: return
	var P := Vector2(w.hero.global_position.x - w.v4.OX, w.hero.global_position.z - w.v4.OZ)
	var hp := w.hero.global_position
	for qid in quests.active_ids():
		var st := quests.cur_step(qid)
		if str(st.get("type", "")) == "go" and st.has("at"):
			if Vector2(hp.x, hp.z).distance_to(Vector2(float(st.at[0]), float(st.at[1]))) > float(st.get("r", 4.0)): continue
			if str(st.get("dialogue", "")) != "" and dialogues.defs.has(str(st.dialogue)):
				dialogues.run(str(st.dialogue), _present, func(): quests.advance(qid))
			elif str(st.get("trouve", "")) != "":
				w.ui.show_dialog(str(st.get("lieu", st.get("texte", ""))), str(st.trouve), [["Continuer", func(): quests.advance(qid)]])
			else: quests.advance(qid)
			return
		if str(st.get("type", "")) != "visit" or not w.narr.PLACE.has(str(st.cible)): continue
		if (w.narr.PLACE[str(st.cible)].pos as Vector2).distance_to(P) > 3.0: continue
		var pid := str(st.cible); w.narr.discover(pid)
		if str(st.get("dialogue", "")) != "" and dialogues.defs.has(str(st.dialogue)):
			dialogues.run(str(st.dialogue), _present, func(): quests.advance(qid))
		else:
			w.ui.show_dialog(str(w.narr.PLACE[pid].data.n), w.narr.place_text(pid) + (("<br><br><i>%s</i>" % st.trouve) if str(st.get("trouve", "")) != "" else ""), [["Continuer", func(): quests.advance(qid)]])
		return

## Étapes « kill » avec « apparition » : les ennemis de mission apparaissent quand le héros approche (à moins de 16 m),
## dans la région chargée qui contient le point (comme missionSpawns de jeu3d).
var spawned := {}
func _spawn_mission_enemies() -> void:
	var hp := w.hero.global_position
	for qid in quests.active_ids():
		var st := quests.cur_step(qid)
		if str(st.get("type", "")) != "kill" or not st.has("apparition"): continue
		var ap: Dictionary = st.apparition
		var at := Vector2(float(ap.at[0]), float(ap.at[1]))
		if Vector2(hp.x, hp.z).distance_to(at) > 16.0: continue
		var alive: Array = (spawned.get(qid, []) as Array).filter(func(e): return is_instance_valid(e) and e.is_alive())
		var need := int(st.get("n", 1)) - int(state.quests[qid].get("n", 0))
		if alive.size() >= need: continue
		var path := "res://data/res/ennemis/%s.tres" % str(ap.kind)
		if not ResourceLoader.exists(path): continue
		var rn = null
		if w.streamer:
			for rid in w.streamer.loaded:
				var r = w.streamer.loaded[rid]
				if r.covers(at.x, at.y): rn = r
		if rn == null and (load(path) as EnemyData).ai == "dragon": continue   # dragon : attendre que sa région soit chargée
		for i in range(alive.size(), need):
			var a := float(i) / maxf(1.0, need) * TAU
			var q := at + Vector2(cos(a), sin(a)) * 2.0
			var y := w.ground_y(q.x, q.y)
			if rn != null:
				var qq: Vector2 = rn.nearest_reachable(q.x, q.y, 6.0)
				if qq != Vector2.INF: q = qq
				y = rn.height(q.x, q.y)
			var e := P1Enemy.new(); e.name = "Saga_%s_%d" % [ap.kind, i]; w.add_child(e)
			e.setup(load(path), Vector3(q.x, y + 0.05, q.y), Color(0.75, 0.6, 0.9), false); e.hero = w.hero; e.respawn_s = 1e9
			w.bridge.register_enemy(e)
			if (e.data as EnemyData).ai == "dragon":
				# dragons légendaires (boss 022-024) : IA dédiée ; les abris se posent sur un sol atteignable
				var dai := DragonAI.new(); dai.name = "DragonIA"; e.add_child(dai); dai.setup(e, w.hero, w)
				# silhouette de dragon à la place du corps provisoire (capsule)
				for c in e.get_children(): if c is MeshInstance3D: c.visible = false
				var dc := {"varkharys": Color(0.75, 0.35, 0.12), "neragor": Color(0.12, 0.3, 0.45), "tharzul": Color(0.4, 0.42, 0.7)}
				e.add_child(DragonModel.new().build(dc.get(dai.kind, Color(0.4, 0.3, 0.4)), 1.4, dai.kind == "tharzul"))
				if rn != null: dai.snap = func(v: Vector3) -> Vector3:
					var g: Vector2 = rn.nearest_reachable(v.x, v.z, 4.0)
					return v if g == Vector2.INF else Vector3(g.x, rn.height(g.x, g.y), g.y)
			else:
				var ai := EnemyAI.new(); ai.name = "IA"; e.add_child(ai); ai.setup(e, w.hero, {"kind": "melee", "color": "jaune", "detect": 14.0})
			alive.append(e)
		spawned[qid] = alive

## PNJ que la saga doit placer elle-même (absents des anciens systèmes), visibles selon leur condition.
var placed := {}
func _place_npcs(list: Array) -> void:
	for d in list:
		if w.npc(str(d.key)) != null or w.narr == null: continue
		var pos: Vector2 = w.narr._spot(float(d.tx), float(d.ty), 0.5)
		if pos == Vector2.INF: continue
		pos = w.v4.nearest_free(pos.x, pos.y, 0.35)   # jamais dans un mur (même règle que les PNJ de P2Narr)
		var npc := P2Npc.new()
		npc.setup({"name": str(d.nom), "role": "narr"}, w.v4.to_world(pos.x, pos.y), str(d.key), str(d.look) + "_walk")
		w.add_child(npc); w.npcs.append(npc); placed[str(d.key)] = d
	_sync_placed()

func _sync_placed() -> void:
	for k in placed:
		var n := w.npc(k)
		if n: n.set_shown(logic.check(placed[k].get("quand")))

# ------------------------------------------------------------------ boucle
func _process(dt: float) -> void:
	director.tick(dt)
	_scan_t -= dt
	if _scan_t > 0.0 or w.hero == null: return
	_scan_t = 0.25
	var p := w.hero.global_position
	_check_portals()
	_check_visits()
	_spawn_mission_enemies()
	_sync_placed()
	if not w.ui.is_open: director.scan(p.x, p.z)

# ------------------------------------------------------------------ portails (seuil du Monde des Dragons)
## saga.json « portails » : [{id, nom, region, at, r, region_vers, vers, quand, message}] — passage vers une région hors carte.
var portals: Array = []
var _portal_nodes := {}
var _portal_cd := 0.0
func _check_portals() -> void:
	if w.streamer == null: return
	_portal_cd = maxf(0.0, _portal_cd - 0.25)
	var hp := w.hero.global_position
	for p in portals:
		var on: bool = w.streamer.loaded.has(str(p.region)) and logic.check(p.get("quand", {}))
		var vis = _portal_nodes.get(p.id)
		if on and (vis == null or not is_instance_valid(vis)):
			var R0: RegionNode = w.streamer.loaded[str(p.region)]
			var n := Node3D.new(); n.name = "Portail_" + str(p.id); R0.add_child(n)
			n.global_position = Vector3(float(p.at[0]), R0.height(float(p.at[0]), float(p.at[1])), float(p.at[1]))
			var ring := P1Mats.cyl(float(p.r), 0.04, P1Mats.glow(Color(0.55, 0.75, 1.0), 2.0, 0.5), Vector3(0, 0.05, 0)); n.add_child(ring)
			n.add_child(P1Mats.cyl(0.25, 3.2, P1Mats.glow(Color(0.7, 0.85, 1.0), 2.5, 0.6), Vector3(-float(p.r), 1.6, 0)))
			n.add_child(P1Mats.cyl(0.25, 3.2, P1Mats.glow(Color(0.7, 0.85, 1.0), 2.5, 0.6), Vector3(float(p.r), 1.6, 0)))
			_portal_nodes[p.id] = n
		elif not on and vis != null and is_instance_valid(vis): vis.queue_free(); _portal_nodes.erase(p.id)
		if on and _portal_cd <= 0.0 and Vector2(hp.x, hp.z).distance_to(Vector2(float(p.at[0]), float(p.at[1]))) <= float(p.r):
			use_portal(p); return

func use_portal(p: Dictionary) -> bool:
	var R2: RegionNode = w.streamer.load_region(str(p.region_vers))
	if R2 == null: return false
	var g: Vector2 = R2.nearest_reachable(float(p.vers[0]), float(p.vers[1]), 8.0)
	if g == Vector2.INF: g = Vector2(float(p.vers[0]), float(p.vers[1]))
	w.hero.global_position = Vector3(g.x, R2.height(g.x, g.y) + 0.3, g.y); w.hero.velocity = Vector3.ZERO
	_portal_cd = 2.0
	if str(p.get("message", "")) != "": w.hero.message.emit(str(p.message))
	state.set_flag("portail_" + str(p.id))
	if _fade: _do_fade(0.6)
	return true

# ------------------------------------------------------------------ conséquences sur le monde
## saga.json « consequences_monde » : [{quand, region, meteo}] — ex. la défaite d'un dragon légendaire calme la météo de sa région.
var consequences: Array = []
var applied_consequences := {}
func apply_world_consequences() -> void:
	if w == null or w.get("regions") == null: return
	for c in consequences:
		var key := "%s/%s" % [c.get("region", ""), JSON.stringify(c.get("quand", {}))]
		if applied_consequences.has(key) or not logic.check(c.get("quand", {})): continue
		var db: Dictionary = w.regions.regions_database
		if db.has(str(c.region)) and c.has("meteo"): db[str(c.region)].weather = (c.meteo as Dictionary).duplicate()
		applied_consequences[key] = true

# ------------------------------------------------------------------ sauvegarde (flags.saga)
func to_dict() -> Dictionary: return state.to_dict()
func from_dict(d: Dictionary) -> void:
	if d.is_empty(): return
	state.from_dict(d)
	_sync_placed()
	apply_world_consequences()

func journal_bbcode() -> String:
	var L := ["[b]Saga — Arc %d : %s[/b]" % [current_arc(), arc_title(current_arc())]]
	for id in quests.active_ids(): L.append("• %s — %s" % [quests.def(id).get("titre", id), quests.hint(id)])
	return "\n".join(L)

func arc_title(n: int) -> String:
	for a in arcs:
		if int(a.n) == n: return str(a.titre)
	return ""
