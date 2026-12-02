## Marécages (P11-M, prompt V2 §11) — Marais de Grisebrume. Le terrain vient de jeu3d (eau T_WATER, relief) ; les
## types de terrain, la marée et les dangers sont posés par-dessus (valeurs : CHOIX_A_VALIDER.md).
##  - berge : normal ; eau peu profonde (≤ 1,5 m de l'eau, ≤ 3 m à marée haute) : 70 %, sangsues après 4 s ;
##  - boue (bord des chenaux, découvert à marée basse) : 45 %, enlisement si immobile 3 s ; bottes : 70 % ;
##  - tourbière (4 nappes) : gaz signalé par des bulles vertes, étourdissement progressif ;
##  - chenaux : barque à la perche entre deux pontons ; île engloutie émergée à marée basse la nuit ;
##  - passerelle de planches : une planche pourrie (craquement, couleur) cède ; réparée, elle tient (sauvegardé) ;
##  - feux-follets la nuit hors des sentiers ; bouton « retour au dernier point sûr » ; brume (assistance).
## Le refuge est Vasebourg, le village du marais dans jeu3d (zone sûre de jeu3d), avec Gobo le passeur (matériel).
class_name SwampSystem
extends Node

signal tide_changed(level: float)
signal terrain_changed(kind: String)

const CYCLE_S := 480.0
const LOW := 0.35
const HIGH := 0.65
const PEAT := [Vector2(20, 112), Vector2(74, 118), Vector2(30, 132), Vector2(84, 96)]   # nappes de tourbière (CHOIX)
const PEAT_R := 4.0
const SPEED := {"berge": 1.0, "peu_profonde": 0.7, "boue": 0.45, "tourbiere": 0.8}
const SHOP := {"bottes": 120, "sels": 25, "perche": 40, "lanterne": 60, "planche": 15}   # Gobo le passeur (prix : CHOIX)

var w
var region: RegionNode
var t := 0.0
var level := 0.5
var dist := PackedFloat32Array()     # distance (m) à l'eau la plus proche, par case de la grille de la région
var dry_dist := PackedFloat32Array() # distance d'une case d'eau à la terre ferme
var kind := "berge"
var still_t := 0.0
var sink := 0.0
var leech_t := 0.0
var gas := 0.0
var last_safe := Vector3.ZERO
var mud_open := false
var mud_shapes: Array = []           # collisions des bords de chenaux désactivées à marée basse
var boat: Node3D
var on_boat := false
var docks: Array = []
var island := Vector2.ZERO
var island_node: Node3D
var plank: Dictionary = {}           # {pos, rotten, repaired, node}
var wisps: Array = []
var mist_assist := false
var _last_pos := Vector3.ZERO

func setup(world, r: RegionNode) -> void:
	w = world; region = r; name = "Marecages"
	last_safe = w.hero.global_position
	_distances(); _mud_collisions(); _island(); _boat(); _plank(); _wisps()

# ------------------------------------------------------------------ grille : distances à l'eau / à la terre
func _distances() -> void:
	var n := region.nx * region.nz
	dist.resize(n); dry_dist.resize(n)
	var qa: Array = []; var qb: Array = []
	for k in n:
		if region.wat[k] == 1: dist[k] = 0.0; qa.append(k); dry_dist[k] = INF
		else: dist[k] = INF; dry_dist[k] = 0.0; qb.append(k)
	_bfs(dist, qa, func(k): return region.wat[k] == 0)
	_bfs(dry_dist, qb, func(k): return region.wat[k] == 1)

func _bfs(d: PackedFloat32Array, q: Array, into: Callable) -> void:
	var head := 0
	while head < q.size():
		var k: int = q[head]; head += 1
		if d[k] >= 4.0: continue
		var i := k % region.nx; var j := k / region.nx
		for o in [[1, 0], [-1, 0], [0, 1], [0, -1]]:
			var a: int = i + o[0]; var c: int = j + o[1]
			if a < 0 or c < 0 or a >= region.nx or c >= region.nz: continue
			var k2 := c * region.nx + a
			if into.call(k2) and d[k2] > d[k] + region.step: d[k2] = d[k] + region.step; q.append(k2)

func _k(x: float, z: float) -> int: return region._cell(x, z)

## Type de terrain d'un point, selon la marée.
func terrain_at(x: float, z: float) -> String:
	if not region.covers(x, z): return "berge"
	for p in PEAT:
		if Vector2(x, z).distance_to(p) < PEAT_R: return "tourbiere"
	var k := _k(x, z)
	if k < 0: return "berge"
	if region.wat[k] == 1: return "boue" if (level < LOW and dry_dist[k] <= 1.5) else "eau"
	var reach_m := 3.0 if level > HIGH else 1.5
	return "peu_profonde" if dist[k] <= reach_m else "berge"

