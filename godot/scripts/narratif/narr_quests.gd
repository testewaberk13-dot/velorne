## Gestionnaire de quêtes narratives (socle N1), piloté par les fichiers godot/data/narratif/quetes/arcNN.json.
## Une quête : {"id", "arc", "titre", "donneur", "dispo": condition, "runtime": "narr" | "p2_narr",
##   "etapes": [{"id", "type": talk|go|inspect|kill|collect|flag|wait, "cible", "n", "at": [x, z], "r",
##               "quand": condition, "texte": indice du journal, "effets": [...] }],
##   "fin_effets": [...], "recompense": {...}}
## « runtime » : "narr" = jouée par ce moteur ; "p2_narr" = encore jouée par l'ancien moteur des missions de Brumeval
## (P2Narr, données de jeu3d) et seulement décrite ici, en attendant sa migration (voir le rapport N1).
## Aucune référence à la scène : le monde envoie des événements (notify) et lit l'état.
class_name NarrQuests
extends RefCounted

signal started(id: String)
signal step_changed(id: String, step: int)
signal completed(id: String)

const DIR := "res://data/narratif/quetes/"

var state: NarrState
var logic: NarrLogic
var defs := {}          # id -> définition
var order: Array = []   # ids dans l'ordre des fichiers

var _polling := false

func _init(s: NarrState, l: NarrLogic) -> void:
	state = s; logic = l; l.quests = self
	s.changed.connect(func(kind, _k): if kind in ["flag", "choice", "seen", "load"]: poll())

## Charge tous les fichiers de quêtes (ou ceux donnés). only_runtime : ne garde que les quêtes jouées par ce moteur.
func load_dir(only_runtime := "narr", files: Array = []) -> int:
	var list := files
	if list.is_empty():
		var da := DirAccess.open(DIR)
		if da == null: return 0
		for f in da.get_files():
			if f.ends_with(".json"): list.append(DIR + f)
		list.sort()
	for p in list: load_file(p, only_runtime)
	return defs.size()

func load_file(path: String, only_runtime := "") -> void:
	var data = JSON.parse_string(FileAccess.get_file_as_string(path))
	if not (data is Dictionary): push_error("NarrQuests : fichier illisible %s" % path); return
	for q in data.get("quetes", []):
		if only_runtime != "" and str(q.get("runtime", "narr")) != only_runtime: continue
		defs[str(q.id)] = q; order.append(str(q.id))

func def(id: String) -> Dictionary: return defs.get(id, {})

func available(id: String) -> bool:
	return defs.has(id) and state.quest_st(id) == NarrState.NONE and logic.check(defs[id].get("dispo"))

func offers_for(npc_keys) -> Array:
	var keys: Array = npc_keys if npc_keys is Array else [str(npc_keys)]
	var out := []
	for id in order:
		var g = defs[id].get("donneur", "")
		var gs: Array = g if g is Array else [str(g)]
		for k in keys:
			if str(k) in gs and available(id): out.append(id); break
	return out

func start(id: String) -> void:
	if not defs.has(id) or state.quest_st(id) != NarrState.NONE: return
	state.set_quest(id, NarrState.ACTIVE, 0)
	state.log("quête", "Nouvelle quête : [b]%s[/b]." % defs[id].get("titre", id))
	started.emit(id)
	_enter_step(id)

func cur_step(id: String) -> Dictionary:
	var st := state.quest_step(id)
	if st < 0 or not defs.has(id): return {}
	var et: Array = defs[id].get("etapes", [])
	return et[st] if st < et.size() else {}

func advance(id: String) -> void:
	if not state.is_active(id): return
	var s := cur_step(id)
	if not s.is_empty(): logic.apply(s.get("effets"))
	var nxt := state.quest_step(id) + 1
	if nxt >= (defs[id].get("etapes", []) as Array).size(): complete(id); return
	state.set_step(id, nxt)
	step_changed.emit(id, nxt)
	_enter_step(id)

