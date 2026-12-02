## Missions narratives de Brumeval (B-05) : arc « Débuts à Brumeval » (Q001 à Q008) de jeu3d, données de
## js/aventure_data.js et moteur traduit de js/aventure.js (lieux, personnages, étapes read / visit / talk / kill / item /
## choice, récompenses, indices, journal, appel d'Édran, fin d'arc). Textes repris mot pour mot.
class_name P2Narr
extends Node

const DATA := "res://data/brumeval_v4/aventure/arc_a1.json"
var w: BrumevalWorld
var v4: P2BrumevalV4
var A: Dictionary
var MISSIONS: Dictionary
## État (G.flags.narr de jeu3d) : missions (st 1 en cours, 2 terminée ; step ; n), indices, drapeaux, lieux découverts,
## événements, personnages rencontrés, journal, mission suivie.
var N := {"m": {}, "clue": {}, "ws": {}, "disc": {}, "ev": {}, "npc": {}, "ctx": {}, "log": [], "track": null, "seq": 0, "rel": {}, "rep": {}}
var PLACE := {}           # id → {data, pos (local), node, reachable}
var place_nodes := {}
var herbs: Array = []     # {pos, node, taken}
var spawned := {}         # mission → [P1Enemy]
var unreachable: Array = []

func setup(world: BrumevalWorld) -> void:
	w = world; v4 = w.v4; name = "Missions"
	A = JSON.parse_string(FileAccess.get_file_as_string(DATA)); MISSIONS = A.missions
	_place_places(); _place_npcs(); _place_herbs()
	sync_places()

# ------------------------------------------------------------------ conditions (traduites des fonctions de jeu3d)
func narrDone(id: String) -> bool: return (N.m.has(id) and int(N.m[id].st) == 2) or (w != null and w.saga != null and w.saga.state.is_done(id))   # N1 : quêtes jouées par le moteur de la saga
func narrStep(id: String) -> int: return int(N.m[id].step) if N.m.has(id) and int(N.m[id].st) == 1 else -1
func narrClue(k: String) -> bool: return N.clue.has(k)
func narrWs(k: String) -> bool: return N.ws.has(k)
func sideDoneId(_id: String) -> bool: return false
func has_style() -> bool: return w.quest.has_style()
func quest_main() -> int: return 1 if w.main_quest_accepted else 0

func cond(e) -> bool:
	if e == null: return true
	var src: String = str(e.__expr) if e is Dictionary else str(e)
	src = src.replace("hasStyleAny(G.player)", "has_style()").replace("G.quests.main", "quest_main()")
	src = src.replace("typeof sagaDone === 'function' && sagaDone()", "false").replace("===", "==").replace("!==", "!=")
	src = src.replace("&&", " and ").replace("||", " or ")
	var re := RegEx.create_from_string("!(?!=)"); src = re.sub(src, " not ", true)
	var ex := Expression.new()
	if ex.parse(src) != OK: push_warning("condition non traduite : " + src); return false
	var r = ex.execute([], self, false)
	return bool(r) if not ex.has_execute_failed() else false

# ------------------------------------------------------------------ lieux et personnages
## Position d'un point du jeu (cases) dans Brumeval : comme nearFreeReach de jeu3d, puis case atteignable la plus proche.
func _spot(tx: float, ty: float, dy := 0.625) -> Vector2:
	var lx := tx + 0.5 - v4.OX; var lz := ty + dy - v4.OZ
	var q := v4.nearest_reachable(lx, lz, 25.0)
	return q