# ------------------------------------------------------------------ boue à marée basse : bords de chenaux praticables
func _mud_collisions() -> void:
	# boîtes séparées pour les cases d'eau à ≤ 1,5 m de la terre : elles bloquent à marée haute, s'ouvrent à marée basse
	var body := StaticBody3D.new(); body.name = "BordsDesChenaux"; body.collision_layer = 2; body.collision_mask = 0; region.add_child(body)
	for j in region.nz:
		var i := 0
		while i < region.nx:
			var k := j * region.nx + i
			if region.wat[k] == 1 and dry_dist[k] <= 1.5:
				var i0 := i
				while i < region.nx and region.wat[j * region.nx + i] == 1 and dry_dist[j * region.nx + i] <= 1.5: i += 1
				var x0 := region.x0 + i0 * region.step - region.step * 0.5; var x1 := region.x0 + i * region.step - region.step * 0.5
				var z := region.z0 + j * region.step
				var bs := BoxShape3D.new(); bs.size = Vector3(x1 - x0, 3.0, region.step)
				var cs := CollisionShape3D.new(); cs.shape = bs; cs.position = Vector3((x0 + x1) * 0.5, 1.0, z); body.add_child(cs); mud_shapes.append(cs)
			else: i += 1
	# ces cases ne sont plus dans les boîtes « bloquées » générales de la région : on les retire du masque
	for k in region.blk.size():
		if region.wat[k] == 1 and dry_dist[k] <= 1.5: region.blk[k] = 0
	var old := region.get_node("Collisions"); old.name = "Collisions_ancien"; old.queue_free()
	region._collisions_walls_only()

func _apply_tide() -> void:
	var open := level < LOW
	if open == mud_open: return
	mud_open = open
	for cs in mud_shapes: (cs as CollisionShape3D).set_deferred("disabled", open)
	w.hero.message.emit("Marée basse : les bords des chenaux sont découverts (boue)." if open else "La marée monte : les chenaux se remplissent.")

func is_night() -> bool: return w.day != null and (w.day.h >= 20.0 or w.day.h < 6.0)
func island_open() -> bool: return level < LOW and is_night()

# ------------------------------------------------------------------ île engloutie
func _island() -> void:
	# centre de la plus grande étendue d'eau (case d'eau la plus éloignée de la terre)
	var best := -1.0
	for k in dry_dist.size():
		if region.wat[k] == 1 and dry_dist[k] < INF and dry_dist[k] > best:
			var x := region.x0 + (k % region.nx) * region.step; var z := region.z0 + (k / region.nx) * region.step
			if region.covers(x, z): best = dry_dist[k]; island = Vector2(x, z)
	island_node = Node3D.new(); island_node.name = "IleEngloutie"; region.add_child(island_node)
	island_node.position = Vector3(island.x, -1.2, island.y)
	var disc := P1Mats.cyl(2.2, 0.6, P1Mats.flat(Color(0.32, 0.3, 0.2)), Vector3(0, 0, 0)); island_node.add_child(disc)
	var body := StaticBody3D.new(); body.collision_layer = 1; var cs := CollisionShape3D.new(); var sh := CylinderShape3D.new(); sh.radius = 2.2; sh.height = 0.6; cs.shape = sh; body.add_child(cs); island_node.add_child(body)
	island_node.set_meta("body", cs)

## Gué vers l'île : à marée basse la nuit, une chaussée de vase relie la berge la plus proche à l'île.
func island_path() -> PackedVector2Array:
	var bestk := -1; var bd := INF
	for k in dist.size():
		if region.wat[k] == 0:
			var x := region.x0 + (k % region.nx) * region.step; var z := region.z0 + (k / region.nx) * region.step
			var d := Vector2(x, z).distance_to(island)
			if d < bd and region.covers(x, z) and region.reach[k] == 1: bd = d; bestk = k
	var shore := Vector2(region.x0 + (bestk % region.nx) * region.step, region.z0 + (bestk / region.nx) * region.step)
	return PackedVector2Array([shore, island])

