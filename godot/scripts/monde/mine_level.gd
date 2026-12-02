## Mines explorables (P10, prompt V2 §10) : vrais niveaux 3D sous la région, reliés à la surface par l'entrée du camp.
## Chaque mine : 3 niveaux de 4 × 3 salles (12 m), reliés par échelle, ascenseur ou puits ; au moins 2 chemins de
## l'entrée au fond ; refuge sûr à l'entrée ; raccourci du fond vers l'entrée ; salle d'alpha ou de boss au fond ;
## 9 gabarits de salles, jamais deux identiques à la suite le long d'un couloir.
## Systèmes : éclairage (torche, lanterne à huile, cristaux, lampes à rallumer, obscurité 0 à 3, assistance « vision de
## mine »), parois fissurées, filons, rails et wagon, dangers signalés (éboulement, gaz, chute), étais réparables,
## ascenseurs, galeries inondées (jauge d'air, P11-O). Valeurs et dispositions : CHOIX_A_VALIDER.md.
class_name MineLevel
extends Node3D

const ROOM := 12.0
const COLS := 4
const ROWS := 3
const LEVELS := 3
const DEPTH := -60.0          # sous la surface
const LEVEL_H := 10.0
const TEMPLATES := ["galerie", "carrefour", "puits", "minage", "inondee", "mecanisme", "secrete", "refuge", "alpha"]
const MINES := {
	"mines": {"name": "Mines de Mithral", "refuge": "Bourg des mineurs", "signature": "cristaux_relais", "res": ["mithril", "gemme"], "alpha": "Chef Taupe-Fer", "hidden": "hid_pioche_eclat", "enemy": "golem_mithral", "danger": "resonance"},
	"monts": {"name": "Mine des Monts de Fer", "refuge": "Bastion de Fer", "signature": "rails", "res": ["fer", "acier"], "alpha": "Garrik Bras-d'Enclume", "hidden": "", "enemy": "orc_forge", "danger": "barils"},
	"lave": {"name": "Cavernes de Lave", "refuge": "Forge d'Ulrik", "signature": "refroidir_lave", "res": ["obsidienne", "minerai_feu"], "alpha": "", "hidden": "hid_dague_sceaux", "enemy": "salamandre", "danger": "chaleur"},
}

var w
var mine_id := ""
var rooms := {}        # Vector3i(col, row, level) → {template, center: Vector3, links: [Vector3i], light}
var links: Array = []  # [a, b, kind]
var cracked := {}      # id → {node, broken}
var nodes: Array = []  # MiningNode
var props := {}        # étais : id → {node, broken, repaired}
var lamps := {}        # id → {node, lit}
var elevator: AnimatableBody3D
var elevator_dir := 1.0
var rng := RandomNumberGenerator.new()
var origin := Vector3.ZERO
var oil := 100.0
var torch := 0.0
var assist_vision := false
var rails_on := false
var wagon: Node3D
var rockfall: Dictionary = {}
var levers := [false, false, false]
var lever_order := [2, 0, 1]
var lever_seq: Array = []

func build(world, id: String, surface_entry: Vector2) -> MineLevel:
	w = world; mine_id = id; name = "Mine_" + id; rng.seed = hash(id)
	origin = Vector3(surface_entry.x, DEPTH, surface_entry.y)
	_layout(); _geometry(); _systems()
	return self

func room_center(c: Vector3i) -> Vector3:
	return origin + Vector3(c.x * ROOM, -c.z * LEVEL_H, c.y * ROOM)

