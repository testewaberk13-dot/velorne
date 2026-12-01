## Famille Feu (10 compétences) — traduction GDScript de js/magic2.js (jeu3d gelé 08c7b12).
## Les nombres (portées, vitesses, durées, multiplicateurs) sont lus dans les effets typés de chaque fiche .tres
## (rôle dans effect.extra.role) ; build_effects() est la table de traduction qui les remplit à la conversion G-03.
## Unités : mètres et secondes (32 px du jeu web = 1 m). Les effets purement visuels (particules, lumière,
## secousses, ralenti) ne sont pas traduits ici : ils relèvent du rendu 3D.
class_name FireSkills
extends RefCounted

const FAMILY := "feu"
const TIER := 1
const ELEMENT := "feu"

static func P(px_val: float) -> float:
	return px_val / 32.0

# ---------------------------------------------------------------- table de traduction (données des fiches)
static func _fx(cls, role: String, values: Dictionary, extra: Dictionary = {}) -> EffectData:
	var e: EffectData = cls.new()
	e.element = ELEMENT
	for k in values: e.set(k, values[k])
	e.extra = extra.duplicate(); e.extra["role"] = role
	return e

static func _burn() -> EffectData:
	return _fx(StatusEffect, "brulure", {"status": "burn", "duration_s": 3.0, "power": 1.0, "chance": 1.0},
		{"tick_s": 0.5, "tick_flat": 3.0, "tick_mag": 0.12, "tick_element": "physique"})

