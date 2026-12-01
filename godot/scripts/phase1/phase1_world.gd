## Scène de test de la Phase 1 (P1-01) : terrain, héros, caméra, verrouillage, mannequins et ennemis simples,
## 10 sorts de Feu branchés sur le noyau de combat de G-04. Construite par code pour rester lisible et testable.
class_name Phase1World
extends Node3D

var bridge: P1CombatBridge
var hero: PlayerController3D
var cam: CameraController3D
var lock: TargetLockController
var hud: P1Hud
var im: InputManager
var touch: P1Touch
var save_sys: SaveSystem
var quality := "standard"
var dummies: Array[P1Enemy] = []
var mobs: Array[P1Enemy] = []

func _ready() -> void:
	im = InputManager.new(); im.name = "Input"; add_child(im)
	_environment()
	_build_level()
	cam = CameraController3D.new(); cam.name = "Camera"; add_child(cam)
	lock = TargetLockController.new(); lock.name = "Lock"; add_child(lock)
	hero = PlayerController3D.new(); hero.name = "Hero"; hero.position = hero_spawn(); hero.spawn_point = hero_spawn()
	hero.cam = cam; hero.lock = lock; hero.im = im
	bridge = P1CombatBridge.new(); bridge.name = "Combat"; add_child(bridge)
	hero.bridge = bridge; add_child(hero); bridge.hero = hero
	hero.mana.caster = bridge.caster
	var ws := WeaponStyleSystem.new(); ws.name = "Weapons"; ws.hero = hero; ws.bridge = bridge; hero.add_child(ws); hero.weapons = ws
	ws.style_changed.connect(func(_id): pass)
	var lev := LevitationComponent.new(); lev.name = "Levitation"; lev.hero = hero; hero.add_child(lev); hero.levitation = lev
	_build_extras()
	cam.exclude(hero); cam.yaw = 0.0; cam.follow(hero.global_position, 0.0)
	lock.candidates = func(): return bridge.enemies
	_spawn_actors()
	hud = HUDPhase1.new(); hud.name = "HUD"; add_child(hud); hud.setup(self)
	hero.message.connect(hud.log_line)
	touch = P1Touch.new(); touch.name = "Touch"; add_child(touch); touch.setup(im, hero)
	save_sys = SaveSystem.new(); save_sys.name = "Save"; save_sys.world = self; save_sys.path = save_path(); add_child(save_sys)
	_after_ready()
	if not P1Mats.headless() and save_sys.has_save():
		add_child(SaveSystem.StartMenu.new(save_sys))
	if P1Mats.headless(): save_sys.autosave_s = 0.0   # tests : pas d'écriture automatique
	P1Quality.apply(self, "performance" if OS.has_feature("mobile") or OS.has_feature("web_android") or OS.has_feature("web_ios") else "standard")

# ---- points d'extension (la Phase 2 / Brumeval les surcharge) ----
func hero_spawn() -> Vector3: return Vector3(0, 0.1, 8)
func save_path() -> String: return "user://velorne_phase1_save.json"
func _build_level() -> void: _terrain()
func _build_extras() -> void:
	_no_fly_zone(Vector3(-24, 0, 14), Vector3(10, 12, 10))
	_water(Vector3(20, 0.02, 2), Vector2(8, 6))
func _spawn_actors() -> void:
	_spawn_enemies(); _spawn_fighters(); _spawn_boss()
func _after_ready() -> void: pass

func _unhandled_input(ev: InputEvent) -> void:
	if ev.is_action_pressed("p1_quality"):
		var i := (P1Quality.LEVELS.find(quality) + 1) % P1Quality.LEVELS.size()
		P1Quality.apply(self, P1Quality.LEVELS[i]); hud.log_line("Qualité graphique : " + quality)

func _environment() -> void:
	var env := WorldEnvironment.new(); var e := Environment.new()
	var sky := Sky.new(); var sm := ProceduralSkyMaterial.new()
	sm.sky_top_color = Color(0.32, 0.5, 0.82); sm.sky_horizon_color = Color(0.78, 0.82, 0.88)
	sm.ground_horizon_color = Color(0.55, 0.6, 0.55); sm.ground_bottom_color = Color(0.25, 0.3, 0.22)
	sky.sky_material = sm; e.sky = sky; e.background_mode = Environment.BG_SKY
	e.ambient_light_source = Environment.AMBIENT_SOURCE_SKY; e.ambient_light_energy = 0.45
	e.tonemap_mode = Environment.TONE_MAPPER_FILMIC
	e.fog_enabled = true; e.fog_density = 0.004; e.fog_light_color = Color(0.75, 0.8, 0.9)
	e.glow_enabled = true; e.glow_intensity = 0.4; e.glow_hdr_threshold = 1.2
	env.environment = e; add_child(env)
	var sun := DirectionalLight3D.new(); sun.rotation_degrees = Vector3(-50, -35, 0)
	sun.light_energy = 1.2; sun.shadow_enabled = true; sun.light_color = Color(1.0, 0.96, 0.88)
	sun.directional_shadow_max_distance = 45.0
	add_child(sun)

