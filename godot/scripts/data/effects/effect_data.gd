## Effet d'une compétence (classe de base). Une compétence = une liste d'effets typés (G-01, Sprint Godot v2).
## Les valeurs viennent de la lecture du code de `jeu3d` gelé (commit 08c7b12) : voir le plan G-04/G-05.
class_name EffectData
extends Resource

## Éléments de dégâts et de résistances : les 11 du jeu web (ELEMENTS de js/registry.js)
## + « son » et « espace », ajoutés officiellement par le créateur le 01/12 (D-023 : résistances de deux boss).
const ELEMENTS := ["physique", "feu", "glace", "foudre", "vent", "terre", "poison", "ombre", "lumiere", "eau", "arcane", "son", "espace"]

## Multiplicateur appliqué à la puissance (attaque ou magie) du lanceur ; 0 = aucun dégât.
@export var damage_mult: float = 0.0
## Élément des dégâts (liste ELEMENTS).
@export var element: String = "physique"
## Délai avant l'effet, en secondes.
@export var delay_s: float = 0.0
## Nombre maximal de cibles (0 = illimité).
@export var max_targets: int = 0
## Utilise la puissance magique (sinon l'attaque physique).
@export var magic: bool = true
## Valeurs propres à un effet unique, quand aucun champ typé ne convient (à éviter, documenté au cas par cas).
@export var extra: Dictionary = {}

## Nom de l'archétype (redéfini par chaque sous-classe).
func kind() -> String:
	return "base"

## Liste des erreurs de données ; vide si l'effet est valide.
func validate() -> PackedStringArray:
	var e := PackedStringArray()
	if damage_mult < 0.0: e.append("damage_mult négatif")
	if delay_s < 0.0: e.append("delay_s négatif")
	if max_targets < 0: e.append("max_targets négatif")
	if not ELEMENTS.has(element): e.append("élément inconnu : %s" % element)
	_validate_extra(e)
	return e

func _validate_extra(_e: PackedStringArray) -> void:
	pass
