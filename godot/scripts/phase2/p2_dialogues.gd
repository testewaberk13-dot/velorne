## Dialogues des PNJ de Brumeval (P2-04). Textes REPRIS MOT POUR MOT de jeu3d gelé (js/story.js, js/menus.js),
## sauf mention PROPOSITION (PNJ dont jeu3d ouvre un menu d'artisanat ou de boutique au lieu d'un dialogue).
## Le nom du héros remplace ${P.name} ; les couleurs de magie sont rendues en gras.
class_name P2Dialogues
extends RefCounted

var w: BrumevalWorld

func _init(world: BrumevalWorld) -> void:
	w = world

func talk(n: P2Npc) -> void:
	n.face(w.hero.global_position)
	# N1 : la saga parle en premier quand une étape de quête ou une scène narrative vise ce PNJ
	if w.saga and w.saga.talk_scene(n): return
	if n.has_meta("talk") and w.saga and w.saga.talk_late(n): return   # N2 : PNJ des régions (offres et répliques de la saga)
	if n.has_meta("talk"): (n.get_meta("talk") as Callable).call(); return   # P4 : voyageurs et caravaniers des routes
	var q: P2IntroQuest = w.quest
	if not n.vdef.is_empty():
		n.talking = true
		if not w.ui.closed.is_connected(_end_talk.bind(n)): w.ui.closed.connect(_end_talk.bind(n), CONNECT_ONE_SHOT)
	# N1 : offres de quêtes et répliques d'état de la saga, si l'ancien moteur n'a ni étape ni offre pour ce PNJ
	if w.saga and not (w.narr and w.narr.has_offer_or_step(n)) and w.saga.talk_late(n): return
	# B-05 : étape de mission, mission à proposer, personnage de l'arc (narrNpcTalk / interact de jeu3d)
	if w.narr:
		var fb := Callable()
		if n.role == "bru" or not n.vdef.is_empty(): fb = func(): bru_say(n)
		elif n.key in ["theobald", "orvael", "kaelen", "aldric", "isolde", "borin", "maelle"]: fb = func(): _usual(n, q)
		if n.role == "narr" or n.narr != "" or w.narr.has_offer_or_step(n):
			if w.narr.npc_talk(n, fb): return
	if n.role == "bru":
		bru_say(n); return
	_usual(n, q)

func _usual(n: P2Npc, q: P2IntroQuest) -> void:
	match n.key:
		"theobald": _theobald(n, q)
		"orvael": _orvael(n, q)
		"kaelen": _kaelen(n, q)
		"aldric": _aldric(n, q)
		"isolde": _isolde(n, q)
		"borin":
			w.ui.show_dialog(n.npc_name, "[PROPOSITION] Le feu de la forge ne s'éteint jamais. Reviens quand tu auras des matériaux : je t'apprendrai à renforcer tes armes. <small>(Dans jeu3d, Borin ouvre l'atelier de forge : il arrivera dans une phase suivante.)</small>", _life_opts(n))
		"maelle":
			w.ui.show_dialog(n.npc_name, "[PROPOSITION] Potions, provisions, tout pour la route ! Mon étal ouvrira bientôt. <small>(Dans jeu3d, Maëlle ouvre la boutique : elle arrivera dans une phase suivante.)</small>", _life_opts(n))
		_:
			w.ui.show_dialog(n.npc_name, "…", [["Au revoir", null]])