func _place_places() -> void:
	for p in A.places:
		var pos := _spot(float(p.tx), float(p.ty))
		if pos == Vector2.INF: unreachable.append(p.id); continue
		PLACE[p.id] = {"data": p, "pos": pos}
		var n := Node3D.new(); n.name = "Lieu_" + str(p.id); n.position = v4.to_world(pos.x, pos.y); w.add_child(n)
		n.add_child(_lore_mesh(str(p.get("prop", ""))))
		if not P1Mats.headless():
			var l := Label3D.new(); l.text = str(p.n); l.position.y = 2.0; l.billboard = BaseMaterial3D.BILLBOARD_ENABLED; l.fixed_size = true
			l.pixel_size = 0.001; l.font_size = 28; l.outline_size = 8; l.modulate = Color(0.85, 0.8, 1.0); n.add_child(l)
		place_nodes[p.id] = n

## Modèle provisoire des objets de lieux (lore_rock, lore_stump, lore_pillar, lore_lamp, lore_fire, lore_grave, lore_bones…).
func _lore_mesh(prop: String) -> Node3D:
	var n := Node3D.new()
	var stone := P1Mats.flat(Color(0.55, 0.53, 0.5)); var wood := P1Mats.flat(Color(0.4, 0.28, 0.17))
	match prop:
		"lore_rock": n.add_child(P1Mats.box(Vector3(1.2, 0.35, 0.9), stone, Vector3(0, 0.17, 0)))
		"lore_stump", "lore_dead": n.add_child(P1Mats.cyl(0.45, 0.7, wood, Vector3(0, 0.35, 0)))
		"lore_pillar": n.add_child(P1Mats.cyl(0.3, 2.4, stone, Vector3(0, 1.2, 0)))
		"lore_lamp":
			n.add_child(P1Mats.cyl(0.06, 2.2, P1Mats.flat(Color(0.2, 0.2, 0.22)), Vector3(0, 1.1, 0)))
			n.add_child(P1Mats.sphere(0.16, P1Mats.glow(Color(1, 0.8, 0.45), 1.5), Vector3(0, 2.3, 0)))
		"lore_fire": n.add_child(P1Mats.cyl(0.4, 0.25, P1Mats.glow(Color(1, 0.5, 0.15), 2.0, 0.9), Vector3(0, 0.12, 0)))
		"lore_grave": n.add_child(P1Mats.box(Vector3(0.7, 1.0, 0.2), stone, Vector3(0, 0.5, 0)))
		"lore_bones": n.add_child(P1Mats.box(Vector3(1.0, 0.25, 0.8), P1Mats.flat(Color(0.85, 0.82, 0.74)), Vector3(0, 0.12, 0)))
		_: n.add_child(P1Mats.sphere(0.3, P1Mats.glow(Color(0.8, 0.7, 1.0), 1.2), Vector3(0, 0.5, 0)))
	return n

## Personnages de l'arc (NARR_NPCS) : ceux qui sont aussi habitants du village pilote (Édran, Torven, Liora) reçoivent
## leur rôle narratif ; les autres (Bérick, Néria, Orlan, Selyne) sont placés comme dans jeu3d. Maëlys l'artisane (PNJ du
## jeu, donneuse de Q002) est ajoutée à son poste du v4.
var pending_npcs: Array = []
func _place_npcs() -> void:
	for d in A.npcs:
		var n: P2Npc = w.npc(str(d.key))
		if n == null and str(d.key).begins_with("berick"):
			n = w.npc(str(d.key))
		if n != null: n.narr = str(d.key); n.narr_def = d; continue
		# P2 : un personnage placé dans une région pas encore construite (Bérick au désert) attend cette région (P6)
		if not v4.in_region(float(d.tx) - v4.OX, float(d.ty) - v4.OZ): pending_npcs.append(str(d.key)); continue
		var pos := _spot(float(d.tx), float(d.ty), 0.5)
		if pos == Vector2.INF: continue
		var npc := P2Npc.new()
		npc.setup({"name": d.name, "role": "narr"}, v4.to_world(pos.x, pos.y), str(d.key), str(d.look) + "_walk")
		npc.narr = str(d.key); npc.narr_def = d
		w.add_child(npc); w.npcs.append(npc)
	if w.npc("maelys_artisane") == null:
		var p := v4.nearest_free(14.2, 2.4)
		var m := P2Npc.new(); m.setup({"name": "Maëlys l'artisane", "role": "artisan"}, v4.to_world(p.x, p.y), "maelys_artisane", "npc_artisan_walk")
		w.add_child(m); w.npcs.append(m)
	sync_npcs()

