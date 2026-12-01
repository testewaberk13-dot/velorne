## Quête d'introduction de Brumeval (P2-04 / P2-05), déroulé de jeu3d (js/story.js) :
## Ancien Théobald → Orvael (Magic Spin au Cercle des Arcanes) → Kaelen (initiation : 3 mannequins à l'épée).
## La récompense est un PARAMÈTRE DE TEST (+100 XP, +50 or), pas une valeur d'équilibrage.
class_name P2IntroQuest
extends Node

signal changed
const TITLE := "Éveil à Brumeval"
const STEPS := [
	"Parler à l'Ancien Théobald",
	"Aller voir le Maître Mage Orvael au Cercle des Arcanes (est)",
	"Activer le Magic Spin",
	"Parler à Kaelen au terrain d'entraînement (ouest)",
	"Détruire 3 mannequins avec le style Épée",
	"Retourner voir Kaelen",
]
const DONE := 6
const REWARD_XP := 100      # paramètre de test
const REWARD_GOLD := 50     # paramètre de test

var w: BrumevalWorld
var step := 0
var accepted := false
var trial_active := false
var trial_left := 3
var dummies: Array = []
var rng := RandomNumberGenerator.new()
var pity_since := 0

func _init(world: BrumevalWorld) -> void:
	w = world; name = "IntroQuest"; rng.randomize()

func has_style() -> bool: return step >= DONE
func is_done() -> bool: return step >= DONE
func objective() -> String:
	if not accepted: return STEPS[0]
	if step >= DONE: return "Quête terminée"
	var s: String = STEPS[step]
	if step == 4: s += " (%d/3)" % (3 - trial_left)
	return s

## Cible du repère de quête (PNJ ou lieu) pour l'étape en cours.
func target_key() -> String:
	if not accepted: return "theobald"
	match step:
		1, 2: return "orvael"
		3, 5: return "kaelen"
		4: return "mannequins"
	return ""

func _set_step(s: int) -> void:
	step = s; changed.emit()
	if s < DONE: w.hero.message.emit("Objectif : " + objective())

func accept() -> void:
	if accepted: return
	accepted = true
	w.hero.message.emit("Nouvelle quête : " + TITLE)
	_set_step(1)

func _process(_dt: float) -> void:
	if accepted and step == 1 and w.hero.global_position.distance_to(w.pois.get("Cercle des Arcanes", w.npc_pos("orvael"))) < 7.0:
		_set_step(2)

## Magic Spin réel (SpinRules, taux du canon 5/25/35/25/10), au Cercle des Arcanes.
func start_ritual() -> void:
	if w.magic != "": return
	if step < 2: step = 2
	var r: Dictionary = w.spin_rules.spin(rng, pity_since)
	pity_since = int(r.since)
	var pool: Array = w.families_by_tier.get(int(r.tier), [])
	var fam: String = pool[rng.randi_range(0, pool.size() - 1)] if not pool.is_empty() else "feu"
	w.set_magic(fam, int(r.tier))
	w.ritual_fx()
	w.hero.message.emit("Magic Spin : %s (%s)%s" % [w.magic_name(), w.magic_tier_name(), " — garantie Épique" if r.forced else ""])
	if fam != "feu":
		w.hero.message.emit("Note de test : seuls les sorts de Feu sont traduits en 3D ; les sorts de Feu restent équipés.")
	_set_step(3)
	w.ui.show_dialog("Orvael, Maître Mage", "Ta magie innée : <b>%s</b> (%s).<br><br>%s Ta magie grandira avec toi ; un jour, d'autres affinités pourront s'y ajouter, mais celle-ci restera ton essence." % [w.magic_name(), w.magic_tier_name(), w.magic_desc()], [["Continuer", null]])

func abandon_trial() -> void:
	trial_active = false
	for d in dummies:
		if is_instance_valid(d): w.bridge.enemies.erase(d); d.queue_free()
	dummies.clear(); _set_step(3)

func start_trial() -> void:
	if trial_active or has_style(): return
	trial_active = true; trial_left = 3
	if w.hero.weapons: w.hero.weapons.equip("epee")
	dummies = w.spawn_trial_dummies(self)
	w.hero.message.emit("Initiation : détruis trois mannequins avec le style Épée.")
	_set_step(4)

func on_dummy_destroyed(e: P1Enemy) -> void:
	if not trial_active: return
	if w.hero.weapons and w.hero.weapons.current != "epee":
		w.hero.message.emit("Ce mannequin ne compte pas : utilise le style Épée."); return
	trial_left = maxi(0, trial_left - 1)
	e.respawn_s = 1e9
	changed.emit()
	if trial_left == 0:
		_set_step(5)
	else:
		w.hero.message.emit("Mannequins : %d/3" % (3 - trial_left))

# js/story.js finishTrial (texte repris)
## Phrase de jeu3d sur la technique d'arme (touche ✦) omise : la technique n'existe pas encore en 3D.
func finish_trial() -> void:
	trial_active = false
	for d in dummies:
		if is_instance_valid(d): w.bridge.enemies.erase(d); d.queue_free()
	dummies.clear()
	w.hero.xp += REWARD_XP; w.hero.gold += REWARD_GOLD
	_set_step(DONE)
	w.hero.message.emit("Quête terminée : %s — récompense de test +%d XP, +%d or" % [TITLE, REWARD_XP, REWARD_GOLD])
	w.ui.show_dialog("Kaelen, maîtresse d'armes", "Bien. Tu as compris l'essentiel.<br><br>Tu as appris le style <b>Épée</b>. L'arme d'entraînement est à toi.<br><br>Tu peux désormais quitter le village. Retourne voir <b>l'Ancien Théobald</b> : il a besoin de toi. D'autres maîtres enseignent leurs styles à travers Vélorne.", [["Merci, maître", null]])

func to_dict() -> Dictionary:
	return {"accepted": accepted, "step": step, "trial_active": trial_active, "trial_left": trial_left, "pity": pity_since}

func from_dict(d: Dictionary) -> void:
	accepted = bool(d.get("accepted", false)); step = int(d.get("step", 0)); pity_since = int(d.get("pity", 0))
	trial_left = int(d.get("trial_left", 3))
	if bool(d.get("trial_active", false)) and step == 4:
		trial_active = false; var left := trial_left; start_trial(); trial_left = left
		for i in 3 - left:
			if i < dummies.size(): w.bridge.enemies.erase(dummies[i]); dummies[i].queue_free()
	changed.emit()