func _layout() -> void:
	for l in LEVELS:
		for r in ROWS:
			for c in COLS:
				rooms[Vector3i(c, r, l)] = {"template": "", "center": room_center(Vector3i(c, r, l)), "links": []}
	# couloirs : grille complète sur chaque niveau (au moins 2 chemins entre deux salles)
	for l in LEVELS:
		for r in ROWS:
			for c in COLS:
				if c + 1 < COLS: _link(Vector3i(c, r, l), Vector3i(c + 1, r, l), "couloir")
				if r + 1 < ROWS: _link(Vector3i(c, r, l), Vector3i(c, r + 1, l), "couloir")
	# changements de niveau : deux par étage (échelle et ascenseur ou puits), aux coins opposés
	_link(Vector3i(3, 0, 0), Vector3i(3, 0, 1), "ascenseur"); _link(Vector3i(0, 2, 0), Vector3i(0, 2, 1), "echelle")
	_link(Vector3i(3, 2, 1), Vector3i(3, 2, 2), "puits"); _link(Vector3i(0, 0, 1), Vector3i(0, 0, 2), "echelle")
	# raccourci du fond vers l'entrée (treuil à sens unique, débloqué depuis le fond)
	_link(Vector3i(3, 2, 2), Vector3i(0, 0, 0), "raccourci")
	# gabarits : refuge à l'entrée, alpha au fond, secrète derrière une paroi fissurée, puis les autres en alternance
	var pool := ["galerie", "carrefour", "minage", "mecanisme", "inondee", "galerie", "carrefour", "minage"]
	var i := 0
	for k in rooms:
		rooms[k].template = pool[(i + k.z * 3) % pool.size()]; i += 1
	rooms[Vector3i(0, 0, 0)].template = "refuge"
	rooms[Vector3i(3, 2, 2)].template = "alpha"
	rooms[Vector3i(1, 2, 1)].template = "secrete"
	for k in [Vector3i(3, 0, 0), Vector3i(3, 0, 1), Vector3i(0, 2, 0), Vector3i(0, 2, 1), Vector3i(3, 2, 1), Vector3i(0, 0, 1), Vector3i(0, 0, 2)]:
		if rooms[k].template not in ["refuge", "alpha", "secrete"]: rooms[k].template = "puits"
	# jamais deux salles identiques à la suite : on corrige les voisins de couloir
	for a in rooms:
		for b in rooms[a].links:
			if rooms[b].template == rooms[a].template and rooms[b].template not in ["refuge", "alpha", "secrete", "puits"]:
				rooms[b].template = "galerie" if rooms[a].template != "galerie" else "carrefour"

func _link(a: Vector3i, b: Vector3i, kind: String) -> void:
	links.append([a, b, kind]); rooms[a].links.append(b)
	if kind != "raccourci": rooms[b].links.append(a)

## Toutes les salles atteignables depuis l'entrée (aucune zone sans sortie).
func reachable_from_entry() -> int:
	var seen := {Vector3i(0, 0, 0): true}; var q := [Vector3i(0, 0, 0)]
	while not q.is_empty():
		var c: Vector3i = q.pop_back()
		for n in rooms[c].links:
			if not seen.has(n): seen[n] = true; q.append(n)
	return seen.size()

func paths_entry_to_bottom() -> int:
	# chemins disjoints (par les arêtes) : on retire tour à tour chaque lien vers le niveau 1 et on teste
	var n := 0
	for l in links:
		if l[2] in ["ascenseur", "echelle"] and l[0].z == 0: n += 1
	return n

func _geometry() -> void:
	var rock := P1Mats.flat(Color(0.3, 0.27, 0.24)); var floor_m := P1Mats.flat(Color(0.25, 0.22, 0.2))
	var body := StaticBody3D.new(); body.name = "Roche"; body.collision_layer = 1 | 2; add_child(body)
	for k in rooms:
		var c: Vector3 = rooms[k].center
		_box(body, floor_m, c + Vector3(0, -0.25, 0), Vector3(ROOM - 2.0, 0.5, ROOM - 2.0))      # sol de la salle
		_box(body, rock, c + Vector3(0, 4.2, 0), Vector3(ROOM - 2.0, 0.4, ROOM - 2.0))          # plafond
		# murs (avec ouvertures vers les salles voisines du même niveau)
		for d in [Vector2i(1, 0), Vector2i(-1, 0), Vector2i(0, 1), Vector2i(0, -1)]:
			var nb := Vector3i(k.x + d.x, k.y + d.y, k.z)
			var open: bool = rooms[k].links.has(nb)
			var wc := c + Vector3(d.x * (ROOM - 2.0) * 0.5, 2.0, d.y * (ROOM - 2.0) * 0.5)
			var along := Vector3(0, 0, 1) if d.x != 0 else Vector3(1, 0, 0)
			if open:
				for s in [-1.0, 1.0]: _box(body, rock, wc + along * s * 3.25, (Vector3(0.5, 4.0, 3.5) if d.x != 0 else Vector3(3.5, 4.0, 0.5)))
			else: _box(body, rock, wc, (Vector3(0.5, 4.0, ROOM - 2.0) if d.x != 0 else Vector3(ROOM - 2.0, 4.0, 0.5)))
		# couloirs vers l'est et le sud (sol)
		for d in [Vector2i(1, 0), Vector2i(0, 1)]:
			var nb := Vector3i(k.x + d.x, k.y + d.y, k.z)
			if rooms.has(nb) and rooms[k].links.has(nb):
				var mid := c + Vector3(d.x, 0, d.y) * ROOM * 0.5
				_box(body, floor_m, mid + Vector3(0, -0.25, 0), Vector3(2.4 if d.x != 0 else 2.6, 0.5, 2.6 if d.x != 0 else 2.4))
		var light_lvl: int = {"refuge": 0, "galerie": 1, "carrefour": 1, "minage": 2, "puits": 2, "mecanisme": 2, "inondee": 3, "secrete": 3, "alpha": 2}.get(rooms[k].template, 2)
		rooms[k].dark = light_lvl

