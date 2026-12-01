## Factions criminelles des routes (P4, prompt V2 §8). Noms, terrains et ruses : prompt V2 (propositions validées pour
## l'implémentation). Créatures choisies dans le bestiaire de jeu3d, nombres et récompenses : CHOIX_A_VALIDER.md.
class_name CriminalFactions
extends RefCounted

const LIST := {
	"chene_rouge": {"n": "Frères du Chêne Rouge", "route": "grande_route_royale", "regions": [], "ruse": "tronc",
		"enemy": "brigand", "gang": 3, "night_only": false,
		"lure": "Un tronc couché barre la route. Des branches fraîchement coupées… c'est un piège.",
		"spring": "Embuscade ! Les Frères du Chêne Rouge surgissent des fourrés."},
	"crochet_rouge": {"n": "Guilde du Crochet Rouge", "route": "", "regions": ["desert"], "ruse": "campement",
		"enemy": "pillard", "gang": 4, "night_only": false,
		"lure": "Un campement abandonné, un feu encore chaud… personne en vue.",
		"spring": "Embuscade ! La Guilde du Crochet Rouge sort des tentes."},
	"scorie_noir": {"n": "Bande du Scorie Noir", "route": "", "regions": ["monts"], "ruse": "eboulement",
		"enemy": "orc_forge", "gang": 3, "night_only": false,
		"lure": "Des cailloux roulent de la paroi. Des barils miniers sont empilés au bord du chemin.",
		"spring": "Éboulement ! La Bande du Scorie Noir attaque."},
	"ecume": {"n": "Maraudeurs de l'Écume", "route": "", "regions": ["cote"], "ruse": "fanal",
		"enemy": "corsaire", "gang": 3, "night_only": true,
		"lure": "Un fanal brille hors du chemin, là où il n'y a pas de port.",
		"spring": "Faux fanal ! Les Maraudeurs de l'Écume t'encerclent."},
	"banquise": {"n": "Coupeurs de Banquise", "route": "", "regions": ["neige", "fjord"], "ruse": "blizzard",
		"enemy": "pillard_fjord", "gang": 3, "night_only": false,
		"lure": "Le blizzard se lève. Des silhouettes blanches bougent entre les rafales.",
		"spring": "Les Coupeurs de Banquise jaillissent de la neige !"},
}
const REWARD_GOLD := 40         # par embuscade repoussée (+ or des créatures)
const REWARD_REP := 30          # Garde des Routes

## Factions actives à cet endroit : sur leur route nommée, ou dans leurs régions ; les fanaux seulement la nuit.
static func at(region_id: String, routes_here: Array, night: bool) -> Array:
	var out: Array = []
	for id in LIST:
		var f: Dictionary = LIST[id]
		if f.night_only and not night: continue
		if (f.route != "" and f.route in routes_here) or region_id in f.regions: out.append(id)
	return out
