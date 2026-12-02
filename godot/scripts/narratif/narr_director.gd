## Déclencheurs d'événements et cinématiques (socle N1), pilotés par godot/data/narratif/evenements/arcNN.json.
## Un événement : {"id", "unique", "quand": condition, "declencheur": {"type": "zone", "at": [x, z], "r"} |
##   {"type": "etat"} | {"type": "manuel"}, "sequence": [étapes]}
## Étapes : {"dialogue": id} · {"fondu": secondes} · {"attente": secondes} · {"effets": [...]} ·
##          {"bulle": [pnj, texte]} · {"message": texte} · {"camera": [x, z]}
## Le directeur ne connaît pas la scène : il reçoit des Callables (present, fade, bubble, message, camera) ;
## une séquence avance dans tick(dt), que le monde appelle à chaque image (ou un test, à la main).
class_name NarrDirector
extends RefCounted

signal event_started(id: String)
signal event_finished(id: String)

const DIR := "res://data/narratif/evenements/"

var state: NarrState
var logic: NarrLogic
var dialogues: NarrDialogues
var defs := {}
var order: Array = []
var present: Callable
var fade: Callable
var bubble: Callable
var message: Callable
var camera: Callable
var enabled := true

var _cur := ""          # événement en cours
var _steps: Array = []
var _i := 0
var _wait := 0.0
var _blocked := false   # attend la fin d'un dialogue

func _init(s: NarrState, l: NarrLogic, d: NarrDialogues) -> void:
	state = s; logic = l; dialogues = d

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
		if not (data is Dictionary): push_error("NarrDirector : fichier illisible %s" % p); continue
		for e in data.get("evenements", []):
			defs[str(e.id)] = e; order.append(str(e.id))
	return defs.size()

func busy() -> bool: return _cur != ""

func ready_event(id: String) -> bool:
	var e: Dictionary = defs.get(id, {})
	if e.is_empty(): return false
	if bool(e.get("unique", true)) and state.was_seen("ev_" + id): return false
	return logic.check(e.get("quand"))

## Cherche un événement à lancer : zones atteintes par le héros (coordonnées monde) et changements d'état.
func scan(hero_x: float, hero_z: float) -> String:
	if not enabled or busy(): return ""
	for id in order:
		var e: Dictionary = defs[id]
		var dc: Dictionary = e.get("declencheur", {"type": "etat"})
		var t := str(dc.get("type", "etat"))
		if t == "manuel": continue
		if t == "zone" and Vector2(hero_x, hero_z).distance_to(Vector2(float(dc.at[0]), float(dc.at[1]))) > float(dc.get("r", 4.0)): continue
		if ready_event(id): play(id); return id
	return ""

func play(id: String) -> bool:
	if busy() or not defs.has(id): return false
	_cur = id; _steps = defs[id].get("sequence", []); _i = 0; _wait = 0.0; _blocked = false
	if bool(defs[id].get("unique", true)): state.mark_seen("ev_" + id)
	event_started.emit(id)
	_run()
	return true

func tick(dt: float) -> void:
	if not busy() or _blocked: return
	if _wait > 0.0:
		_wait -= dt
		if _wait > 0.0: return
	_i += 1
	_run()

func _run() -> void:
	while _cur != "":
		if _i >= _steps.size():
			var id := _cur; _cur = ""; event_finished.emit(id); return
		var s: Dictionary = _steps[_i]
		if s.has("dialogue"):
			if not dialogues.defs.has(str(s.dialogue)) or not present.is_valid(): _i += 1; continue
			_blocked = true
			dialogues.run(str(s.dialogue), present, func(): _blocked = false; _i += 1; _run())
			return
		if s.has("fondu"):
			if fade.is_valid(): fade.call(float(s.fondu))
			_wait = float(s.fondu); return
		if s.has("attente"): _wait = float(s.attente); return
		if s.has("effets"): logic.apply(s.effets)
		elif s.has("bulle"):
			if bubble.is_valid(): bubble.call(str(s.bulle[0]), str(s.bulle[1]))
		elif s.has("message"):
			if message.is_valid(): message.call(str(s.message))
		elif s.has("camera"):
			if camera.is_valid(): camera.call(Vector2(float(s.camera[0]), float(s.camera[1])))
		_i += 1
