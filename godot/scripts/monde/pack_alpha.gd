## Monstres uniques qui commandent des meutes (P12, prompt V2 §13). Un seul exemplaire nommé, un territoire et un
## repaire ; ordres à la meute (ENCERCLER, CHARGER, RETRAITE, RENFORTS) ; aura qui renforce les membres proches et
## s'estompe avec la distance ; signal (hurlement, cri, vibration, chant) qui convoque la meute, interruptible ;
## mort de l'alpha → meute DÉSORGANISÉE ou en FUITE ; membres tués → moins de renforts ; au moins 5 attaques,
## 2 phases, jamais plus de 2 fois la même d'affilée ; jamais en zone sûre ; ne quitte pas son territoire ;
## vaincu, il ne revient pas (meute reconstituée plus faible avec un chef secondaire).
class_name PackAlpha
extends Node

signal alpha_died(alpha_id: String)
signal pack_command(order: String)

const DEFS := {
	"gorrak": {"name": "Gorrak le Hurle-Pierre", "region": "monts", "member": "loup_vent", "boss": "ogre_fer", "n": 5, "signal": "hurlement", "marine": false,
		"attacks": ["morsure", "bond", "hurlement", "coup_de_roche", "charge"], "reward": "trophee_gorrak", "hidden": "hid_lance_gardienne", "title": "Briseur de meute"},
	"mere_grisebrume": {"name": "Mère Grisebrume", "region": "marais", "member": "lezard_marais", "boss": "gelee_toxique", "n": 6, "signal": "cri", "marine": false,
		"attacks": ["langue", "crachat", "saut", "appel", "ecrasement"], "reward": "glande_grisebrume", "hidden": "", "title": "Fléau des marais"},
	"taupe_fer": {"name": "Chef Taupe-Fer", "region": "mines", "member": "chauve_mithral", "boss": "golem_mithral", "n": 5, "signal": "vibration", "marine": false,
		"attacks": ["fouissement", "griffes", "eboulement", "appel", "charge"], "reward": "griffe_taupe_fer", "hidden": "", "title": "Maître des galeries"},
	"cerf_cendre": {"name": "Grand Cerf Cendré", "region": "forest", "member": "loup_corrompu", "boss": "wolf_brute", "n": 4, "signal": "brame", "marine": false,
		"attacks": ["cornes", "piétinement", "brame", "charge", "ruade"], "reward": "bois_cendre", "hidden": "", "title": "Chasseur du cerf"},
	"roi_recifs": {"name": "Roi des Récifs", "region": "cote", "member": "serpent_mer", "boss": "crabe_geant", "n": 5, "signal": "vibration", "marine": true,
		"attacks": ["encerclement", "charge_du_fond", "morsure", "vibration", "coup_de_queue"], "reward": "dent_roi_recifs", "hidden": "", "title": "Roi déchu des récifs"},
}

var id := ""
var D: Dictionary
var w
var territory: Rect2
var lair := Vector2.ZERO
var node: P1Enemy
var pack_members: Array = []
var _alive := true
var phase := 1
var last_attacks: Array = []
var signal_t := -1.0          # signal en cours (s restantes), interruptible
var reinforcements := 2
var order := ""
var disorganized := false
var aura_r := 10.0

func setup(world, alpha_id: String, rect: Rect2, at: Vector2) -> PackAlpha:
	w = world; id = alpha_id; D = DEFS[id]; territory = rect; lair = at; name = "Alpha_" + id
	return self

static func defeated(world, alpha_id: String) -> bool:
	return world.get("alphas_dead") != null and world.alphas_dead.has(alpha_id)

func spawn(parent: Node, height_fn: Callable) -> void:
	if PackAlpha.defeated(w, id):
		_spawn_secondary(parent, height_fn); return
	var ed: EnemyData = (load("res://data/res/ennemis/%s.tres" % D.boss) as EnemyData).duplicate()
	ed.display_name = D.name; ed.hp = int(ed.hp * 8)
	node = _enemy(parent, ed, lair, height_fn, Color(0.85, 0.75, 0.2))
	node.died.connect(func(_e): die())
	for i in int(D.n): _add_member(parent, height_fn, 1.0)

func _spawn_secondary(parent: Node, height_fn: Callable) -> void:
	# meute reconstituée, plus faible, avec un chef secondaire (pas l'alpha)
	for i in maxi(1, int(D.n) / 2): _add_member(parent, height_fn, 0.7)
	disorganized = false

