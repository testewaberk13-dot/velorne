## Cible de combat (ennemi, mannequin) — logique pure, sans rendu : la scène 3D d'un ennemi en porte une.
## Positions sur le plan du sol en mètres (Vector2 : x, et y = profondeur du jeu web ; en 3D : Vector3(x, 0, y)).
class_name CombatTarget
extends RefCounted

var id: int = 0
var data: EnemyData
var pos: Vector2 = Vector2.ZERO
## Rayon de collision (r du jeu web) en mètres.
var radius_m: float = 0.4
var resistances: Dictionary = {}
var hp: float = 1.0
var max_hp: float = 1.0
var is_boss: bool = false
var is_heavy: bool = false
var dead: bool = false
## États (secondes restantes), comme dans le jeu web.
var burn: float = 0.0
var burn_tick: float = 0.0
var slow_t: float = 0.0
var root_t: float = 0.0
var stun: float = 0.0
var curse_until: float = -1.0
## Poison (niveaux) et fin du délai entre deux réactions élémentaires.
var poison: float = 0.0
var react_until: float = -1.0
## Recul accumulé (m/s), appliqué par le déplacement de l'ennemi.
var kb: Vector2 = Vector2.ZERO

static func from_enemy(e: EnemyData, at: Vector2) -> CombatTarget:
	var t := CombatTarget.new()
	t.data = e; t.pos = at; t.radius_m = e.radius / CombatWorld.PX_PER_M
	t.resistances = e.resistances.duplicate(); t.hp = e.hp; t.max_hp = e.hp
	t.is_boss = e.is_boss; t.is_heavy = bool(e.extra.get("heavy", 0))
	return t
