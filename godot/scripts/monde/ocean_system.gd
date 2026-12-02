## Océan exploitable (P11-O, prompt V2 §12) : surface et navigation (O-1), transition et nage (O-2), vue sous-marine
## (O-3), souffle et pression (O-4), contenu sous-marin (O-5), combat et dangers en mer (O-6), monde vivant (O-7),
## qualité (O-8). Régions maritimes de jeu3d : Côte des Épaves, Archipel des Sirènes, Fjord des Baleines (et l'eau des
## autres régions pour nager en surface).
## Moteur de rendu : le projet est en « Forward+ » pour le bureau ; les captures sont faites en « Compatibility »
## (OpenGL sous Xvfb, sans GPU). Chaque effet a un repli : brouillard (partout), teinte (partout), rayons (maillages
## translucides), caustiques (texture animée projetée, désactivées en basse qualité), particules (selon la qualité),
## surface vue d'en dessous (plan semi-transparent).
## Les sites sous-marins sont des volumes 3D sous la région (comme les mines), entrés par une plongée depuis un point
## marqué en surface (bulles, épave visible) ; leur fond est à 20 à 60 m sous la surface.
class_name OceanSystem
extends Node

signal swim_state_changed(state: String)
signal air_changed(value: float)

enum Swim { LAND, SURFACE_SWIM, DIVING, UNDERWATER_IDLE, SURFACING }
const STATE_NAMES := ["LAND", "SURFACE_SWIM", "DIVING", "UNDERWATER_IDLE", "SURFACING"]
const AIR_BASE := 45.0
const LAMP_DEPTH := 30.0
const PRESSURE_DEPTH := 40.0
const SAFE := {"Port-Baleine": Vector2(236, 320), "Phare de la Vigie": Vector2(40, 173), "Atoll des Navigateurs": Vector2(40, 389)}
const SAFE_R := 14.0
const ZONES := {   # O-3 : visibilité (m), couleur du brouillard, lumière
	"archipel": {"vis": 70.0, "fog": Color(0.1, 0.62, 0.62), "rays": 1.0, "caust": 1.0},
	"cote": {"vis": 30.0, "fog": Color(0.12, 0.26, 0.18), "rays": 0.5, "caust": 0.5},
	"fjord": {"vis": 45.0, "fog": Color(0.2, 0.3, 0.42), "rays": 0.3, "caust": 0.3},
	"abysses": {"vis": 12.0, "fog": Color(0.02, 0.04, 0.1), "rays": 0.0, "caust": 0.0},
}
const SITES := {   # O-5 : sites sous-marins (entrée en surface, profondeur, poches d'air tous les 40 à 60 m, danger, récompense, indice)
	"cimetiere_coques": {"region": "cote", "entry": Vector2(22, 200), "depth": 25.0, "zone": "cote", "name": "Le Cimetière des Coques",
		"danger": "courant", "reward": "coffre_capitaine", "hint": "silhouettes d'épaves visibles depuis la surface", "alpha": "roi_recifs"},
	"fanal_mort": {"region": "cote", "entry": Vector2(14, 188), "depth": 20.0, "zone": "cote", "name": "Le Fanal Mort",
		"danger": "piege_maraudeurs", "reward": "indice_qcrim04", "hint": "un phare penché sous la surface"},
	"la_breche": {"region": "cote", "entry": Vector2(30, 206), "depth": 45.0, "zone": "abysses", "name": "La Brèche",
		"danger": "courant_fort", "reward": "hid_lame_maree", "hint": "bulles qui remontent d'une faille", "alpha": "reine_courants"},
	"jardins_corail": {"region": "archipel", "entry": Vector2(50, 380), "depth": 12.0, "zone": "archipel", "name": "Les Jardins de Corail",
		"danger": "", "reward": "perles", "hint": "eau turquoise et coraux visibles"},
	"foret_algues": {"region": "archipel", "entry": Vector2(70, 395), "depth": 18.0, "zone": "archipel", "name": "La Forêt d'Algues",
		"danger": "embuscade", "reward": "algue_rare", "hint": "algues qui affleurent"},
	"palais_englouti": {"region": "archipel", "entry": Vector2(60, 400), "depth": 35.0, "zone": "archipel", "name": "Le Palais Englouti",
		"danger": "enigme_lumiere", "reward": "hid_egide_palais", "hint": "reflets de colonnes sous la surface", "alpha": "sirene_matrone"},
	"dessous_banquise": {"region": "fjord", "entry": Vector2(220, 300), "depth": 15.0, "zone": "fjord", "name": "Le Dessous de la Banquise",
		"danger": "froid", "reward": "ecaille_glacee", "hint": "trous de glace marqués", "alpha": "mere_glaces"},
	"cimetiere_baleines": {"region": "fjord", "entry": Vector2(250, 330), "depth": 30.0, "zone": "fjord", "name": "Le Cimetière des Baleines",
		"danger": "alpha", "reward": "os_baleine", "hint": "côtes géantes qui dépassent de l'eau"},
	"fosse_fjord": {"region": "fjord", "entry": Vector2(262, 345), "depth": 60.0, "zone": "abysses", "name": "La Fosse du Fjord",
		"danger": "obscurite", "reward": "perle_noire", "hint": "eau noire, lueurs bleues la nuit", "alpha": "grand_kraken"},
}