func complete(id: String) -> void:
	if state.is_done(id) or not defs.has(id): return
	state.set_quest(id, NarrState.DONE, 0)
	logic.apply(defs[id].get("fin_effets"))
	state.log("quête", "Quête terminée : [b]%s[/b]." % defs[id].get("titre", id))
	completed.emit(id)
	poll()   # une fin peut en débloquer une autre (étapes « flag » ou « wait »)

## Étapes qui se valident par une condition (flag, wait) : vérifiées à l'entrée et à chaque poll().
func _enter_step(id: String) -> void:
	var s := cur_step(id)
	if s.is_empty(): return
	if str(s.get("type", "")) in ["flag", "wait", "kill"] and _cond_met(s): advance(id)

## Étapes validées par l'état : drapeau, condition, ou boss unique déjà vaincu (drapeau « tue_<id> » posé par le monde).
func _cond_met(s: Dictionary) -> bool:
	match str(s.type):
		"flag": return state.has_flag(str(s.cible))
		"wait": return logic.check(s.get("quand"))
		"kill":
			if int(s.get("n", 1)) > 1: return false
			var t: Array = s.cible if s.cible is Array else [str(s.cible)]
			for k in t:
				if str(k).begins_with("boss_") and state.has_flag("tue_" + str(k)): return true
			return false
	return false

func poll() -> void:
	if _polling: return
	_polling = true
	for id in order:
		if state.is_active(id):
			var s := cur_step(id)
			if not s.is_empty() and str(s.get("type", "")) in ["flag", "wait", "kill"] and _cond_met(s): advance(id)
	_polling = false

## Événement du monde : type (talk, go, inspect, kill, collect), argument (pnj, lieu, type d'ennemi, objet), nombre.
## Renvoie la liste des quêtes dont l'étape a été validée.
func notify(type: String, arg, count := 1) -> Array:
	var hit := []
	for id in order:
		if not state.is_active(id): continue
		var s := cur_step(id)
		if s.is_empty() or str(s.get("type", "")) != type or not matches(s, arg): continue
		if s.has("quand") and not logic.check(s.quand): continue
		var need := int(s.get("n", 1))
		if need > 1 and state.add_count(id, count) < need: continue
		hit.append(id); advance(id)
	return hit

## La cible d'une étape (texte ou liste) correspond-elle à l'un des arguments (texte ou liste : clé, nom…) ?
static func matches(s: Dictionary, arg) -> bool:
	var targets: Array = s.cible if s.get("cible") is Array else [str(s.get("cible", ""))]
	var args: Array = arg if arg is Array else [str(arg)]
	for a in args:
		if str(a) in targets.map(func(t): return str(t)): return true
	return false

## Étape courante d'un type donné qui vise l'un des arguments (sans la valider) : {"id", "step"} ou {}.
func peek(type: String, arg) -> Dictionary:
	for id in order:
		if not state.is_active(id): continue
		var s := cur_step(id)
		if s.is_empty() or str(s.get("type", "")) != type or not matches(s, arg): continue
		if s.has("quand") and not logic.check(s.quand): continue
		return {"id": id, "step": s}
	return {}

## Étapes « go » : le monde appelle cette fonction avec la position du héros (coordonnées monde, mètres).
func check_position(x: float, z: float) -> Array:
	var hit := []
	for id in order:
		if not state.is_active(id): continue
		var s := cur_step(id)
		if s.is_empty() or str(s.get("type", "")) != "go" or not s.has("at"): continue
		if Vector2(x, z).distance_to(Vector2(float(s.at[0]), float(s.at[1]))) <= float(s.get("r", 3.0)):
			hit.append(id); advance(id)
	return hit

func hint(id: String) -> String:
	var s := cur_step(id)
	return str(s.get("texte", "")) if not s.is_empty() else ""

func active_ids() -> Array:
	return order.filter(func(i): return state.is_active(i))
