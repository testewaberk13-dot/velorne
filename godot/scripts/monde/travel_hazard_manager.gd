## Dangers de la route (P4) : événements dynamiques de jeu3d (js/aventure.js, dynamicEvent / dynCheck / tempNpcTalk).
## Premier événement après 120 s, puis toutes les 150 à 270 s (2,5 à 4,5 min) quand le calme revient ; 70 % de chances
## qu'il se produise ; jamais dans un village ni en zone sûre.
##  - voyageur (55 %) : passe 110 s, donne une rumeur sur un lieu non découvert de la région (direction seulement) ;
##  - caravanier attaqué (45 %) : 3 créatures de la région ; une fois défendu, or (20 + niveau × 6) et réputation
##    « Garde des Routes » + 25.
## Godot : l'événement se place sur la route la plus proche quand il y en a une à moins de 8 m du point tiré (P3).
class_name TravelHazardManager
extends Node

signal event_started(kind: String, npc: Node)
signal caravan_saved(npc: Node, gold: int)
signal ambush_sprung(faction: String)
signal ambush_cleared(faction: String)

## P4 : embuscades des factions criminelles. Quand une faction est active à l'endroit du héros (sa route nommée ou ses
## régions), 40 % des événements deviennent une embuscade. Toujours annoncée : un leurre visible (tronc, campement,
## éboulement, fanal, blizzard) et un message, puis la bande sort 4 s plus tard ou quand le héros s'approche à 6 m.
const AMBUSH_SHARE := 0.4
const SPRING_DELAY := 4.0
const SPRING_RADIUS := 6.0

const TRAVELER_NAMES := ["Une colporteuse", "Un pèlerin", "Une éclaireuse", "Un vieux berger", "Un messager", "Une chasseuse", "Un ménestrel", "Une marchande de sel"]
const TRAVELER_LOOKS := ["npc_merchant", "npc_guard", "npc_alchemist", "npc_m_arc", "npc_artisan", "npc_mage"]
const TRAVELER_LINES := [
	"J'ai vu quelque chose d'étrange en passant, vers le {dir}. Je ne me suis pas arrêté : ce genre d'endroit, on le laisse aux héros.",
	"Si tu cherches des histoires, va vers le {dir}. Les anciens de la région en parlent à voix basse.",
	"On raconte qu'il y a un lieu oublié vers le {dir}. Moi, je n'y suis jamais allé. Personne n'y va.",
	"Vers le {dir}, j'ai senti un drôle de froid, comme si l'endroit se souvenait de quelque chose.",
]
const DIRS := ["est", "sud-est", "sud", "sud-ouest", "ouest", "nord-ouest", "nord", "nord-est"]
const CALM_R := 420.0 / 32.0       # calm() : aucun ennemi en alerte à moins de 420 px

var w                               # BrumevalWorld
var t := 0.0
var next := 120.0
var _tick := 0.0
var rng := RandomNumberGenerator.new()
var temps: Array = []               # PNJ temporaires {npc, until, tk, ...}
var enabled := true
var assist_no_ambush := false       # option d'assistance : seulement des voyageurs, pas d'embuscade

func setup(world) -> void:
	w = world; name = "DangersDeLaRoute"; rng.randomize()

## « vers le {dir} » de jeu3d donne « vers le est » : article élidé devant est / ouest.
static func vers(dir: String) -> String: return ("vers l'" if dir in ["est", "ouest"] else "vers le ") + dir

static func dir_word(d: Vector2) -> String:
	var a := rad_to_deg(atan2(d.y, d.x))
	return DIRS[posmod(int(round(a / 45.0)), 8)]

func calm() -> bool:
	if w.ui.is_open: return false
	if w.get("boss_fight") == true: return false
	for e in w.bridge.enemies:
		if is_instance_valid(e) and e.is_alive() and e.ai != null and e.chase and e.global_position.distance_to(w.hero.global_position) < CALM_R: return false
	return true

func _process(dt: float) -> void:
	if not enabled or w == null: return
	t += dt; _tick += dt
	if _tick < 0.5: return
	_tick = 0.0
	_check()
	if t > next and calm():
		next = t + 150.0 + rng.randf() * 120.0
		if rng.randf() < 0.7: dynamic_event()