static func build_effects(skill_id: String) -> Array[EffectData]:
	var r: Array[EffectData] = []
	match skill_id:
		"F1":
			r.append(_fx(ProjectileEffect, "boule", {"speed_mps": P(120), "range_m": P(402.6), "count": 1, "pierce": 0, "homing": true},
				{"accel_mps2": P(330), "max_speed_mps": P(340), "turn_rad_s": 1.5, "wobble": 0.8, "wobble_freq": 9.0,
				 "hit_radius_m": P(9), "life_s": 1.4, "spawn_fwd_x_m": P(18), "spawn_fwd_y_m": P(12), "spawn_dy_m": P(-2), "aim_dy_m": P(-10),
				 "note_portee": "range_m = distance d'un vol en ligne droite de 1,4 s (120 → 340 px/s) ; la boule s'arrête au temps, pas à la distance"}))
			r.append(_fx(ZoneEffect, "explosion", {"damage_mult": 1.2, "radius_m": P(34)}, {"kb": 100.0}))
			r.append(_burn())
		"F2":
			r.append(_fx(ZoneEffect, "danse", {"damage_mult": 0.8, "radius_m": P(58), "duration_s": 1.8, "tick_s": 0.4},
				{"hits_at": [0.35, 0.75, 1.15, 1.55], "kb": 20.0, "pull": 110.0}))
			r.append(_burn())
		"F3":
			r.append(_fx(ProjectileEffect, "lance", {"damage_mult": 1.15, "speed_mps": P(560), "range_m": P(290), "pierce": -1},
				{"charge_s": 0.22, "hit_radius_m": P(12), "life_s": 1.2, "spawn_fwd_x_m": P(14), "spawn_fwd_y_m": P(9), "spawn_dy_m": P(-12), "hit_dy_m": P(12), "kb": 140.0}))
			r.append(_burn())
		"F4":
			r.append(_fx(ZoneEffect, "fournaise", {"damage_mult": 0.4, "radius_m": P(44), "duration_s": 5.8, "tick_s": 0.5},
				{"radius_grow_m": P(16), "grow_s": 3.0, "start_s": 0.15, "stop_k": 0.97, "kb": 0.0}))
			r.append(_fx(StatusEffect, "ralentissement", {"status": "slow", "duration_s": 1.2, "power": 0.4}))
			r.append(_burn())
		"F5":
			r.append(_fx(ZoneEffect, "impact", {"damage_mult": 2.4, "radius_m": P(64), "delay_s": 0.95}, {"kb": 250.0, "stun_s": 0.35, "life_s": 1.85}))
			r.append(_fx(ProjectileEffect, "debris", {"damage_mult": 0.45, "count": 9, "speed_mps": P(60)},
				{"speed_max_mps": P(130), "angle_jitter": 0.3, "vz_min": P(150), "vz_max": P(260), "gravity": P(520), "z0_m": P(6),
				 "depth_squash": 0.6, "radius_m": P(15), "life_s": 2.2, "kb": 40.0}))
			r.append(_burn())
		"F6":
			r.append(_fx(StatusEffect, "chaines", {"status": "root", "duration_s": 2.9, "power": 1.0, "max_targets": 4}, {"search_radius_m": P(100),
				"root_start_s": 0.3, "root_refresh_s": 0.15, "boss_release_s": 1.5, "tick_start_s": 0.5, "tick_s": 0.5, "tick_mult": 0.22}))
			r.append(_fx(ZoneEffect, "rupture", {"damage_mult": 0.8, "radius_m": P(26), "delay_s": 2.78}, {"kb": 120.0}))
			r.append(_burn())
		"F7":
			r.append(_fx(SummonEffect, "phenix", {"summon_id": "phenix_flamme", "count": 1, "lifetime_s": 2.2, "uses_slot": false, "damage_mult": 1.25},
				{"distance_m": P(230), "min_distance_m": P(40), "step_m": P(20), "before_s": 0.45, "fly_s": 0.95, "hit_radius_m": P(20), "kb": 150.0}))
			r.append(_fx(ZoneEffect, "explosion", {"damage_mult": 1.9, "radius_m": P(60), "delay_s": 1.4}, {"kb": 230.0}))
			r.append(_burn())
		"F8":
			r.append(_fx(BuffEffect, "fourreau", {"stat": "atk", "amount": 0.0, "duration_s": 9.0, "on_self": true},
				{"on_hit_mult_raw": 0.3, "on_hit_status": "burn", "on_hit_kb": 80.0}))
			r.append(_burn())
		"F9":
			r.append(_fx(TransformEffect, "volcan", {"form_id": "coeur_du_volcan", "duration_s": 7.0, "replaces_body": false},
				{"atk_mult": 1.25, "mag_mult": 1.2, "poise": true}))
			r.append(_fx(ZoneEffect, "eruption_au_coup", {"damage_mult": 0.5, "radius_m": P(30)}, {"chance": 0.4, "icd_s": 0.15, "kb": 110.0, "raw_mult": true}))
			r.append(_fx(ZoneEffect, "flammes_esquive", {"damage_mult": 0.3, "radius_m": P(18), "duration_s": 2.2, "tick_s": 0.4},
				{"count": 4, "spacing_s": 0.055, "back_k": 4.0, "kb": 0.0, "raw_mult": true}))
			r.append(_burn())
		"F10":
			r.append(_fx(ZoneEffect, "soleil", {"damage_mult": 5.2, "radius_m": P(150), "delay_s": 2.45, "duration_s": 3.65, "tick_s": 0.45},
				{"charge_s": 0.7, "pull_s": 1.75, "pull_radius_m": P(170), "pull_accel": 1500.0, "tick_radius_m": P(120),
				 "tick_mult": 0.3, "kb": 340.0, "stun_s": 0.9}))
			r.append(_burn())
	return r

# ---------------------------------------------------------------- lecture des paramètres
static func eff(skill: SkillData, role: String) -> EffectData:
	for e in skill.effects:
		if e != null and e.extra.get("role", "") == role: return e
	push_error("%s : effet « %s » absent de la fiche" % [skill.id, role])
	return null

static func prm(skill: SkillData, role: String, key: String, default = null):
	var e := eff(skill, role)
	if e == null: return default
	if key in e: return e.get(key)
	return e.extra.get(key, default)

# ---------------------------------------------------------------- utilitaires partagés
## base(k) du jeu web : (14 + puissance au lancement × k) / max(1, mag actuelle) — multiplié ensuite par mag dans strike().
static func base(w: CombatWorld, pw: float, k: float) -> float:
	return (14.0 + pw * k) / max(1.0, w.caster.mag(w.time))

