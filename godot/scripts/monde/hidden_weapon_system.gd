## Armes cachées (P9, prompt V2 §9). Une seule instance par partie ; jamais dans un coffre, un Spin, un marchand ni un
## butin ; drapeau « récupérée » sauvegardé et emplacement vide visible ; récupération en cas de perte (gardien des
## objets précieux au tableau des primes de Brumeval) ; au moins un indice avant d'arriver, jamais de marqueur.
## L'accès est conditionné par le monde (marée basse la nuit, tempête, paroi à briser, plongée, énigme, alpha).
class_name HiddenWeaponSystem
extends Node

signal weapon_found(weapon_id: String)

const DIR := "res://data/monde/armes_cachees/"
var w
var sources := {}       # weapon_id → HiddenWeaponSource
var recovered := {}     # weapon_id → true (sauvegardé)
var hints_heard := {}   # weapon_id → true
var opened := {}        # conditions ouvertes par les autres systèmes (paroi brisée, énigme résolue, alpha vaincu, plongée)
var spots := {}         # weapon_id → Node3D (présentoir, vide une fois récupérée)

func setup(world) -> void:
	w = world; name = "ArmesCachees"
	for f in DirAccess.get_files_at(DIR):
		if f.begins_with("src_") and f.ends_with(".tres"):
			var s: HiddenWeaponSource = load(DIR + f); sources[s.weapon_id] = s

static func is_hidden(item_id: String) -> bool: return FileAccess.file_exists(DIR + item_id + ".tres")

## À appliquer à toute table de butin, coffre, Spin ou boutique : retire les armes cachées.
static func filter_items(items: Array) -> Array:
	return items.filter(func(it):
		var id := str(it[0]) if it is Array else (str(it.split(":")[0]) if it is String else str(it))
		return not is_hidden(id))

static func weapon(id: String) -> ItemData: return load(DIR + id + ".tres")

func hear_hint(id: String) -> void:
	if hints_heard.has(id): return
	hints_heard[id] = true
	if w.narr: w.narr.log_line("rumeur", sources[id].hint_text)

## Condition d'accès propre à chaque arme (vraie quand le monde le permet).
func access_open(id: String) -> bool:
	var s: HiddenWeaponSource = sources[id]
	match s.access_type:
		"NIGHT_TIDE": return w.swamp != null and w.swamp.island_open()
		"STORM": return w.regions.current_region_id == "hurlevents" and w.regions.weather in ["tempete", "vent", "orage"]
		_: return opened.has(id)

func open_access(id: String) -> void: opened[id] = true

## Position du présentoir : donnée par la source, ou calculée sur la carte de jeu3d (île engloutie, sommet).
func spot_position(id: String) -> Vector2:
	var s: HiddenWeaponSource = sources[id]
	if s.access_type == "NIGHT_TIDE" and w.swamp: return w.swamp.island
	if s.position != Vector2.ZERO: return s.position
	var r: RegionNode = w.streamer.loaded.get(s.region_id)
	if r == null: return Vector2.INF
	if s.access_type == "STORM":   # point atteignable le plus haut de la région
		var best := -INF; var bp := Vector2.INF
		for k in r.reach.size():
			if r.reach[k] == 1 and r.H[k] > best: best = r.H[k]; bp = Vector2(r.x0 + (k % r.nx) * r.step, r.z0 + (k / r.nx) * r.step)
		return bp
	return r.rect.get_center()

## Ramassage : seulement si l'accès est ouvert, une seule fois par partie.
func try_take(id: String) -> bool:
	if recovered.has(id) or not access_open(id): return false
	recovered[id] = true
	w.inventory[id] = 1
	w.hero.message.emit("Arme cachée trouvée : %s" % weapon(id).display_name)
	if w.narr: w.narr.log_line("decouverte", "%s, trouvée à « %s »." % [weapon(id).display_name, sources[id].location_id])
	if spots.has(id) and is_instance_valid(spots[id]): _show_empty(spots[id])
	if w.rquests: w.rquests.set_flag({"hid_faux_marais": "hidden_faux_marais"}.get(id, "hidden_" + id))
	weapon_found.emit(id)
	return true

func _show_empty(n: Node3D) -> void:
	for c in n.get_children(): if c.name == "Arme": c.queue_free()

## Présentoir posé quand la région est chargée (emplacement vide si l'arme est déjà récupérée).
func place_spot(id: String) -> Node3D:
	var p := spot_position(id)
	if p == Vector2.INF: return null
	var n := Node3D.new(); n.name = "Presentoir_" + id; w.add_child(n)
	n.global_position = Vector3(p.x, w.ground_y(p.x, p.y), p.y)
	n.add_child(P1Mats.box(Vector3(1.2, 0.5, 0.7), P1Mats.flat(Color(0.35, 0.33, 0.3)), Vector3(0, 0.25, 0)))
	var arme := P1Mats.box(Vector3(0.12, 1.3, 0.12), P1Mats.glow(Color(0.85, 0.85, 1.0), 1.4), Vector3(0, 1.1, 0)); arme.name = "Arme"; n.add_child(arme)
	if recovered.has(id): _show_empty(n)
	spots[id] = n
	return n

## Présentoir à une position donnée (salle secrète d'une mine, site sous-marin).
func place_spot_at(id: String, at: Vector3) -> Node3D:
	var n := Node3D.new(); n.name = "Presentoir_" + id; w.add_child(n); n.global_position = at
	n.add_child(P1Mats.box(Vector3(1.2, 0.5, 0.7), P1Mats.flat(Color(0.35, 0.33, 0.3)), Vector3(0, 0.25, 0)))
	var arme := P1Mats.box(Vector3(0.12, 1.3, 0.12), P1Mats.glow(Color(0.85, 0.85, 1.0), 1.4), Vector3(0, 1.1, 0)); arme.name = "Arme"; n.add_child(arme)
	if recovered.has(id): _show_empty(n)
	spots[id] = n
	return n

func near_spot() -> String:
	for id in spots:
		var n: Node3D = spots[id]
		if is_instance_valid(n) and n.global_position.distance_to(w.hero.global_position) < 2.0: return id
	return ""

## Gardien des objets précieux : rend une arme cachée récupérée mais perdue (jamais irrécupérable).
func recover_lost() -> Array:
	var back: Array = []
	for id in recovered:
		if int(w.inventory.get(id, 0)) == 0: w.inventory[id] = 1; back.append(id)
	if not back.is_empty(): w.hero.message.emit("Le gardien te rend : " + ", ".join(back.map(func(i): return weapon(i).display_name)))
	return back

func to_dict() -> Dictionary: return {"recovered": recovered.duplicate(), "hints": hints_heard.duplicate(), "opened": opened.duplicate()}
func from_dict(d: Dictionary) -> void:
	recovered = (d.get("recovered", {}) as Dictionary).duplicate(); hints_heard = (d.get("hints", {}) as Dictionary).duplicate(); opened = (d.get("opened", {}) as Dictionary).duplicate()
	for id in spots: if recovered.has(id) and is_instance_valid(spots[id]): _show_empty(spots[id])
