## P7 — Toutes les familles de magie dans le monde jouable. Feu garde ses 10 compétences traduites (G-04). Pour les
## autres familles (26 historiques + 12 nouvelles), chaque compétence du grimoire (10 par famille, données de jeu3d :
## nom, rôle, mana, recharge, ultime) est lancée par un ARCHÉTYPE tiré de son rôle (projectile, zone, explosion,
## rayon, chaîne, pluie, tourbillon, élan, renforcement) avec l'élément et l'état de la famille. Ce n'est pas une
## traduction exacte du code JavaScript de chaque compétence : c'est une approximation fidèle au rôle, notée dans
## CHOIX_A_VALIDER.md. Les réactions élémentaires (Choc thermique, Fonte, Conduction…) jouent pour toutes.
class_name FamilySpells
extends RefCounted

## État appliqué par défaut selon l'élément de la famille (statuts gérés par CombatWorld.apply_status).
const ELEMENT_STATUS := {"glace": "slow", "feu": "burn", "poison": "poison", "foudre": "stun", "ombre": "curse", "malediction": "curse",
	"necromancie": "curse", "terre": "root", "nature": "root", "eau": "slow", "vent": "", "lumiere": "", "temps": "slow", "gravite": "root", "sang": "", "son": "stun"}
const KEYWORDS := [
	["pluie|météore|meteore|averse|chute", "rain"], ["tornade|tourbillon|vortex|cyclone|trou noir|attire", "vortex"],
	["rayon|faisceau|laser|lance de lumière", "beam"], ["chaîne|chaine|rebond|arc électrique|ricoch", "chain"],
	["élan|elan|bond|charge|ruée|ruee|dash|téléport|teleport|saut|plongeon", "dash"],
	["bouclier|barrière|barriere|protection|armure|soin|régén|regen|renfort|aura de|accélér|hâte|hate|posture|buff", "buff"],
	["zone|champ|sol|terrain|nappe|brume|piège|piege|invocation|familier|totem|mur", "zone"],
	["explosion|nova|onde|déflagration|deflagration|souffle|cri|impact|frappe|éruption|eruption", "nova"],
	["projectile|trait|flèche|fleche|éclat|eclat|boule|lame|dard|orbe|tir", "proj"]]
const STATUS_WORDS := [["gel|givr|fige|cristallis", "freeze"], ["ralent|engourd", "slow"], ["brûl|brul|embras", "burn"], ["poison|toxique|venin", "poison"],
	["malédiction|malediction|maudit", "curse"], ["étourd|etourd|assomm|paralys", "stun"], ["immobil|enracin|entrave|lien", "root"]]

static var _cache := {}

static func archetype(sk: SkillData) -> String:
	if sk.is_ultimate: return "ultime"
	var t := (sk.role + " " + sk.catalog_mechanic).to_lower()
	for kw in KEYWORDS:
		var re := RegEx.create_from_string("(" + kw[0] + ")")
		if re.search(t): return kw[1]
	return "proj"

static func status_of(sk: SkillData, element: String) -> String:
	var t := (sk.role + " " + sk.description + " " + sk.catalog_mechanic).to_lower()
	for sw in STATUS_WORDS:
		if RegEx.create_from_string("(" + sw[0] + ")").search(t): return sw[1]
	return ELEMENT_STATUS.get(element, "")

## Puissance relative tirée du coût en mana et de la recharge (comme le jeu : plus cher = plus fort).
static func power(sk: SkillData) -> float:
	if sk.is_ultimate: return 4.0
	return clampf(0.6 + float(sk.mana_cost) / 18.0 + sk.cooldown_s / 12.0, 0.6, 3.2)

static func loadout(family_id: String) -> Array[SkillData]:
	var out: Array[SkillData] = []
	var fam: FamilyData = load("res://data/res/familles/%s.tres" % family_id)
	if fam == null: return out
	# 10 emplacements : 9 compétences (dans l'ordre du grimoire), puis l'ultime en 10e (touche 0)
	var ult: SkillData = null
	for s in fam.skills:
		if s.is_ultimate: ult = s
		elif out.size() < 9: out.append(s)
	if ult: out.append(ult)
	return out

