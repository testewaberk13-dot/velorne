## Style de combat (7, canon : epee, katana, arc, faux, bouclier, dagues, lance). Source : STYLES de js/registry.js.
class_name WeaponStyleData
extends Resource
const CANON_IDS := ["epee", "katana", "arc", "faux", "bouclier", "dagues", "lance"]
@export var id: String = ""
@export var display_name: String = ""
@export var combos: PackedStringArray = []
@export var heavy: String = ""
## Ouverture de l'arc de frappe (radians, champ arc du jeu web).
@export var arc: float = 1.0
@export var ranged: bool = false
@export var technique: String = ""
@export_multiline var description: String = ""
@export var extra: Dictionary = {}
func validate() -> PackedStringArray:
	var e := PackedStringArray()
	if not CANON_IDS.has(id): e.append("style hors canon : %s" % id)
	if combos.is_empty(): e.append("aucun coup de combo")
	return e