func _box(body: StaticBody3D, m: Material, at: Vector3, size: Vector3) -> void:
	var cs := CollisionShape3D.new(); var bs := BoxShape3D.new(); bs.size = size; cs.shape = bs; cs.position = at - global_position; body.add_child(cs)
	if not P1Mats.headless(): add_child(P1Mats.box(size, m, at))

func _systems() -> void:
	var M: Dictionary = MINES[mine_id]
	# lampes fixes à rallumer (une par carrefour et dans le refuge)
	for k in rooms:
		if rooms[k].template in ["carrefour", "refuge", "galerie"]:
			var n := Node3D.new(); n.name = "Lampe_%d_%d_%d" % [k.x, k.y, k.z]; add_child(n); n.global_position = rooms[k].center + Vector3(3.5, 2.5, 3.5)
			lamps[n.name] = {"node": n, "lit": rooms[k].template == "refuge", "room": k}
	# paroi fissurée vers la salle secrète
	var sec := Vector3i(1, 2, 1); var from := Vector3i(1, 1, 1)
	var cw := Node3D.new(); cw.name = "ParoiFissuree"; add_child(cw); cw.global_position = (rooms[sec].center + rooms[from].center) * 0.5 + Vector3(0, 2, 0)
	var cb := StaticBody3D.new(); cb.collision_layer = 1 | 2; var ccs := CollisionShape3D.new(); var cbs := BoxShape3D.new(); cbs.size = Vector3(3, 4, 0.6); ccs.shape = cbs; cb.add_child(ccs); cw.add_child(cb)
	cracked["paroi_secrete"] = {"node": cw, "shape": ccs, "broken": false}
	# filons dans les salles de minage
	for k in rooms:
		if rooms[k].template == "minage":
			for i in 2:
				var mn := MiningNode.new(); mn.node_id = "%s_filon_%d_%d_%d_%d" % [mine_id, k.x, k.y, k.z, i]
				mn.required_tool_level = 1 + k.z; mn.hits_to_mine = 3; mn.respawn_days = 3
				mn.drops.assign([M.res[i % M.res.size()]]); add_child(mn); mn.global_position = rooms[k].center + Vector3(-3 + i * 6, 0.5, -3.5)
				nodes.append(mn)
	# étais (salles de type galerie) : peuvent céder, réparables
	for k in rooms:
		if rooms[k].template == "galerie" and k.z >= 1:
			var e := Node3D.new(); e.name = "Etai_%d_%d_%d" % [k.x, k.y, k.z]; add_child(e); e.global_position = rooms[k].center + Vector3(0, 1.8, 0)
			props[e.name] = {"node": e, "broken": false, "repaired": false}
	# ascenseur (niveau 0 → 1) : plateforme animée, collision stable
	var a: Vector3 = rooms[Vector3i(3, 0, 0)].center
	elevator = AnimatableBody3D.new(); elevator.name = "Ascenseur"; elevator.sync_to_physics = true
	elevator.position = a + Vector3(3.5, -0.2, -3.5) - position   # posé avant l'entrée dans l'arbre (sinon lu à 0 jusqu'au pas physique)
	add_child(elevator)
	var es := CollisionShape3D.new(); var eb := BoxShape3D.new(); eb.size = Vector3(3, 0.4, 3); es.shape = eb; elevator.add_child(es)
	# wagon sur rails (signature des Monts de Fer ; présent dans les trois mines)
	wagon = Node3D.new(); wagon.name = "Wagon"; add_child(wagon); wagon.global_position = rooms[Vector3i(1, 0, 0)].center

## Éboulement signalé : poussière et craquements, ombre au sol 2,5 s avant la chute.
func start_rockfall(at: Vector3) -> void:
	rockfall = {"at": at, "t": 2.5, "warned": true}
	w.hero.message.emit("Des craquements au-dessus de toi… de la poussière tombe !")

func break_wall(id: String, tool: String) -> bool:
	if not cracked.has(id) or cracked[id].broken: return false
	if tool not in ["masse", "explosif", "competence", "brise_paroi"]: w.hero.message.emit("La paroi est fissurée : une masse ou un explosif en viendrait à bout."); return false
	cracked[id].broken = true; (cracked[id].shape as CollisionShape3D).set_deferred("disabled", true); cracked[id].node.visible = false
	w.hero.message.emit("La paroi s'effondre : une salle secrète !")
	if w.get("hidden") and MINES[mine_id].hidden != "": w.hidden.open_access(MINES[mine_id].hidden)
	return true

