## PNJ (96 placés dans jeu3d, dont les 60 PNJ nommés du cahier 2 en partie). Position en cases du jeu web (1 case = 1 m).
class_name NpcData
extends Resource
@export var id: String = ""
@export var display_name: String = ""
@export var role: String = ""
@export var tile: Vector2 = Vector2.ZERO
@export var zone: String = ""
@export var source_look: String = ""
@export var dialogues: PackedStringArray = []
## Biographies et rôles narratifs : PROPOSITION tant que non validés.
@export_enum("PROPOSITION", "CANON") var lore_status: String = "PROPOSITION"
@export var extra: Dictionary = {}
func validate() -> PackedStringArray:
	var e := PackedStringArray()
	if id == "": e.append("id vide")
	if display_name == "": e.append("nom vide")
	return e
