## Répliques des habitants de Brumeval (B-03) : traduction de talk(n, c) de assets/demo/v4/story.js, textes repris
## mot pour mot. Contexte c : heure, secrets trouvés, objets, drapeaux, fête, réparation de la maison des Vey.
class_name P2BruTalk
extends RefCounted

static func talk(n: P2Npc, c: Dictionary) -> Array:
	var h: float = c.h
	var late := h >= 20.0 or h < 6.0; var morning := h < 11.0
	var L: Array = []
	var greet := "Bonsoir." if late else ("Bonjour !" if morning else "Bonne journée.")
	var found: Dictionary = c.found; var items: Dictionary = c.items; var flags: Dictionary = c.flags
	var act := n.act
	match str(n.vdef.id):
		"edran":
			if items.get("registre") and not flags.get("edran_registre"):
				flags["edran_registre"] = 1
				return ["Tu as trouvé le registre… Alors tu sais.", "Aldwin m'avait confié la maison. J'ai laissé la brume et le temps la ronger. J'avais honte d'y retourner.", "Si quelqu'un doit la relever, c'est Torven. Parle-lui."]
			if act == "work": L.append(greet + " Je classe les archives. Chaque famille de Brumeval a sa page, ici.")
			elif act == "sit" and str(n.entry[1]).begins_with("banc_chene"): L.append("Ce vieux chêne en a vu, des amoureux. Regarde bien son écorce, un jour.")
			else: L.append(greet + " Les jours se ressemblent à Brumeval, et c'est très bien ainsi.")
			if not found.get("bibliotheque"): L.append("Mes livres ? Je les range selon le soleil. Une vieille manie.")
			return L
		"maelys":
			if c.fete: return ["La fête ! Tout le monde est sur la place. Prends une pomme, c'est offert."]
			if act == "work": return [greet + " Pommes, épices, fil de laine — tout ce qu'il faut à Brumeval.", "Si tu passes par la ferme, dis à Gaspard que j'attends ses œufs."]
			return [greet + " Je ferme bientôt. Reviens demain matin."]
		"borin":
			if act == "work": return ["*CLANG* — Hm ? Ah, un visiteur.", "Je forge des fers pour l'écurie et des clous pour Torven. Les épées, c'est pour les gens pressés."]
			return ["Laisse-moi manger en paix, j'ai tapé le fer toute la journée."]
		"hugues":
			if late: return ["Halte… ah, ce n'est que toi. Je surveille le pont.", "Le renard blanc ? Tu l'as suivi ? Alors il t'a choisi." if found.get("renard") else "La nuit, de l'autre côté du pont, on voit parfois un renard blanc. On dit qu'il guide ceux qui le suivent."]
			if act == "work": return ["Un, deux ! Un, deux ! — Pardon, l'entraînement du matin."]
			return [greet + " Je fais ma ronde. Brumeval est calme, et je compte bien que ça dure."]
		"liora":
			if act == "gather": return ["Chut, ne marche pas sur la sauge !", "Tu es passé derrière la cascade ? Alors tu as vu les signes des Veilleurs…" if found.get("grotte") else "Derrière la cascade, l'eau chante différemment. Mon père disait qu'on pouvait y passer à pied sec, de pierre en pierre."]
			if act == "work": return [greet + " Infusion de menthe des brumes : contre la toux et les mauvais rêves.", "Torven passe ses journées à l'établi devant chez moi. Il dit que c'est pour la lumière… "]
			return [greet + " Belle journée pour cueillir."]
		"torven":
			if items.get("lettre_torven") and not flags.get("torven_lettre"):
				flags["torven_lettre"] = 1
				return ["… C'est l'écriture d'Aldwin.", "« Si nous ne revenons pas, répare la maison pour Ilya. » Il m'a demandé ça, et moi je lui en voulais d'être parti…", "Demain, je commence. Cette maison aura un toit avant l'hiver. Merci."]
			if int(c.repair) == 1: return ["Je refais la charpente de la maison d'Aldwin. Encore un peu de patience."]
			if int(c.repair) == 2: return ["La maison des Vey est debout. Peut-être qu'un jour, quelqu'un y vivra de nouveau."]
			if act == "work": return [greet + " Une charrette pour Gaspard. Le chêne, c'est dur, mais ça dure.", "La maison abandonnée ? … Je n'aime pas en parler."]
			return [greet + " Une chope au coin du feu, voilà ce qu'il me faut."]
		"gwenna":
			return [greet + " Bienvenue au Chêne Tranquille ! Soupe, pain, et un lit si tu en as besoin.", "Tu as vu Mousse ? Mon chat. Il dort au soleil près de la porte, ce paresseux." if not found.get("chat") else "Mousse t'a adopté, on dirait !", "Édran ? Il parle toujours du soleil quand il range ses livres. Drôle d'homme." if not found.get("bibliotheque") else "Édran a l'air plus léger, ces temps-ci."]
		"anselme":
			if act == "pray": return ["… que l'aube garde Brumeval. — Ah, bienvenue dans la chapelle, voyageur."]
			return [greet + " La chapelle est ouverte à tous.", "La statue de grenouille, près de la cascade ? Les anciens disaient qu'elle ne s'éveille qu'à l'aube." if not found.get("grenouille") else "Tu as vu la grenouille s'éveiller ? Peu de gens peuvent en dire autant."]
	return [greet]