var w
var t := 0.0
var state := Swim.LAND
var air := AIR_BASE
var air_max := AIR_BASE
var depth := 0.0
var site := ""               # site sous-marin où l'on se trouve
var site_nodes := {}         # id → Node3D (volume construit à la demande)
var pockets := {}            # id → [Vector3]
var last_port := Vector3.ZERO
var last_safe_water := Vector3.ZERO
var boat: Node3D
var boat_hp := 100.0
var on_boat := false
var boat_vel := Vector2.ZERO
var boat_heading := 0.0
var assist_breath := false
var assist_currents := false
var quality := "standard"    # O-8 : haute / standard / basse / test_leger
var events_t := 120.0
var amb: Dictionary = {}
var found := {}              # récompenses récupérées (sauvegardé)
var entries := {}            # entrée de chaque site posée sur l'eau la plus proche de jeu3d (CHOIX 81)

func entry(id: String) -> Vector2: return entries.get(id, SITES[id].entry)

func setup(world) -> void:
	w = world; name = "Ocean"; last_port = w.hero.global_position; last_safe_water = last_port

# ------------------------------------------------------------------ zones sûres marines
func marine_safe(p: Vector2) -> bool:
	for k in SAFE:
		if p.distance_to(SAFE[k]) < SAFE_R: return true
	return false

# ------------------------------------------------------------------ O-1 bateau
func spawn_boat(at: Vector2) -> Node3D:
	if boat and is_instance_valid(boat): boat.queue_free()
	boat = Node3D.new(); boat.name = "Bateau"; w.add_child(boat)
	boat.add_child(P1Mats.box(Vector3(1.8, 0.6, 4.2), P1Mats.flat(Color(0.5, 0.33, 0.2)), Vector3(0, 0.1, 0)))
	boat.add_child(P1Mats.box(Vector3(0.12, 3.0, 0.12), P1Mats.flat(Color(0.4, 0.28, 0.18)), Vector3(0, 1.6, 0)))
	boat.global_position = Vector3(at.x, OceanSurface.get_height(at, t), at.y); boat_vel = Vector2.ZERO
	return boat