## npcPresent de jeu3d : présence conditionnelle (Bérick part au désert après Q005).
func sync_npcs() -> void:
	for n in w.npcs:
		if n.narr_def.is_empty(): continue
		var want := cond(n.narr_def.get("when"))
		if n.shown != want and n.vdef.is_empty(): n.set_shown(want)

## Herbes médicinales (décors « herb » de jeu3d) : à cueillir (étape « item » de Q004).
func _place_herbs() -> void:
	for p in w.D.props:
		if str(p.type) != "herb": continue
		var pos := _spot(float(p.x) / 32.0 - 0.5, float(p.y) / 32.0 - 0.625)
		if pos == Vector2.INF: continue
		var n := Node3D.new(); n.name = "Herbe"; n.position = v4.to_world(pos.x, pos.y)
		n.add_child(P1Mats.sphere(0.28, P1Mats.glow(Color(0.5, 1.0, 0.45), 1.2), Vector3(0, 0.25, 0))); w.add_child(n)
		herbs.append({"pos": pos, "node": n, "taken": false})

func place_visible(id: String) -> bool:
	return PLACE.has(id) and cond(PLACE[id].data.get("req"))

func place_text(id: String) -> String:
	var p: Dictionary = PLACE[id].data
	if p.has("after") and cond(p.after.when): return str(p.after.txt)
	return str(p.txt)

func sync_places() -> void:
	for id in place_nodes: place_nodes[id].visible = place_visible(id)

# ------------------------------------------------------------------ journal et état
func log_line(kind: String, txt: String) -> void:
	N.seq = int(N.seq) + 1; N.log.append([kind, txt, N.seq])

func discover(id: String) -> void:
	if N.disc.has(id): return
	N.disc[id] = int(N.seq) + 1; var p: Dictionary = PLACE[id].data
	log_line("lieu", ("Lieu secret découvert : " if p.get("hidden", false) else "Découverte : ") + "[b]" + str(p.n) + "[/b].")
	w.hero.message.emit(("Lieu secret : " if p.get("hidden", false) else "Lieu découvert : ") + str(p.n))

func add_clue(k: String, txt: String) -> void:
	if N.clue.has(k): return
	N.clue[k] = txt; log_line("indice", txt); w.hero.message.emit("Indice noté dans le journal")

func mission_avail(id: String) -> bool: return not N.m.has(id) and cond(MISSIONS[id].get("req"))

func giver_match(n: P2Npc, giver: String) -> bool: return n.narr == giver or n.npc_name == giver

func start_mission(id: String) -> void:
	if N.m.has(id): return
	N.m[id] = {"st": 1, "step": 0, "n": 0, "s0": N.seq}
	if N.track == null: N.track = id
	log_line("mission", "Nouvelle mission — [b]%s[/b]. %s" % [MISSIONS[id].n, MISSIONS[id].ctx])
	w.hero.message.emit("Mission : " + str(MISSIONS[id].n))
	sync_places()

func cur_step(id: String):
	if not N.m.has(id) or int(N.m[id].st) != 1: return null
	var st: Array = MISSIONS[id].steps
	return st[int(N.m[id].step)] if int(N.m[id].step) < st.size() else null

## stepHit : mission en cours dont l'étape actuelle correspond.
func step_hit(t: String, arg) -> Dictionary:
	for id in MISSIONS:
		var s = cur_step(id)
		if s == null or str(s.t) != t: continue
		if (t == "read" or t == "visit") and str(s.place) == str(arg): return {"id": id, "step": s}
		if (t == "talk" or t == "choice") and arg is P2Npc and giver_match(arg, str(s.who)): return {"id": id, "step": s}
	return {}