static func fire_hit(w: CombatWorld, e: CombatTarget, mult: float, kb: float, stun: float = 0.0, no_burn: bool = false, no_proc: bool = false) -> void:
	w.innate_hit(e, mult, "" if no_burn else "burn", TIER, ELEMENT, kb, stun, no_proc)

static func fire_area(w: CombatWorld, p: Vector2, r: float, mult: float, kb: float, stun: float = 0.0, no_proc: bool = false) -> int:
	var n := 0
	for e in w.targets:
		if w.in_circle(e, p, r): fire_hit(w, e, mult, kb, stun, false, no_proc); n += 1
	return n

## E : contexte de lancement, comme dans le jeu web : { t: CombatTarget ou null, tx, ty (Vector2 cible), a (angle) }.
static func cast(w: CombatWorld, skill: SkillData, ctx: Dictionary) -> SpellInstance:
	var pw: float = w.caster.mag(w.time)
	var s: SpellInstance
	match skill.id:
		"F1": s = Brasier.new(w, skill, ctx, pw)
		"F2": s = Danse.new(w, skill, ctx, pw)
		"F3": s = Lance.new(w, skill, ctx, pw)
		"F4": s = Fournaise.new(w, skill, ctx, pw)
		"F5": s = Meteore.new(w, skill, ctx, pw)
		"F6": s = Chaines.new(w, skill, ctx, pw)
		"F7": s = Phenix.new(w, skill, ctx, pw)
		"F8":
			w.caster.buffs["fourreau"] = w.time + float(prm(skill, "fourreau", "duration_s"))
			s = Marker.new(skill, float(prm(skill, "fourreau", "duration_s")))
		"F9":
			w.caster.buffs["volcan"] = w.time + float(prm(skill, "volcan", "duration_s"))
			s = Marker.new(skill, float(prm(skill, "volcan", "duration_s")))
		"F10": s = Soleil.new(w, skill, ctx, pw)
		_:
			push_error("compétence Feu inconnue : " + skill.id); return null
	s.skill_id = skill.id
	return w.add_spell(s)

# Paramètres des effets « au coup » (F8, F9), lus une fois dans les fiches.
static var _f8: SkillData
static var _f9: SkillData
static func set_state_skills(f8: SkillData, f9: SkillData) -> void:
	_f8 = f8; _f9 = f9

## fireOnHit : coups d'arme (non magiques) pendant Fourreau solaire et/ou Cœur du volcan.
static func on_weapon_hit(w: CombatWorld, e: CombatTarget) -> void:
	if e.dead: return
	var c := w.caster
	if c.has_buff("fourreau", w.time) and _f8:
		w.innate_hit(e, float(prm(_f8, "fourreau", "on_hit_mult_raw")), "burn", TIER, ELEMENT, float(prm(_f8, "fourreau", "on_hit_kb")), 0.0, true)
	if c.has_buff("volcan", w.time) and _f9 and c.volcan_icd_until < w.time and w.rand01() < float(prm(_f9, "eruption_au_coup", "chance")):
		c.volcan_icd_until = w.time + float(prm(_f9, "eruption_au_coup", "icd_s"))
		fire_area(w, e.pos, float(prm(_f9, "eruption_au_coup", "radius_m")), float(prm(_f9, "eruption_au_coup", "damage_mult")),
			float(prm(_f9, "eruption_au_coup", "kb")), 0.0, true)

## volcanDodge : 4 foyers de flammes laissés derrière soi à l'esquive pendant Cœur du volcan.
static func on_dodge(w: CombatWorld) -> void:
	if _f9 == null or not w.caster.has_buff("volcan", w.time): return
	var n := int(prm(_f9, "flammes_esquive", "count"))
	for i in n:
		w.later(i * float(prm(_f9, "flammes_esquive", "spacing_s")), func():
			var p := w.caster.pos - w.caster.dodge_vel * float(prm(_f9, "flammes_esquive", "back_k"))
			w.add_spell(Flamme.new(_f9, p)))