static func element_of(family_id: String) -> String:
	if not _cache.has(family_id):
		var fam: FamilyData = load("res://data/res/familles/%s.tres" % family_id)
		_cache[family_id] = {"el": fam.element if fam and fam.element != "" else family_id, "tier": fam.tier if fam else 1, "color": fam.color if fam else Color.WHITE}
	return _cache[family_id].el

static func tier_of(family_id: String) -> int:
	element_of(family_id); return int(_cache[family_id].tier)

static func cast(w: CombatWorld, sk: SkillData, ctx: Dictionary) -> SpellInstance:
	var s: FamilySpell
	var k := archetype(sk)
	match k:
		"proj": s = Proj.new()
		"nova": s = Nova.new()
		"zone": s = Zone.new()
		"beam": s = Beam.new()
		"chain": s = Chain.new()
		"rain": s = Rain.new()
		"vortex": s = Vortex.new()
		"dash": s = Dash.new()
		"buff": s = Buff.new()
		_: s = Ultime.new()
	s.setup(w, sk, ctx, k)
	s.skill_id = sk.id
	return w.add_spell(s)

## Base commune : élément, état, dégâts (innate_hit de jeu3d : rareté de la famille comprise), rayon, couleur.
class FamilySpell extends SpellInstance:
	var sk: SkillData; var kind := ""; var el := ""; var st := ""; var tier := 1; var pw := 1.0; var ang := 0.0
	var tgt: CombatTarget; var tx := Vector2.ZERO; var radius := 1.2; var hit := {}; var color := Color.WHITE
	func setup(w: CombatWorld, s: SkillData, ctx: Dictionary, k: String) -> void:
		sk = s; kind = k; el = FamilySpells.element_of(s.family); st = FamilySpells.status_of(s, el); tier = FamilySpells.tier_of(s.family)
		pw = FamilySpells.power(s); ang = float(ctx.get("a", 0.0)); tgt = ctx.get("t"); pos = w.caster.pos; tx = ctx.get("tx", pos); color = s.color
		init(w)
	func init(_w: CombatWorld) -> void: pass
	func hit_target(w: CombatWorld, e: CombatTarget, mult: float, kb := 90.0) -> void:
		w.innate_hit(e, mult * pw, st, tier, el, kb)
	func area(w: CombatWorld, p: Vector2, r: float, mult: float, kb := 90.0, once := true) -> int:
		var n := 0
		for e in w.targets:
			if e.dead or (once and hit.has(e.id)): continue
			if w.in_circle(e, p, r): hit_target(w, e, mult, kb); n += 1; if once: hit[e.id] = true
		return n

class Proj extends FamilySpell:
	var spd := 9.0
	func init(_w: CombatWorld) -> void: life = 1.4; radius = 0.45
	func update(w: CombatWorld, dt: float) -> void:
		if tgt and not tgt.dead: ang = lerp_angle(ang, atan2(tgt.pos.y - pos.y, tgt.pos.x - pos.x), minf(1.0, dt * 4.0))
		pos += Vector2(cos(ang), sin(ang)) * spd * dt
		if area(w, pos, radius, 1.0) > 0 or w.is_solid.call(pos) or t >= life: dead = true

class Nova extends FamilySpell:
	func init(w: CombatWorld) -> void:
		life = 0.35; radius = 2.4 + pw * 0.3
		pos = tx if tgt else w.caster.pos
	func update(w: CombatWorld, _dt: float) -> void:
		area(w, pos, radius * minf(1.0, t / 0.2 + 0.3), 0.9, 140.0)
		if t >= life: dead = true

class Zone extends FamilySpell:
	var tick := 0.0
	func init(_w: CombatWorld) -> void: life = 3.0; radius = 2.2; pos = tx
	func update(w: CombatWorld, dt: float) -> void:
		tick -= dt
		if tick <= 0.0: tick = 0.5; hit.clear(); area(w, pos, radius, 0.3, 20.0)
		if t >= life: dead = true

