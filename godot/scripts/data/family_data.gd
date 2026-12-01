## Famille de magie (39 : 27 historiques + 12 nouvelles). tier = rareté au Magic Spin (1 Commune … 5 Légendaire).
class_name FamilyData
extends Resource
@export var id: String = ""
@export var display_name: String = ""
@export var tier: int = 1
@export var color: Color = Color.WHITE
@export var is_new: bool = false
@export var element: String = ""
## Catégorie du jeu web (MAGIC_DATA.cat) et affinité.
@export var category: String = ""
@export_multiline var description: String = ""
@export var ultimate_name: String = ""
@export var skills: Array[SkillData] = []
## Textes de conception de la famille (mot pour mot) : identité (catalogue des 270) ;
## rareté/catégorie, mécanique signature, ressource, apparence (dossier des 12 nouvelles magies).
@export_multiline var catalog_identity: String = ""
@export_multiline var catalog_rarity_category: String = ""
@export_multiline var catalog_signature: String = ""
@export_multiline var catalog_resource: String = ""
@export_multiline var catalog_appearance: String = ""
@export var catalog_source: String = ""
@export var extra: Dictionary = {}

func expected_skill_count() -> int:
	return 11 if is_new else 10

func validate() -> PackedStringArray:
	var e := PackedStringArray()
	if id == "": e.append("id vide")
	if tier < 1 or tier > 5: e.append("rareté hors de 1..5")
	if skills.size() != expected_skill_count(): e.append("%d compétences au lieu de %d" % [skills.size(), expected_skill_count()])
	var seen := {}
	for s in skills:
		if s == null: e.append("compétence nulle"); continue
		if s.family != id: e.append("%s n'appartient pas à %s" % [s.id, id])
		if seen.has(s.slot): e.append("emplacement %s en double" % s.slot)
		seen[s.slot] = true
		if s.is_new != is_new: e.append("%s : is_new incohérent" % s.id)
	if skills.size() == expected_skill_count() and not seen.has("ULT"): e.append("pas d'ultime")
	return e