## Pilotage : poussée (avant/arrière), gouvernail, inertie, vitesse limitée par le vent, tangage et roulis de la houle.
func boat_step(dt: float, thrust: float, rudder: float) -> void:
	if boat == null: return
	boat_heading += rudder * 0.9 * dt * clampf(boat_vel.length() / 3.0, 0.3, 1.0)
	var fwd := Vector2(sin(boat_heading), cos(boat_heading))
	var vmax := 4.0 + OceanSurface.wind * 5.0
	boat_vel += fwd * thrust * 3.0 * dt
	boat_vel = boat_vel.lerp(fwd * boat_vel.dot(fwd), minf(1.0, dt * 1.5))   # quille : glisse latérale amortie
	boat_vel *= (1.0 - 0.15 * dt)
	if boat_vel.length() > vmax: boat_vel = boat_vel.normalized() * vmax
	var p := Vector2(boat.global_position.x, boat.global_position.z) + boat_vel * dt
	if _reef(p): boat_vel *= -0.3; boat_hp = maxf(5.0, boat_hp - 10.0); w.hero.message.emit("Le bateau racle un récif !"); p = Vector2(boat.global_position.x, boat.global_position.z)
	var n := OceanSurface.normal(p, t)
	boat.global_position = Vector3(p.x, OceanSurface.get_height(p, t), p.y)
	boat.rotation = Vector3(atan2(n.z, n.y), boat_heading, -atan2(n.x, n.y))
	if on_boat: w.hero.global_position = boat.global_position + Vector3(0, 0.6, 0)

## Récifs visibles avant l'impact (écume) : cases non-eau à moins de 0,6 m d'un bord, hors ports.
func _reef(p: Vector2) -> bool:
	var r: RegionNode = w.streamer.region_node_at(p.x, p.y) if w.streamer else null
	return r != null and not r.is_water(p.x, p.y) and r.is_blocked(p.x, p.y) and not marine_safe(p)

func repair_boat() -> void: boat_hp = 100.0

# ------------------------------------------------------------------ O-2 / O-4 nage, plongée, air
func set_state(s: int) -> void:
	if s == state: return
	state = s; swim_state_changed.emit(STATE_NAMES[s])
	if s == Swim.DIVING: w.hero.message.emit("Tu plonges. (Éclaboussure, le son s'étouffe.)")
	if s == Swim.SURFACING: w.hero.message.emit("Tu remontes vers la surface.")

## Entrée dans l'eau depuis la berge, un ponton ou le bateau.
func enter_water(p: Vector2) -> void:
	set_state(Swim.SURFACE_SWIM); depth = 0.0

## Plonger : depuis la surface, sur un site marqué → volume sous-marin du site.
func dive(site_id: String = "") -> bool:
	if state not in [Swim.SURFACE_SWIM, Swim.LAND] and not on_boat: return false
	var sid := site_id if site_id != "" else nearest_site(Vector2(w.hero.global_position.x, w.hero.global_position.z), 8.0)
	if sid == "": return false
	on_boat = false; site = sid
	var vol := _build_site(sid)
	set_state(Swim.DIVING)
	w.hero.global_position = vol.get_meta("entry"); depth = 2.0
	return true

func nearest_site(p: Vector2, r: float) -> String:
	for id in SITES:
		if p.distance_to(entry(id)) < r: return id
	return ""