func advance(id: String) -> void:
	var s = cur_step(id)
	if s == null: return
	if s.has("clue"): add_clue(str(s.clue[0]), str(s.clue[1]))
	if s.has("found") and (str(s.t) == "read" or str(s.t) == "visit"): log_line("mission", "%s — %s" % [MISSIONS[id].n, s.found])
	if s.get("take", false) and str(s.t) == "item": w.inventory[str(s.id)] = maxi(0, int(w.inventory.get(str(s.id), 0)) - int(s.c))
	N.m[id].step = int(N.m[id].step) + 1; N.m[id].n = 0; N.m[id].erase("item_ok")
	if int(N.m[id].step) >= MISSIONS[id].steps.size(): finish(id); return
	w.hero.message.emit("%s : %s" % [MISSIONS[id].n, MISSIONS[id].steps[int(N.m[id].step)].hint])
	sync_places()

func grant(R) -> Array:
	var out := []
	if R == null: return out
	if R.has("gold"): w.hero.gold += int(R.gold); out.append("%d or" % int(R.gold))
	if R.has("xp"): w.hero.xp += int(R.xp); out.append("%d XP" % int(R.xp))
	for it in R.get("items", []): w.inventory[str(it[0])] = int(w.inventory.get(str(it[0]), 0)) + int(it[1]); out.append("%d × %s" % [int(it[1]), it[0]])
	if R.has("rel"): N.rel[str(R.rel[0])] = int(N.rel.get(str(R.rel[0]), 0)) + int(R.rel[1])
	if R.has("rep"):   # P4 : réputation de faction (repGain de jeu3d, G.flags.rep)
		if w.get("factions") != null and Factions.FACTIONS.has(str(R.rep[0])): w.factions.gain(str(R.rep[0]), int(R.rep[1]))
		else: N.rep[str(R.rep[0])] = int(N.rep.get(str(R.rep[0]), 0)) + int(R.rep[1])
	if R.has("ws"): N.ws[str(R.ws)] = 1
	return out

func finish(id: String, choice_key := "") -> void:
	var M: Dictionary = MISSIONS[id]
	N.m[id].st = 2; N.m[id].s1 = N.seq
	var got := grant(M.reward)
	if choice_key != "" and M.reward.has("choice") and M.reward.choice.has(choice_key): got.append_array(grant(M.reward.choice[choice_key]))
	log_line("mission", "Mission accomplie — [b]%s[/b]. %s" % [M.n, M.outro])
	w.hero.message.emit("Mission accomplie : %s%s" % [M.n, (" (" + ", ".join(got) + ")") if not got.is_empty() else ""])
	if N.track == id:
		N.track = null
		for k in MISSIONS:
			if N.m.has(k) and int(N.m[k].st) == 1: N.track = k; break
	sync_places(); sync_npcs(); arc_check()

func arc_check() -> void:
	if N.ev.has("arc_a1"): return
	for id in MISSIONS:
		if not narrDone(id): return
	N.ev["arc_a1"] = 1; log_line("arc", "Fin de l'arc [b]%s[/b]." % A.arc.n)
	w.ui.show_dialog("— %s —" % A.arc.n, str(A.arc_outro), [["Continuer", null]])

func step_hint(id: String) -> String:
	var s = cur_step(id)
	if s == null: return ""
	var h := str(s.hint)
	if str(s.t) == "kill": h += " (%d/%d)" % [int(N.m[id].n), int(s.c)]
	if str(s.t) == "item": h += " (%d/%d)" % [mini(int(s.c), int(w.inventory.get(str(s.id), 0))), int(s.c)]
	return h

# ------------------------------------------------------------------ dialogues
func say_of(s) -> String: return str(s.say)

