## Effets visuels 3D de la famille Feu (provisoires, lisibles, peu coûteux) : un visuel par sort actif du
## CombatWorld, synchronisé à chaque pas ; explosions, braises, anneaux, cratères, chiffres de dégâts.
## La logique (portées, touches) reste dans FireSkills : le visuel ne fait que la montrer.
class_name P1FireVfx
extends Node3D

var bridge: P1CombatBridge
var _vis := {}          # SpellInstance → Node3D
var _state := {}        # SpellInstance → Dictionary (drapeaux d'événements déjà montrés)
var _fx: Array = []     # [Node3D, durée restante, fonction de mise à jour]
## Réglés par P1Quality (P1-13) : nombre maximal de lumières dynamiques des effets, facteur de particules.
var max_lights := 6
var particles_k := 1.0
var _lights := 0
var _aura_fourreau: Node3D
var _aura_volcan: Node3D

const ORANGE := Color(1.0, 0.45, 0.1)
const GOLD := Color(1.0, 0.8, 0.3)
const WHITE_HOT := Color(1.0, 0.95, 0.75)

func to3(p: Vector2, y := 0.0) -> Vector3:
	return Vector3(p.x, y, p.y)

# ------------------------------------------------------------ petits effets temporaires
func _add_fx(n: Node3D, life: float, upd: Callable = Callable()) -> void:
	add_child(n); _fx.append([n, life, upd, life])

func text(at: Vector3, s: String, col: Color, k := 1.0) -> void:
	if P1Mats.headless(): return
	var l := Label3D.new(); l.text = s; l.modulate = col; l.font_size = int(64 * k); l.outline_size = 10
	l.billboard = BaseMaterial3D.BILLBOARD_ENABLED; l.no_depth_test = true; l.fixed_size = true; l.pixel_size = 0.0011; l.position = at
	_add_fx(l, 0.9, func(n, u): n.position.y += 0.02; n.modulate.a = u)

func ring(at: Vector3, r: float, col: Color, life := 0.35) -> void:
	var t := TorusMesh.new(); t.inner_radius = 0.92; t.outer_radius = 1.0; t.rings = 32; t.ring_segments = 6
	var m := P1Mats.mesh(t, P1Mats.glow(col, 3.0, 0.8), at + Vector3(0, 0.05, 0))
	m.scale = Vector3(0.2, 0.2, 0.2) * r
	_add_fx(m, life, func(n, u): var s: float = r * (1.0 - u * 0.8); n.scale = Vector3(s, max(0.05, s * 0.3), s))

func explosion(at: Vector3, r: float, col := ORANGE) -> void:
	var s := P1Mats.sphere(1.0, P1Mats.glow(col, 3.5, 0.75), at + Vector3(0, 0.4, 0))
	s.scale = Vector3.ONE * r * 0.3
	_add_fx(s, 0.4, func(n, u): n.scale = Vector3.ONE * r * (1.0 - u * 0.7 + 0.0) * (0.4 + (1.0 - u)); n.transparency = 1.0 - u)
	ring(at, r, GOLD, 0.45)
	embers(at, int(clamp(r * 8.0, 8, 60)), r)
	if _count_lights() < max_lights:
		var light := OmniLight3D.new(); light.add_to_group("p1_fx_light"); light.light_color = col; light.omni_range = r * 3.0; light.light_energy = 4.0; light.position = at + Vector3(0, 1, 0)
		_add_fx(light, 0.35, func(n, u): n.light_energy = 4.0 * u)
	scorch(at, r * 0.8)

func embers(at: Vector3, n: int, r: float) -> void:
	if P1Mats.headless(): return  # CPUParticles3D : erreurs internes du rendu factice de Godot 4.3
	n = int(n * particles_k)
	if n < 1: return
	var p := CPUParticles3D.new(); p.one_shot = true; p.amount = n; p.lifetime = 0.9; p.explosiveness = 0.95
	p.position = at + Vector3(0, 0.3, 0); p.direction = Vector3.UP; p.spread = 70.0
	p.initial_velocity_min = 2.0 * max(0.6, r); p.initial_velocity_max = 4.0 * max(0.6, r); p.gravity = Vector3(0, -6, 0)
	var q := QuadMesh.new(); q.size = Vector2(0.08, 0.08); q.material = P1Mats.glow(GOLD, 4.0)
	(q.material as StandardMaterial3D).billboard_mode = BaseMaterial3D.BILLBOARD_ENABLED
	p.mesh = q; p.emitting = true
	_add_fx(p, 1.1)