func _static(shape: Shape3D, mesh: MeshInstance3D, at: Vector3, layer: int, rot := Vector3.ZERO) -> StaticBody3D:
	var b := StaticBody3D.new(); b.position = at; b.rotation_degrees = rot; b.collision_layer = layer; b.collision_mask = 0
	var cs := CollisionShape3D.new(); cs.shape = shape; b.add_child(cs); b.add_child(mesh); add_child(b)
	return b

func _box(size: Vector3, at: Vector3, col: Color, layer := 2, rot := Vector3.ZERO) -> StaticBody3D:
	var s := BoxShape3D.new(); s.size = size
	return _static(s, P1Mats.box(size, P1Mats.flat(col)), at, layer, rot)

func _terrain() -> void:
	# sol (calque 1)
	_box(Vector3(70, 1, 70), Vector3(0, -0.5, 0), Color(0.27, 0.42, 0.22), 1)
	# murs d'enceinte et murs de test (calque 2 « murs » : bloquent les sorts — Lance, Brasier, Phénix)
	var stone := Color(0.55, 0.52, 0.5)
	for p in [[Vector3(0, 1.5, -35), Vector3(70, 3, 1)], [Vector3(0, 1.5, 35), Vector3(70, 3, 1)], [Vector3(-35, 1.5, 0), Vector3(1, 3, 70)], [Vector3(35, 1.5, 0), Vector3(1, 3, 70)]]:
		_box(p[1], p[0], stone)
	_box(Vector3(6, 2.5, 0.8), Vector3(-9, 1.25, -4), stone)
	_box(Vector3(0.8, 2.5, 6), Vector3(10, 1.25, -2), stone)
	# rochers, pente légère et plateformes (calque 1 : on marche dessus)
	for r in [[Vector3(-14, 0.6, 10), 1.3], [Vector3(15, 0.5, 12), 1.0], [Vector3(-4, 0.4, -16), 0.9], [Vector3(18, 0.7, -14), 1.5]]:
		var sh := SphereShape3D.new(); sh.radius = r[1]
		_static(sh, P1Mats.sphere(r[1], P1Mats.flat(Color(0.48, 0.45, 0.42))), r[0], 1)
	_box(Vector3(6, 0.5, 8), Vector3(-18, 0.6, -10), Color(0.6, 0.5, 0.36), 1, Vector3(12, 0, 0))
	_box(Vector3(4, 1.0, 4), Vector3(-20, 0.5, -20), Color(0.6, 0.5, 0.36), 1)
	_box(Vector3(4, 2.0, 4), Vector3(-25, 1.0, -20), Color(0.6, 0.5, 0.36), 1)
	_box(Vector3(4, 6.0, 4), Vector3(22, 3.0, 20), Color(0.5, 0.45, 0.42), 2)   # tour (obstacle vertical pour la lévitation)

## Zone d'interdiction de vol (rouge translucide) : décollage refusé, vol en cours → descente planée.
func _no_fly_zone(center: Vector3, size: Vector3) -> void:
	var a := Area3D.new(); a.name = "ZoneSansVol"; a.position = center + Vector3(0, size.y * 0.5, 0); a.collision_layer = 0; a.collision_mask = 1
	var cs := CollisionShape3D.new(); var b := BoxShape3D.new(); b.size = size; cs.shape = b; a.add_child(cs)
	a.add_child(P1Mats.box(size, P1Mats.glow(Color(1, 0.2, 0.2), 0.6, 0.12)))
	a.body_entered.connect(func(body): if body == hero: hero.levitation.forbidden = true)
	a.body_exited.connect(func(body): if body == hero: hero.levitation.forbidden = false)
	add_child(a)

## Eau peu profonde : on la survole en lévitation ; à pied elle ralentit (× 0,6).
func _water(center: Vector3, size: Vector2) -> void:
	var m := P1Mats.box(Vector3(size.x, 0.04, size.y), P1Mats.glow(Color(0.2, 0.45, 0.8), 0.4, 0.55), center); m.name = "Eau"; add_child(m)
	var a := Area3D.new(); a.position = center + Vector3(0, 0.5, 0); a.collision_layer = 0; a.collision_mask = 1
	var cs := CollisionShape3D.new(); var b := BoxShape3D.new(); b.size = Vector3(size.x, 1.0, size.y); cs.shape = b; a.add_child(cs)
	a.body_entered.connect(func(body): if body == hero: hero.status.apply("eau", 9999.0))
	a.body_exited.connect(func(body): if body == hero: hero.status.effects.erase("eau"))
	add_child(a)

