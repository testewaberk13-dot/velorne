## Factions et réputation (P4) : reprise de js/progression.js de jeu3d (FACTIONS, REP_RANKS, REP_AT, repGain).
## Seuils et gains : PROPOSITIONS de jeu3d, repris tels quels. Stockage : flags.rep de la sauvegarde, comme G.flags.rep.
class_name Factions
extends RefCounted

signal toast(text: String, color: Color)

const REP_RANKS := ["Inconnu", "Connu", "Reconnu", "Apprécié", "Respecté", "Éminent", "Légendaire"]
const REP_AT := [0, 100, 300, 700, 1500, 3000, 6000]
const FACTIONS := {
	"garde": {"n": "Garde des Routes", "d": "Protège les routes et les voyageurs. Réputation : chasser les monstres, aider les villages."},
	"artisans": {"n": "Cercle des Artisans", "d": "Forgerons, alchimistes et fabricants. Réputation : fabriquer et améliorer. Effet : réduction chez les marchands."},
	"cartographes": {"n": "Cartographes de l'Aube", "d": "Explorateurs qui dressent la carte de Vélorne. Réputation : explorer. Effet : voyage rapide moins cher."},
	"vivant": {"n": "Gardiens du Vivant", "d": "Veillent sur les marais et les créatures. Réputation : libérer les marais."},
	"navigateurs": {"n": "Ligue des Navigateurs", "d": "Maîtres des mers et des côtes (régions maritimes à venir)."},
	"archives": {"n": "Veilleurs des Archives", "d": "Gardiens du savoir ancien. Réputation : remplir le codex."},
	"cendre": {"n": "Ordre de la Cendre", "d": "Ordre forgé au cœur du volcan. Réputation : briser le sceau du cratère."},
	"pacte": {"n": "Pacte des Peuples Libres", "d": "Alliance des peuples du désert et des cimes. Réputation : briser les sceaux du désert et des Pics."},
	"voile": {"n": "Veilleurs du Voile", "d": "Surveillent la frontière entre le monde et Nyx. Réputation : affronter Malvorak."},
}
var rep := {}

func rank(f: String) -> int:
	var v := int(rep.get(f, 0)); var r := 0
	for i in REP_AT.size():
		if v >= int(REP_AT[i]): r = i
	return r

func rank_name(f: String) -> String: return REP_RANKS[rank(f)]

## repGain de jeu3d : faction découverte au premier gain, annonce à chaque nouveau rang.
func gain(f: String, n: int) -> void:
	var before := -1 if not rep.has(f) else rank(f)
	rep[f] = int(rep.get(f, 0)) + n
	var after := rank(f)
	if before == -1: toast.emit("Faction découverte : " + str(FACTIONS[f].n), Color("#c4b5fd"))
	elif after > before: toast.emit("%s : rang « %s »" % [FACTIONS[f].n, REP_RANKS[after]], Color("#ffe27a"))