## Volume sous-marin d'un site : fond, parois, poches d'air tous les 40 à 60 m, chemin principal et alternatif,
## épave ou ruine, coffre ou arme cachée, secret relié aux drapeaux. Construit sous la région (y négatif).
func _build_site(id: String) -> Node3D:
	if site_nodes.has(id): return site_nodes[id]
	var S: Dictionary = SITES[id]
	var e0 := entry(id)
	var base := Vector3(e0.x, -100.0 - float(S.depth), e0.y)
	var n := Node3D.new(); n.name = "Site_" + id; w.add_child(n); n.global_position = base
	var surface_y := base.y + float(S.depth)
	n.set_meta("surface_y", surface_y); n.set_meta("entry", Vector3(base.x, surface_y - 2.0, base.z)); n.set_meta("bottom", base.y)
	var body := StaticBody3D.new(); body.collision_layer = 1 | 2; n.add_child(body)
	var cs := CollisionShape3D.new(); var bs := BoxShape3D.new(); bs.size = Vector3(120, 1, 120); cs.shape = bs; cs.position = Vector3(0, -0.5, 0); body.add_child(cs)
	if not P1Mats.headless(): n.add_child(P1Mats.box(Vector3(120, 1, 120), P1Mats.flat(Color(0.55, 0.5, 0.35)), Vector3(0, -0.5, 0)))
	# surface vue d'en dessous (O-3, repli simple) : plan translucide au niveau de la surface ; parois du site
	if not P1Mats.headless():
		var sm := StandardMaterial3D.new(); sm.albedo_color = Color(0.55, 0.8, 0.85, 0.45); sm.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA; sm.cull_mode = BaseMaterial3D.CULL_DISABLED; sm.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
		var pl := MeshInstance3D.new(); var pm := PlaneMesh.new(); pm.size = Vector2(120, 120); pl.mesh = pm; pl.material_override = sm; n.add_child(pl); pl.position = Vector3(0, float(S.depth), 0)
		for side in [Vector3(60, 0, 0), Vector3(-60, 0, 0), Vector3(0, 0, 60), Vector3(0, 0, -60)]:
			n.add_child(P1Mats.box(Vector3(1 if side.x != 0 else 120, float(S.depth), 120 if side.x != 0 else 1), P1Mats.flat(Color(0.25, 0.3, 0.3)), side + Vector3(0, float(S.depth) * 0.5, 0)))
	# poches d'air : tous les 50 m le long du chemin principal (vers la récompense, à 100 m) et une sur l'alternatif
	var pk: Array = []
	for i in 3: pk.append(base + Vector3(0, float(S.depth) * 0.5, 50.0 * i))
	pk.append(base + Vector3(25, float(S.depth) * 0.5, 50))
	pockets[id] = pk
	for p in pk:
		var b := Node3D.new(); b.name = "PocheDAir"; n.add_child(b); b.global_position = p
		if not P1Mats.headless(): b.add_child(P1Mats.sphere(1.2, P1Mats.glow(Color(0.8, 0.95, 1.0), 0.6, 0.3), Vector3.ZERO))
	# récompense au bout du chemin principal (100 m)
	var rw := Node3D.new(); rw.name = "Recompense"; n.add_child(rw); rw.global_position = base + Vector3(0, 0.6, 100)
	rw.set_meta("reward", S.reward)
	if not P1Mats.headless(): rw.add_child(P1Mats.box(Vector3(1, 0.7, 0.7), P1Mats.flat(Color(0.6, 0.45, 0.2)), Vector3.ZERO))
	n.set_meta("reward_node", rw)
	site_nodes[id] = n
	return n

func take_reward(id: String) -> bool:
	if found.has(id): return false
	var r: String = SITES[id].reward
	found[id] = true
	if r.begins_with("hid_") and w.get("hidden"):
		w.hidden.open_access(r); return w.hidden.try_take(r)
	w.inventory[r] = int(w.inventory.get(r, 0)) + 1
	w.hero.message.emit("Trouvé : " + r)
	return true

## Remonter : depuis le volume du site, retour en surface au point d'entrée.
func surface() -> void:
	if site == "": return
	var e0 := entry(site)
	set_state(Swim.SURFACING)
	w.hero.global_position = Vector3(e0.x, OceanSurface.get_height(e0, t) + 0.2, e0.y)
	site = ""; depth = 0.0; set_state(Swim.SURFACE_SWIM); air = air_max

func in_pocket() -> bool:
	if site == "": return false
	for p in pockets.get(site, []):
		if w.hero.global_position.distance_to(p) < 2.0: return true
	return false

## Pas de simulation sous l'eau : profondeur, air (plus rapide en effort), pression, remontée forcée à zéro.
func underwater_step(dt: float, effort: bool) -> void:
	if site == "": return
	var vol: Node3D = site_nodes[site]
	depth = maxf(0.0, float(vol.get_meta("surface_y")) - w.hero.global_position.y)
	if state == Swim.DIVING and depth > 3.0: set_state(Swim.UNDERWATER_IDLE)
	if in_pocket(): air = minf(air_max, air + dt * 15.0)
	elif not assist_breath: air -= dt * (1.6 if effort else 1.0)
	else: air -= dt * 0.5
	if depth > PRESSURE_DEPTH and int(w.inventory.get("scaphandre", 0)) == 0: w.hero.health.damage(1.0 * dt)
	if air <= 0.0:
		air = 0.0; w.hero.health.damage(4.0 * dt)
		amb["noair"] = float(amb.get("noair", 0.0)) + dt
		if float(amb.noair) > 3.0:
			amb.noair = 0.0; w.hero.message.emit("Plus d'air ! Tu es ramené à la surface."); surface()
	else: amb["noair"] = 0.0
	air_changed.emit(air)