## narrNpcTalk / interact de jeu3d : étape « parler » ou « choix », mission à proposer, mission en cours, puis
## présentation et répliques (personnages de l'arc) ; renvoie false si rien de narratif (dialogue habituel du PNJ).
func npc_talk(n: P2Npc, fallback: Callable) -> bool:
	_met(n)
	var hit := step_hit("talk", n)
	if hit.is_empty(): hit = step_hit("choice", n)
	if not hit.is_empty():
		if str(hit.step.t) == "choice": _choice(n, hit.id, hit.step); return true
		var opts := [["Continuer", func(): advance(hit.id)]]
		if fallback.is_valid(): opts.append(["Autre chose", func(): advance(hit.id); fallback.call()])
		w.ui.show_dialog(n.npc_name, say_of(hit.step), opts); return true
	for id in MISSIONS:
		if giver_match(n, str(MISSIONS[id].giver)) and mission_avail(id):
			var M: Dictionary = MISSIONS[id]
			var later = (func(): fallback.call()) if fallback.is_valid() else null
			w.ui.show_dialog(n.npc_name, "%s<br><br><small>%s · %s%s</small>" % [M.intro, A.arc.n, M.type, (" · niveau conseillé %d" % int(M.lvl)) if M.has("lvl") else ""],
				[["Accepter", func(): start_mission(id)], ["Plus tard", later]]); return true
	if n.narr_def.is_empty(): return false
	for id in MISSIONS:
		if N.m.has(id) and int(N.m[id].st) == 1 and giver_match(n, str(MISSIONS[id].giver)):
			w.ui.show_dialog(n.npc_name, "<b>%s</b><br><br>%s<br><br><small>Étape : %s</small>" % [MISSIONS[id].n, MISSIONS[id].goal, step_hint(id)], [["Compris", null]]); return true
	if fallback.is_valid(): return false   # habitant réuni : la vie au village prend le relais
	var d: Dictionary = n.narr_def; var idle: Array = d.get("idle", ["…"])
	var first := int(N.npc.get(n.npc_name, {}).get("talks", 0)) <= 1
	w.ui.show_dialog(n.npc_name, (("<i>%s</i><br><br>" % d.bio) if first and d.has("bio") else "") + str(idle[randi() % idle.size()]), [["Au revoir", null]])
	return true

func _met(n: P2Npc) -> void:
	var k := n.npc_name
	if not N.npc.has(k): N.npc[k] = {"met": 0, "talks": 0}
	N.npc[k].talks = int(N.npc[k].talks) + 1
	if int(N.npc[k].met) == 0: N.npc[k].met = int(N.seq) + 1; log_line("rencontre", "Rencontre : [b]%s[/b]." % k.split(",")[0])

func _choice(n: P2Npc, id: String, s: Dictionary) -> void:
	var opts := []
	for o in s.opts:
		opts.append([str(o[0]), func():
			N.m[id]["ch"] = {str(s.key): str(o[1])}; N.ws["choix_" + str(s.key)] = str(o[1])
			log_line("mission", "%s — choix : « %s »." % [MISSIONS[id].n, o[0]])
			w.ui.show_dialog(n.npc_name, str(o[2]), [["Terminer", func(): N.m[id].step = MISSIONS[id].steps.size(); finish(id, str(o[1]))]])])
	w.ui.show_dialog(n.npc_name, str(s.q), opts)

## readPlace de jeu3d : découverte, texte du lieu et, si une étape le demande, ce qu'on y trouve.
func read_place(id: String) -> void:
	discover(id)
	var hit := step_hit("read", id)
	if hit.is_empty(): hit = step_hit("visit", id)
	var extra := ("<br><br><i>%s</i>" % hit.step.found) if not hit.is_empty() and hit.step.has("found") else ""
	if extra == "" and w.saga: extra = w.saga.place_extra(id)   # N1 : étape « examiner » d'une quête de la saga
	var p: Dictionary = PLACE[id].data
	w.ui.show_dialog(str(p.n), place_text(id) + extra, [["Continuer", func():
		if not hit.is_empty(): advance(hit.id)
		elif w.saga: w.saga.on_place_read(id)]])

