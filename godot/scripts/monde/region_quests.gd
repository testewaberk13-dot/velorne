## Quêtes de région (P6 / P11-M) : petites quêtes à étapes données par les PNJ des régions de jeu3d.
## Textes et récompenses : PROPOSITION (CHOIX_A_VALIDER.md). Étapes : collect (objet à ramasser), visit (lieu, avec
## condition), flag (drapeau posé par un autre système : alpha vaincu, arme cachée trouvée), talk (retour au PNJ).
class_name RegionQuests
extends Node

signal quest_done(id: String)

const QUESTS := {
	"m_remedes": {"region": "marais", "giver": "Mère Odile", "title": "Remèdes pour Vasebourg",
		"intro": "La fièvre des marais revient. Rapporte-moi trois racines de vase : elles ne poussent que sur la boue découverte à marée basse. Les sentiers sûrs longent les berges.",
		"steps": [{"type": "collect", "item": "racine_vase", "n": 3, "hint": "Ramasser 3 racines de vase à marée basse (bord des chenaux)"},
			{"type": "talk", "hint": "Rapporter les racines à Mère Odile"}],
		"done": "Merci. La marée donne et reprend : tu as appris à lire ses heures.", "reward": {"gold": 150, "xp": 300}},
	"m_follets": {"region": "marais", "giver": "Brin", "title": "Les lueurs qui égarent",
		"intro": "Des voyageurs suivent des lueurs la nuit et ne reviennent pas. Va voir de près deux de ces feux-follets, sans t'attarder dans le gaz.",
		"steps": [{"type": "visit", "what": "wisp", "n": 2, "hint": "Approcher deux feux-follets, la nuit"}, {"type": "talk", "hint": "Raconter à Brin ce que tu as vu"}],
		"done": "Des poches de gaz sous la tourbière… les lueurs y mènent. Je préviendrai le passeur.", "reward": {"gold": 120, "xp": 260}},
	"m_grisebrume": {"region": "marais", "giver": "Gobo", "title": "La Mère Grisebrume",
		"intro": "Une bête énorme commande les crapauds et les sangsues. Tant qu'elle vit, ma barque ne sort plus la nuit.",
		"steps": [{"type": "flag", "flag": "alpha_mere_grisebrume", "hint": "Vaincre la Mère Grisebrume"}, {"type": "talk", "hint": "Annoncer la nouvelle à Gobo"}],
		"done": "La meute s'est dispersée ! Les chenaux sont à nous.", "reward": {"gold": 400, "xp": 900}},
	"m_ile": {"region": "marais", "giver": "Brin", "title": "Ce que garde l'île engloutie",
		"intro": "Mon grand-père parlait d'une île qui sort des eaux quand la marée est basse, la nuit. Il disait qu'une faux y dort.",
		"steps": [{"type": "flag", "flag": "hidden_faux_marais", "hint": "Trouver ce que cache l'île engloutie (marée basse, la nuit)"}, {"type": "talk", "hint": "Retourner voir Brin"}],
		"done": "Alors c'était vrai… Garde-la bien.", "reward": {"gold": 200, "xp": 500}},
}
var w
var state := {}     # id → {step, n, done}
var flags := {}
var pickups: Array = []

func setup(world) -> void: w = world; name = "QuetesDeRegion"

func giver_quests(npc_name: String) -> Array:
	return QUESTS.keys().filter(func(id): return npc_name.begins_with(QUESTS[id].giver))

func talk(npc_name: String) -> bool:
	var ids := giver_quests(npc_name)
	if ids.is_empty(): return false
	for id in ids:
		var q: Dictionary = QUESTS[id]
		if not state.has(id):
			w.ui.show_dialog(npc_name, q.intro, [["Accepter « %s »" % q.title, func(): accept(id)], ["Plus tard", null]]); return true
		var s: Dictionary = state[id]
		if s.done: continue
		var stp: Dictionary = q.steps[int(s.step)]
		if stp.type == "talk": _finish(id, npc_name); return true
		w.ui.show_dialog(npc_name, "« %s » : %s." % [q.title, stp.hint], [["D'accord", null]]); return true
	return false