# ------------------------------------------------------------------ barque
func _boat() -> void:
	# deux pontons : les cases de berge atteignables les plus proches des deux extrémités de la plus longue étendue d'eau
	var ws: Array = []
	for k in region.wat.size():
		if region.wat[k] == 1:
			var x := region.x0 + (k % region.nx) * region.step; var z := region.z0 + (k / region.nx) * region.step
			if region.covers(x, z): ws.append(Vector2(x, z))
	if ws.size() < 4: return
	var a: Vector2 = ws[0]; var b: Vector2 = ws[0]
	for p in ws:
		if p.x + p.y < a.x + a.y: a = p
		if p.x + p.y > b.x + b.y: b = p
	for e in [a, b]:
		var q := region.nearest_reachable(e.x, e.y, 10.0)
		if q != Vector2.INF: docks.append({"land": q, "water": e})
	boat = Node3D.new(); boat.name = "Barque"; region.add_child(boat)
	var hull := P1Mats.box(Vector3(1.2, 0.35, 2.6), P1Mats.flat(Color(0.45, 0.3, 0.18)), Vector3(0, 0, 0)); boat.add_child(hull)
	if not docks.is_empty(): boat.position = Vector3(docks[0].water.x, -0.3, docks[0].water.y)

func near_dock() -> Dictionary:
	for d in docks:
		if Vector2(w.hero.global_position.x, w.hero.global_position.z).distance_to(d.land) < 2.5: return d
	return {}

func board() -> bool:
	if boat == null or on_boat: return false
	var d := near_dock()
	if d.is_empty(): return false
	on_boat = true; boat.position = Vector3(d.water.x, -0.3, d.water.y)
	w.hero.collision_mask = 1   # la barque glisse sur l'eau : les cases d'eau (calque 2) ne bloquent plus
	w.hero.global_position = boat.position + Vector3(0, 0.4, 0)
	w.hero.message.emit("Tu montes dans la barque. Avance à la perche ; reviens vers un ponton pour descendre.")
	return true

func disembark() -> bool:
	if not on_boat: return false
	var best := {}; var bd := 6.0
	for d in docks:
		var dd: float = Vector2(boat.position.x, boat.position.z).distance_to(d.water)
		if dd < bd: bd = dd; best = d
	if best.is_empty(): w.hero.message.emit("Approche d'un ponton pour descendre."); return false
	on_boat = false; w.hero.collision_mask = 1 | 2 | 4
	w.hero.global_position = Vector3(best.land.x, region.height(best.land.x, best.land.y) + 0.3, best.land.y)
	return true

# ------------------------------------------------------------------ passerelle à planche pourrie
func _plank() -> void:
	# passerelle entre la berge et le ponton de la barque : une planche pourrie (couleur plus sombre, craquement)
	if docks.is_empty(): return
	var p: Vector2 = (docks[0].land + docks[0].water) * 0.5
	var n := Node3D.new(); n.name = "PlanchePourrie"; region.add_child(n); n.position = Vector3(p.x, region.height(p.x, p.y) + 0.05, p.y)
	n.add_child(P1Mats.box(Vector3(1.0, 0.08, 0.5), P1Mats.flat(Color(0.3, 0.24, 0.16)), Vector3.ZERO))
	plank = {"pos": p, "rotten": true, "repaired": false, "node": n, "broken": false}

func repair_plank(free := false) -> bool:
	if plank.is_empty() or plank.repaired: return false
	if not free:
		if int(w.inventory.get("planche", 0)) <= 0: w.hero.message.emit("Il faut une planche (Gobo le passeur en vend)."); return false
		w.inventory["planche"] = int(w.inventory.planche) - 1
	plank.repaired = true; plank.rotten = false; plank.broken = false
	(plank.node.get_child(0) as MeshInstance3D).material_override = P1Mats.flat(Color(0.6, 0.45, 0.28))
	w.hero.message.emit("Planche remplacée : la passerelle tient.")
	return true

# ------------------------------------------------------------------ feux-follets
func _wisps() -> void:
	for p in PEAT:
		var n := Node3D.new(); n.name = "FeuFollet"; region.add_child(n); n.position = Vector3(p.x, region.height(p.x, p.y) + 1.2, p.y)
		n.add_child(P1Mats.sphere(0.18, P1Mats.glow(Color(0.5, 1.0, 0.6), 3.0), Vector3.ZERO)); n.visible = false
		wisps.append(n)

# ------------------------------------------------------------------ retour au point sûr
func return_to_safe() -> void:
	if on_boat: disembark()
	w.hero.global_position = last_safe; w.hero.velocity = Vector3.ZERO; sink = 0.0
	w.hero.message.emit("Retour au dernier point sûr.")