func scorch(at: Vector3, r: float, life := 2.5) -> void:
	var c := P1Mats.cyl(r, 0.02, P1Mats.glow(Color(0.12, 0.05, 0.03), 0.2, 0.6), at + Vector3(0, 0.02, 0))
	_add_fx(c, life, func(n, u): n.transparency = 1.0 - u)

func on_cast(skill_id: String) -> void:
	if bridge and bridge.hero: ring(bridge.hero.global_position, 0.9, GOLD, 0.3)

# ------------------------------------------------------------ synchronisation avec les sorts actifs
func sync(dt: float) -> void:
	var alive := {}
	for s in bridge.world.spells:
		alive[s] = true
		if not _vis.has(s): _vis[s] = _make(s); _state[s] = {}
		_update(s, _vis[s], _state[s])
	for s in _vis.keys():
		if not alive.has(s):
			_on_end(s, _state[s])
			if is_instance_valid(_vis[s]): _vis[s].queue_free()
			_vis.erase(s); _state.erase(s)
	for i in range(_fx.size() - 1, -1, -1):
		var f = _fx[i]; f[1] -= dt
		if f[1] <= 0.0 or not is_instance_valid(f[0]):
			if is_instance_valid(f[0]): f[0].queue_free()
			_fx.remove_at(i); continue
		if f[2].is_valid(): f[2].call(f[0], f[1] / f[3])
	_auras()

func _make(s: SpellInstance) -> Node3D:
	var n := Node3D.new(); add_child(n)
	if s is FireSkills.Brasier:
		n.add_child(P1Mats.sphere(0.22, P1Mats.glow(WHITE_HOT, 4.0)))
		n.add_child(P1Mats.sphere(0.34, P1Mats.glow(ORANGE, 2.5, 0.55)))
		n.add_child(_light(ORANGE, 4.0, 1.5))
	elif s is FireSkills.Danse:
		for k in 5:
			var t := TorusMesh.new(); t.inner_radius = 0.95; t.outer_radius = 1.0
			var m := P1Mats.mesh(t, P1Mats.glow(ORANGE if k % 2 == 0 else GOLD, 3.0, 0.7))
			m.name = "r%d" % k; n.add_child(m)
		n.add_child(_light(ORANGE, 5.0, 2.0))
	elif s is FireSkills.Lance:
		var c := P1Mats.cyl(0.06, 1.1, P1Mats.glow(WHITE_HOT, 4.0), Vector3.ZERO, 0.01)
		c.rotation_degrees = Vector3(0, 0, -90); c.name = "lance"; n.add_child(c)
		n.add_child(_light(GOLD, 3.0, 1.0))
	elif s is FireSkills.Fournaise:
		var d := P1Mats.cyl(1.0, 0.04, P1Mats.glow(Color(0.9, 0.25, 0.05), 2.0, 0.65)); d.name = "disc"; n.add_child(d)
		var d2 := P1Mats.cyl(0.8, 0.05, P1Mats.glow(GOLD, 2.5, 0.45)); d2.name = "core"; n.add_child(d2)
		n.add_child(_light(ORANGE, 4.0, 3.0))
	elif s is FireSkills.Meteore:
		var rock := P1Mats.sphere(0.45, P1Mats.flat(Color(0.25, 0.12, 0.08))); rock.name = "rock"; n.add_child(rock)
		var halo := P1Mats.sphere(0.65, P1Mats.glow(ORANGE, 3.0, 0.6)); halo.name = "halo"; n.add_child(halo)
		var mark := P1Mats.cyl(1.0, 0.02, P1Mats.glow(Color(1, 0.2, 0.05), 1.5, 0.35)); mark.name = "mark"; n.add_child(mark)
	elif s is FireSkills.Debris:
		n.add_child(P1Mats.box(Vector3(0.14, 0.14, 0.14), P1Mats.glow(Color(0.9, 0.3, 0.05), 2.0)))
	elif s is FireSkills.Chaines:
		n.name = "chaines"
	elif s is FireSkills.Phenix:
		var body := Node3D.new(); body.name = "bird"; n.add_child(body)
		body.add_child(P1Mats.sphere(0.35, P1Mats.glow(WHITE_HOT, 3.5)))
		for side in [-1, 1]:
			var w := P1Mats.box(Vector3(1.2, 0.05, 0.45), P1Mats.glow(ORANGE, 3.0, 0.8), Vector3(0.6 * side, 0.1, 0.1))
			w.name = "aile%d" % side; body.add_child(w)
		body.add_child(P1Mats.box(Vector3(0.12, 0.05, 0.9), P1Mats.glow(GOLD, 3.0, 0.8), Vector3(0, 0, 0.6)))
		body.add_child(_light(ORANGE, 5.0, 2.5))
	elif s is FireSkills.Flamme:
		n.add_child(P1Mats.cyl(0.3, 0.6, P1Mats.glow(ORANGE, 3.0, 0.75), Vector3(0, 0.3, 0), 0.02))
	elif s is P1Arrow:
		var shaft := P1Mats.box(Vector3(0.04, 0.04, 0.7), P1Mats.glow(Color(1, 0.95, 0.8), 1.5)); shaft.name = "f"; n.add_child(shaft)
	elif s is FireSkills.Soleil:
		var sun := P1Mats.sphere(1.0, P1Mats.glow(WHITE_HOT, 5.0, 0.9)); sun.name = "sun"; n.add_child(sun)
		var mark := P1Mats.cyl(1.0, 0.02, P1Mats.glow(GOLD, 1.5, 0.3)); mark.name = "mark"; n.add_child(mark)
		n.add_child(_light(GOLD, 6.0, 8.0))
	return n