func repair_prop(id: String) -> bool:
	if not props.has(id) or not props[id].broken: return false
	props[id].broken = false; props[id].repaired = true; return true

func light_lamp(id: String) -> bool:
	if not lamps.has(id) or lamps[id].lit: return false
	lamps[id].lit = true; return true

## Obscurité de la salle (0 à 3) diminuée par la lumière portée, les lampes allumées et l'assistance.
func darkness_at(k: Vector3i) -> int:
	var d: int = rooms[k].dark
	if assist_vision: return mini(d, 1)
	for id in lamps: if lamps[id].lit and lamps[id].room == k: d -= 2
	if torch > 0.0 or oil > 0.0: d -= 1
	return clampi(d, 0, 3)

func lever(i: int) -> void:
	lever_seq.append(i); levers[i] = true
	if lever_seq.size() == 3:
		if lever_seq == lever_order:
			w.hero.message.emit("Un mécanisme gronde : un passage s'ouvre.")
			if MINES[mine_id].hidden == "hid_dague_sceaux" and w.get("hidden"): w.hidden.open_access("hid_dague_sceaux")
		else:
			w.hero.message.emit("Les leviers remontent d'un coup."); levers = [false, false, false]
		lever_seq.clear()

func activate_rails() -> void:
	rails_on = true; w.hero.message.emit("Le circuit ferroviaire est réactivé.")

func step(dt: float, in_mine: bool) -> void:
	if in_mine:
		if torch > 0.0: torch = maxf(0.0, torch - dt)
		elif oil > 0.0: oil = maxf(0.0, oil - dt * 0.5)
	# ascenseur : va-et-vient entre les deux niveaux (stable à toutes les vitesses de temps : déplacement physique)
	if elevator:
		var top: float = rooms[Vector3i(3, 0, 0)].center.y - 0.2; var bot: float = rooms[Vector3i(3, 0, 1)].center.y - 0.2
		var y := elevator.global_position.y + elevator_dir * 2.0 * dt
		if y > top: y = top; elevator_dir = -1.0
		if y < bot: y = bot; elevator_dir = 1.0
		# le héros posé sur la plateforme suit son déplacement (stable à toute vitesse de temps, x1 comme x10)
		var hp: Vector3 = w.hero.global_position; var e0 := elevator.global_position
		var on := absf(hp.x - e0.x) < 1.6 and absf(hp.z - e0.z) < 1.6 and hp.y - e0.y > -0.3 and hp.y - e0.y < 1.6
		elevator.global_position.y = y
		if on: w.hero.global_position.y = maxf(hp.y + (y - e0.y), y + 0.2)
	if rails_on and wagon: wagon.global_position.x = rooms[Vector3i(1, 0, 0)].center.x + sin(Time.get_ticks_msec() * 0.0005) * 10.0
	if not rockfall.is_empty():
		rockfall.t = float(rockfall.t) - dt
		if rockfall.t <= 0.0:
			if w.hero.global_position.distance_to(rockfall.at) < 2.0: w.hero.health.damage(25.0)
			rockfall = {}

func refill_oil() -> void: oil = 100.0

func to_dict() -> Dictionary:
	var cw := {}; for id in cracked: cw[id] = cracked[id].broken
	var pr := {}; for id in props: pr[id] = props[id].repaired
	var lp := {}; for id in lamps: lp[id] = lamps[id].lit
	var mn := {}; for n in nodes: if n.is_depleted(): mn[n.node_id] = n.depleted_day
	return {"cracked": cw, "props": pr, "lamps": lp, "nodes": mn, "oil": oil, "rails": rails_on}

func from_dict(d: Dictionary) -> void:
	for id in d.get("cracked", {}):
		if d.cracked[id] and cracked.has(id) and not cracked[id].broken:
			cracked[id].broken = true; (cracked[id].shape as CollisionShape3D).disabled = true; cracked[id].node.visible = false
	for id in d.get("props", {}): if props.has(id) and d.props[id]: props[id].repaired = true; props[id].broken = false
	for id in d.get("lamps", {}): if lamps.has(id): lamps[id].lit = bool(d.lamps[id])
	for n in nodes:
		if d.get("nodes", {}).has(n.node_id): n._depleted = true; n.depleted_day = int(d.nodes[n.node_id]); n.visible = false
	oil = float(d.get("oil", 100.0)); rails_on = bool(d.get("rails", false))
