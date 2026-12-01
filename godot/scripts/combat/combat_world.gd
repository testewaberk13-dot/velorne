## Monde de combat (logique pure, sans rendu) : temps, cibles, sorts actifs, actions différées, journal des dégâts.
## Reprend l'ordre d'un pas du jeu web (main.js tick) : actions différées, puis états des ennemis (brûlure…),
## puis sorts actifs. Formules de dégâts : strikeEnemy, innateHit, damageEnemy, fireHit (jeu3d gelé 08c7b12).
class_name CombatWorld
extends RefCounted

const PX_PER_M := 32.0
## Le jeu web teste les touches par rapport au centre du corps du sprite, 8 px au-dessus des pieds (axe y du sol).
## Conservé pour la fidélité aux mesures ; à remettre à 0 si le créateur le décide pour la 3D.
const LEGACY_HURT_OFFSET_M := 8.0 / 32.0
## Brûlure (entities.js) : dure 3 s, une touche toutes les 0,5 s de 3 + mag × 0,12 dégâts physiques.
const BURN_DURATION := 3.0
const BURN_TICK := 0.5
const BURN_FLAT := 3.0
const BURN_MAG := 0.12

var time: float = 0.0
var targets: Array[CombatTarget] = []
var spells: Array[SpellInstance] = []
var caster: CombatCaster
var log: Array[Dictionary] = []
## Hasard : RandomNumberGenerator, ou valeur fixe (>= 0) pour reproduire une mesure.
var rng := RandomNumberGenerator.new()
var fixed_random: float = -1.0
## Murs : Callable(Vector2) -> bool ; par défaut, aucun mur.
var is_solid: Callable = func(_p: Vector2) -> bool: return false
var _later: Array = []
var _source := "sort"

static func px(v: float) -> float:
	return v / PX_PER_M

func rand01() -> float:
	return fixed_random if fixed_random >= 0.0 else rng.randf()

func rnd(a: float, b: float) -> float:
	return a + (b - a) * rand01()

func add_target(t: CombatTarget) -> CombatTarget:
	t.id = targets.size(); targets.append(t); return t

func add_spell(s: SpellInstance) -> SpellInstance:
	spells.append(s); return s

func later(delay_s: float, fn: Callable) -> void:
	_later.append({"t": delay_s, "fn": fn})

func alive_targets() -> Array[CombatTarget]:
	var r: Array[CombatTarget] = []
	for t in targets:
		if not t.dead: r.append(t)
	return r

## inCircle du jeu web : distance au centre du corps < r + moitié du rayon de la cible.
func in_circle(t: CombatTarget, p: Vector2, r: float) -> bool:
	return not t.dead and p.distance_to(t.pos + Vector2(0, -LEGACY_HURT_OFFSET_M)) < r + t.radius_m * 0.5

func step(dt: float) -> void:
	time += dt
	if caster: caster.tick_cooldowns(dt)
	# actions différées
	for l in _later: l.t -= dt
	var due := _later.filter(func(l): return l.t <= 0.0)
	_later = _later.filter(func(l): return l.t > 0.0)
	for l in due: l.fn.call()
	# états des cibles
	_source = "brulure"
	for e in targets:
		if e.dead: continue
		if e.burn > 0.0:
			e.burn -= dt; e.burn_tick -= dt
			if e.burn_tick <= 0.0:
				e.burn_tick = BURN_TICK
				damage(e, BURN_FLAT + caster.mag(time) * BURN_MAG, false, Vector2.ZERO, 0.0, 0.0, "physique")
		if e.slow_t > 0.0: e.slow_t -= dt
		if e.root_t > 0.0: e.root_t -= dt
		if e.stun > 0.0: e.stun = max(0.0, e.stun - dt)
	_source = "sort"
	# sorts actifs
	# boucle par indice : un sort créé pendant le pas (ex. débris du Météore) avance dans ce même pas, comme dans le jeu web
	var i := 0
	while i < spells.size():
		var s := spells[i]
		s.t += dt
		s.update(self, dt)
		i += 1
	spells = spells.filter(func(s): return not s.dead and s.t < s.life)

