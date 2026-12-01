## P7 — Effets visuels des familles hors Feu : directs et percutants, SANS cercle magique (prompt V2 §4) : traits,
## éclats, ondes de choc en volume (dôme qui s'étend), pluie d'impacts, rayon, tourbillon en colonne, flash au coup.
## Rendu des sorts actifs FamilySpells, couleur de la famille ; rien en mode sans rendu.
class_name FamilyVfx
extends Node3D

var bridge
var nodes := {}      # SpellInstance → Node3D

func on_cast(_sk: SkillData) -> void:
	if bridge and bridge.hero and bridge.hero.get("cam") and bridge.hero.cam.has_method("shake"): bridge.hero.cam.shake(0.06)

func _process(_dt: float) -> void:
	if bridge == null or P1Mats.headless(): return
	var alive := {}
	for s in bridge.world.spells:
		if not (s is FamilySpells.FamilySpell) or s.dead: continue
		alive[s] = true
		if not nodes.has(s): nodes[s] = _make(s)
		_update(nodes[s], s)
	for s in nodes.keys():
		if not alive.has(s): (nodes[s] as Node3D).queue_free(); nodes.erase(s)

func _mat(c: Color, a := 0.85) -> StandardMaterial3D:
	var m := StandardMaterial3D.new(); m.albedo_color = Color(c.r, c.g, c.b, a); m.emission_enabled = true; m.emission = c; m.emission_energy_multiplier = 2.2
	m.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA; m.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED; return m

func _make(s) -> Node3D:
	var n := Node3D.new(); add_child(n)
	var c: Color = s.color
	match s.kind:
		"proj": n.add_child(P1Mats.sphere(0.22, _mat(c), Vector3(0, 1.0, 0)))
		"nova", "ultime": var d := P1Mats.sphere(1.0, _mat(c, 0.35), Vector3.ZERO); d.name = "dome"; n.add_child(d)
		"zone": var z := P1Mats.cyl(1.0, 1.4, _mat(c, 0.25), Vector3(0, 0.7, 0)); z.name = "col"; n.add_child(z)
		"beam": var b := P1Mats.box(Vector3(1, 0.18, 0.18), _mat(c), Vector3(0.5, 1.0, 0)); b.name = "ray"; n.add_child(b)
		"vortex": var v := P1Mats.cyl(1.0, 3.0, _mat(c, 0.3), Vector3(0, 1.5, 0), 0.3); v.name = "col"; n.add_child(v)
		"rain", "chain": n.add_child(P1Mats.sphere(0.35, _mat(c), Vector3(0, 1.2, 0)))
		"dash", "buff": var a := P1Mats.sphere(0.9, _mat(c, 0.25), Vector3(0, 0.9, 0)); n.add_child(a)
	return n

func _update(n: Node3D, s) -> void:
	var y: float = bridge.hero.global_position.y
	n.global_position = Vector3(s.pos.x, y, s.pos.y)
	match s.kind:
		"nova", "ultime":
			var r: float = s.radius * minf(1.0, s.t / 0.25 + 0.3); var d := n.get_node("dome"); d.scale = Vector3(r, r * 0.45, r)
		"zone", "vortex": var col := n.get_node("col"); col.scale = Vector3(s.radius, 1, s.radius); col.rotation.y += 0.2
		"beam":
			var a: Vector2 = bridge.world.caster.pos
			n.global_position = Vector3(a.x, y, a.y); n.rotation.y = -s.ang; (n.get_node("ray") as Node3D).scale.x = s.radius; (n.get_node("ray") as Node3D).position.x = s.radius * 0.5
