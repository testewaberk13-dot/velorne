## Conditions et effets narratifs, décrits en JSON dans godot/data/narratif/ (socle N1).
## Une condition est un dictionnaire (ou un tableau = « toutes ») :
##   {"flag": "x"} · {"not": C} · {"all": [C…]} · {"any": [C…]}
##   {"quest": "q001", "st": "done|active|none|failed", "step_gte": n, "step": n}
##   {"seen": "id"} · {"choice": "clé", "is": valeur} · {"rel_gte": ["pnj", n]}
##   {"hour_between": [debut, fin]} (gère minuit) · {"fact": "nom", "arg": x, "is": valeur}
## Les « faits » viennent du monde (anciennes missions, objets, lieux découverts) via le Callable ctx.fact :
## le moteur ne dépend d'aucune scène, ce qui le rend testable seul et réutilisable par joueur.
## Un effet est un dictionnaire ; une liste d'effets s'applique dans l'ordre :
##   {"set": "flag", "v": val} · {"clear": "flag"} · {"choose": "clé", "v": val} · {"rel": "pnj", "d": n}
##   {"seen": "id"} · {"log": "texte", "kind": "…"} · {"quest_start": "id"} · {"quest_advance": "id"}
##   {"quest_complete": "id"} · {"quest_fail": "id"} · {"do": "action", "arg": x} (action du monde, via ctx.act)
class_name NarrLogic
extends RefCounted

var state: NarrState
var fact: Callable      # func(nom: String, arg) -> Variant
var act: Callable       # func(nom: String, arg) -> void
var quests: NarrQuests  # optionnel : pour quest_start / quest_advance avec étapes

func _init(s: NarrState, fact_fn := Callable(), act_fn := Callable()) -> void:
	state = s; fact = fact_fn; act = act_fn

const ST := {"none": 0, "active": 1, "done": 2, "failed": 3}

func check(c) -> bool:
	if c == null: return true
	if c is Array:
		for x in c:
			if not check(x): return false
		return true
	if not (c is Dictionary): return bool(c)
	var d: Dictionary = c
	if d.is_empty(): return true
	if d.has("all"): return check(d.all)
	if d.has("any"):
		for x in d.any:
			if check(x): return true
		return false
	if d.has("not"): return not check(d["not"])
	if d.has("flag"):
		if d.has("is"): var fv = state.flag(str(d.flag)); return typeof(fv) == typeof(d["is"]) and fv == d["is"]
		return state.has_flag(str(d.flag))
	if d.has("quest"):
		var id := str(d.quest)
		if d.has("st") and state.quest_st(id) != int(ST.get(str(d.st), -1)): return false
		if d.has("step") and state.quest_step(id) != int(d.step): return false
		if d.has("step_gte") and state.quest_step(id) < int(d.step_gte) and not state.is_done(id): return false
		return true
	if d.has("seen"): return state.was_seen(str(d.seen))
	if d.has("choice"): var cv = state.choices.get(str(d.choice)); return typeof(cv) == typeof(d.get("is")) and cv == d.get("is")
	if d.has("rel_gte"): return state.rel(str(d.rel_gte[0])) >= int(d.rel_gte[1])
	if d.has("hour_between"):
		var h = _fact("hour", null)
		if h == null: return false
		var a := float(d.hour_between[0]); var b := float(d.hour_between[1]); var hf := float(h)
		return (hf >= a and hf < b) if a <= b else (hf >= a or hf < b)
	if d.has("fact"):
		var v = _fact(str(d.fact), d.get("arg"))
		if d.has("is"): return typeof(v) == typeof(d["is"]) and v == d["is"]
		return NarrState.truthy(v)
	push_warning("NarrLogic : condition inconnue %s" % str(d))
	return false

func _fact(n: String, arg):
	return fact.call(n, arg) if fact.is_valid() else null

func apply(effects) -> void:
	if effects == null: return
	if effects is Dictionary: effects = [effects]
	for e in effects:
		if e.has("set"): state.set_flag(str(e.set), e.get("v", true))
		elif e.has("clear"): state.clear_flag(str(e.clear))
		elif e.has("choose"): state.choose(str(e.choose), e.get("v"))
		elif e.has("rel"): state.add_rel(str(e.rel), int(e.get("d", 1)))
		elif e.has("seen"): state.mark_seen(str(e.seen))
		elif e.has("log"): state.log(str(e.get("kind", "histoire")), str(e.log))
		elif e.has("quest_start"):
			if quests: quests.start(str(e.quest_start))
			else: state.set_quest(str(e.quest_start), NarrState.ACTIVE, 0)
		elif e.has("quest_advance"):
			if quests: quests.advance(str(e.quest_advance))
		elif e.has("quest_complete"):
			if quests: quests.complete(str(e.quest_complete))
			else: state.set_quest(str(e.quest_complete), NarrState.DONE, 0)
		elif e.has("quest_fail"): state.set_quest(str(e.quest_fail), NarrState.FAILED, 0)
		elif e.has("do"):
			if act.is_valid(): act.call(str(e["do"]), e.get("arg"))
		else: push_warning("NarrLogic : effet inconnu %s" % str(e))