class Beam extends FamilySpell:
	func init(w: CombatWorld) -> void: life = 0.25; radius = 7.0
	func update(w: CombatWorld, _dt: float) -> void:
		var a := w.caster.pos; var b := a + Vector2(cos(ang), sin(ang)) * radius; pos = b
		for e in w.targets:
			if e.dead or hit.has(e.id): continue
			if e.pos.distance_to(Geometry2D.get_closest_point_to_segment(e.pos, a, b)) < 0.6 + e.radius_m * 0.5: hit[e.id] = true; hit_target(w, e, 1.1, 60.0)
		if t >= life: dead = true

class Chain extends FamilySpell:
	var jumps := 4
	func init(w: CombatWorld) -> void: life = 0.6
	func update(w: CombatWorld, _dt: float) -> void:
		if t > 0.0 and jumps == 4:
			var cur: CombatTarget = tgt
			if cur == null:
				var best := 4.0
				for e in w.targets:
					if not e.dead and e.pos.distance_to(w.caster.pos) < best: best = e.pos.distance_to(w.caster.pos); cur = e
			while cur != null and jumps > 0:
				hit[cur.id] = true; hit_target(w, cur, 0.8 * pow(0.85, 4 - jumps), 40.0); jumps -= 1; pos = cur.pos
				var nxt: CombatTarget = null; var bd := 3.5
				for e in w.targets:
					if not e.dead and not hit.has(e.id) and e.pos.distance_to(cur.pos) < bd: bd = e.pos.distance_to(cur.pos); nxt = e
				cur = nxt
			jumps = 0
		if t >= life: dead = true

class Rain extends FamilySpell:
	var drops := 6; var next := 0.0
	func init(_w: CombatWorld) -> void: life = 1.8; pos = tx; radius = 1.0
	func update(w: CombatWorld, dt: float) -> void:
		next -= dt
		if next <= 0.0 and drops > 0:
			next = 0.25; drops -= 1
			var p := tx + Vector2(w.rnd(-1.8, 1.8), w.rnd(-1.8, 1.8)); hit.clear(); area(w, p, radius, 0.55, 80.0)
		if t >= life: dead = true

class Vortex extends FamilySpell:
	var tick := 0.0
	func init(_w: CombatWorld) -> void: life = 2.0; pos = tx; radius = 3.0
	func update(w: CombatWorld, dt: float) -> void:
		for e in w.targets:
			if not e.dead and e.pos.distance_to(pos) < radius and not e.is_boss: e.kb += (pos - e.pos).normalized() * CombatWorld.px(60.0) * dt * 10.0
		tick -= dt
		if tick <= 0.0: tick = 0.4; hit.clear(); area(w, pos, radius * 0.6, 0.35, 0.0)
		if t >= life: dead = true

class Dash extends FamilySpell:
	func init(w: CombatWorld) -> void:
		life = 0.25; w.caster.dodge_vel = Vector2(cos(ang), sin(ang)) * 14.0; radius = 1.1
	func update(w: CombatWorld, _dt: float) -> void:
		pos = w.caster.pos; area(w, pos, radius, 0.8, 150.0)
		if t >= life: dead = true; w.caster.dodge_vel = Vector2.ZERO

class Buff extends FamilySpell:
	func init(w: CombatWorld) -> void:
		life = 6.0
		var r := (sk.role + " " + sk.description).to_lower()
		if r.contains("soin") or r.contains("régén") or r.contains("regen"): w.caster.buffs["regen"] = w.time + life
		elif r.contains("hâte") or r.contains("accél") or r.contains("vitesse"): w.caster.buffs["haste"] = w.time + life
		else: w.caster.buffs["shield"] = w.time + life
		w.caster.buffs["cdr"] = w.time + 2.0
	func update(w: CombatWorld, _dt: float) -> void:
		pos = w.caster.pos
		if t >= life: dead = true

class Ultime extends FamilySpell:
	var waves := 3; var next := 0.0
	func init(w: CombatWorld) -> void: life = 2.0; pos = tx if tgt else w.caster.pos; radius = 4.5
	func update(w: CombatWorld, dt: float) -> void:
		next -= dt
		if next <= 0.0 and waves > 0: next = 0.5; waves -= 1; hit.clear(); area(w, pos, radius, 0.7, 160.0)
		if t >= life: dead = true
