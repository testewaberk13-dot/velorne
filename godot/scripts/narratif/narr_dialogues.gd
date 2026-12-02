## Système de dialogues narratifs (socle N1), piloté par godot/data/narratif/dialogues/arcNN.json.
## Deux formes :
##  - scène : {"id", "pnj": [clés], "priorite", "unique", "quand": condition, "noeuds": {"debut": {"qui", "texte",
##            "suite": id | "choix": [{"label", "va", "quand", "effets"}], "effets"}}, "fin_effets"}
##  - répliques : {"id", "pnj", "type": "repliques", "quand", "priorite", "lignes": [texte…]} (une au hasard)
## Le premier dialogue dont la condition est vraie, par priorité décroissante, l'emporte. L'affichage passe par un
## Callable present(qui, texte, options) où options = [[libellé, Callable ou null]] : même forme que P2DialogueUI,
## et facile à simuler dans les tests.
class_name NarrDialogues
extends RefCounted

signal finished(id: String)

const DIR := "res://data/narratif/dialogues/"

var state: NarrState
var logic: NarrLogic
var defs := {}
var order: Array = []
var names := {}          # clé de PNJ -> nom affiché par défaut
var rng := RandomNumberGenerator.new()

func _init(s: NarrState, l: NarrLogic) -> void:
	state = s; logic = l; rng.seed = 7

func load_dir(files: Array = []) -> int:
	var list := files
	if list.is_empty():
		var da := DirAccess.open(DIR)
		if da == null: return 0
		for f in da.get_files():
			if f.ends_with(".json"): list.append(DIR + f)
		list.sort()
	for p in list:
		var data = JSON.parse_string(FileAccess.get_file_as_string(p))
		if not (data is Dictionary): push_error("NarrDialogues : fichier illisible %s" % p); continue
		for k in data.get("noms", {}): names[k] = data.noms[k]
		for d in data.get("dialogues", []):
			defs[str(d.id)] = d; order.append(str(d.id))
	return defs.size()

func eligible(id: String) -> bool:
	var d: Dictionary = defs.get(id, {})
	if d.is_empty(): return false
	if bool(d.get("unique", false)) and state.was_seen(id): return false
	return logic.check(d.get("quand"))

## Meilleur dialogue pour ce PNJ (ou "" si aucun).
func pick(npc_key: String, kinds := ["scene", "repliques"]) -> String:
	var best := ""; var bp := -INF
	for id in order:
		var d: Dictionary = defs[id]
		if not (npc_key in d.get("pnj", [])): continue
		if not (str(d.get("type", "scene")) in kinds): continue
		if not eligible(id): continue
		var p := float(d.get("priorite", 0))
		if p > bp: bp = p; best = id
	return best

## Joue un dialogue. on_end est appelé à la fin (après les effets de fin).
func run(id: String, present: Callable, on_end := Callable()) -> bool:
	var d: Dictionary = defs.get(id, {})
	if d.is_empty(): return false
	var who_def := str(names.get((d.get("pnj", [""]) as Array)[0] if not (d.get("pnj", []) as Array).is_empty() else "", ""))
	if str(d.get("type", "scene")) == "repliques":
		var L: Array = d.get("lignes", [])
		if L.is_empty(): return false
		present.call(str(d.get("qui", who_def)), str(L[rng.randi() % L.size()]), [["Au revoir", func(): _end(id, d, on_end)]])
		return true
	_show(id, d, "debut", who_def, present, on_end)
	return true

func _show(id: String, d: Dictionary, node_id: String, who_def: String, present: Callable, on_end: Callable) -> void:
	var nodes: Dictionary = d.get("noeuds", {})
	if not nodes.has(node_id): _end(id, d, on_end); return
	var n: Dictionary = nodes[node_id]
	logic.apply(n.get("effets"))
	var opts := []
	if n.has("choix"):
		for c in n.choix:
			if c.has("quand") and not logic.check(c.quand): continue
			var go := str(c.get("va", ""))
			var eff = c.get("effets")
			opts.append([str(c.label), func():
				logic.apply(eff)
				if go == "": _end(id, d, on_end)
				else: _show(id, d, go, who_def, present, on_end)])
	elif n.has("suite"):
		var nx := str(n.suite)
		opts.append([str(n.get("bouton", "Continuer")), func(): _show(id, d, nx, who_def, present, on_end)])
	else:
		opts.append([str(n.get("bouton", "Fin")), func(): _end(id, d, on_end)])
	present.call(str(n.get("qui", who_def)), str(n.get("texte", "")), opts)

func _end(id: String, d: Dictionary, on_end: Callable) -> void:
	logic.apply(d.get("fin_effets"))
	if bool(d.get("unique", false)): state.mark_seen(id)
	finished.emit(id)
	if on_end.is_valid(): on_end.call()