func has_offer_or_step(n: P2Npc) -> bool:
	if not step_hit("talk", n).is_empty() or not step_hit("choice", n).is_empty(): return true
	for id in MISSIONS:
		if giver_match(n, str(MISSIONS[id].giver)) and mission_avail(id): return true
	return false

## Lieu ou herbe à portée (action G).
func nearest_action(P: Vector2) -> Dictionary:
	var best := {}; var bd := 1e9
	for id in PLACE:
		if not place_visible(id) or str(PLACE[id].data.get("prop", "")) == "": continue
		var d: float = (PLACE[id].pos as Vector2).distance_to(P)
		if d < 1.8 and d < bd: bd = d; best = {"type": "place", "id": id, "label": "Examiner : " + str(PLACE[id].data.n), "d": d}
	for h in herbs:
		if h.taken: continue
		var d: float = (h.pos as Vector2).distance_to(P)
		if d < 1.4 and d < bd: bd = d; best = {"type": "herb", "h": h, "label": "Cueillir l'herbe médicinale", "d": d}
	return best

func do_action(a: Dictionary) -> void:
	if a.type == "place": read_place(str(a.id))
	elif a.type == "herb":
		a.h.taken = true; a.h.node.visible = false
		w.inventory["herbe"] = int(w.inventory.get("herbe", 0)) + 1
		w.hero.message.emit("Herbe médicinale (%d)" % int(w.inventory.herbe))
		_items()

# ------------------------------------------------------------------ boucle : lieux à visiter, combats, objets, appels
var _t := 0.0
func _process(dt: float) -> void:
	if w == null or w.ui.is_open: return
	_t += dt
	if _t < 0.2: return
	_t = 0.0
	var P := Vector2(w.hero.global_position.x - v4.OX, w.hero.global_position.z - v4.OZ)
	for id in PLACE:
		if not place_visible(id): continue
		var d: float = (PLACE[id].pos as Vector2).distance_to(P)
		var has_prop := str(PLACE[id].data.get("prop", "")) != ""
		if d < (2.6 if has_prop else 3.5): discover(id)
	for id in MISSIONS:
		var s = cur_step(id)
		if s == null: continue
		if str(s.t) == "visit" and PLACE.has(str(s.place)) and (PLACE[str(s.place)].pos as Vector2).distance_to(P) < 3.0:
			var pid := str(s.place); discover(pid)
			w.ui.show_dialog(str(PLACE[pid].data.n), place_text(pid) + (("<br><br><i>%s</i>" % s.found) if s.has("found") else ""), [["Continuer", func(): advance(id)]])
			return
	_spawns(P); _items(); _scripted(P)

