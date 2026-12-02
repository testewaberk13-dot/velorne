## Source d'une arme cachée (P9, prompt V2 §9) : une arme qui ne se trouve qu'à un endroit précis.
class_name HiddenWeaponSource
extends Resource

@export var weapon_id: String = ""
@export var region_id: String = ""          # identifiant textuel de jeu3d (le prompt proposait un entier)
@export var location_id: String = ""
@export var access_type: String = ""        # WALL_BREAK, DIVE, NIGHT_TIDE, STORM, PUZZLE, LIGHT_PUZZLE, BOSS_GUARD, ABILITY
@export var required_ability: String = ""
@export var hint_sources: Array[String] = []
@export var hint_text: String = ""
@export var exclude_from_loot: bool = true
@export var one_per_world: bool = true
@export var position: Vector2 = Vector2.ZERO   # mètres du monde (placement : CHOIX)