# ---------------------------------------------------------------- les sorts
class Marker extends SpellInstance:
	func _init(skill: SkillData, d: float) -> void:
		life = d; skill_id = skill.id

class Brasier extends SpellInstance:
	var sk: SkillData; var pw: float; var ang: float; var spd: float; var seed: float; var tgt: CombatTarget
	func _init(w: CombatWorld, skill: SkillData, ctx: Dictionary, p: float) -> void:
		sk = skill; pw = p; ang = ctx.a
		var c := w.caster.pos
		pos = c + Vector2(cos(ang) * FireSkills.prm(sk, "boule", "spawn_fwd_x_m"), FireSkills.prm(sk, "boule", "spawn_dy_m") + sin(ang) * FireSkills.prm(sk, "boule", "spawn_fwd_y_m"))
		spd = FireSkills.prm(sk, "boule", "speed_mps"); life = 1.5; seed = w.rnd(0, 9); tgt = ctx.get("t")
	func update(w: CombatWorld, dt: float) -> void:
		spd = min(float(FireSkills.prm(sk, "boule", "max_speed_mps")), spd + float(FireSkills.prm(sk, "boule", "accel_mps2")) * dt)
		var want := ang
		if tgt != null and not tgt.dead:
			want = atan2(tgt.pos.y + float(FireSkills.prm(sk, "boule", "aim_dy_m")) - pos.y, tgt.pos.x - pos.x)
		var d := fmod(want - ang + PI * 3.0, PI * 2.0) - PI
		var turn: float = FireSkills.prm(sk, "boule", "turn_rad_s")
		ang += clamp(d, -turn * dt, turn * dt) + sin(t * float(FireSkills.prm(sk, "boule", "wobble_freq")) + seed) * float(FireSkills.prm(sk, "boule", "wobble")) * dt
		pos += Vector2(cos(ang), sin(ang)) * spd * dt
		var hit: CombatTarget = null
		for e in w.targets:
			if w.in_circle(e, pos, FireSkills.prm(sk, "boule", "hit_radius_m")): hit = e; break
		if hit != null or w.is_solid.call(pos) or t > float(FireSkills.prm(sk, "boule", "life_s")):
			dead = true
			FireSkills.fire_area(w, pos, FireSkills.prm(sk, "explosion", "radius_m"), FireSkills.base(w, pw, FireSkills.prm(sk, "explosion", "damage_mult")), FireSkills.prm(sk, "explosion", "kb"))

class Danse extends SpellInstance:
	var sk: SkillData; var pw: float; var hits: Array; var hi := 0
	func _init(w: CombatWorld, skill: SkillData, _ctx: Dictionary, p: float) -> void:
		sk = skill; pw = p; life = FireSkills.prm(sk, "danse", "duration_s"); hits = FireSkills.prm(sk, "danse", "hits_at"); pos = w.caster.pos
	func update(w: CombatWorld, _dt: float) -> void:
		pos = w.caster.pos
		if hi < hits.size() and t >= float(hits[hi]):
			hi += 1
			for e in w.targets:
				if w.in_circle(e, pos, FireSkills.prm(sk, "danse", "radius_m")):
					FireSkills.fire_hit(w, e, FireSkills.base(w, pw, FireSkills.prm(sk, "danse", "damage_mult")), FireSkills.prm(sk, "danse", "kb"))
					e.kb += (pos - e.pos).normalized() * FireSkills.P(FireSkills.prm(sk, "danse", "pull"))