## Kinds de la région du héros (regionKinds de jeu3d) : les monstres non-boss placés dans la même zone (la forêt compte
## aussi le cimetière et le camp gobelin).
func region_kinds() -> Array:
	var hp := Vector2(w.hero.global_position.x, w.hero.global_position.z)
	var z: Dictionary = w.regions.zone_at(hp); var out := {}
	for s in w.D.spawns:
		var k: String = s.kind
		if k.begins_with("boss_") or not ResourceLoader.exists("res://data/res/ennemis/%s.tres" % k): continue
		var sz: Dictionary = w.regions.zone_at(Vector2(float(s.x) / 32.0, float(s.y) / 32.0))
		if sz.get("id") == z.get("id") or (z.get("id") == "forest" and sz.get("id") in ["ruins", "camp"]): out[k] = true
	return out.keys()

func _spot() -> Vector2:
	var hp := Vector2(w.hero.global_position.x, w.hero.global_position.z)
	var a := rng.randf() * TAU; var p := hp + Vector2(roundf(cos(a) * 7.0), roundf(sin(a) * 5.0))
	if w.roads:
		var q: Vector2 = w.roads.pts[w.roads.nearest_id(p)]
		if q.distance_to(p) < 8.0 and q.distance_to(hp) > 3.0: p = q
	var v4 = w.v4
	var r: Vector2 = v4.nearest_reachable(p.x - v4.OX, p.y - v4.OZ, 6.0, _ok_spot)
	if r == Vector2.INF: return Vector2.INF
	return Vector2(r.x + v4.OX, r.y + v4.OZ)

func _ok_spot(lx: float, lz: float) -> bool:
	var v4 = w.v4
	return not w.in_safe_zone(Vector3(lx + v4.OX, 0, lz + v4.OZ)) and v4.in_region(lx, lz) and v4.blocked(lx, lz, 0.4) == ""

func dynamic_event(force_kind := "") -> bool:
	var hp := Vector3(w.hero.global_position)
	if str(w.regions.zone_at(Vector2(hp.x, hp.z)).get("id", "")) == "village" or w.regions.is_player_safe() or w.in_safe_zone(hp): return false
	var pos := _spot()
	if pos == Vector2.INF: return false
	var kinds := region_kinds()
	var roll := rng.randf()
	var facs := factions_here()
	if force_kind == "embuscade" or (force_kind == "" and not facs.is_empty() and not assist_no_ambush and rng.randf() < AMBUSH_SHARE):
		if facs.is_empty(): return false
		return start_ambush(facs[rng.randi() % facs.size()])
	if force_kind == "voyageur" or (force_kind == "" and (roll < 0.55 or kinds.is_empty() or assist_no_ambush)):
		var target := _rumor_target(Vector2(hp.x, hp.z))
		var nm: String = TRAVELER_NAMES[rng.randi() % TRAVELER_NAMES.size()]; var look: String = TRAVELER_LOOKS[rng.randi() % TRAVELER_LOOKS.size()]
		var n := _spawn_temp(look, nm, pos, 110.0, {"tk": "voyageur", "target": target})
		w.hero.message.emit(nm + " passe sur le chemin.")
		event_started.emit("voyageur", n); return true
	if kinds.is_empty(): return false
	var kind: String = kinds[rng.randi() % kinds.size()]
	var n := _spawn_temp("npc_merchant", "Un caravanier attaqué", pos, 75.0, {"tk": "caravane", "wave": [], "saved": false, "kind": kind})
	var ed: EnemyData = load("res://data/res/ennemis/%s.tres" % kind)
	var rec: Dictionary = n.get_meta("dyn")
	for i in 3:
		# jeu3d : (i − 1) × 50 px de côté, 60 à 90 px au nord du caravanier
		var ex := pos.x + (i - 1) * 50.0 / 32.0; var ez := pos.y - (60.0 + rng.randf() * 30.0) / 32.0
		# case atteignable (pas sur le plateau au-dessus d'une falaise), hors zone sûre
		var lq: Vector2 = w.v4.nearest_reachable(ex - w.v4.OX, ez - w.v4.OZ, 6.0, _ok_spot)
		if lq == Vector2.INF: lq = Vector2(pos.x - w.v4.OX, pos.y - w.v4.OZ)
		ex = lq.x + w.v4.OX; ez = lq.y + w.v4.OZ
		var e := P1Enemy.new(); e.name = "Embuscade_%s_%d" % [kind, w.bridge.enemies.size()]; w.add_child(e)
		e.setup(ed, Vector3(ex, w.ground_y(ex, ez) + 0.05, ez), w.WILD_COLORS.get(kind, Color(0.5, 0.5, 0.5)), false)
		e.hero = w.hero; e.respawn_s = 1e9
		w.bridge.register_enemy(e)
		var ai := EnemyAI.new(); ai.name = "IA"; e.add_child(ai); ai.setup(e, w.hero, w.WILD_PROFILES.get(kind, {"kind": "melee"}))
		ai.aggro.safe_zone = w.in_safe_zone; ai.aggro.hurt_aggro = true
		e.chase = true
		rec.wave.append(e)
	w.hero.message.emit("Des cris ! Un caravanier est attaqué tout près.")
	event_started.emit("caravane", n); return true

