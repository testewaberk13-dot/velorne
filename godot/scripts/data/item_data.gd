## Objet (156, REG) : armes, armures, accessoires, matériaux, consommables, grimoires, reliques, objets de quête.
## La Partie 5 du cahier des charges impose rareté et rang séparés.
class_name ItemData
extends Resource
## Valeurs réelles du champ kind de REG (vérifiées sur l'export G-02).
const KINDS := ["weapon", "armor", "accessory", "material", "consumable", "grimoire", "relic", "relicraw", "quest", "lore", "upgrade"]
@export var id: String = ""
@export var display_name: String = ""
@export var kind: String = "material"
## Emplacement d'équipement ou catégorie d'armure (slot du jeu web : weapon, light, medium, heavy, magic, special, acc…).
@export var slot: String = ""
@export var style: String = ""
## Rareté numérique du jeu web (1 = commune…) et rang (lettre ou vide), séparés comme l'exige la Partie 5.
@export var rarity: int = 0
@export var rank: String = ""
@export var price: int = 0
@export var base_damage: float = 0.0
@export var attack_speed: float = 0.0
@export var attack_range: float = 0.0
@export var critical_chance: float = 0.0
@export var critical_damage: float = 0.0
@export var stackable: bool = false
@export var unique: bool = false
@export_multiline var description: String = ""
@export_multiline var lore: String = ""
## Autres champs d'origine (passiveEffects, activeSkills, magicSynergies, upgradePaths, awakening, tradeRules…).
@export var extra: Dictionary = {}
func validate() -> PackedStringArray:
	var e := PackedStringArray()
	if id == "": e.append("id vide")
	if not KINDS.has(kind): e.append("catégorie inconnue : %s" % kind)
	if kind == "weapon" and style == "": e.append("arme sans style")
	return e