## damageEnemy : résistance, malédiction, arrondi (au moins 1), recul (boss × 0,25, lourd × 0,55), étourdissement (pas les boss).
func damage(e: CombatTarget, dmg: float, crit: bool, dir: Vector2, kb: float, stun: float, el: String) -> float:
	if e.dead: return 0.0
	dmg = _reaction(e, dmg, el)
	var rs := float(e.resistances.get(el, 0.0))
	dmg *= 1.0 - rs
	if e.curse_until > time: dmg *= 1.25
	var d: float = max(1.0, roundf(dmg))
	e.hp -= d
	var k := 0.25 if e.is_boss else (0.55 if e.is_heavy else 1.0)
	e.kb += dir * px(kb) * k
	if stun > 0.0 and not e.is_boss: e.stun = max(e.stun, stun)
	log.append({"t": time, "e": e.id, "dmg": d, "el": el, "kb": kb, "stun": stun, "crit": crit, "src": _source})
	if e.hp <= 0.0: e.dead = true
	return d

## Réactions élémentaires (combos.js, arme ou sort) : une au plus toutes les 1,5 s par cible.
## Choc thermique (glace sur brûlure ×1,6), Explosion toxique (feu sur poison ×1,5), Conduction (foudre sur
## ralentissement ×1,4), Fonte (feu sur ralentissement ×1,3), Purification (lumière sur malédiction ×1,5).
func _reaction(e: CombatTarget, dmg: float, el: String) -> float:
	if e.react_until >= time: return dmg
	var r := ""
	if el == "glace" and e.burn > 0.0: dmg *= 1.6; e.burn = 0.0; r = "choc_thermique"
	elif el == "feu" and e.poison > 0.0: dmg *= 1.5; e.poison = 0.0; r = "explosion_toxique"
	elif el == "foudre" and e.slow_t > 0.0: dmg *= 1.4; r = "conduction"
	elif el == "feu" and e.slow_t > 0.0: dmg *= 1.3; e.slow_t = 0.0; r = "fonte"
	elif el == "lumiere" and e.curse_until > time: dmg *= 1.5; e.curse_until = -1.0; r = "purification"
	if r != "":
		e.react_until = time + 1.5
		log.append({"t": time, "e": e.id, "reaction": r})
	return dmg

## strikeEnemy : dégâts = (mag si magique, sinon atk) × mult × hasard(0,9–1,1), critique éventuel.
func strike(e: CombatTarget, mult: float, magic: bool, el: String, kb: float = 120.0, stun: float = 0.0, no_proc: bool = false) -> float:
	if e.dead: return 0.0
	var dmg := (caster.mag(time) if magic else caster.atk(time)) * mult * rnd(0.9, 1.1)
	var crit := rand01() < caster.crit
	if crit: dmg *= caster.crit_dmg
	var dir := (e.pos - caster.pos).normalized()
	var d := damage(e, dmg, crit, dir, kb, stun, el)
	if not no_proc and not magic and (caster.has_buff("fourreau", time) or caster.has_buff("volcan", time)):
		FireSkills.on_weapon_hit(self, e)
	return d

## innateHit : multiplicateur de rareté (1 + 0,07 × (tier − 1)) puis effet d'état.
func innate_hit(e: CombatTarget, mult: float, status: String, family_tier: int, el: String, kb: float, stun: float = 0.0, no_proc: bool = false) -> void:
	strike(e, mult * (1.0 + 0.07 * (family_tier - 1)), true, el, kb, stun, no_proc)
	apply_status(e, status)

func apply_status(e: CombatTarget, st: String) -> void:
	if st == "" or e.dead: return
	var r: float = 1.0 - min(0.6, 0.5 if e.is_boss else 0.0)
	match st:
		"burn": e.burn = BURN_DURATION
		"slow": e.slow_t = max(e.slow_t, 3.0)
		"root": e.root_t = max(e.root_t, 1.6 * r)
		"stun": e.stun = max(e.stun, 0.8)