func factions_here() -> Array:
	var hp := Vector2(w.hero.global_position.x, w.hero.global_position.z)
	var routes: Array = w.named_routes.routes_at(hp, 12.0) if w.named_routes else []
	var night: bool = w.day != null and (w.day.h >= 20.0 or w.day.h < 6.0)
	return CriminalFactions.at(w.regions.region_at(hp), routes, night)

## Le leurre se pose sur la route, 10 à 14 m devant le héros (sens de la marche, sinon caméra), hors zone sûre.
func _ambush_spot() -> Vector2:
	var hp := Vector2(w.hero.global_position.x, w.hero.global_position.z)
	var fwd := Vector2(w.hero.velocity.x, w.hero.velocity.z)
	if fwd.length() < 0.5: fwd = Vector2(-sin(w.cam.yaw), -cos(w.cam.yaw))
	var p := hp + fwd.normalized() * 12.0
	if w.roads:
		var q: Vector2 = w.roads.pts[w.roads.nearest_id(p)]
		if q.distance_to(p) < 8.0 and q.distance_to(hp) > 6.0: p = q
	var r: Vector2 = w.v4.nearest_reachable(p.x - w.v4.OX, p.y - w.v4.OZ, 6.0, _ok_spot)
	return Vector2.INF if r == Vector2.INF else Vector2(r.x + w.v4.OX, r.y + w.v4.OZ)

var ambush := {}     # embuscade en cours : {faction, lure, at, t0, sprung, gang, until}

func start_ambush(fid: String) -> bool:
	if not ambush.is_empty(): return false
	var p := _ambush_spot()
	if p == Vector2.INF: return false
	var f: Dictionary = CriminalFactions.LIST[fid]
	var lure := _lure(f.ruse, p)
	ambush = {"faction": fid, "lure": lure, "at": p, "t0": t, "sprung": false, "gang": [], "until": t + 120.0, "cleared": false}
	w.hero.message.emit(str(f.lure))
	event_started.emit("embuscade", lure); return true