class Lance extends SpellInstance:
	var sk: SkillData; var pw: float; var a: float; var d := 0.0; var fired := false; var start: Vector2; var hit := {}
	func _init(w: CombatWorld, skill: SkillData, ctx: Dictionary, p: float) -> void:
		sk = skill; pw = p; a = ctx.a; life = FireSkills.prm(sk, "lance", "life_s")
	func update(w: CombatWorld, dt: float) -> void:
		if t < float(FireSkills.prm(sk, "lance", "charge_s")):
			var c := w.caster.pos
			start = c + Vector2(cos(a) * FireSkills.prm(sk, "lance", "spawn_fwd_x_m"), FireSkills.prm(sk, "lance", "spawn_dy_m") + sin(a) * FireSkills.prm(sk, "lance", "spawn_fwd_y_m"))
			return
		if not fired: fired = true; pos = start
		var v: float = float(FireSkills.prm(sk, "lance", "speed_mps")) * dt
		pos += Vector2(cos(a), sin(a)) * v; d += v
		var hp := pos + Vector2(0, FireSkills.prm(sk, "lance", "hit_dy_m"))
		for e in w.targets:
			if not hit.has(e.id) and w.in_circle(e, hp, FireSkills.prm(sk, "lance", "hit_radius_m")):
				hit[e.id] = true
				FireSkills.fire_hit(w, e, FireSkills.base(w, pw, FireSkills.prm(sk, "lance", "damage_mult")), FireSkills.prm(sk, "lance", "kb"))
		if d > float(FireSkills.prm(sk, "lance", "range_m")) or w.is_solid.call(hp): dead = true

class Fournaise extends SpellInstance:
	var sk: SkillData; var pw: float; var r := 0.0; var tick := 0.0
	func _init(_w: CombatWorld, skill: SkillData, ctx: Dictionary, p: float) -> void:
		sk = skill; pw = p; pos = ctx.tx; life = FireSkills.prm(sk, "fournaise", "duration_s")
	func update(w: CombatWorld, dt: float) -> void:
		var k := t / life
		r = float(FireSkills.prm(sk, "fournaise", "radius_m")) + float(FireSkills.prm(sk, "fournaise", "radius_grow_m")) * min(1.0, t / float(FireSkills.prm(sk, "fournaise", "grow_s")))
		if t < float(FireSkills.prm(sk, "fournaise", "start_s")): return
		tick -= dt
		if tick <= 0.0 and k < float(FireSkills.prm(sk, "fournaise", "stop_k")):
			tick = FireSkills.prm(sk, "fournaise", "tick_s")
			for e in w.targets:
				if w.in_circle(e, pos, r):
					FireSkills.fire_hit(w, e, FireSkills.base(w, pw, FireSkills.prm(sk, "fournaise", "damage_mult")), FireSkills.prm(sk, "fournaise", "kb"))
					e.slow_t = max(e.slow_t, float(FireSkills.prm(sk, "ralentissement", "duration_s")))

class Meteore extends SpellInstance:
	var sk: SkillData; var pw: float; var impacted := false
	func _init(_w: CombatWorld, skill: SkillData, ctx: Dictionary, p: float) -> void:
		sk = skill; pw = p; pos = ctx.tx; life = FireSkills.prm(sk, "impact", "life_s")
	func update(w: CombatWorld, _dt: float) -> void:
		if t < float(FireSkills.prm(sk, "impact", "delay_s")) or impacted: return
		impacted = true
		FireSkills.fire_area(w, pos, FireSkills.prm(sk, "impact", "radius_m"), FireSkills.base(w, pw, FireSkills.prm(sk, "impact", "damage_mult")), FireSkills.prm(sk, "impact", "kb"), FireSkills.prm(sk, "impact", "stun_s"))
		var n := int(FireSkills.prm(sk, "debris", "count"))
		for i in n:
			var a := float(i) / n * 6.28 + w.rnd(-float(FireSkills.prm(sk, "debris", "angle_jitter")), float(FireSkills.prm(sk, "debris", "angle_jitter")))
			var s := w.rnd(FireSkills.prm(sk, "debris", "speed_mps"), FireSkills.prm(sk, "debris", "speed_max_mps"))
			w.add_spell(Debris.new(w, sk, pw, pos, a, s))