## missionSpawns : les ennemis d'une étape « kill » apparaissent quand le héros approche du lieu (à moins de 14 m).
func _spawns(P: Vector2) -> void:
	for id in MISSIONS:
		var s = cur_step(id)
		if s == null or str(s.t) != "kill" or not s.has("spawn"): continue
		var pid := str(s.spawn.place)
		if not PLACE.has(pid): continue
		var alive := (spawned.get(id, []) as Array).filter(func(e): return is_instance_valid(e) and e.is_alive())
		var need := int(s.c) - int(N.m[id].n)
		if alive.size() >= need or (PLACE[pid].pos as Vector2).distance_to(P) > 14.0: continue
		var path := "res://data/res/ennemis/%s.tres" % str(s.spawn.kind)
		if not ResourceLoader.exists(path): continue
		var ed: EnemyData = load(path)
		var list: Array = alive
		for i in range(alive.size(), need):
			var a := float(i) / maxf(1.0, need) * TAU + randf()
			var q := v4.nearest_reachable((PLACE[pid].pos as Vector2).x + cos(a) * 1.9, (PLACE[pid].pos as Vector2).y + sin(a) * 1.6, 6.0)
			if q == Vector2.INF: q = PLACE[pid].pos
			var e := P1Enemy.new(); e.name = "Mission_%s_%d" % [s.spawn.kind, i]; w.add_child(e)
			e.setup(ed, v4.to_world(q.x, q.y, 0.05), Color(0.7, 0.7, 0.85), false); e.hero = w.hero; e.respawn_s = 1e9
			w.bridge.register_enemy(e)
			var ai := EnemyAI.new(); ai.name = "IA"; e.add_child(ai); ai.setup(e, w.hero, {"kind": "melee", "color": "jaune", "detect": 14.0})
			ai.aggro.hurt_aggro = true
			e.died.connect(_on_kill.bind(id, str(s.spawn.kind)), CONNECT_ONE_SHOT)
			list.append(e)
		spawned[id] = list
		if not N.m[id].get("spawned", false): N.m[id].spawned = true; w.hero.message.emit(str(s.hint))

func _on_kill(_e, id: String, kind: String) -> void:
	var s = cur_step(id)
	if s == null or str(s.t) != "kill" or not (s.kinds as Array).has(kind): return
	N.m[id].n = int(N.m[id].n) + 1
	if int(N.m[id].n) >= int(s.c): advance(id)
	else: w.hero.message.emit("%s : %d/%d" % [MISSIONS[id].n, int(N.m[id].n), int(s.c)])

func _items() -> void:
	for id in MISSIONS:
		var s = cur_step(id)
		if s != null and str(s.t) == "item" and int(w.inventory.get(str(s.id), 0)) >= int(s.c) and not N.m[id].get("item_ok", false):
			N.m[id].item_ok = true; advance(id)

## Événements scriptés de jeu3d : Édran interpelle le héros (Q001), Selyne lui fait signe (Q008).
func _scripted(P: Vector2) -> void:
	var in_village := w.village.has_point(Vector2(P.x + v4.OX, P.y + v4.OZ))
	var calm := true
	for e in w.bridge.enemies:
		if e.is_alive() and e.ai and e.ai.state in [EnemyAI.S.CHASE, EnemyAI.S.ATTACK] and e.global_position.distance_to(w.hero.global_position) < 13.0: calm = false
	if not N.ev.has("edran_appel") and mission_avail("q001") and in_village and calm:
		var n: P2Npc = w.npc("edran")
		if n:
			N.ev["edran_appel"] = 1; _met(n)
			w.ui.show_dialog(n.npc_name, "%s<br><br>%s" % [MISSIONS.q001.trig, MISSIONS.q001.intro], [["Accepter", func(): start_mission("q001")], ["Plus tard", null]])
			return
	if not N.ev.has("selyne_appel") and mission_avail("q008") and in_village and calm:
		N.ev["selyne_appel"] = 1
		w.hero.message.emit("Selyne, la vieille voyante, te fait signe depuis l'est du village.")
		log_line("evenement", "Selyne, la vieille voyante, t'a fait signe. Elle semble t'attendre.")

func journal_bbcode() -> String:
	var s := "[b]%s[/b]\n" % A.arc.n
	for id in MISSIONS:
		var M: Dictionary = MISSIONS[id]; var mark := "☐"
		if narrDone(id): mark = "☑"
		elif N.m.has(id): mark = "▶"
		elif not mission_avail(id): mark = "·"
		s += "%s %s — %s%s\n" % [mark, str(id).to_upper(), M.n, ("  [font_size=13](%s)[/font_size]" % step_hint(id)) if N.m.has(id) and int(N.m[id].st) == 1 else ""]
	if not N.clue.is_empty():
		s += "[b]Indices[/b]\n"
		for k in N.clue: s += "✧ %s\n" % N.clue[k]
	return s
