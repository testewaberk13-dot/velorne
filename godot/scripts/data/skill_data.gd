## Fiche d'une compétence (une des 402). Source : GRIMOIRE de jeu3d gelé (commit 08c7b12) ; textes de conception :
## catalogue des 270 compétences et document des 132 nouvelles compétences (rattachés en G-03).
class_name SkillData
extends Resource

const SLOTS := ["C1", "C2", "C3", "C4", "C5", "C6", "C7", "C8", "C9", "C11", "ULT"]
const TYPES := ["", "offensive", "défensive", "ultime", "transformation", "utilitaire", "mobilité"]

## Identifiant du jeu web (ex. « Gfeu3 », « NM-orochi-01 »).
@export var id: String = ""
## Famille (identifiant interne du jeu web : feu, neant, runes, orochi…).
@export var family: String = ""
## Emplacement dans la famille : C1…C9, C11 (nouvelles magies), ULT (10ᵉ = ultime).
@export var slot: String = "C1"
@export var display_name: String = ""
@export var role: String = ""
@export_multiline var description: String = ""
@export var mana_cost: int = 0
@export var cooldown_s: float = 0.0
## Couleur de fond de l'icône (champ bg).
@export var color: Color = Color.WHITE
## Type (nouvelles magies seulement).
@export var skill_type: String = ""
## Énergie gagnée (gain) et coût d'énergie (cost) propres aux nouvelles magies ; -1 = sans objet.
@export var gain: int = -1
@export var energy_cost: int = -1
@export var is_ultimate: bool = false
## Fait partie des 132 nouvelles compétences (12 nouvelles familles).
@export var is_new: bool = false
## Effets typés (remplis en G-04 / G-05 par lecture du code de cast).
@export var effects: Array[EffectData] = []
## Le comportement d'origine est du code (fonction cast) : vrai tant que les effets ne sont pas tous traduits.
@export var has_code_effect: bool = true
## Textes de conception (catalogue) : spécification du rendu 3D, des animations et du son.
## Catalogue des 270 : 11 rubriques. Dossier des 132 : Fonctionnement (catalog_function) et
## Direction visuelle / animation (catalog_visual). Textes recopiés mot pour mot.
@export_multiline var catalog_concept: String = ""
@export_multiline var catalog_mechanic: String = ""
@export_multiline var catalog_function: String = ""
@export_multiline var catalog_visual: String = ""
@export_multiline var catalog_animation: String = ""
@export_multiline var catalog_vfx: String = ""
@export_multiline var catalog_sound: String = ""
@export_multiline var catalog_impact: String = ""
@export_multiline var catalog_environment: String = ""
@export_multiline var catalog_upgrades: String = ""
@export_multiline var catalog_interactions: String = ""
## « conforme » (même nom que le jeu) ; « proposition_maj » (compétence renommée ou refondue depuis le document :
## texte mis à jour d'après le jeu, marqué [PROPOSITION], décision du créateur du 01/12) ; « » (non rattachée).
@export var catalog_status: String = ""
## Ancien texte du document pour les fiches mises à jour : { nom_document, source, champs }.
@export var catalog_archive: Dictionary = {}
## Nom de la compétence dans le document, et emplacement (fichier, ligne).
@export var catalog_name: String = ""
@export var catalog_source: String = ""
## Code d'origine (fonction cast du jeu web), conservé pour la traduction des effets (G-04 et suivants).
@export_multiline var source_code: String = ""
## Champs d'origine sans équivalent typé (ic, fam, no, v2, boss, mob, inv, raw, icon…).
@export var extra: Dictionary = {}
## Commit du jeu web d'où vient la fiche.
@export var source_commit: String = ""

func validate() -> PackedStringArray:
	var e := PackedStringArray()
	if id == "": e.append("id vide")
	if family == "": e.append("famille vide")
	if not SLOTS.has(slot): e.append("emplacement inconnu : %s" % slot)
	if display_name == "": e.append("nom vide")
	if mana_cost < 0: e.append("coût de mana négatif")
	if cooldown_s < 0.0: e.append("recharge négative")
	if not TYPES.has(skill_type): e.append("type inconnu : %s" % skill_type)
	if is_ultimate != (slot == "ULT"): e.append("is_ultimate incohérent avec l'emplacement")
	if slot == "C11" and not is_new: e.append("C11 réservé aux nouvelles magies")
	if not has_code_effect and effects.is_empty(): e.append("aucun effet alors que le code d'origine est déclaré traduit")
	if catalog_status != "" and catalog_source == "": e.append("texte de catalogue sans source")
	for i in effects.size():
		var fx := effects[i]
		if fx == null: e.append("effet %d nul" % i); continue
		for m in fx.validate(): e.append("effet %d (%s) : %s" % [i, fx.kind(), m])
	return e