## Les 5 ennemis de combat (P1-09) : fiches de jeu3d + profil de comportement de test.
const COMBAT_ENEMIES := [
	{"id": "goblin_rogue", "nom": "Gobelin", "at": Vector3(-12, 0.05, -20), "col": Color(0.4, 0.6, 0.3), "kind": "melee", "color": "jaune", "flee": 0.25},
	{"id": "wolf_brute", "nom": "Loup", "at": Vector3(-4, 0.05, -24), "col": Color(0.4, 0.38, 0.45), "kind": "charge", "color": "bleu", "detect": 11.0},
	{"id": "skeleton_archer", "nom": "Squelette", "at": Vector3(4, 0.05, -24), "col": Color(0.85, 0.85, 0.78), "kind": "melee", "color": "rouge", "melee_variant": true, "windup_k": 1.8},
	{"id": "skeleton_archer", "nom": "Archer", "at": Vector3(12, 0.05, -26), "col": Color(0.7, 0.7, 0.62), "kind": "shoot", "color": "bleu", "keep": 4.0, "detect": 12.0},
	{"id": "demon_brute", "nom": "Brute", "at": Vector3(20, 0.05, -20), "col": Color(0.45, 0.25, 0.2), "kind": "slam", "color": "rouge", "windup_k": 2.0},
]
var fighters: Array[P1Enemy] = []
var boss: P1Enemy

## Boss de test (P1-10), dans l'arène au sud-est.
func _spawn_boss() -> void:
	var e := P1Enemy.new(); e.name = "Boss"; add_child(e)
	e.setup(BossAI.make_data(), Vector3(28, 0.05, -29), Color(0.35, 0.2, 0.45), false); e.hero = hero
	add_child(P1Mats.cyl(9.0, 0.03, P1Mats.glow(Color(0.6, 0.2, 0.7), 0.6, 0.18), Vector3(27, 0.03, -28)))  # arène du boss
	e.scale = Vector3.ONE * 1.6; e.respawn_s = 1e9
	bridge.register_enemy(e)
	var ai := BossAI.new(); ai.name = "BossIA"; e.add_child(ai); ai.setup(e, hero, self)
	ai.defeated.connect(func(): hero.message.emit("Gardien d'essai vaincu ! Récompense de test : +300 XP"))
	boss = e

## Invocation du boss : un gobelin avec IA, qui ne réapparaît pas.
func spawn_minion(at: Vector3) -> P1Enemy:
	var ed: EnemyData = (load("res://data/res/ennemis/goblin_rogue.tres") as EnemyData).duplicate()
	ed.display_name = "Gobelin invoqué"
	var e := P1Enemy.new(); e.name = "Invocation%d" % bridge.enemies.size(); add_child(e)
	e.setup(ed, at, Color(0.5, 0.3, 0.6), false); e.hero = hero; e.respawn_s = 1e9
	bridge.register_enemy(e)
	var ai := EnemyAI.new(); e.add_child(ai); ai.setup(e, hero, {"kind": "melee", "color": "jaune", "detect": 30.0})
	ai.aggro.hurt_aggro = true
	return e

func _spawn_fighters() -> void:
	for spec in COMBAT_ENEMIES:
		var ed: EnemyData = (load("res://data/res/ennemis/%s.tres" % spec.id) as EnemyData).duplicate()
		if spec.get("melee_variant", false):
			# PROPOSITION de test : pas de squelette de mêlée dans jeu3d ; variante du squelette archer au corps à corps.
			ed.display_name = "Squelette guerrier (test)"; ed.attack_range = 32.0; ed.windup_s = 0.4; ed.attack_cooldown_s = 1.4
		var e := P1Enemy.new(); e.name = spec.nom; add_child(e)
		e.setup(ed, spec.at, spec.col, false); e.hero = hero
		bridge.register_enemy(e)
		var ai := EnemyAI.new(); ai.name = "IA"; e.add_child(ai); ai.setup(e, hero, spec)
		fighters.append(e)

func _spawn_enemies() -> void:
	var dummy_data: EnemyData = (load("res://data/res/ennemis/dummy.tres") as EnemyData).duplicate()
	dummy_data.hp = 5000; dummy_data.display_name = "Mannequin"
	for i in 3:
		var d := P1Enemy.new(); d.name = "Mannequin%d" % i; add_child(d)
		d.setup(dummy_data, Vector3(-4 + i * 4, 0.05, -2), Color(0.8, 0.68, 0.45), false)
		d.respawn_s = 3.0; d.immovable = true; bridge.register_enemy(d); dummies.append(d)
	for spec in [["slime", Vector3(-10, 0.05, -12), Color(0.45, 0.75, 0.35)], ["goblin_rogue", Vector3(6, 0.05, -14), Color(0.4, 0.55, 0.3)], ["loup_corrompu", Vector3(14, 0.05, -6), Color(0.35, 0.33, 0.4)]]:
		var ed: EnemyData = load("res://data/res/ennemis/%s.tres" % spec[0])
		var e := P1Enemy.new(); e.name = spec[0]; add_child(e)
		e.setup(ed, spec[1], spec[2], true); e.hero = hero
		bridge.register_enemy(e); mobs.append(e)