## Leurres visibles (modèles provisoires) : signal avant toute attaque.
func _lure(ruse: String, p: Vector2) -> Node3D:
	var n := Node3D.new(); n.name = "Leurre_" + ruse; w.add_child(n); n.global_position = Vector3(p.x, w.ground_y(p.x, p.y), p.y)
	var bark := P1Mats.flat(Color(0.36, 0.25, 0.16))
	match ruse:
		"tronc":
			# tronc couché en travers du chemin (contournable par les bas-côtés), avec collision
			var dir := Vector2(1, 0)
			if w.roads:
				var i: int = w.roads.nearest_id(p); var j := mini(i + 1, w.roads.pts.size() - 1)
				if w.roads.road_of[j] == w.roads.road_of[i] and w.roads.pts[j] != w.roads.pts[i]: dir = (w.roads.pts[j] - w.roads.pts[i]).normalized()
			n.rotation.y = atan2(-dir.x, -dir.y)     # tronc perpendiculaire au chemin
			var trunk := P1Mats.cyl(0.32, 3.4, bark, Vector3(0, 0.3, 0), 0.32); trunk.rotation.z = PI / 2; n.add_child(trunk)
			var body := StaticBody3D.new(); body.collision_layer = 2; var cs := CollisionShape3D.new(); var bx := BoxShape3D.new(); bx.size = Vector3(3.4, 0.6, 0.6); cs.shape = bx; cs.position.y = 0.3; body.add_child(cs); n.add_child(body)
		"campement":
			n.add_child(P1Mats.box(Vector3(1.8, 1.2, 1.8), P1Mats.flat(Color(0.7, 0.6, 0.45)), Vector3(-1.5, 0.6, 0)))
			n.add_child(P1Mats.sphere(0.25, P1Mats.glow(Color(1, 0.55, 0.2), 2.5), Vector3(0.8, 0.2, 0)))
		"eboulement":
			for i in 3: n.add_child(P1Mats.cyl(0.3, 0.7, P1Mats.flat(Color(0.45, 0.32, 0.2)), Vector3(-1.2 + i * 0.7, 0.35, 1.2), 0.3))
		"fanal":
			n.add_child(P1Mats.box(Vector3(0.12, 2.0, 0.12), bark, Vector3(0, 1.0, 0)))
			n.add_child(P1Mats.sphere(0.22, P1Mats.glow(Color(1, 0.85, 0.4), 3.0), Vector3(0, 2.1, 0)))
			if not P1Mats.headless():
				var l := OmniLight3D.new(); l.light_color = Color(1, 0.8, 0.45); l.light_energy = 2.0; l.omni_range = 9.0; l.position.y = 2.1; n.add_child(l)
		"blizzard":
			if w.has_method("_on_weather"): w._on_weather("blizzard")
	return n

func _spring() -> void:
	var f: Dictionary = CriminalFactions.LIST[ambush.faction]
	ambush.sprung = true
	var ed: EnemyData = load("res://data/res/ennemis/%s.tres" % f.enemy)
	var p: Vector2 = ambush.at
	for i in int(f.gang):
		var a := TAU * float(i) / float(f.gang) + 0.4
		var tq := p + Vector2(cos(a), sin(a)) * 4.0
		var lq: Vector2 = w.v4.nearest_reachable(tq.x - w.v4.OX, tq.y - w.v4.OZ, 6.0, _ok_spot)
		if lq == Vector2.INF: lq = Vector2(p.x - w.v4.OX, p.y - w.v4.OZ)
		var ex: float = lq.x + w.v4.OX; var ez: float = lq.y + w.v4.OZ
		var e := P1Enemy.new(); e.name = "Bande_%s_%d" % [ambush.faction, w.bridge.enemies.size()]; w.add_child(e)
		var ed2: EnemyData = ed.duplicate(); ed2.display_name = "%s (%s)" % [ed.display_name, f.n]
		e.setup(ed2, Vector3(ex, w.ground_y(ex, ez) + 0.05, ez), Color(0.55, 0.15, 0.12), false)
		e.hero = w.hero; e.respawn_s = 1e9
		w.bridge.register_enemy(e)
		var ai := EnemyAI.new(); ai.name = "IA"; e.add_child(ai); ai.setup(e, w.hero, {"kind": "melee", "color": "jaune", "detect": 14.0})
		ai.aggro.safe_zone = w.in_safe_zone; ai.aggro.hurt_aggro = true; e.chase = true
		ambush.gang.append(e)
	w.hero.message.emit(str(f.spring))
	ambush_sprung.emit(ambush.faction)

func _check_ambush() -> void:
	if ambush.is_empty(): return
	var hp := Vector2(w.hero.global_position.x, w.hero.global_position.z)
	if not ambush.sprung and (t - float(ambush.t0) >= SPRING_DELAY or hp.distance_to(ambush.at) <= SPRING_RADIUS): _spring()
	if ambush.sprung and not ambush.cleared and (ambush.gang as Array).all(func(e): return not is_instance_valid(e) or not e.is_alive()):
		ambush.cleared = true; ambush.until = t + 20.0
		var f: Dictionary = CriminalFactions.LIST[ambush.faction]
		w.hero.gold += CriminalFactions.REWARD_GOLD; w.factions.gain("garde", CriminalFactions.REWARD_REP)
		if w.narr: w.narr.log_line("evenement", "Tu as repoussé une embuscade des %s." % f.n)
		w.hero.message.emit("Embuscade repoussée : +%d or (Garde des Routes)" % CriminalFactions.REWARD_GOLD)
		ambush_cleared.emit(ambush.faction)
	if t >= float(ambush.until):
		if is_instance_valid(ambush.lure): ambush.lure.queue_free()
		ambush = {}