class Debris extends SpellInstance:
	var sk: SkillData; var pw: float; var vel: Vector2; var z: float; var vz: float; var landed := false
	func _init(w: CombatWorld, skill: SkillData, p: float, at: Vector2, a: float, s: float) -> void:
		sk = skill; pw = p; pos = at; skill_id = skill.id; life = FireSkills.prm(sk, "debris", "life_s")
		z = FireSkills.prm(sk, "debris", "z0_m")
		vel = Vector2(cos(a) * s, sin(a) * s * float(FireSkills.prm(sk, "debris", "depth_squash")))
		vz = w.rnd(FireSkills.prm(sk, "debris", "vz_min"), FireSkills.prm(sk, "debris", "vz_max"))
	func update(w: CombatWorld, dt: float) -> void:
		vz -= float(FireSkills.prm(sk, "debris", "gravity")) * dt; z += vz * dt; pos += vel * dt
		if z <= 0.0:
			z = 0.0
			if not landed:
				landed = true; vel = Vector2.ZERO; vz = 0.0
				FireSkills.fire_area(w, pos, FireSkills.prm(sk, "debris", "radius_m"), FireSkills.base(w, pw, FireSkills.prm(sk, "debris", "damage_mult")), FireSkills.prm(sk, "debris", "kb"))

class Chaines extends SpellInstance:
	var sk: SkillData; var pw: float; var tg: Array[CombatTarget] = []; var tick := 0.0; var burst := false
	func _init(w: CombatWorld, skill: SkillData, ctx: Dictionary, p: float) -> void:
		sk = skill; pw = p; pos = ctx.tx; life = FireSkills.prm(sk, "chaines", "duration_s")
		var near: Array = []
		for e in w.targets:
			if not e.dead and pos.distance_to(e.pos) < float(FireSkills.prm(sk, "chaines", "search_radius_m")): near.append(e)
		near.sort_custom(func(a, b): return pos.distance_to(a.pos) < pos.distance_to(b.pos))
		for i in min(near.size(), int(FireSkills.prm(sk, "chaines", "max_targets"))): tg.append(near[i])
	func update(w: CombatWorld, dt: float) -> void:
		tick -= dt
		var alive := tg.filter(func(e): return not e.dead)
		if t > float(FireSkills.prm(sk, "chaines", "root_start_s")):
			for e in alive:
				if e.is_boss and t > float(FireSkills.prm(sk, "chaines", "boss_release_s")): continue
				e.root_t = max(e.root_t, float(FireSkills.prm(sk, "chaines", "root_refresh_s")))
		if t > float(FireSkills.prm(sk, "chaines", "tick_start_s")) and tick <= 0.0:
			tick = FireSkills.prm(sk, "chaines", "tick_s")
			for e in alive: FireSkills.fire_hit(w, e, FireSkills.base(w, pw, FireSkills.prm(sk, "chaines", "tick_mult")), 0.0)
		if not burst and t >= float(FireSkills.prm(sk, "rupture", "delay_s")):
			burst = true
			for e in alive:
				FireSkills.fire_area(w, e.pos, FireSkills.prm(sk, "rupture", "radius_m"), FireSkills.base(w, pw, FireSkills.prm(sk, "rupture", "damage_mult")), FireSkills.prm(sk, "rupture", "kb"))

