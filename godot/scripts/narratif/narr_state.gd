## État narratif d'UN joueur (socle N1) : drapeaux, quêtes, choix, relations, scènes vues, journal.
## Données pures et sérialisables (to_dict / from_dict) : aucune référence à la scène ni au héros, pour qu'un futur
## mode multijoueur puisse tenir un NarrState par joueur (player_id) côté serveur sans toucher au reste.
class_name NarrState
extends RefCounted

signal changed(kind: String, key: String)

const VERSION := 1
const NONE := 0
const ACTIVE := 1
const DONE := 2
const FAILED := 3

var player_id := "solo"
var flags := {}          # drapeau -> valeur (bool, int ou texte)
var quests := {}         # id -> {"st": 0..3, "step": int, "n": compteur de l'étape, "t": séquence de départ}
var choices := {}        # clé de choix -> valeur retenue (décisions du joueur, pour les conséquences)
var relations := {}      # pnj -> entier (0 inconnu … 5 lien profond, échelle REL_LV du jeu)
var seen := {}           # scène / dialogue unique déjà joué -> séquence
var journal: Array = []  # [{"seq", "kind", "txt"}]
var seq := 0

func _tick() -> int:
	seq += 1
	return seq

# ---- drapeaux
func set_flag(k: String, v = true) -> void:
	flags[k] = v; _tick(); changed.emit("flag", k)
func clear_flag(k: String) -> void:
	if flags.erase(k): _tick(); changed.emit("flag", k)
func has_flag(k: String) -> bool:
	return flags.has(k) and NarrState.truthy(flags[k])

## Vrai au sens des conditions : ni null, ni false, ni 0, ni texte vide (sans comparer des types différents).
static func truthy(v) -> bool:
	match typeof(v):
		TYPE_NIL: return false
		TYPE_BOOL: return v
		TYPE_INT, TYPE_FLOAT: return v != 0
		TYPE_STRING: return v != ""
	return true
func flag(k: String, def = null): return flags.get(k, def)

# ---- quêtes
func quest_st(id: String) -> int: return int(quests.get(id, {}).get("st", NONE))
func quest_step(id: String) -> int: return int(quests.get(id, {}).get("step", -1)) if quest_st(id) == ACTIVE else -1
func is_done(id: String) -> bool: return quest_st(id) == DONE
func is_active(id: String) -> bool: return quest_st(id) == ACTIVE
func set_quest(id: String, st: int, step := 0) -> void:
	quests[id] = {"st": st, "step": step, "n": 0, "t": _tick()}
	changed.emit("quest", id)
func set_step(id: String, step: int) -> void:
	if not quests.has(id): return
	quests[id].step = step; quests[id].n = 0; _tick(); changed.emit("quest", id)
func add_count(id: String, n := 1) -> int:
	if not quests.has(id): return 0
	quests[id].n = int(quests[id].n) + n; changed.emit("quest", id)
	return int(quests[id].n)

# ---- choix, relations, scènes, journal
func choose(k: String, v) -> void:
	choices[k] = v; _tick(); changed.emit("choice", k)
func rel(npc: String) -> int: return int(relations.get(npc, 0))
func add_rel(npc: String, d: int) -> void:
	relations[npc] = clampi(rel(npc) + d, 0, 5); changed.emit("rel", npc)
func mark_seen(id: String) -> void:
	seen[id] = _tick(); changed.emit("seen", id)
func was_seen(id: String) -> bool: return seen.has(id)
func log(kind: String, txt: String) -> void:
	journal.append({"seq": _tick(), "kind": kind, "txt": txt}); changed.emit("journal", kind)

# ---- sauvegarde
func to_dict() -> Dictionary:
	return {"v": VERSION, "player_id": player_id, "flags": flags.duplicate(true), "quests": quests.duplicate(true),
		"choices": choices.duplicate(true), "relations": relations.duplicate(), "seen": seen.duplicate(), "journal": journal.duplicate(true), "seq": seq}

func from_dict(d: Dictionary) -> void:
	player_id = str(d.get("player_id", "solo"))
	flags = (d.get("flags", {}) as Dictionary).duplicate(true)
	quests = {}
	for k in d.get("quests", {}):
		var q: Dictionary = d.quests[k]
		quests[k] = {"st": int(q.get("st", 0)), "step": int(q.get("step", 0)), "n": int(q.get("n", 0)), "t": int(q.get("t", 0))}
	choices = (d.get("choices", {}) as Dictionary).duplicate(true)
	relations = {}
	for k in d.get("relations", {}): relations[k] = int(d.relations[k])
	seen = {}
	for k in d.get("seen", {}): seen[k] = int(d.seen[k])
	journal = (d.get("journal", []) as Array).duplicate(true)
	seq = int(d.get("seq", 0))
	changed.emit("load", "")