func _count_lights() -> int:
	return get_tree().get_nodes_in_group("p1_fx_light").size() if is_inside_tree() else 0

func _light(col: Color, energy: float, rng: float) -> Node3D:
	if _count_lights() >= max_lights: return Node3D.new()
	var l := OmniLight3D.new(); l.add_to_group("p1_fx_light"); l.light_color = col; l.light_energy = energy; l.omni_range = rng; l.position.y = 0.6
	return l

func _update(s, n: Node3D, st: Dictionary) -> void:
	if s is FireSkills.Brasier:
		n.position = to3(s.pos, 0.9)
		if randf() < 0.5: embers(n.position, 2, 0.2)
	elif s is FireSkills.Danse:
		n.position = to3(s.pos, 0.0)
		var r := FireSkills.prm(s.sk, "danse", "radius_m") as float
		for k in 5:
			var m := n.get_node("r%d" % k) as Node3D
			var rr := r * (0.55 + 0.1 * k) * (0.85 + 0.15 * sin(s.t * 6.0 + k))
			m.scale = Vector3(rr, 1.0, rr); m.position.y = 0.3 + 0.25 * k + 0.1 * sin(s.t * 9.0 + k)
			m.rotation.y = s.t * (3.0 + k) * (1 if k % 2 == 0 else -1); m.rotation.x = 0.15 * sin(s.t * 5.0 + k)
	elif s is FireSkills.Lance:
		n.visible = s.fired
		n.position = to3(s.pos, 0.6); n.rotation.y = -s.a
		if s.fired and not st.has("sc"):
			st["sc"] = true
	elif s is FireSkills.Fournaise:
		n.position = to3(s.pos, 0.0)
		var d := n.get_node("disc") as Node3D; d.scale = Vector3(s.r, 1, s.r)
		var c := n.get_node("core") as Node3D; c.scale = Vector3(s.r, 1, s.r) * (0.8 + 0.1 * sin(s.t * 6.0))
		if randf() < 0.3: embers(n.position + Vector3(randf_range(-s.r, s.r) * 0.6, 0, randf_range(-s.r, s.r) * 0.6), 2, 0.3)
	elif s is FireSkills.Meteore:
		var fall: float = FireSkills.prm(s.sk, "impact", "delay_s")
		var u: float = clamp(s.t / fall, 0.0, 1.0)
		var r: float = FireSkills.prm(s.sk, "impact", "radius_m")
		n.position = to3(s.pos, 0.0)
		(n.get_node("rock") as Node3D).position = Vector3(2.5 * (1.0 - u * u), 10.0 * (1.0 - u * u) + 0.4, 0)
		(n.get_node("halo") as Node3D).position = (n.get_node("rock") as Node3D).position
		(n.get_node("rock") as Node3D).visible = not s.impacted; (n.get_node("halo") as Node3D).visible = not s.impacted
		(n.get_node("mark") as Node3D).scale = Vector3(r, 1, r); (n.get_node("mark") as Node3D).visible = not s.impacted
		if s.impacted and not st.has("boom"): st["boom"] = true; explosion(n.position, r)
	elif s is FireSkills.Debris:
		n.position = to3(s.pos, s.z + 0.1); n.rotation += Vector3(0.2, 0.3, 0.1)
		if s.landed and not st.has("land"): st["land"] = true; explosion(to3(s.pos), FireSkills.prm(s.sk, "debris", "radius_m"))
	elif s is FireSkills.Chaines:
		_chains(s, n, st)
	elif s is FireSkills.Phenix:
		n.position = to3(s.pos, 1.2 + 0.2 * sin(s.t * 5.0))
		var b := n.get_node("bird") as Node3D
		var dir: Vector2 = s.to - s.from
		b.rotation.y = -atan2(dir.y, dir.x) - PI / 2.0
		for side in [-1, 1]: (b.get_node("aile%d" % side) as Node3D).rotation.z = side * 0.5 * sin(s.t * 15.0)
		b.visible = s.t < s.before + s.fly
		if s.boomed and not st.has("boom"): st["boom"] = true; explosion(to3(s.to), FireSkills.prm(s.sk, "explosion", "radius_m"))
	elif s is P1Arrow:
		n.position = to3(s.pos, 1.0); n.rotation.y = -atan2(s.vel.y, s.vel.x) - PI / 2.0
	elif s is FireSkills.Flamme:
		n.position = to3(s.pos, 0.0); n.scale = Vector3.ONE * (1.0 - s.t / s.life * 0.6)
	elif s is FireSkills.Soleil:
		n.position = to3(s.pos, 0.0)
		var sun := n.get_node("sun") as Node3D
		var grow: float = min(1.0, s.t / s.charge)
		sun.position.y = 2.6; sun.scale = Vector3.ONE * (0.3 + 0.9 * grow) * (1.0 + 0.08 * sin(s.t * 25.0))
		sun.visible = not s.boomed
		var pr: float = FireSkills.prm(s.sk, "soleil", "pull_radius_m")
		(n.get_node("mark") as Node3D).scale = Vector3(pr, 1, pr); (n.get_node("mark") as Node3D).visible = not s.boomed
		if s.boomed and not st.has("boom"): st["boom"] = true; explosion(n.position, FireSkills.prm(s.sk, "soleil", "radius_m"), WHITE_HOT)