class Phenix extends SpellInstance:
	var sk: SkillData; var pw: float; var from: Vector2; var to: Vector2; var hit := {}; var boomed := false
	var before: float; var fly: float
	func _init(w: CombatWorld, skill: SkillData, ctx: Dictionary, p: float) -> void:
		sk = skill; pw = p
		var a: float = ctx.a; var dist: float = FireSkills.prm(sk, "phenix", "distance_m")
		from = w.caster.pos
		while dist > float(FireSkills.prm(sk, "phenix", "min_distance_m")) and not FireSkills.line_clear(w, from, from + Vector2(cos(a), sin(a)) * dist):
			dist -= float(FireSkills.prm(sk, "phenix", "step_m"))
		to = from + Vector2(cos(a), sin(a)) * dist
		before = FireSkills.prm(sk, "phenix", "before_s"); fly = FireSkills.prm(sk, "phenix", "fly_s")
		life = before + fly + 0.8; pos = from
	func update(w: CombatWorld, _dt: float) -> void:
		var u := clampf((t - before) / fly, 0.0, 1.0)
		var e := 2.0 * u * u if u < 0.5 else 1.0 - pow(-2.0 * u + 2.0, 2.0) / 2.0
		pos = from.lerp(to, 0.0 if t < before else e)
		if t >= before and t < before + fly:
			for en in w.targets:
				if not hit.has(en.id) and w.in_circle(en, pos, FireSkills.prm(sk, "phenix", "hit_radius_m")):
					hit[en.id] = true
					FireSkills.fire_hit(w, en, FireSkills.base(w, pw, FireSkills.prm(sk, "phenix", "damage_mult")), FireSkills.prm(sk, "phenix", "kb"))
		if not boomed and t >= before + fly:
			boomed = true
			FireSkills.fire_area(w, to, FireSkills.prm(sk, "explosion", "radius_m"), FireSkills.base(w, pw, FireSkills.prm(sk, "explosion", "damage_mult")), FireSkills.prm(sk, "explosion", "kb"))

class Flamme extends SpellInstance:
	var sk: SkillData; var tick := 0.0
	func _init(skill: SkillData, at: Vector2) -> void:
		sk = skill; skill_id = skill.id; pos = at; life = FireSkills.prm(sk, "flammes_esquive", "duration_s")
	func update(w: CombatWorld, dt: float) -> void:
		tick -= dt
		if tick <= 0.0:
			tick = FireSkills.prm(sk, "flammes_esquive", "tick_s")
			FireSkills.fire_area(w, pos, FireSkills.prm(sk, "flammes_esquive", "radius_m"), FireSkills.prm(sk, "flammes_esquive", "damage_mult"), FireSkills.prm(sk, "flammes_esquive", "kb"))

class Soleil extends SpellInstance:
	var sk: SkillData; var pw: float; var tk := 0.0; var boomed := false; var charge: float; var pull: float
	func _init(_w: CombatWorld, skill: SkillData, ctx: Dictionary, p: float) -> void:
		sk = skill; pw = p; pos = ctx.tx; life = FireSkills.prm(sk, "soleil", "duration_s")
		charge = FireSkills.prm(sk, "soleil", "charge_s"); pull = FireSkills.prm(sk, "soleil", "pull_s")
	func update(w: CombatWorld, dt: float) -> void:
		if t > charge and t < charge + pull:
			for e in w.targets:
				if not e.dead and pos.distance_to(e.pos) < float(FireSkills.prm(sk, "soleil", "pull_radius_m")):
					e.kb += (pos - e.pos).normalized() * FireSkills.P(FireSkills.prm(sk, "soleil", "pull_accel")) * dt
			tk -= dt
			if tk <= 0.0:
				tk = FireSkills.prm(sk, "soleil", "tick_s")
				for e in w.targets:
					if w.in_circle(e, pos, FireSkills.prm(sk, "soleil", "tick_radius_m")):
						FireSkills.fire_hit(w, e, FireSkills.base(w, pw, FireSkills.prm(sk, "soleil", "tick_mult")), 0.0)
		if not boomed and t >= charge + pull:
			boomed = true
			FireSkills.fire_area(w, pos, FireSkills.prm(sk, "soleil", "radius_m"), FireSkills.base(w, pw, FireSkills.prm(sk, "soleil", "damage_mult")), FireSkills.prm(sk, "soleil", "kb"), FireSkills.prm(sk, "soleil", "stun_s"))

## lineClear du jeu web : aucun mur sur le segment (échantillonné tous les 8 px).
static func line_clear(w: CombatWorld, a: Vector2, b: Vector2) -> bool:
	var n := int(ceil(a.distance_to(b) / P(8))) + 1
	for i in n + 1:
		if w.is_solid.call(a.lerp(b, float(i) / max(1, n))): return false
	return true
