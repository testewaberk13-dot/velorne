class_name M05Creature
extends M04Creature
## Mission M-05 : creature avec role (distance, zone, ralentissement), capacite speciale,
## bouclier temporaire et provocation. Valeurs : PROPOSITIONS de prototype.

var type_label := ""
var speed_label := ""
var ranged := false
var aoe_radius := 0.0
var slow_on_hit := 0.0
var cost := 0.0
var ability_name := ""
var ability_desc := ""
var ability_cost := 0.0
var ability_cooldown := 8.0
var ability_cd_left := 0.0
var shield_hp := 0.0
var taunt_t := 0.0
var arena: Node = null  # M05Arena, pour les degats de zone

const KITE_DISTANCE := 70.0

func setup(id: StringName, stats: Dictionary, slot: int) -> void:
	super(id, stats, slot)
	ranged = stats.get("ranged", false)
	aoe_radius = float(stats.get("aoe_radius", 0.0))
	slow_on_hit = float(stats.get("slow_on_hit", 0.0))
	cost = float(stats.get("cost", 0.0))
	speed_label = stats.get("speed_label", "")
	ability_name = stats.get("ability", "")
	ability_desc = stats.get("ability_desc", "")
	ability_cost = float(stats.get("ability_cost", 0.0))
	ability_cooldown = float(stats.get("ability_cooldown", 8.0))
	if not hit_landed.is_connected(_on_own_hit):
		hit_landed.connect(_on_own_hit)

func take_damage(amount: float) -> void:
	if shield_hp > 0.0 and amount > 0.0 and not dead:
		var absorbed := minf(shield_hp, amount)
		shield_hp -= absorbed
		amount -= absorbed
		if amount <= 0.0:
			_flash = 0.12
			queue_redraw()
			return
	super(amount)

func step(dt: float, target: Node2D, leader_pos: Vector2) -> void:
	ability_cd_left = maxf(0.0, ability_cd_left - dt)
	taunt_t = maxf(0.0, taunt_t - dt)
	if taunt_t <= 0.0:
		shield_hp = 0.0
	# unite a distance : recule si l'ennemi est trop pres (garde ses distances), puis tire
	if ranged and target != null and not dead:
		var away := position - target.position
		if away.length() < KITE_DISTANCE and away.length() > 0.001:
			position += away.normalized() * move_speed * 0.8 * dt
	super(dt, target, leader_pos)

func _on_own_hit(target: Node2D, _amount: float) -> void:
	if not is_instance_valid(target):
		return
	if slow_on_hit > 0.0 and target.has_method("apply_slow"):
		target.apply_slow(slow_on_hit)
	if aoe_radius > 0.0 and arena != null:
		arena.damage_area(target.position, aoe_radius, damage, target)

func _draw() -> void:
	super()
	if taunt_t > 0.0:
		draw_arc(Vector2.ZERO, RADIUS + 7.0, 0.0, TAU, 32, Color(0.6, 0.9, 1.0, 0.9), 3.0)