func _add_member(parent: Node, height_fn: Callable, k: float) -> void:
	var a := randf() * TAU; var p := lair + Vector2(cos(a), sin(a)) * (3.0 + randf() * 3.0)
	p = Vector2(clampf(p.x, territory.position.x + 1, territory.end.x - 1), clampf(p.y, territory.position.y + 1, territory.end.y - 1))
	var ed: EnemyData = (load("res://data/res/ennemis/%s.tres" % D.member) as EnemyData).duplicate(); ed.hp = int(ed.hp * k)
	var e := _enemy(parent, ed, p, height_fn, Color(0.5, 0.45, 0.35))
	pack_members.append(e)

func _enemy(parent: Node, ed: EnemyData, p: Vector2, height_fn: Callable, col: Color) -> P1Enemy:
	var e := P1Enemy.new(); e.name = "%s_%d" % [id, pack_members.size()]; parent.add_child(e)
	var at := Vector3(p.x, float(height_fn.call(p.x, p.y)) + 0.05, p.y)
	e.setup(ed, at, col, false); e.global_position = at; e.spawn_point = at   # parent pas forcément à l'origine (site sous-marin)
	e.hero = w.hero; e.respawn_s = 1e9; w.bridge.register_enemy(e)
	var ai := EnemyAI.new(); ai.name = "IA"; e.add_child(ai); ai.setup(e, w.hero, {"kind": "melee", "color": "jaune", "detect": 12.0})
	ai.aggro.safe_zone = w.in_safe_zone
	return e

func members_alive() -> Array: return pack_members.filter(func(e): return is_instance_valid(e) and e.is_alive())

## Choix de l'attaque : jamais plus de 2 fois la même d'affilée ; la phase 2 (sous 50 % PV) ajoute le signal.
func next_attack() -> String:
	var pool: Array = (D.attacks as Array).duplicate()
	if phase == 1: pool = pool.slice(0, 4)
	var last2 := last_attacks.slice(-2)
	if last2.size() == 2 and last2[0] == last2[1]: pool.erase(last2[0])
	var a: String = pool[randi() % pool.size()]
	last_attacks.append(a)
	if last_attacks.size() > 6: last_attacks.remove_at(0)
	return a

func command(o: String) -> void:
	order = o; pack_command.emit(o)

func start_signal() -> void:
	signal_t = 2.0; w.hero.message.emit("%s pousse un %s : la meute répond !" % [D.name, D.signal])

func interrupt_signal() -> bool:
	if signal_t <= 0.0: return false
	signal_t = -1.0; w.hero.message.emit("Signal interrompu !"); return true

## Aura : bonus aux membres proches, qui s'estompe avec la distance (0 à aura_r m).
func aura_bonus(member: Node3D) -> float:
	if not _alive or node == null: return 0.0
	var d := member.global_position.distance_to(node.global_position)
	return clampf(1.0 - d / aura_r, 0.0, 1.0) * 0.3

func die() -> void:
	if not _alive: return
	_alive = false; disorganized = true
	if w.get("alphas_dead") != null: w.alphas_dead[id] = true
	for e in members_alive():
		if e.ai and e.ai.get("aggro"): e.ai.aggro.detect = 2.0     # désorganisés : ne coordonnent plus, fuient ou attaquent au hasard
	w.hero.message.emit("%s est vaincu ! La meute se disperse." % D.name)
	if w.narr: w.narr.log_line("bestiaire", "%s vaincu." % D.name)
	w.inventory[D.reward] = 1
	if D.hidden != "" and w.get("hidden"): w.hidden.open_access(D.hidden)
	if w.get("rquests") and id == "mere_grisebrume": w.rquests.set_flag("alpha_mere_grisebrume")
	alpha_died.emit(id)

func step(dt: float) -> void:
	if not _alive or node == null or not is_instance_valid(node): return
	# territoire : l'alpha n'en sort jamais
	var p := Vector2(node.global_position.x, node.global_position.z)
	if not territory.has_point(p):
		var q := Vector2(clampf(p.x, territory.position.x, territory.end.x), clampf(p.y, territory.position.y, territory.end.y))
		node.global_position = Vector3(q.x, node.global_position.y, q.y); node.chase = false
	if node.target and node.target.hp < node.target.max_hp * 0.5: phase = 2
	if signal_t > 0.0:
		signal_t -= dt
		if signal_t <= 0.0 and reinforcements > 0:
			var lost := int(D.n) - members_alive().size()
			var n := mini(2, lost); reinforcements -= 1
			for i in n: _add_member(node.get_parent(), w.ground_y, 1.0)
			command("RENFORTS"); return
	# ordres selon la situation
	var hp := Vector2(w.hero.global_position.x, w.hero.global_position.z)
	if w.in_safe_zone(w.hero.global_position): command("RETRAITE"); return
	var alive := members_alive().size()
	if alive >= 3 and hp.distance_to(p) < 12.0: command("ENCERCLER")
	elif alive > 0 and hp.distance_to(p) < 6.0: command("CHARGER")
