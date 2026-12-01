## Mission narrative (44, MISSIONS) ou quête secondaire (42, SIDEQ) — même ressource, champ kind.
## Les 10 parties d'une mission du jeu web : contexte, déclenchement, introduction, objectif, déroulement, découvertes,
## événements, conclusion, conséquences, lien.
class_name QuestData
extends Resource
@export var id: String = ""
@export_enum("mission", "secondaire") var kind: String = "mission"
## Arc (a1…a9) et numéro Q001…Q072.
@export var arc: String = ""
@export var number: int = 0
@export var quest_type: String = ""
@export var display_name: String = ""
@export var giver: String = ""
## Niveau conseillé ; 0 = non défini (les quêtes secondaires du jeu web n'en ont pas).
@export var level: int = 1
## Condition de déclenchement : dans le jeu web, une fonction ; ici sa traduction (ex. « done:q001 »), à remplir en G-03.
@export var requirement: String = ""
@export_multiline var context: String = ""
@export_multiline var trigger: String = ""
@export_multiline var intro: String = ""
@export_multiline var goal: String = ""
@export var steps: Array[QuestStepData] = []
@export_multiline var discoveries: String = ""
@export_multiline var events: String = ""
@export_multiline var outro: String = ""
@export_multiline var consequences: String = ""
@export_multiline var link: String = ""
## Récompense : { gold, xp, items, rel, rep, ws }.
@export var reward: Dictionary = {}
## Statut du contenu : les histoires restent PROPOSITION tant que le créateur ne les a pas validées.
@export_enum("PROPOSITION", "CANON") var lore_status: String = "PROPOSITION"
## Code d'origine de la condition (req) et autres champs sans équivalent typé.
@export var extra: Dictionary = {}

func validate() -> PackedStringArray:
	var e := PackedStringArray()
	if id == "": e.append("id vide")
	if display_name == "": e.append("nom vide")
	if level < 1 and not (kind == "secondaire" and level == 0): e.append("niveau < 1")
	if kind == "mission" and steps.is_empty(): e.append("mission sans étape")
	for i in steps.size():
		if steps[i] == null: e.append("étape %d nulle" % i); continue
		for m in steps[i].validate(): e.append("étape %d : %s" % [i, m])
	return e
