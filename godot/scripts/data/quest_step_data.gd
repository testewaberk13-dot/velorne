## Étape de mission ou de quête. Types du moteur narratif du jeu web : talk, read, visit, kill, item, choice, wait, riddle.
class_name QuestStepData
extends Resource
const TYPES := ["talk", "read", "visit", "kill", "item", "choice", "wait", "riddle"]
@export var type: String = "talk"
## Cible selon le type : PNJ (talk), lieu (read, visit), ennemis (kill), objet (item).
@export var target: String = ""
## Toutes les cibles admises (ex. plusieurs espèces pour kill), après application des alias (D-023).
@export var targets: PackedStringArray = []
@export var count: int = 1
@export_multiline var text: String = ""
@export_multiline var hint: String = ""
## Choix proposés (choice) : [{ "label": …, "result": … }].
@export var choices: Array[Dictionary] = []
## Champs d'origine sans équivalent typé (place, spawn, clue, vague…).
@export var extra: Dictionary = {}
func validate() -> PackedStringArray:
	var e := PackedStringArray()
	if not TYPES.has(type): e.append("type d'étape inconnu : %s" % type)
	if count < 1: e.append("count doit être ≥ 1")
	if type == "choice" and choices.size() < 2: e.append("choix avec moins de 2 options")
	return e
