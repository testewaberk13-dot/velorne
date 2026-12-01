## Race jouable (5, canon : humain, elfe, orc, lezard, demi_demon).
class_name RaceData
extends Resource
const CANON_IDS := ["humain", "elfe", "orc", "lezard", "demi_demon"]
@export var id: String = ""
@export var display_name: String = ""
@export_multiline var origin: String = ""
@export var resistances: Dictionary = {}
@export var traits: PackedStringArray = []
@export var weaknesses: PackedStringArray = []
@export var extra: Dictionary = {}
func validate() -> PackedStringArray:
	var e := PackedStringArray()
	if not CANON_IDS.has(id): e.append("race hors canon : %s" % id)
	return e
