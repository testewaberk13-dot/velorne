## Ennemi (122 dans jeu3d : ENEMIES). Champs du jeu web : name, hp, dmg, spd, xp, gold, ai, res, mon, look, boss, scale, atk, range, cd, wind, r, bw, bh.
class_name EnemyData
extends Resource
@export var id: String = ""
@export var display_name: String = ""
@export var hp: int = 1
@export var damage: int = 0
## Vitesse du jeu web (pixels/s ; 32 px = 1 m).
@export var speed: float = 0.0
@export var xp: int = 0
## Or lâché : intervalle [min, max] du jeu web.
@export var gold_min: int = 0
@export var gold_max: int = 0
## Élément de l'ennemi (champ el), s'il en a un.
@export var element: String = ""
## Comportement (ai du jeu web : melee, ranged, boss…).
@export var ai: String = ""
## Résistances par élément (-1..1).
@export var resistances: Dictionary = {}
@export var is_boss: bool = false
@export var is_elite: bool = false
@export var scale: float = 1.0
@export var attack_range: float = 0.0
@export var attack_cooldown_s: float = 0.0
@export var windup_s: float = 0.0
## Rayon de collision (r du jeu web, en pixels).
@export var radius: float = 0.0
## Apparence d'origine (planche du jeu web), pour référence lors de la création du modèle 3D.
@export var source_look: String = ""
@export var region: String = ""
## Autres champs d'origine sans équivalent typé.
@export var extra: Dictionary = {}

func validate() -> PackedStringArray:
	var e := PackedStringArray()
	if id == "": e.append("id vide")
	if hp <= 0: e.append("PV ≤ 0")
	if damage < 0 or speed < 0.0 or xp < 0 or gold_min < 0 or gold_max < gold_min: e.append("valeur négative ou intervalle d'or invalide")
	if element != "" and not EffectData.ELEMENTS.has(element): e.append("élément inconnu : %s" % element)
	for k in resistances:
		if not EffectData.ELEMENTS.has(str(k)): e.append("résistance à un élément inconnu : %s" % k)
	return e