func _chains(s, n: Node3D, st: Dictionary) -> void:
	if not st.has("made"):
		st["made"] = true
		for i in s.tg.size():
			var c := P1Mats.cyl(0.45, 1.6, P1Mats.glow(ORANGE, 2.5, 0.5), Vector3(0, 0.8, 0), 0.3); c.name = "c%d" % i; n.add_child(c)
	for i in s.tg.size():
		var c := n.get_node_or_null("c%d" % i) as Node3D
		if c == null: continue
		var e: CombatTarget = s.tg[i]
		c.global_position = to3(e.pos, 0.8); c.rotation.y = s.t * 4.0
		c.visible = s.t > 0.3 and not e.dead
		c.scale = Vector3.ONE * clamp((s.t - 0.3) / 0.4, 0.05, 1.0)
	if s.burst and not st.has("boom"):
		st["boom"] = true
		for e in s.tg:
			if not e.dead: explosion(to3(e.pos), FireSkills.prm(s.sk, "rupture", "radius_m"))

func _on_end(s, _st: Dictionary) -> void:
	if s is FireSkills.Brasier: explosion(to3(s.pos), FireSkills.prm(s.sk, "explosion", "radius_m"))
	elif s is FireSkills.Lance: embers(to3(s.pos, 0.5), 10, 0.4)

func _auras() -> void:
	if bridge.hero == null: return
	var w := bridge.world
	var f := bridge.caster.has_buff("fourreau", w.time)
	var v := bridge.caster.has_buff("volcan", w.time)
	if f and _aura_fourreau == null:
		_aura_fourreau = P1Mats.cyl(0.08, 1.0, P1Mats.glow(ORANGE, 3.0, 0.8), Vector3(0.45, 1.0, -0.3), 0.02)
		bridge.hero.add_child(_aura_fourreau)
	elif not f and _aura_fourreau != null: _aura_fourreau.queue_free(); _aura_fourreau = null
	if v and _aura_volcan == null:
		_aura_volcan = Node3D.new()
		_aura_volcan.add_child(P1Mats.cyl(0.7, 2.0, P1Mats.glow(Color(1, 0.3, 0.05), 1.5, 0.25), Vector3(0, 1.0, 0), 0.4))
		_aura_volcan.add_child(_light(Color(1, 0.35, 0.1), 4.0, 3.0))
		bridge.hero.add_child(_aura_volcan)
	elif not v and _aura_volcan != null: _aura_volcan.queue_free(); _aura_volcan = null