# js/story.js talkElder + js/menus.js (rôle « quest »)
func _theobald(n: P2Npc, q: P2IntroQuest) -> void:
	if w.magic == "":
		w.ui.show_dialog(n.npc_name, "Bienvenue à Brumeval, %s. Tu arrives en des temps troublés : les orcs de Grakhul rôdent dans la forêt.<br><br>Mais avant de te battre, il faut savoir qui tu es. Chaque âme porte une <b>magie innée</b> endormie. Seul le <b>Maître Mage Orvael</b> peut la révéler. Son <b>Cercle des Arcanes</b> se trouve à l'est du village." % w.hero_name,
			[["J'y vais", func(): q.accept()]])
		return
	if not q.has_style():
		w.ui.show_dialog(n.npc_name, "Ta magie s'est éveillée : <b>%s</b>. Les anciens en parleront longtemps.<br><br>Mais la magie seule ne suffit pas. <b>Kaelen</b>, notre maîtresse d'armes, t'attend au terrain d'entraînement à l'ouest." % w.magic_name(), [["Compris", null]])
		return
	if not w.main_quest_accepted:
		w.ui.show_dialog(n.npc_name, "Voyageur ! Le chef de guerre orc <b>Grakhul</b> s'est installé dans la clairière au nord de la forêt. Ses gobelins pillent nos réserves. Peux-tu nous débarrasser de lui ?<br><br><small>Au village : la forge de Borin, l'atelier de Maëlys, l'alchimiste Eldrin, Thalor le maître runique et Séraphine pour les reliques. Le <b>Sanctuaire des lames</b> et l'<b>Autel de l'Exception</b> sont au nord de la place.</small>",
			[["J'accepte", func(): w.main_quest_accepted = true; w.hero.message.emit("Nouvelle quête : Le chef de guerre (suite : phase suivante)")], ["Plus tard", null]])
	else:
		w.ui.show_dialog(n.npc_name, "Grakhul se terre au bout du chemin du nord. Améliore tes armes chez Borin avant de l'affronter, et utilise la <b>parade parfaite</b> contre ses coups lourds !", [["Compris", null]])

# js/story.js talkArchmage
const ORVAEL_PAGES := [
	"Approche, %s. Je suis <b>Orvael</b>, Maître Mage de Brumeval.<br><br>Chaque être naît avec une affinité magique. Elle dort au fond de l'âme tant qu'aucun rituel ne l'éveille. Beaucoup vivent toute leur vie sans jamais la connaître.",
	"Le rituel s'appelle le <b>Magic Spin</b>. Je trace le cercle des sceaux, j'appelle les courants du monde… et ton âme répond. <b>Personne ne choisit</b> : ni toi, ni moi. Certaines affinités sont répandues, d'autres n'apparaissent qu'une fois par génération.",
	"Sache une chose : la magie qui s'éveillera sera ta <b>magie innée</b>. Elle ne pourra jamais être remplacée. Tu pourras en apprendre d'autres plus tard, mais elle restera ton essence.<br><br>Es-tu prêt à découvrir ce que tu es ?",
]
func _orvael(n: P2Npc, q: P2IntroQuest) -> void:
	if w.magic != "":
		w.ui.show_dialog(n.npc_name, "Ta magie innée : <b>%s</b> (%s).<br><br>%s Ta magie grandira avec toi ; un jour, d'autres affinités pourront s'y ajouter, mais celle-ci restera ton essence." % [w.magic_name(), w.magic_tier_name(), w.magic_desc()],
			[["Restaure mes forces", func(): w.hero.health.value = w.hero.max_hp; w.bridge.caster.mp = w.bridge.caster.max_mp], ["Au revoir", null]])
		return
	_orvael_page(n, q, 0)

func _orvael_page(n: P2Npc, q: P2IntroQuest, i: int) -> void:
	var txt: String = ORVAEL_PAGES[i] % w.hero_name if i == 0 else ORVAEL_PAGES[i]
	if i < ORVAEL_PAGES.size() - 1:
		w.ui.show_dialog(n.npc_name, txt, [["Continuer", func(): _orvael_page(n, q, i + 1)], ["Plus tard", null]])
	else:
		w.ui.show_dialog(n.npc_name, txt, [["Commencer le rituel", func(): q.start_ritual()], ["Pas encore", null]])

