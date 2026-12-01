## Règles du Magic Spin (canon, intouchables) : taux 5/25/35/25/10, garantie Épique au 5ᵉ tirage, double magie 0,5 %.
## Reprend exactement rollMagicTier / performMagicSpin de js/magic.js.
class_name SpinRules
extends Resource

const TIER_NAMES := {1: "Commune", 2: "Inhabituelle", 3: "Rare", 4: "Épique", 5: "Légendaire"}
const CANON_RATES := {1: 5, 2: 25, 3: 35, 4: 25, 5: 10}

@export var rates: Dictionary = CANON_RATES.duplicate()
@export var pity_at: int = 5
@export var pity_min_tier: int = 4
@export var double_magic_rate: float = 0.005

## Les taux sont-ils exactement ceux du canon ? (ils ne doivent jamais changer)
func is_canon() -> bool:
	for k in CANON_RATES:
		if int(rates.get(k, -1)) != CANON_RATES[k]: return false
	return rates.size() == CANON_RATES.size() and pity_at == 5 and pity_min_tier == 4 and is_equal_approx(double_magic_rate, 0.005)

## Tire une rareté ≥ min_tier, proportionnellement aux taux.
func roll_tier(rng: RandomNumberGenerator, min_tier: int = 1) -> int:
	var tiers := [1, 2, 3, 4, 5].filter(func(k): return k >= min_tier)
	var tot := 0
	for k in tiers: tot += int(rates[k])
	var x := rng.randf() * tot
	for k in tiers:
		x -= int(rates[k])
		if x < 0.0: return k
	return tiers[tiers.size() - 1]

## Un tirage complet. since = tirages consécutifs sans Épique ou mieux (conservé au niveau du compte).
## Comme performMagicSpin : la seconde magie (double, 0,5 %) a sa propre rareté, tirée sans garantie ;
## le compteur revient à 0 si l'une des deux magies est Épique ou mieux.
## Renvoie { tier, forced, double, tier2 (0 si pas de double), since (nouvelle valeur du compteur) }.
func spin(rng: RandomNumberGenerator, since: int) -> Dictionary:
	var t := roll_tier(rng)
	var forced := false
	if t < pity_min_tier and since + 1 >= pity_at:
		t = roll_tier(rng, pity_min_tier)
		forced = true
	var double := rng.randf() < double_magic_rate
	var t2 := roll_tier(rng) if double else 0
	var good := t >= pity_min_tier or t2 >= pity_min_tier
	return {"tier": t, "forced": forced, "double": double, "tier2": t2, "since": 0 if good else since + 1}

func validate() -> PackedStringArray:
	var e := PackedStringArray()
	if not is_canon(): e.append("taux ou garantie différents du canon 5/25/35/25/10, garantie au 5ᵉ, double 0,5 %")
	return e
