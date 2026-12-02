## Entrées des mines (P10) : un portail près du refuge de surface de chaque région minière (camp des mineurs, forteresse
## de Haldor, forge souterraine) mène au refuge de la mine (niveau 0, zone sûre) ; un portail dans le refuge ramène en
## surface. Les mines sont construites à la demande, sous leur région, et gardent leur état (sauvegardé).
class_name MineManager
extends Node

const ENTRANCES := {"mines": "Mines de Mithral", "monts": "Mine des Monts de Fer", "lave": "Cavernes de Lave"}
var w
var mines := {}          # id → MineLevel
var portals := {}        # id → {surface: Node3D, exit: Node3D, surface_pos: Vector3}
var inside := ""
var saved := {}

func setup(world) -> void: w = world; name = "Mines"

func on_region_loaded(id: String, r: RegionNode) -> void:
	if not ENTRANCES.has(id) or portals.has(id): return
	var tr = r.R.travel
	var base := Vector2(tr.x, tr.y) if tr else r.rect.get_center()
	var q := r.nearest_reachable(base.x + 6.0, base.y + 4.0, 10.0)
	if q == Vector2.INF: q = base
	var n := Node3D.new(); n.name = "EntreeMine_" + id; w.add_child(n); n.global_position = Vector3(q.x, r.height(q.x, q.y), q.y)
	n.add_child(P1Mats.box(Vector3(3.0, 3.0, 0.6), P1Mats.flat(Color(0.2, 0.17, 0.15)), Vector3(0, 1.5, 0)))
	n.add_child(P1Mats.box(Vector3(0.3, 3.2, 0.3), P1Mats.flat(Color(0.45, 0.32, 0.2)), Vector3(-1.6, 1.6, 0.2)))
	n.add_child(P1Mats.box(Vector3(0.3, 3.2, 0.3), P1Mats.flat(Color(0.45, 0.32, 0.2)), Vector3(1.6, 1.6, 0.2)))
	portals[id] = {"surface": n, "surface_pos": n.global_position + Vector3(0, 0.3, 1.8)}

func mine(id: String) -> MineLevel:
	if mines.has(id): return mines[id]
	var p: Vector3 = portals[id].surface_pos if portals.has(id) else Vector3.ZERO
	var m := MineLevel.new(); w.add_child(m); m.build(w, id, Vector2(p.x, p.z))
	if saved.has(id): m.from_dict(saved[id])
	_populate(m)
	mines[id] = m
	return m

func _populate(m: MineLevel) -> void:
	var M: Dictionary = MineLevel.MINES[m.mine_id]
	var ed: EnemyData = load("res://data/res/ennemis/%s.tres" % M.enemy) if ResourceLoader.exists("res://data/res/ennemis/%s.tres" % M.enemy) else load("res://data/res/ennemis/slime.tres")
	for k in m.rooms:
		var t: String = m.rooms[k].template
		if t in ["galerie", "minage", "carrefour"] and k.z >= 1:
			var e := P1Enemy.new(); e.name = "Mine_%s_%d_%d_%d" % [m.mine_id, k.x, k.y, k.z]; m.add_child(e)
			e.setup(ed, m.rooms[k].center + Vector3(2, 0.1, 2), Color(0.45, 0.4, 0.35), false); e.hero = w.hero; e.respawn_s = 60.0
			w.bridge.register_enemy(e)
			var ai := EnemyAI.new(); ai.name = "IA"; e.add_child(ai); ai.setup(e, w.hero, {"kind": "melee", "color": "jaune", "detect": 8.0}); ai.aggro.safe_zone = w.in_safe_zone
	# armes cachées dans la salle secrète (paroi fissurée ou énigme de leviers)
	if M.hidden != "" and w.get("hidden"):
		w.hidden.place_spot_at(M.hidden, m.rooms[Vector3i(1, 2, 1)].center)
	# alpha ou chef au fond (salle d'alpha) : Chef Taupe-Fer (Mithral, P12) ; Garrik (Monts de Fer, prime Q-CRIM-03)
	var bottom: Vector3 = m.rooms[Vector3i(3, 2, 2)].center + Vector3(0, 0.2, 0)
	if m.mine_id == "mines" and w.get("alpha_mgr"): w.alpha_mgr.spawn_at("taupe_fer", bottom, m)
	if m.mine_id == "monts" and w.get("bounty") and w.bounty.bounties["Q-CRIM-03"].state == "repaire": w.bounty.spawn_chief("Q-CRIM-03", Vector2(bottom.x, bottom.z))
	# portail de sortie dans le refuge
	var ex := Node3D.new(); ex.name = "SortieMine"; m.add_child(ex); ex.global_position = m.rooms[Vector3i(0, 0, 0)].center + Vector3(-3.5, 0, -3.5)
	portals[m.mine_id]["exit"] = ex

func refuge_rect(id: String) -> AABB:
	var m: MineLevel = mines[id]; var c: Vector3 = m.rooms[Vector3i(0, 0, 0)].center
	return AABB(c - Vector3(5, 1, 5), Vector3(10, 6, 10))

func in_refuge(p: Vector3) -> bool:
	for id in mines:
		if refuge_rect(id).has_point(p): return true
	return false

func enter(id: String) -> void:
	var m := mine(id)
	inside = id
	w.hero.global_position = m.rooms[Vector3i(0, 0, 0)].center + Vector3(0, 0.5, 0); w.hero.velocity = Vector3.ZERO
	w.hero.message.emit("Tu entres dans %s. Refuge : %s." % [MineLevel.MINES[id].name, MineLevel.MINES[id].refuge])

func leave() -> void:
	if inside == "": return
	w.hero.global_position = portals[inside].surface_pos; w.hero.velocity = Vector3.ZERO; inside = ""

func near_portal() -> String:
	for id in portals:
		var P: Dictionary = portals[id]
		if inside == "" and P.surface.global_position.distance_to(w.hero.global_position) < 2.5: return "in:" + id
		if inside == id and P.has("exit") and P.exit.global_position.distance_to(w.hero.global_position) < 2.5: return "out:" + id
	return ""

func action() -> bool:
	var p := near_portal()
	if p.begins_with("in:"): enter(p.substr(3)); return true
	if p.begins_with("out:"): leave(); return true
	return false

func step(dt: float) -> void:
	for id in mines: (mines[id] as MineLevel).step(dt, id == inside)

func to_dict() -> Dictionary:
	var d := saved.duplicate()
	for id in mines: d[id] = (mines[id] as MineLevel).to_dict()
	return d
func from_dict(d: Dictionary) -> void:
	saved = d.duplicate(true)
	for id in mines: if saved.has(id): (mines[id] as MineLevel).from_dict(saved[id])
