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
	quests.notify("kill", str(e.data.id))

## Étapes « visit » : le héros arrive près d'un lieu de lore (positions de P2Narr, coordonnées locales du village).
func _check_visits() -> void:
	if w.narr == null or w.ui.is_open: return
	var P := Vector2(w.hero.global_position.x - w.v4.OX, w.hero.global_position.z - w.v4.OZ)
	for qid in quests.active_ids():
		var st := quests.cur_step(qid)
		if str(st.get("type", "")) != "visit" or not w.narr.PLACE.has(str(st.cible)): continue
		if (w.narr.PLACE[str(st.cible)].pos as Vector2).distance_to(P) > 3.0: continue
		var pid := str(st.cible); w.narr.discover(pid)
		if str(st.get("dialogue", "")) != "" and dialogues.defs.has(str(st.dialogue)):
			dialogues.run(str(st.dialogue), _present, func(): quests.advance(qid))
		else:
			w.ui.show_dialog(str(w.narr.PLACE[pid].data.n), w.narr.place_text(pid) + (("<br><br><i>%s</i>" % st.trouve) if str(st.get("trouve", "")) != "" else ""), [["Continuer", func(): quests.advance(qid)]])
		return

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
	quests.check_position(p.x, p.z)
	_check_visits()
	_sync_placed()
	if not w.ui.is_open: director.scan(p.x, p.z)

# ------------------------------------------------------------------ sauvegarde (flags.saga)
func to_dict() -> Dictionary: return state.to_dict()
func from_dict(d: Dictionary) -> void:
	if d.is_empty(): return
	state.from_dict(d)
	_sync_placed()

func journal_bbcode() -> String:
	var L := ["[b]Saga — Arc %d : %s[/b]" % [current_arc(), arc_title(current_arc())]]
	for id in quests.active_ids(): L.append("• %s — %s" % [quests.def(id).get("titre", id), quests.hint(id)])
	return "\n".join(L)

func arc_title(n: int) -> String:
	for a in arcs:
		if int(a.n) == n: return str(a.titre)
	return ""