func _rumor_target(hp: Vector2) -> String:
	if w.narr == null: return ""
	var zid: String = str(w.regions.zone_at(hp).get("id", "")); var cand: Array = []
	for id in w.narr.PLACE:
		if w.narr.N.disc.has(id) or not w.narr.place_visible(id): continue
		var lp: Vector2 = w.narr.PLACE[id].pos
		if str(w.regions.zone_at(Vector2(lp.x + w.v4.OX, lp.y + w.v4.OZ)).get("id", "")) == zid: cand.append(id)
	return "" if cand.is_empty() else str(cand[rng.randi() % cand.size()])

func _spawn_temp(look: String, nm: String, p: Vector2, life: float, data: Dictionary) -> P2Npc:
	var n := P2Npc.new()
	n.setup({"name": nm, "role": "temp"}, Vector3(p.x, w.ground_y(p.x, p.y), p.y), "temp_%d" % (temps.size() + int(t * 10)), look + "_walk")
	w.add_child(n); w.npcs.append(n)
	data["until"] = t + life; data["npc"] = n
	n.set_meta("dyn", data); n.set_meta("talk", _talk.bind(n))
	temps.append(data)
	return n

## dynCheck de jeu3d + départ des PNJ temporaires.
func _check() -> void:
	_check_ambush()
	for d in temps.duplicate():
		var n: P2Npc = d.npc
		if d.tk == "caravane" and not d.saved and d.wave.all(func(e): return not is_instance_valid(e) or not e.is_alive()):
			d.saved = true; d.until = t + 25.0
			var lvl := int(w.hero.get("level")) if w.hero.get("level") != null else 1
			var g := 20 + lvl * 6; w.hero.gold += g
			w.factions.gain("garde", 25)
			var kn: String = (load("res://data/res/ennemis/%s.tres" % d.kind) as EnemyData).display_name.to_lower()
			if w.narr: w.narr.log_line("evenement", "Tu as défendu un caravanier attaqué par des %ss." % kn)
			w.hero.message.emit("Caravanier sauvé : +%d or (Garde des Routes)" % g)
			caravan_saved.emit(n, g)
		if t >= float(d.until):
			temps.erase(d)
			if is_instance_valid(n): w.npcs.erase(n); n.queue_free()

## tempNpcTalk de jeu3d.
func _talk(n: P2Npc) -> void:
	var d: Dictionary = n.get_meta("dyn")
	if d.tk == "voyageur":
		var txt := "Belle journée pour voyager, non ? Les routes sont plus sûres qu'avant… un peu."
		var id: String = d.get("target", "")
		if id != "" and w.narr and not w.narr.N.disc.has(id):
			var lp: Vector2 = w.narr.PLACE[id].pos; var np := Vector2(n.global_position.x - w.v4.OX, n.global_position.z - w.v4.OZ)
			var dir := dir_word(lp - np)
			txt = str(TRAVELER_LINES[rng.randi() % TRAVELER_LINES.size()]).replace("vers le {dir}", vers(dir))
			if not d.get("told", false):
				d.told = true
				w.narr.log_line("rumeur", "%s a parlé d'un lieu étrange %s (%s)." % [n.npc_name, vers(dir), w.regions.zone_at(Vector2(n.global_position.x, n.global_position.z)).get("name", "")])
		w.ui.show_dialog(n.npc_name, txt, [["Merci", null]]); return
	if d.tk == "caravane":
		w.ui.show_dialog(n.npc_name, "Tu m'as sauvé la vie ! Je raconterai partout ce que tu as fait." if d.saved else "À l'aide ! Ils vont tout prendre !", [["…", null]]); return
	w.ui.show_dialog(n.npc_name, "…", [["Au revoir", null]])