# js/story.js talkMaster (style « epee », Kaelen)
const KAELEN_HELLO := "L'épée est le premier langage du combattant : garde, frappe, déplacement. Tout le reste en découle."
func _kaelen(n: P2Npc, q: P2IntroQuest) -> void:
	if q.has_style():
		w.ui.show_dialog(n.npc_name, "%s<br><br>Tu maîtrises le style <b>Épée</b> (maîtrise 1/10). Continue de t'entraîner : chaque coup porté avec ce style le renforce. C'est ton style actuel." % KAELEN_HELLO, [["Au revoir", null]])
		return
	if q.trial_active:
		if q.trial_left > 0:
			w.ui.show_dialog(n.npc_name, "Les mannequins t'attendent : encore <b>%d</b> à détruire avec le style Épée.<br><br><small>Attaque : appuie pour enchaîner les coups, maintiens pour une attaque chargée. Esquive pour te repositionner.</small>" % q.trial_left, [["J'y retourne", null], ["Abandonner l'initiation", func(): q.abandon_trial()]])
		else:
			q.finish_trial()
		return
	if w.magic == "":
		w.ui.show_dialog(n.npc_name, "Tu n'as pas encore traversé le rituel du Maître Mage. Reviens quand ton affinité sera éveillée : je t'entraînerai en conséquence.", [["D'accord", null]])
		return
	w.ui.show_dialog(n.npc_name, "%s<br><br>Je peux t'enseigner le style <b>Épée</b> : %s<br>Technique : <b>Taille tournoyante</b>.<br><br>Pour l'initiation, je te prête une arme d'entraînement : détruis trois mannequins avec ce style." % [KAELEN_HELLO, w.style_desc("epee")],
		[["Commencer l'initiation", func(): q.start_trial()], ["Plus tard", null]])

# js/menus.js rôle « guard »
func _aldric(n: P2Npc, q: P2IntroQuest) -> void:
	if not q.has_style():
		w.ui.show_dialog(n.npc_name, "Halte ! Personne ne quitte Brumeval sans formation : la forêt grouille de monstres. " + ("Va voir <b>Kaelen</b> au terrain d'entraînement, à l'ouest." if w.magic != "" else "Commence par rencontrer le <b>Maître Mage Orvael</b>, à l'est."), [["Compris", null]])
	else:
		w.ui.show_dialog(n.npc_name, "Halte ! Au nord, la forêt est infestée. Les gobelins campent à l'est, et le vieux cimetière à l'ouest grouille de squelettes. On dit qu'un roi y est enterré…", [["Merci", null]])

# js/menus.js rôle « mage »
func _isolde(n: P2Npc, q: P2IntroQuest) -> void:
	var t := ("La magie coule en toi : ta magie innée est <b>%s</b>. Associée au bon style d'arme, elle crée une synergie. Veux-tu que je restaure tes forces ?" % w.magic_name()) if w.magic != "" else "Je sens une magie endormie en toi… Seul le Maître Mage Orvael peut l'éveiller, au Cercle des Arcanes à l'est. Veux-tu que je restaure tes forces ?"
	w.ui.show_dialog(n.npc_name, t, [["Oui, restaure-moi", func(): w.hero.health.value = w.hero.max_hp; w.bridge.caster.mp = w.bridge.caster.max_mp], ["Non merci", null]])

# ---- habitants du village pilote (B-03) : say() de brumevalLife.js — répliques une à une, « Suite » puis « Fermer »
func _end_talk(n: P2Npc) -> void:
	await w.get_tree().process_frame
	if w.ui.is_open: w.ui.closed.connect(_end_talk.bind(n), CONNECT_ONE_SHOT); return
	n.talking = false

## Habitant réuni : son rôle du jeu d'abord, avec en plus « Et la vie au village ? » (indices des secrets).
func _life_opts(n: P2Npc) -> Array:
	if n.vdef.is_empty(): return [["Au revoir", null]]
	return [["« Et la vie au village ? »", func(): bru_say(n)], ["Au revoir", null]]

func bru_say(n: P2Npc) -> void:
	n.talking = true
	var lines := P2BruTalk.talk(n, w.bru_context())
	var title := n.npc_name if n.npc_name.contains(",") else "%s, %s" % [n.npc_name, n.vdef.get("title", "")]
	w.mark_hints(n)
	_page(title, lines, 0, n)

func _page(title: String, lines: Array, i: int, n: P2Npc) -> void:
	var last := i >= lines.size() - 1
	if last: w.ui.show_dialog(title, str(lines[i]), [["Fermer", func():
		n.talking = false
		if w.bru_life: w.bru_life.check_evolution()]])   # checkEvolution après la conversation, comme jeu3d
	else: w.ui.show_dialog(title, str(lines[i]), [["Suite", func(): _page(title, lines, i + 1, n)]])
