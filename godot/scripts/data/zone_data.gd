## Zone ou région du monde (26 dans jeu3d : 21 régions + sous-zones). Rectangle en cases du jeu web.
class_name ZoneData
extends Resource
@export var id: String = ""
@export var display_name: String = ""
@export var rect_tiles: Rect2i = Rect2i()
@export var music: String = ""
## Obscurité ambiante 0..1 (champ dark).
@export var darkness: float = 0.0
@export var safe: bool = false
## Identifiant d'origine dans le jeu web, si l'identifiant a été changé (D-023).
@export var source_id: String = ""
@export var extra: Dictionary = {}
func validate() -> PackedStringArray:
	var e := PackedStringArray()
	if id == "": e.append("id vide")
	if rect_tiles.size.x <= 0 or rect_tiles.size.y <= 0: e.append("rectangle vide")
	if darkness < 0.0 or darkness > 1.0: e.append("obscurité hors de 0..1")
	return e