func use_air_item(item: String) -> bool:
	if item == "rel_fiole_poix":
		var c := int(w.inventory.get("fiole_charges", 3))
		if int(w.inventory.get(item, 0)) == 0 or c <= 0: return false
		w.inventory["fiole_charges"] = c - 1; air = minf(air_max, air + 20.0); w.hero.message.emit("Fiole de Poix : une bulle d'air (+20 s)"); return true
	return false

func needs_lamp() -> bool: return depth > LAMP_DEPTH and int(w.inventory.get("lampe_frontale", 0)) == 0 and int(w.inventory.get("lanterne", 0)) == 0

## O-3 : réglages d'ambiance sous l'eau (brouillard, teinte, rayons, caustiques, particules) selon zone et profondeur.
func ambience() -> Dictionary:
	if site == "": return {"fog": false}
	var Z: Dictionary = ZONES[SITES[site].zone]
	var k := clampf(depth / 60.0, 0.0, 1.0)
	var q: float = {"haute": 1.0, "standard": 0.7, "basse": 0.35, "test_leger": 0.0}.get(quality, 0.7)
	return {"fog": true, "fog_color": (Z.fog as Color).lerp(Color(0.0, 0.03, 0.08), k), "fog_density": lerpf(3.0 / float(Z.vis), 6.0 / float(Z.vis), k),
		"saturation": 1.0 - k * 0.6, "rays": float(Z.rays) * (1.0 - k) * q, "caustics": float(Z.caust) * (1.0 - k * 1.5) * q if quality != "basse" else 0.0,
		"particles": int(200 * q), "lamp": needs_lamp()}

# ------------------------------------------------------------------ O-6 événements marins
func marine_event_due(dt: float) -> String:
	events_t -= dt
	if events_t > 0.0: return ""
	events_t = 150.0 + randf() * 120.0
	var p := Vector2(w.hero.global_position.x, w.hero.global_position.z)
	if marine_safe(p) or not on_boat: return ""
	var night: bool = w.day != null and (w.day.h >= 20.0 or w.day.h < 6.0)
	var opts := ["tempete", "monstre"]
	if night: opts.append("abordage")
	var e: String = opts[randi() % opts.size()]
	match e:
		"tempete": OceanSurface.storm = true; w.hero.message.emit("Le ciel se ferme : une tempête se lève, les vagues grossissent.")
		"monstre": w.hero.message.emit("Une ombre immense passe sous la coque… des tentacules !"); boat_hp = maxf(5.0, boat_hp - 15.0)
		"abordage": w.hero.message.emit("Un faux fanal brille… Les Maraudeurs de l'Écume abordent !")
	return e

func step(dt: float) -> void:
	t += dt
	if on_boat: boat_step(dt, 0.0, 0.0)

func to_dict() -> Dictionary:
	var bp := boat.global_position if boat and is_instance_valid(boat) else Vector3.ZERO
	return {"state": state, "air": air, "depth": depth, "site": site, "boat": [bp.x, bp.z, boat_heading, boat_hp], "on_boat": on_boat, "found": found.duplicate()}

func from_dict(d: Dictionary) -> void:
	air = float(d.get("air", AIR_BASE)); found = (d.get("found", {}) as Dictionary).duplicate()
	var b: Array = d.get("boat", [0, 0, 0, 100])
	if float(b[0]) != 0.0 or float(b[1]) != 0.0: spawn_boat(Vector2(b[0], b[1])); boat_heading = float(b[2]); boat_hp = float(b[3])
	if str(d.get("site", "")) != "": site = str(d.site); var vol := _build_site(site); state = int(d.get("state", Swim.UNDERWATER_IDLE)); depth = float(d.get("depth", 5.0)); w.hero.global_position = Vector3(vol.global_position.x, float(vol.get_meta("surface_y")) - depth, vol.global_position.z)
	else: state = int(d.get("state", Swim.LAND))