func accept(id: String) -> void:
	state[id] = {"step": 0, "n": 0, "done": false}
	w.hero.message.emit("Quête : " + QUESTS[id].title)
	if id == "m_remedes": _spawn_roots()

func _advance(id: String) -> void:
	state[id].step = int(state[id].step) + 1; state[id].n = 0
	var q: Dictionary = QUESTS[id]
	if int(state[id].step) < q.steps.size(): w.hero.message.emit("« %s » : %s" % [q.title, q.steps[int(state[id].step)].hint])

func _finish(id: String, npc_name: String) -> void:
	var q: Dictionary = QUESTS[id]
	state[id].done = true; w.hero.gold += int(q.reward.gold); w.hero.xp += int(q.reward.xp)
	w.ui.show_dialog(npc_name, q.done, [["Merci", null]])
	w.hero.message.emit("Quête terminée : %s (+%d or)" % [q.title, int(q.reward.gold)])
	quest_done.emit(id)

## Drapeau posé par un autre système (alpha vaincu, arme cachée récupérée).
func set_flag(f: String) -> void:
	flags[f] = true
	for id in state:
		var s: Dictionary = state[id]
		if s.done: continue
		var stp: Dictionary = QUESTS[id].steps[int(s.step)]
		if stp.type == "flag" and stp.flag == f: _advance(id)

## Racines de vase : sur les bords de chenaux (boue), ramassables seulement à marée basse.
func _spawn_roots() -> void:
	if w.swamp == null: return
	var sw: SwampSystem = w.swamp; var R: RegionNode = sw.region; var got := 0; var k := 0
	while got < 4 and k < R.wat.size():
		if R.wat[k] == 1 and sw.dry_dist[k] <= 1.0 and k % 97 == 0:
			var x := R.x0 + (k % R.nx) * R.step; var z := R.z0 + (k / R.nx) * R.step
			if R.covers(x, z) and not w.in_safe_zone(Vector3(x, 0, z)):
				var n := Node3D.new(); n.name = "RacineDeVase"; R.add_child(n); n.position = Vector3(x, -0.25, z)
				n.add_child(P1Mats.sphere(0.2, P1Mats.flat(Color(0.5, 0.35, 0.2)), Vector3(0, 0.15, 0))); pickups.append(n); got += 1
		k += 1

func step(_dt: float) -> void:
	if w == null or w.swamp == null: return
	var hp := Vector2(w.hero.global_position.x, w.hero.global_position.z)
	for n in pickups.duplicate():
		if not is_instance_valid(n): pickups.erase(n); continue
		if (w.swamp as SwampSystem).level < SwampSystem.LOW and hp.distance_to(Vector2(n.global_position.x, n.global_position.z)) < 1.4:
			pickups.erase(n); n.queue_free(); collect("racine_vase")
	if state.has("m_follets") and not state.m_follets.done and int(state.m_follets.step) == 0 and (w.swamp as SwampSystem).is_night():
		for f in (w.swamp as SwampSystem).wisps:
			if not f.has_meta("vu") and hp.distance_to(Vector2(f.global_position.x, f.global_position.z)) < 3.0:
				f.set_meta("vu", true); state.m_follets.n = int(state.m_follets.n) + 1
				w.hero.message.emit("Feu-follet observé (%d/2)" % int(state.m_follets.n))
				if int(state.m_follets.n) >= 2: _advance("m_follets")

func collect(item: String) -> void:
	w.inventory[item] = int(w.inventory.get(item, 0)) + 1
	for id in state:
		var s: Dictionary = state[id]
		if s.done: continue
		var stp: Dictionary = QUESTS[id].steps[int(s.step)]
		if stp.type == "collect" and stp.item == item:
			s.n = int(s.n) + 1; w.hero.message.emit("%s (%d/%d)" % [stp.hint, int(s.n), int(stp.n)])
			if int(s.n) >= int(stp.n): _advance(id)

func to_dict() -> Dictionary: return {"state": state.duplicate(true), "flags": flags.duplicate()}
func from_dict(d: Dictionary) -> void:
	state = (d.get("state", {}) as Dictionary).duplicate(true); flags = (d.get("flags", {}) as Dictionary).duplicate()
