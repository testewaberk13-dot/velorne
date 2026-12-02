## Quêtes de traque (P5, prompt V2 §8) : Q-CRIM-01 à 05, une par faction criminelle des routes (P4), monnaie Écu Noir,
## reliques. Noms des chefs (sauf Garrik Bras-d'Enclume, donné par le prompt), niveaux, or et repaires : CHOIX 50.
## Déroulement : affiche au tableau des primes de Brumeval → accepter → 2 embuscades de la bande repoussées (indices)
## → repaire révélé (direction et carte) → chef vaincu à son repaire → retour au tableau : or, relique, 1 Écu Noir.
## Les repaires sont dans des régions pas encore construites (P6) : le chef apparaît quand le héros arrive à 40 m.
class_name BountyHuntSystem
extends Node

signal bounty_completed(bounty_id: String, rewards: Dictionary)
signal bounty_changed(bounty_id: String)

const CLUES_NEEDED := 2
const CHIEF_HP_MULT := 6.0
const LAIR_RADIUS := 40.0
const BOUNTIES := {
	"Q-CRIM-01": {"faction": "chene_rouge", "chief": "Aldous, le Sergent Déchu", "lvl": 12, "gold": 600, "relic": "rel_egide_sergent",
		"lair": "La Souche Rouge", "region": "marais", "at": Vector2(46, 108),
		"poster": "Recherché : Aldous, dit le Sergent Déchu. Chef des Frères du Chêne Rouge, qui couchent des troncs sur la Grande Route Royale."},
	"Q-CRIM-02": {"faction": "crochet_rouge", "chief": "Rashid au Crochet", "lvl": 22, "gold": 1200, "relic": "rel_cimeterre_crochet",
		"lair": "Le campement des dunes", "region": "desert", "at": Vector2(132, 46),
		"poster": "Recherché : Rashid au Crochet. La Guilde du Crochet Rouge attire les caravanes dans de faux campements du Désert d'Arkhan."},
	"Q-CRIM-03": {"faction": "scorie_noir", "chief": "Garrik Bras-d'Enclume", "lvl": 34, "gold": 2200, "relic": "rel_broyeroche",
		"lair": "Le fond de la mine des Monts de Fer", "region": "monts", "at": Vector2(240, 262),
		"poster": "Recherché : Garrik Bras-d'Enclume. La Bande du Scorie Noir provoque des éboulements sur les routes des Monts de Fer."},
	"Q-CRIM-04": {"faction": "ecume", "chief": "Capitaine Morue-Noire", "lvl": 30, "gold": 1800, "relic": "rel_harpon_abysses",
		"lair": "Le Fanal Mort", "region": "cote", "at": Vector2(18, 196),
		"poster": "Recherché : le Capitaine Morue-Noire. Les Maraudeurs de l'Écume allument de faux fanaux sur la Côte des Épaves."},
	"Q-CRIM-05": {"faction": "banquise", "chief": "Hrolf Coupe-Givre", "lvl": 44, "gold": 3000, "relic": "rel_pelisse_haldor",
		"lair": "La crevasse des Coupeurs", "region": "fjord", "at": Vector2(222, 330),
		"poster": "Recherché : Hrolf Coupe-Givre. Les Coupeurs de Banquise attaquent sous le blizzard, des Pics de Givrenuit au Fjord des Baleines."},
}
const EXCHANGE := {"rel_compas_solaire": 2, "rel_fiole_poix": 1}   # reliques échangées contre des Écus Noirs
const RELIC_DIR := "res://data/monde/reliques/"

var w
var bounties := {}      # id → {state: "affiche"|"acceptee"|"repaire"|"chef_vaincu"|"terminee", clues, chief}
var black_coins := 0
var board: Node3D

func setup(world) -> void:
	w = world; name = "TraquesQCRIM"
	for id in BOUNTIES: bounties[id] = {"state": "affiche", "clues": 0}

static func relic(id: String) -> ItemData: return load(RELIC_DIR + id + ".tres")

func bounty_for_faction(fid: String) -> String:
	for id in BOUNTIES:
		if BOUNTIES[id].faction == fid: return id
	return ""

func accept(id: String) -> void:
	if bounties[id].state != "affiche": return
	bounties[id].state = "acceptee"
	w.hero.message.emit("Prime acceptée : %s" % BOUNTIES[id].chief)
	if w.narr: w.narr.log_line("prime", BOUNTIES[id].poster)
	bounty_changed.emit(id)

## Embuscade repoussée (P4) : un indice pour la prime de cette bande ; au 2e, le repaire est révélé.
func on_ambush_cleared(fid: String) -> void:
	var id := bounty_for_faction(fid)
	if id == "" or bounties[id].state != "acceptee": return
	bounties[id].clues = int(bounties[id].clues) + 1
	if int(bounties[id].clues) >= CLUES_NEEDED:
		bounties[id].state = "repaire"
		var B: Dictionary = BOUNTIES[id]
		var hp := Vector2(w.hero.global_position.x, w.hero.global_position.z)
		var dir := TravelHazardManager.dir_word(B.at - hp)
		w.hero.message.emit("Un bandit avoue : %s se cache à « %s », %s (%s)." % [B.chief, B.lair, TravelHazardManager.vers(dir), w.regions.regions_database[B.region].name])
		if w.narr: w.narr.log_line("prime", "%s : repaire « %s » (%s)." % [B.chief, B.lair, w.regions.regions_database[B.region].name])
	else:
		w.hero.message.emit("Indice sur %s (%d/%d)" % [BOUNTIES[id].chief, int(bounties[id].clues), CLUES_NEEDED])
	bounty_changed.emit(id)