# ------------------------------------------------------------------ boucle
func step(dt: float) -> void:
	t = fmod(t + dt, CYCLE_S)
	level = 0.5 + 0.5 * sin(TAU * t / CYCLE_S)
	tide_changed.emit(level)
	_apply_tide()
	var io := island_open()
	island_node.position.y = 0.05 if io else -1.2
	(island_node.get_meta("body") as CollisionShape3D).disabled = not io
	for f in wisps: f.visible = is_night()
	var hp: Vector3 = w.hero.global_position
	if on_boat:
		_boat_step(dt); return
	if not region.covers(hp.x, hp.z):
		w.hero.terrain_speed = 1.0; return
	var k2 := terrain_at(hp.x, hp.z)
	if k2 != kind: kind = k2; terrain_changed.emit(kind); _announce(kind)
	var moving := hp.distance_to(_last_pos) > 0.02; _last_pos = hp
	var bottes := int(w.inventory.get("bottes", 0)) > 0
	var spd: float = SPEED.get(kind, 1.0)
	if kind == "boue":
		if bottes: spd = 0.7
		still_t = 0.0 if moving else still_t + dt
		if still_t > 3.0: sink = minf(1.0, sink + dt * 0.25)
		elif moving: sink = maxf(0.0, sink - dt * 0.5)
		spd *= (1.0 - sink * 0.85)
		if sink > 0.5 and int(fmod(t * 2.0, 6.0)) == 0: w.hero.message.emit("Tu t'enlises ! Bouge, ou sers-toi de la perche.")
	else: sink = 0.0; still_t = 0.0
	if kind == "peu_profonde":
		leech_t += dt
		if leech_t > 4.0 and int(w.inventory.get("sels", 0)) == 0: w.hero.health.damage(1.0 * dt)
	else: leech_t = 0.0
	if kind == "tourbiere":
		gas = minf(1.0, gas + dt * 0.2)
		if gas > 0.6: w.hero.health.damage(2.0 * dt)
	else: gas = maxf(0.0, gas - dt * 0.4)
	w.hero.terrain_speed = spd
	if kind == "berge" and not w.in_safe_zone(hp): last_safe = hp
	elif w.in_safe_zone(hp): last_safe = hp
	if not plank.is_empty() and not plank.repaired and not plank.broken and Vector2(hp.x, hp.z).distance_to(plank.pos) < 0.6:
		plank.broken = true; plank.node.visible = false
		w.hero.message.emit("Crac ! La planche pourrie cède. Tu tombes dans la vase.")
		return_to_safe()

func _boat_step(_dt: float) -> void:
	var hp: Vector3 = w.hero.global_position
	var k := _k(hp.x, hp.z)
	if k >= 0 and region.wat[k] == 0 and dist[k] > 0.8:
		# hors de l'eau : la barque reste au bord (pas de barrière invisible : la berge est visible)
		w.hero.global_position = Vector3(boat.position.x, hp.y, boat.position.z)
	else:
		boat.position = Vector3(hp.x, -0.3, hp.z)
	w.hero.terrain_speed = 0.8

func _announce(k: String) -> void:
	match k:
		"peu_profonde": w.hero.message.emit("Eau peu profonde : tu avances plus lentement. Attention aux sangsues.")
		"boue": w.hero.message.emit("Boue épaisse : ne reste pas immobile.")
		"tourbiere": w.hero.message.emit("Des bulles vertes remontent de la tourbière… du gaz.")

func to_dict() -> Dictionary: return {"t": t, "plank": plank.get("repaired", false)}
func from_dict(d: Dictionary) -> void:
	t = float(d.get("t", 0.0)); level = 0.5 + 0.5 * sin(TAU * t / CYCLE_S)
	if bool(d.get("plank", false)): repair_plank(true)

## Boutique de Gobo le passeur (PNJ de Vasebourg dans jeu3d).
func open_shop() -> void:
	var opts: Array = []
	for it in HiddenWeaponSystem.filter_items(SHOP.keys()):
		opts.append(["%s (%d or)" % [it.capitalize(), SHOP[it]], func(): buy(it)])
	opts.append(["Au revoir", null])
	w.ui.show_dialog("Gobo le passeur", "Bottes, sels contre les sangsues, perches, lanternes, planches… Tout ce qu'il faut pour le marais.", opts)

func buy(it: String) -> bool:
	var price := int(SHOP[it])
	if w.hero.gold < price: w.hero.message.emit("Pas assez d'or."); return false
	w.hero.gold -= price; w.inventory[it] = int(w.inventory.get(it, 0)) + 1
	w.hero.message.emit("Acheté : " + it); return true

## Action contextuelle (touche Parler) : barque, planche, sortir de la boue avec la perche.
func action() -> bool:
	if on_boat: return disembark()
	if not near_dock().is_empty(): return board()
	if not plank.is_empty() and plank.broken and Vector2(w.hero.global_position.x, w.hero.global_position.z).distance_to(plank.pos) < 3.0: return repair_plank()
	if kind == "boue" and sink > 0.2 and int(w.inventory.get("perche", 0)) > 0:
		sink = 0.0; still_t = 0.0; w.hero.message.emit("Tu t'appuies sur la perche et te dégages de la boue."); return true
	return false