## Chef à son repaire : apparaît quand le héros s'approche (région construite), une seule fois.
func _process(_dt: float) -> void:
	if w == null: return
	var hp := Vector2(w.hero.global_position.x, w.hero.global_position.z)
	for id in bounties:
		var b: Dictionary = bounties[id]
		if b.state != "repaire" or b.has("chief_node"): continue
		if hp.distance_to(BOUNTIES[id].at) <= LAIR_RADIUS: spawn_chief(id)

func spawn_chief(id: String, at := Vector2.INF) -> P1Enemy:
	var B: Dictionary = BOUNTIES[id]; var f: Dictionary = CriminalFactions.LIST[B.faction]
	var p: Vector2 = B.at if at == Vector2.INF else at
	var ed: EnemyData = (load("res://data/res/ennemis/%s.tres" % f.enemy) as EnemyData).duplicate()
	ed.display_name = "%s (niv. %d)" % [B.chief, int(B.lvl)]; ed.hp = int(round(float(ed.hp) * CHIEF_HP_MULT))
	var e := P1Enemy.new(); e.name = "Chef_" + id; w.add_child(e)
	e.setup(ed, Vector3(p.x, w.ground_y(p.x, p.y) + 0.05, p.y), Color(0.7, 0.1, 0.1), false)
	e.hero = w.hero; e.respawn_s = 1e9
	w.bridge.register_enemy(e)
	var ai := EnemyAI.new(); ai.name = "IA"; e.add_child(ai); ai.setup(e, w.hero, {"kind": "slam", "color": "rouge", "windup_k": 2.0, "detect": 12.0})
	ai.aggro.safe_zone = w.in_safe_zone; ai.aggro.hurt_aggro = true
	e.died.connect(func(_e): _chief_down(id))
	bounties[id].chief_node = e
	w.hero.message.emit("%s est là. %s" % [B.chief, f.n])
	return e

func _chief_down(id: String) -> void:
	if bounties[id].state != "repaire": return
	bounties[id].state = "chef_vaincu"; bounties[id].erase("chief_node")
	w.hero.message.emit("%s est vaincu. Retourne au tableau des primes de Brumeval." % BOUNTIES[id].chief)
	bounty_changed.emit(id)

func claim(id: String) -> Dictionary:
	if bounties[id].state != "chef_vaincu": return {}
	var B: Dictionary = BOUNTIES[id]
	bounties[id].state = "terminee"
	w.hero.gold += int(B.gold); black_coins += 1
	w.inventory[B.relic] = 1
	w.factions.gain("garde", 100)
	var rel := relic(B.relic)
	w.hero.message.emit("Prime payée : %d or, %s, 1 Écu Noir" % [int(B.gold), rel.display_name])
	if w.narr: w.narr.log_line("prime", "%s : prime touchée." % B.chief)
	var rewards := {"gold": int(B.gold), "item": B.relic, "black_coins": 1}
	bounty_completed.emit(id, rewards); bounty_changed.emit(id)
	return rewards

func exchange(relic_id: String) -> bool:
	var cost := int(EXCHANGE.get(relic_id, 999))
	if black_coins < cost or int(w.inventory.get(relic_id, 0)) > 0: return false
	black_coins -= cost; w.inventory[relic_id] = 1
	w.hero.message.emit("Échange : %s contre %d Écu%s Noir%s" % [relic(relic_id).display_name, cost, "s" if cost > 1 else "", "s" if cost > 1 else ""])
	return true

# ------------------------------------------------------------------ tableau des primes
const STATE_TXT := {"affiche": "affichée", "acceptee": "acceptée", "repaire": "repaire connu", "chef_vaincu": "chef vaincu : à toucher", "terminee": "terminée"}

func open_board() -> void:
	var h := "Écus Noirs : %d\n" % black_coins
	var opts: Array = []
	for id in BOUNTIES:
		var B: Dictionary = BOUNTIES[id]; var b: Dictionary = bounties[id]
		var reg: String = w.regions.regions_database[B.region].name
		h += "\n[b]%s — %s[/b] (niv. %d, %d or) : %s" % [id, B.chief, int(B.lvl), int(B.gold), STATE_TXT[b.state]]
		if b.state == "acceptee": h += " — indices %d/%d" % [int(b.clues), CLUES_NEEDED]
		if b.state == "repaire": h += " — « %s », %s" % [B.lair, reg]
		if b.state == "affiche": opts.append(["Accepter %s" % id, accept.bind(id)])
		if b.state == "chef_vaincu": opts.append(["Toucher la prime %s" % id, func(): claim(id)])
	for r in EXCHANGE:
		if int(w.inventory.get(r, 0)) == 0 and black_coins >= int(EXCHANGE[r]): opts.append(["Échanger %d Écu(s) Noir(s) : %s" % [int(EXCHANGE[r]), relic(r).display_name], func(): exchange(r)])
	if w.get("hidden") and not w.hidden.recovered.is_empty(): opts.append(["Gardien des objets précieux (armes cachées perdues)", func(): w.hidden.recover_lost()])
	opts.append(["Fermer", null])
	w.ui.show_dialog("Tableau des primes de Brumeval", h, opts)

func to_dict() -> Dictionary:
	var out := {}
	for id in bounties: out[id] = {"state": bounties[id].state, "clues": int(bounties[id].clues)}
	return {"bounties": out, "coins": black_coins}

func from_dict(d: Dictionary) -> void:
	black_coins = int(d.get("coins", 0))
	for id in d.get("bounties", {}):
		if bounties.has(id): bounties[id] = {"state": str(d.bounties[id].state), "clues": int(d.bounties[id].clues)}
