"""Arcs 12 à 17 (Bible scénaristique). « bible » : mot pour mot ; « claude » : à relire.
Mystères protégés : aucune réplique ne nomme l'intermédiaire de Malvorak, le Sans-Nom, ni ne tranche la nature
d'Aether et de Nyx, la fonction des Sceaux ou de la Couronne (Bible, arc 17, « Arbitrages restant ouverts »)."""
from narr_dsl import *

SAMIR, NAHLIA, ISERIA, THERYN, RHOVAN, AELION = "Samir, intendant des Blés", "Nahlia la marchande", "Iséria, oracle des défis", "Theryn, maître de l'Arène", "Rhovan, marchand des routes", "Aelion, archéologue"
HALDOR = "Haldor, seigneur de la forteresse"
RIVAL = "Le rival"   # Bible : « le rival récurrent », sans nom ; nom à définir par le créateur


def arc12():
    A = Arc(12, "Le tournoi des peuples libres")
    A.dlg("a12_samir", [(SAMIR, "Une foule peut applaudir un champion. Elle doit aussi pouvoir rentrer chez elle en sécurité."),
                        (SAMIR, "Le rassemblement des peuples, à l'Arène des Échos. C'est une fête, pas une obligation politique.")], auteur="bible")
    A.quest({"id": "a12_invitation", "titre": "Le retour des routes", "donneur": [SAMIR], "offre": "", "etapes": [
        talk(SAMIR, dialogue="a12_samir", texte="Recevoir l'invitation de Samir"),
        kill(["brigand"], 4, "Escorter les derniers convois des familles de Nahlia", at=(120, 185))], "source": "Bible 12.01-12.05"}, niveau=46)
    A.dlg("a12_iseria", [(ISERIA, "Un tournoi révèle ton niveau. La façon dont tu traites celui qui tombe révèle le reste.")], auteur="bible")
    A.dlg("a12_rival", [
        (RIVAL, "Je ne veux plus courir derrière ton ombre. Je veux savoir ce que je vaux quand tu es en face."),
        {"choix": [("Avec respect", [{"choose": "a12_attitude", "v": "respect"}]), ("Avec provocation", [{"choose": "a12_attitude", "v": "provocation"}]), ("Avec distance", [{"choose": "a12_attitude", "v": "distance"}])]}],
        auteur="bible", fonction="Réplique repère du rival (bible) ; le rival n'a pas de nom dans la Bible.")
    A.quest({"id": "a12_arene", "titre": "L'Arène des Échos", "donneur": [ISERIA], "offre": "Les règles sont affichées : aucune attaque mortelle dans les épreuves officielles.", "etapes": [
        talk(ISERIA, dialogue="a12_iseria", texte="Écouter les règles d'Iséria"),
        go(146, 182, "Retrouver le rival dans les coulisses", dialogue="a12_rival"),
        kill(["loup_dore"], 3, "Qualifications : cibles mobiles et parcours", at=(150, 178)),
        choice(ISERIA, "a12_epreuve3", "Troisième épreuve : un concurrent blessé, le chrono qui tourne.", [["Aider le concurrent", "aider", "Les arbitres notent. Le public aussi."], ["Courir au chrono", "chrono", "Tu gagnes quelques secondes. Le public murmure."]])],
        "source": "Bible 12.06-12.20"}, niveau=46)
    A.dlg("a12_fragment", [
        (ISERIA, "La salle d'exposition est fermée. Un éclat cristallin dont la forme rappelle une couronne fendue… il a disparu."),
        (THERYN, "Le registre des visiteurs a été falsifié. Ça prouve une manipulation. Pas un nom."),
        (RHOVAN, "Une pièce de fixation remplacée dans l'atelier de réparation. J'ai suivi la piste jusque-là."),
        (ISERIA, "Personne n'accusera un concurrent sans preuve. Le résultat de la finale est suspendu.")],
        fonction="Bible 12.31-12.45. Theryn est le maître de l'Arène dans le jeu ; la construction de l'Arène est replacée avant la chute de Malvorak (CHOIX n° 96).")
    A.quest({"id": "a12_finale", "titre": "La finale interrompue", "donneur": [ISERIA], "offre": "", "etapes": [
        kill(["brigand"], 2, "Finale contre le rival (manches d'exhibition)", at=(148, 184)),
        talk(ISERIA, dialogue="a12_fragment", texte="Enquêter dans les coulisses"),
        choice(THERYN, "a12_rival_choix", "Le rival veut régler l'affaire par un duel privé contre celui qui a soupçonné un de ses proches.", [
            ["Le convaincre de préserver les preuves", "preuves", "Il reste. Sa colère aussi."], ["L'accompagner pour éviter l'escalade", "accompagner", "Le face-à-face s'arrête avant le pire. Les blessures restent."],
            ["Le laisser partir", "laisser", "Tu le retrouves plus tard, épuisé. Il avoue avoir parfois confondu reconnaissance et domination."]])],
        "source": "Bible 12.36-12.50"}, niveau=47)
    A.quest({"id": "a12_cristal", "titre": "La route de la Forêt de Cristal", "donneur": [AELION], "offre": "", "etapes": [
        talk(AELION, dit="Les marques de l'atelier correspondent à une méthode de taille. Une méthode, pas un auteur.", texte="Montrer les marques à Aelion"),
        place("p_sylphes", "Écouter les quatre notes du cercle des sylphes", trouve="Une note indique que le fragment a été déplacé pour le protéger d'une vibration anormale. Les quatre notes reviennent : leur sens reste ouvert.")],
        "source": "Bible 12.51-12.55"}, niveau=47)
    A.quest(src_side("q029", [HALDOR], at=(250, 240)), principale=False)
    A.quest(src_mission("q032", [HALDOR], kill_at={1: (236, 262)}), principale=False)
    A.quest(dict(src_side("q030", [HALDOR]), etapes=[kill(["boss_monts"], 1, "Vaincre Gorvak, golem-roi des forges"), talk(HALDOR, dit="Dans son cœur de fer, un sceau noir sert de rivet. Je ne prétends pas connaître les autres sceaux. Le métal a été réparé plusieurs fois : la trace ne dit pas qui l'a posé.", texte="Rapporter à Haldor")]), niveau=48)
    A.dlg("a12_champion", [
        (ISERIA, "Les épreuves reprennent, sous une forme sûre. Le duel d'exhibition n'a aucune conséquence sur l'enquête."),
        (RIVAL, "On remet ça ? Pour le plaisir, cette fois."),
        {"choix": [("Accepter le duel", [{"choose": "a12_exhibition", "v": "oui"}]), ("Refuser poliment", [{"choose": "a12_exhibition", "v": "non"}])]}],
        fonction="Bible 12.61-12.65.")
    A.finale({"id": "a12_champion", "titre": "Un champion sans couronne", "donneur": [ISERIA], "offre": "", "etapes": [talk(ISERIA, dialogue="a12_champion", texte="Revenir aux Plaines d'Or")],
              "fin_effets": [{"log": "Les peuples dressent une première liste de protecteurs volontaires. Le fragment reste sous garde.", "kind": "histoire"}]}, niveau=48)
    return A


KAELOR, ALDARAN = "Kaelor, chevalier repenti", "Esprit d'Aldaran"


def arc13():
    A = Arc(13, "La Citadelle de Malvorak")
    A.dlg("a13_edran", [("Édran, archiviste", "Rapporte les faits. Ne les arrange pas pour en faire un récit héroïque. La Citadelle mérite mieux qu'une légende.")], fonction="Bible 13.02.")
    A.dlg("a13_kaelor", [
        (KAELOR, "Je vous guiderai jusqu'aux abords. Je ne demanderai pas pardon pour ce que j'ai fait."),
        (KAELOR, "Je peux expliquer pourquoi j'ai obéi. Je ne peux pas prétendre que cela efface ce que j'ai fait.")], auteur="bible",
        fonction="Bible 13.03 et réplique repère. Dans le jeu, Kaelor est « libéré à sa chute » : sa fiche suit désormais la Bible (CHOIX n° 96).")
    A.quest({"id": "a13_depart", "titre": "La décision de partir", "donneur": ["edran"], "offre": "", "etapes": [
        talk("edran", dialogue="a13_edran", texte="Parler à Édran avant la Citadelle"),
        talk(KAELOR, dialogue="a13_kaelor", texte="Retrouver Kaelor aux abords de la Citadelle")], "source": "Bible 13.01-13.05"}, niveau=49)
    A.quetes[-1]["dialogue_offre"] = A.dlg("a13_offre", [("Édran, archiviste", "Les preuves des sceaux et de la Couronne mènent toutes à la Citadelle."),
        {"choix": [("Je pars.", [{"quest_start": "a13_depart"}]), ("Pas encore.", [])]}], unique=False)
    A.quest({"id": "a13_chevaliers", "titre": "Les chevaliers déchus", "donneur": [KAELOR], "offre": "", "etapes": [
        place("p_banniere", "Passer la bannière déchirée"),
        choice(KAELOR, "a13_chevaliers", "Les chevaliers refusent le passage et somment Kaelor de répondre de son ancienne loyauté.", [
            ["Laisser Kaelor parler", "kaelor", "Kaelor assume ses actes. Certains baissent leurs armes."], ["Intervenir dans le débat", "joueur", "Tu présentes les preuves. Le ton monte."]]),
        kill(["chevalier_demon"], 3, "Forcer le passage si les négociations échouent", at=(222, 104))], "source": "Bible 13.06-13.20"}, niveau=49)
    A.quest(dict(src_side("chev", [ALDARAN]), titre="Libérer les chevaliers"), principale=False)
    A.quest({"id": "a13_echos", "titre": "Les échos du Sceau noir", "donneur": [KAELOR], "offre": "Certains couloirs réagissent aux traces des sceaux. Magique ou mécanique, je ne sais pas.", "etapes": [
        kill(["garde_ossements"], 4, "Affronter les quatre Échos : obéissance, peur, ambition, protection devenue contrôle", at=(232, 112))], "source": "Bible 13.21-13.25"}, niveau=50)
    A.dlg("a13_aldaran", [
        (ALDARAN, "Un royaume ne se juge pas seulement à ce qu'il a bâti, mais à ceux qu'il a laissés derrière ses murs."),
        ("Joueur", "Qu'est-il arrivé à la Citadelle ?"),
        (ALDARAN, "J'ai pris des décisions pendant une crise. Certaines conséquences m'ont échappé. Je ne me présente ni comme un saint, ni comme un tyran. Juge mes actes un par un.")],
        auteur="bible", fonction="Réplique repère d'Aldaran (bible) et 13.26-13.30 : souvenirs limités.")
    A.quest({"id": "a13_aldaran", "titre": "Les souvenirs d'Aldaran", "donneur": [ALDARAN], "offre": "", "etapes": [
        talk(ALDARAN, dialogue="a13_aldaran", texte="Écouter l'Esprit d'Aldaran"),
        go(240, 100, "Classer les archives scellées", trouve="Des registres incomplets, des sceaux de cire. Un inventaire mentionne la Couronne d'Aube, sans contexte. Une note relie un transfert à une personne désignée seulement par un titre.")],
        "fin_effets": [{"set": "indice_inventaire_couronne"}], "source": "Bible 13.26-13.40"}, niveau=50)
    A.dlg("a13_oui", [
        ("Malvorak", "Je n'étais… que le premier… à dire oui…"),
        ("Joueur", "Oui à quoi ? À qui ?"),
        ("Malvorak", "…"),
        (KAELOR, "Nous avons gagné. Et la seule question qui compte vient de commencer.")],
        fonction="Citation source (jeu3d BOSS_LINKS.boss_malvorak, reprise par la Bible) ; l'auteur de la proposition reste non nommé (Bible 13.47).")
    A.quest({"id": "a13_malvorak", "titre": "La chambre de Malvorak", "donneur": [KAELOR], "offre": "", "etapes": [
        kill(["boss_malvorak"], 1, "Affronter Malvorak"),
        go(246, 108, "Écouter les dernières paroles de Malvorak", dialogue="a13_oui", r=8)],
        "fin_effets": [{"set": "premier_oui_entendu"}, {"log": "« Je n'étais… que le premier… à dire oui… »", "kind": "indice"}], "source": "Bible 13.41-13.50"}, niveau=51)
    A.dlg("a13_rapport", [
        ("Édran, archiviste", "Que me rapportes-tu ? Je n'effacerai pas les contradictions pour faire une version plus facile à raconter."),
        {"choix": [("Les récits bruts", [{"choose": "a13_rapport", "v": "recits"}]), ("Une chronologie prudente", [{"choose": "a13_rapport", "v": "chronologie"}]), ("Un dossier critique", [{"choose": "a13_rapport", "v": "critique"}])]}],
        fonction="Bible 13.51-13.55.")
    A.finale({"id": "a13_rapport", "titre": "Le rapport d'Édran", "donneur": ["edran"], "offre": "", "etapes": [talk("edran", dialogue="a13_rapport", texte="Remettre le rapport à Édran")],
              "fin_effets": [{"log": "Malvorak est tombé. Les peuples réagissent selon ce qu'ils ont vécu. La paix n'est pas acquise.", "kind": "histoire"}]}, niveau=51)
    return A


MORWEN = "Morwen, veilleuse du Voile"


def arc14():
    A = Arc(14, "Le Pacte des peuples libres")
    A.dlg("a14_convocation", [
        ("Édran, archiviste", "Les régions qui ont accepté de partager leurs témoignages peuvent se rencontrer. Tu ne seras ni souverain, ni chef de coalition. Témoin, et intermédiaire."),
        ("Édran, archiviste", "Si nous supprimons les contradictions, nous ne sauvons pas l'histoire. Nous fabriquons un mensonge plus propre.")],
        auteur="bible", fonction="Bible 14.01-14.05 et réplique repère d'Édran.")
    A.quest({"id": "a14_convocation", "titre": "La convocation", "donneur": ["edran"], "offre": "", "etapes": [
        talk("edran", dialogue="a14_convocation", texte="Écouter Édran"),
        go(140, 318, "Accompagner le convoi de documents jusqu'à la Vallée des Ombres", r=8, trouve="Les représentants arrivent avec des demandes contradictoires : sécurité, archives, réparations, contrôle des sceaux.")],
        "source": "Bible 14.01-14.05"}, niveau=52)
    A.quetes[-1]["dialogue_offre"] = A.dlg("a14_offre", [("Édran, archiviste", "Il est temps de réunir les peuples."), {"choix": [("J'y vais.", [{"quest_start": "a14_convocation"}]), ("Plus tard.", [])]}], unique=False)
    A.dlg("a14_termes", [
        ("Une représentante", "Tous les fragments doivent être centralisés. Sinon, la prochaine catastrophe nous trouvera divisés."),
        ("Un représentant", "Je ne confierai pas une relique à une autorité unique. Plus jamais."),
        (RIVAL, "Moi, je soutiens une mesure plus dure. Tu appelles cela justice parce que tu n'as pas reçu la même blessure."),
        {"choix": [("Proposer des observateurs régionaux et des copies réparties", [{"choose": "a14_termes", "v": "reparti"}]), ("Soutenir la centralisation", [{"choose": "a14_termes", "v": "central"}])]}],
        fonction="Bible 14.06-14.15 ; réplique repère du rival (bible).")
    A.quest({"id": "a14_termes", "titre": "Les termes du Pacte", "donneur": [MORWEN], "offre": "", "etapes": [talk(MORWEN, dialogue="a14_termes", texte="Assister aux premières discussions")]}, niveau=52)
    A.quest({"id": "a14_sauvetage", "titre": "La mission de sauvetage", "donneur": [MORWEN], "offre": "Une expédition civile a disparu près de la Vallée. Une balise, et au loin un porteur de fragment.", "etapes": [
        choice(MORWEN, "a14_sauvetage", "Deux pistes. Laquelle suis-tu ?", [["Les survivants de la balise", "survivants", "Les civils sont sauvés. Le porteur s'échappe."], ["Le porteur du fragment", "porteur", "Une équipe de secours secondaire part vers la balise. Tous ne rentrent pas."]]),
        kill(["ombre_errante"], 4, "Tenir la position pendant l'évacuation", at=(160, 330))], "source": "Bible 14.16-14.20"}, niveau=53)
    A.quest(src_side("q049", [MORWEN], at=(150, 340)), principale=False)
    A.quest({"id": "a14_trahison", "titre": "La trahison révélée", "donneur": [MORWEN], "offre": "", "etapes": [
        talk(MORWEN, dit="Un membre de la coalition a transmis l'itinéraire de l'expédition pour éviter une guerre plus vaste. Il a exposé des civils.", texte="Écouter les preuves"),
        choice(MORWEN, "a14_revanche", "Un proche d'une victime veut retrouver le traître avant qu'il ne quitte la région.", [
            ["Protéger le suspect pour un procès", "proces", "Le suspect sera jugé. Certains ne te le pardonnent pas."], ["Refuser une exécution sommaire et se retirer", "refus", "Tu ne prends part à rien. La colère reste dans la vallée."],
            ["Poursuivre la vengeance", "vengeance", "Tu rattrapes le traître. Ce que tu fais ensuite te suivra longtemps."]])], "source": "Bible 14.21-14.30"}, niveau=53)
    A.dlg("a14_morwen", [(MORWEN, "Une borne n'est pas une frontière à conquérir. C'est parfois le dernier avertissement avant qu'on perde quelqu'un.")], auteur="bible")
    A.dlg("a14_vaelor", [("Vaelor le Déchu", "Il m'a promis de me rendre mon nom…"), ("Joueur", "Qui ? Qui t'a promis ?"), ("Vaelor le Déchu", "…")],
        fonction="Citation source (jeu3d BOSS_LINKS.boss_ombres) ; aucune identité révélée (Bible 14.38).")
    A.quest({"id": "a14_vaelor", "titre": "Vaelor et le nom perdu", "donneur": [MORWEN], "offre": "", "etapes": [
        talk(MORWEN, dialogue="a14_morwen", texte="Demander audience à Morwen"),
        place("p_voile", "Approcher la borne du Voile"),
        kill(["boss_ombres"], 1, "Affronter Vaelor le Déchu"),
        go(176, 344, "Recueillir les dernières paroles de Vaelor", dialogue="a14_vaelor", r=8)],
        "fin_effets": [{"set": "nom_promis_entendu"}], "source": "Bible 14.31-14.40 ; jeu3d Q050"}, niveau=54)
    A.quest(src_side("q010", ["Ysold, gardienne du refuge"]), principale=False)
    A.quest({"id": "a14_attaque", "titre": "L'attaque sur le Pacte", "donneur": [MORWEN], "offre": "", "etapes": [
        kill(["chevalier_dechu"], 4, "Défendre le point de ravitaillement", at=(135, 320)),
        choice(MORWEN, "a14_pacte", "Le Pacte peut être signé par les régions qui l'acceptent. Une clause interdit qu'un seul membre s'approprie tous les fragments.", [["Signer en témoin itinérant", "temoin", "Tu reçois un rôle de témoin, pas un commandement."], ["Rester en dehors", "dehors", "Le Pacte est signé sans toi. Il tient quand même, fragile."]])],
        "source": "Bible 14.41-14.55"}, niveau=55)
    A.dlg("a14_lumieres", [
        ("Selyne, la vieille voyante", "Trois lumières. Dans la glace. Dans le sang du sable. Parmi des étoiles qui ne sont pas les nôtres."),
        ("Selyne, la vieille voyante", "Ne me crois pas. Va voir. Les lumières ne donnent pas les réponses : elles montrent où commencer à regarder.")],
        fonction="Bible 14.56-14.57 ; vision source jeu3d Q062.")
    A.finale({"id": "a14_lumieres", "titre": "La route des trois lumières", "donneur": ["selyne"], "offre": "", "etapes": [talk("selyne", dialogue="a14_lumieres", texte="Écouter la vision de Selyne")]}, niveau=55)
    return A


# ------------------------------------------------------------------ les trois dragons légendaires
# Décision du créateur (02/12/2026) : boss 022-024, difficulté ULTIME, chacun avec une quête secondaire
# obligatoire pour une étape ultérieure, défaite avec conséquence. Lieux « envisagés » (non canoniques) ;
# chronologie, textes et conséquences ci-dessous : PROPOSITION (auteur claude).
# Créateur 02/12 (2e message) : ce sont les trois frères du Grand Dragon, devenus fous ; vaincus, ils se retirent et remercient.
DRAGONS = {
    "varkharys": dict(boss="boss_varkharys", nom="Varkharys, le Dévoreur de soleils", court="Varkharys", titre="Le Dévoreur de soleils",
        lieu="le Cratère de Cendrefeu", at=(160, 95), obs=(150, 100), niveau=86, debloque="l'épreuve du volcan",
        offre=[("Maître Odran", "Le moment est venu pour le premier des frères. Varkharys boit le soleil au-dessus de Cendrefeu ; tant qu'il n'aura pas repris ses esprits, le volcan ne dormira pas."),
               ("Joueur", "Comment l'approcher ?"),
               ("Maître Odran", "Regarde avant de frapper. Quand il appelle le zénith, seules les ombres te garderont. Ce n'est pas la force qui le vaincra : c'est l'attention.")],
        obs_txt="Les roches portent des traces noires en cercle : des ombres figées, là où d'autres se sont abrités. La lumière tombe d'en haut, par vagues.",
        fin="Varkharys secoue la tête, comme au sortir d'un long rêve. « Le soleil ne me brûle plus les yeux. Merci. Dis à mon frère que je suis revenu. » Il se retire dans le cratère ; les cendres se raréfient sur Cendrefeu.",
        odran="Le volcan se calme. L'épreuve peut avoir lieu. Souviens-toi de ce que tu as appris sous ce soleil.",
        effets=[{"set": "dragon_varkharys_vaincu"}]),
    "neragor": dict(boss="boss_neragor", nom="Néragor, le Fléau des abysses", court="Néragor", titre="Le Fléau des abysses",
        lieu="l'Archipel des Sirènes", at=(33, 388), obs=(45, 402), niveau=89, debloque="la route du seuil des dragons",
        offre=[("Maître Odran", "Le deuxième frère. La route du seuil longe les eaux de l'Archipel, et tant que Néragor soulève les abysses, personne n'y passe."),
               ("Joueur", "Que dois-je savoir ?"),
               ("Maître Odran", "Il plonge, et sous l'eau il ne craint presque rien. Attends qu'il remonte. Et quand la mer tourne, ne lutte pas contre elle de front : marche de côté.")],
        obs_txt="Les vagues arrivent en anneaux réguliers, avec un creux entre chacune. Les épaves échouées montrent par où l'eau tire.",
        fin="Néragor reste un long moment à la surface, immobile. « J'entendais la mer hurler. C'était moi. Merci. » Il redescend dans les profondeurs ; les tempêtes de l'Archipel s'espacent.",
        odran="La route du seuil est ouverte. Tu as vu ce que les profondeurs gardent ; garde-le aussi.",
        effets=[{"set": "dragon_neragor_vaincu"}]),
    "tharzul": dict(boss="boss_tharzul", nom="Tharz'ul, le Briseur des cieux", court="Tharz'ul", titre="Le Briseur des cieux",
        lieu="les Îles flottantes d'Aether", at=(147, 384), obs=(143, 397), niveau=90, debloque="les routes aériennes vers les clans",
        offre=[("Ysgarath, l'Ancien des cimes", "Mon dernier frère. Tant que Tharz'ul brise le ciel d'Aether, les routes aériennes vers les clans restent coupées."),
               ("Joueur", "Où le trouver ?"),
               ("Ysgarath, l'Ancien des cimes", "Au-dessus des îles d'Aether. Ne reste jamais immobile sous son ciel. Et regarde où tombe la foudre : ce qu'elle frappe une fois, elle le cherche encore.")],
        donneur=["Ysgarath, l'Ancien des cimes"], retour="Ysgarath, l'Ancien des cimes",
        obs_txt="Des pierres noircies se dressent là où la foudre est tombée, encore chargées. Le vent tourne, il ne souffle jamais deux fois du même côté.",
        fin="Tharz'ul se pose enfin. « Le ciel s'est tu. Je t'en remercie, et mes frères aussi. » Il remonte au-dessus des nuages ; le vent d'Aether retombe et les routes aériennes se rouvrent.",
        odran="Mes trois frères sont revenus. Je te dois ce que mon espèce ne doit presque jamais : de la gratitude. Les clans t'attendent ; ils jugent les actes, pas les récits.",
        effets=[{"set": "dragon_tharzul_vaincu"}]),
}


def dragon_quest(A, k, after):
    D = DRAGONS[k]
    A.dlg("dr_%s_offre" % k, D["offre"] + [{"choix": [("J'irai", [{"quest_start": "dr_%s" % k}]), ("Pas encore", [])]}],
          fonction="PROPOSITION — quête obligatoire du dragon %s (décision créateur 02/12)." % D["court"])
    A.dlg("dr_%s_obs" % k, [("Narration", D["obs_txt"])], fonction="PROPOSITION — observation avant le combat (règle 6 : maîtrise et observation).")
    A.dlg("dr_%s_fin" % k, [("Narration", D["fin"])], fonction="Créateur 02/12 : vaincu, le frère reprend ses esprits, se retire et remercie ; texte claude.")
    return A.quest({"id": "dr_%s" % k, "titre": D["titre"], "donneur": D.get("donneur", ["odran"]), "offre": "", "source": "Décision créateur 02/12 (boss %s) ; textes PROPOSITION" % D["boss"],
                    "description": "%s menace %s. Sa défaite débloque %s. Difficulté ultime." % (D["nom"], D["lieu"], D["debloque"]),
                    "dragon": k,
                    "etapes": [go(*D["obs"], "Observer le territoire de %s" % D["court"], dialogue="dr_%s_obs" % k, r=6.0),
                               kill([D["boss"]], 1, "Affronter %s" % D["nom"], at=D["at"]),
                               go(*D["at"], "Constater ce qui change", dialogue="dr_%s_fin" % k, r=10.0),
                               talk(D.get("retour", "odran"), dit=D["odran"], texte="Revenir voir %s" % ("Ysgarath" if D.get("retour") else "Maître Odran"))],
                    "fin_effets": D["effets"] + [{"log": "%s vaincu." % D["nom"], "kind": "histoire"}, {"do": "message", "arg": "%s vaincu — %s" % (D["court"], D["fin"])}]},
                   dialogue_offre="dr_%s_offre" % k, principale=False, niveau=D["niveau"], extra_dispo=[{"quest": after, "st": "done"}, {"flag": "freres_mission"}])


def arc15():
    A = Arc(15, "Les trois lumières et les cinq épreuves")
    A.quest(dict(src_mission("q062", ["selyne"]), titre="Les trois lumières"), niveau=56)
    A.dlg("a15_odran", [
        ("Maître Odran", "Kaelen, Maître Ren, et les autres ont fait leur travail. Je ne prends la place de personne."),
        ("Joueur", "Pourquoi n'être pas venu plus tôt ?"),
        ("Maître Odran", "Parce que les épreuves ne servent à rien avant d'avoir vu le monde. Les épreuves ne sont pas là pour faire de toi un maître des autres. Elles doivent t'apprendre à te gouverner toi-même.")],
        auteur="bible", fonction="Bible 15.21-15.25 et réplique repère d'Odran.")
    A.quest({"id": "a15_odran", "titre": "L'arrivée de Maître Odran", "donneur": ["odran"], "offre": "", "etapes": [talk("odran", dialogue="a15_odran", texte="Rencontrer Maître Odran à Brumeval")]}, niveau=78)
    # Décision du créateur (02/12) : la première rencontre avec un dragon est une négociation. Le Grand Dragon
    # (nommé Ysgarath par Claude à la demande du créateur, 02/12) demande de ramener à la raison ses trois frères devenus fous (Varkharys, Néragor, Tharz'ul) — plus tard.
    A.dlg("a15_appel", [("Maître Odran", "Quelque chose t'attend sur les hauteurs de Hurlevents, devant le seuil encore fermé. Il a demandé à te voir, toi."),
                        ("Joueur", "Qui ?"),
                        ("Maître Odran", "Un dragon. Le plus ancien que j'aie jamais vu. Ne tire pas ton arme. Annonce-toi, et écoute.")],
          fonction="Idée du créateur (02/12) ; texte claude.")
    A.dlg("a15_grand_dragon", [
        ("Narration", "Une ombre immense se pose sur la crête. Le vent tombe d'un coup. Le dragon ne rugit pas : il attend."),
        ("Ysgarath, l'Ancien des cimes", "On m'appelle Ysgarath. Les hommes des cimes disaient l'Ancien, quand ils osaient encore monter jusqu'ici."),
        ("Ysgarath, l'Ancien des cimes", "Tu t'es annoncé. C'est plus que beaucoup de ceux de ton espèce. Je ne suis pas venu me battre."),
        ("Joueur", "Alors pourquoi êtes-vous venu ?"),
        ("Joueur", "Que voulez-vous de moi ?"),
        ("Ysgarath, l'Ancien des cimes", "Trois de mes frères ont perdu la raison. Varkharys boit le soleil au-dessus de Cendrefeu. Néragor soulève les abysses de l'Archipel. Tharz'ul brise le ciel d'Aether."),
        ("Ysgarath, l'Ancien des cimes", "Ce ne sont pas des bêtes. Ce sont mes frères. Je ne te demande pas de les tuer : je te demande de les ramener à la raison."),
        ("Joueur", "Pourquoi ne le faites-vous pas vous-même ?"),
        ("Joueur", "Est-ce seulement possible ?"),
        ("Ysgarath, l'Ancien des cimes", "Contre l'un des nôtres, ma colère ne ferait qu'ajouter une tempête à la leur. Toi, tu peux les forcer à s'arrêter assez longtemps pour qu'ils se souviennent de qui ils sont."),
        ("Ysgarath, l'Ancien des cimes", "Pas aujourd'hui. Tu n'es pas prêt, et ils ne le sont pas non plus. Le moment viendra, et Odran le reconnaîtra."),
        {"choix": [("Je ramènerai vos frères à la raison", [{"set": "freres_mission"}, {"choose": "a15_grand_dragon", "v": "promesse"}]),
                   ("J'essaierai, sans rien promettre", [{"set": "freres_mission"}, {"choose": "a15_grand_dragon", "v": "prudence"}])]}],
        fonction="Idée du créateur (02/12) : négociation, mission différée d'arrêter les trois frères ; texte claude, à relire.")
    A.quest({"id": "a15_grand_dragon", "titre": "La parole d'Ysgarath", "donneur": ["odran"], "offre": "",
             "source": "Décision du créateur 02/12 : première rencontre draconique = négociation (Bible 16.05 adaptée)",
             "etapes": [talk("odran", dialogue="a15_appel", texte="Écouter Maître Odran"),
                        go(18, 300, "Rencontrer Ysgarath, le Grand Dragon, sur les hauteurs de Hurlevents", dialogue="a15_grand_dragon", r=6.0),
                        talk("odran", dit="Il t'a confié ses frères. Ce n'est pas un ordre, c'est une confiance. Nous saurons quand le moment sera venu.", texte="Rapporter la rencontre à Maître Odran")],
             "fin_effets": [{"log": "Ysgarath, le Grand Dragon, a demandé de ramener à la raison ses trois frères devenus fous.", "kind": "histoire"}]}, niveau=78)
    for qid, at in (("q067", (212, 50)), ("q068", (150, 62)), ("q069", (12, 134)), ("q070", (274, 222)), ("q071", (278, 152))):
        # DRAGONS (créateur 02/12) : Varkharys doit être vaincu avant l'épreuve du volcan
        A.quest(src_mission(qid, ["odran"], kill_at={0: at}), extra_dispo=[{"quest": "dr_varkharys", "st": "done"}] if qid == "q070" else None)
        if qid == "q069": dragon_quest(A, "varkharys", after="q069")
        if qid == "q071": dragon_quest(A, "neragor", after="q071")
    A.dlg("a15_gardien", [("Un gardien", "Tu as trouvé le passage. Il te reste à comprendre pourquoi tu voulais le franchir.")], auteur="bible")
    A.finale(dict(src_mission("q072", ["odran"], kill_at={1: (12, 294)}), etapes=[
        place("n_dragons", "Atteindre le seuil du Monde des Dragons", dialogue="a15_gardien"),
        kill(["dragon_seuil"], 1, "Affronter le gardien ultime du seuil", at=(12, 294)),
        talk("odran", dit="Je t'ai conduit jusqu'ici. Je ne peux pas choisir ce que tu feras de ce que tu vas apprendre.", texte="Revenir voir Maître Odran")]), niveau=90,
        extra_dispo=[{"quest": "dr_neragor", "st": "done"}])
    return A


def arc16():
    """Le Monde des Dragons n'existe pas encore comme région : l'arc se joue en séquences au seuil (Hurlevents)."""
    A = Arc(16, "Le Monde des Dragons")
    S = (12, 294)
    D = "Un dragon archiviste"
    A.dlg("a16_regard", [("Narration", "Au-delà du seuil : un territoire vaste, habité, organisé. Des routes aériennes, des nids, des lieux de rassemblement."),
                         ("Maître Odran", "Je reconnais certains signes. Je n'ai jamais parcouru tout ce monde.")], fonction="Bible 16.01-16.04.")
    A.dlg("a16_silence", [("Un dragon du silence", "Nous ne parlerons pas du passé. Certaines archives sont dangereuses."),
                          ("Un dragon du silence", "Tu as défendu nos couvées. Nous partagerons une partie de nos récits. Pas les plus sensibles.")], fonction="Bible 16.11-16.15.")
    A.dlg("a16_memoire", [(D, "Nous avons vécu plus longtemps que vos royaumes. Cela ne signifie pas que nous avons tout compris."),
                          (D, "Plusieurs chants racontent le même événement. Ils ne s'accordent pas sur les intentions des puissances anciennes."),
                          (D, "Il manque une partie de ce texte. Nous savons qu'elle manque. Nous ne savons pas pourquoi.")], auteur="bible", fonction="Réplique repère du dragon archiviste (bible) et 16.16-16.20.")
    A.dlg("a16_revelation", [("Un dragon de la révélation", "Le silence nous a coûté des proches. Il est une autre forme de domination. Il faut tout révéler."),
                             {"choix": [("Une diffusion progressive, avec les limites de chaque document", [{"choose": "a16_diffusion", "v": "progressive"}]), ("Tout révéler maintenant", [{"choose": "a16_diffusion", "v": "totale"}])]}], fonction="Bible 16.21-16.25.")
    A.dlg("a16_aether_nyx", [(D, "« Azhar — prisonnier d'Aether, libéré par Nyx. » Prisonnier… ce mot décrit-il une condamnation, ou une fonction ?"),
                             (D, "Certains d'entre nous ont été protégés par ce qu'on attribue à Aether. D'autres en ont souffert."),
                             ("Un dragon", "Un souffle de Nyx sous un village ne prouve pas une intention. Ta brume de Brumeval ne prouve rien d'autre qu'un souffle."),
                             ("Narration", "Le journal garde les deux lectures. Aucune n'est encore choisie.")], fonction="Bible 16.31-16.40 ; lampe d'Azhar (jeu3d).")
    A.dlg("a16_couronne", [(D, "Symbole, instrument, mémoire, ou autre chose : nous ne nous accordons pas sur la Couronne d'Aube."),
                           ("Narration", "Un fragment réagit à certaines vibrations. Cela ne prouve pas qu'il contrôle les sceaux."),
                           {"choix": [("Ne pas assembler les fragments sans comprendre les risques", [{"choose": "a16_fragments", "v": "attendre"}])]}], fonction="Bible 16.41-16.45.")
    A.dlg("a16_gardiens", [(D, "Les archives parlent des Quatre Gardiens des Sceaux noirs. Et des Veilleurs. Ce ne sont pas les mêmes mots."),
                           ("Narration", "Sceau reçu, porté, fondu, cousu, riveté, conservé dans la cire : Zahrak, Kragh, Mère Grisebrume, Ignaroth et d'autres. Tu prépares un dossier de comparaison."),
                           (D, "Une partie des archives est perdue. Je ne comblerai pas les lacunes par intuition.")], fonction="Bible 16.46-16.50.")
    A.dlg("a16_division", [("Un compagnon", "Si toutes nos certitudes tombent aujourd'hui, promets-moi au moins de ne pas remplacer les anciennes par de nouvelles sans preuve."),
                           ("Maître Odran", "Je t'ai préparé à traverser les épreuves. Pas à choisir à ta place."),
                           {"choix": [("Détruire les sceaux", [{"choose": "a16_sceaux", "v": "detruire"}]), ("Les conserver", [{"choose": "a16_sceaux", "v": "conserver"}]), ("Les étudier", [{"choose": "a16_sceaux", "v": "etudier"}]), ("Les répartir", [{"choose": "a16_sceaux", "v": "repartir"}])]}],
          auteur="bible", fonction="Réplique repère d'un compagnon (bible) ; 16.51-16.55.")
    A.dlg("a16_lieu", [("Narration", "Le lieu de mémoire. La fresque des deux puissances qui tendent les mains au-dessus d'un monde en formation, la même qu'au Temple Enfoui."),
                       ("Narration", "Les chants, les inscriptions et les témoignages se répondent, et se contredisent. Une vérité complète est proche."),
                       ("Narration", "Le lieu s'arrête avant l'explication décisive.")], fonction="Bible 16.56-16.60.")
    # N4 : l'arc se joue dans la région « Monde des Dragons » (au-delà du portail du seuil de Hurlevents).
    Y = "Ysgarath, l'Ancien des cimes"
    GT, SIL, ARC, REV = "Gardien du territoire", "Un dragon du silence", "Un dragon archiviste", "Un dragon de la révélation"
    L = dict(arrivee=(-212, 295), pierres=(-236, 281), nids=(-286, 267), chants=(-252, 263), aire=(-254, 326), passage=(-309, 298), memoire=(-298, 329))
    A.dlg("a16_ysgarath", [(Y, "Tu es venu jusqu'ici. Deux de mes frères ont repris leurs esprits : je l'ai senti, comme on sent revenir une saison."),
                           (Y, "Le troisième brise encore le ciel d'Aether. Mais d'abord, apprends nos lois. Ici, on ne te jugera pas sur tes paroles.")],
          fonction="N4 : retour d'Ysgarath dans le Monde des Dragons ; texte claude.")
    A.dlg("a16_regles", [(GT, "Annonce ta présence. Ne touche pas aux pierres marquées. Tiens-toi loin des nids."),
                         ("Joueur", "Je suis venu avec Maître Odran, à l'invitation d'Ysgarath."),
                         (GT, "Ce droit de passage est limité, et révocable si tes actes contredisent tes engagements.")],
          fonction="Bible 16.06-16.10 (lois du territoire) ; texte claude.")
    A.dlg("a16_creature_choix", [("Narration", "Dans la gorge, une créature ancienne dort en travers du passage. Ses périodes de repos, ses marques de territoire : tout indique qu'elle est là depuis toujours."),
                                 (ARC, "Nous ne l'avons jamais tuée. Elle maintient peut-être un équilibre que nous ne comprenons pas."),
                                 {"choix": [("La détourner", [{"choose": "a16_creature", "v": "detourner"}]), ("L'apaiser", [{"choose": "a16_creature", "v": "apaiser"}]), ("La combattre", [{"choose": "a16_creature", "v": "combattre"}])]}],
          fonction="Bible 16.26-16.30 ; mêmes trois issues qu'avant (clé a16_creature).")
    DON = ["odran", Y]
    A.quest({"id": "a16_seuil", "titre": "Le premier regard", "donneur": DON, "offre": "", "etapes": [
        go(*L["arrivee"], "Franchir le seuil (portail de Hurlevents)", dialogue="a16_regard", r=6),
        talk(Y, dialogue="a16_ysgarath", texte="Retrouver Ysgarath"),
        talk(GT, dialogue="a16_regles", texte="Apprendre les lois du territoire auprès du Gardien")]}, niveau=90)
    dragon_quest(A, "tharzul", after="a16_seuil")
    A.quest({"id": "a16_clans", "titre": "Les trois clans", "donneur": DON, "offre": "", "etapes": [
        kill(["harpie_tempete"], 3, "Défendre les nids du clan du silence", at=L["nids"]),
        talk(SIL, dialogue="a16_silence", texte="Écouter les dragons du silence"),
        talk(ARC, dialogue="a16_memoire", texte="Écouter les dragons de mémoire, dans la Salle des chants"),
        talk(REV, dialogue="a16_revelation", texte="Écouter les dragons de la révélation, sur leur aire")]}, niveau=90, extra_dispo=[{"quest": "dr_tharzul", "st": "done"}])
    A.quest({"id": "a16_creature", "titre": "La créature du passage ancien", "donneur": DON, "offre": "", "etapes": [
        go(*L["passage"], "Observer la créature du passage ancien", dialogue="a16_creature_choix", r=5)]}, niveau=90)
    A.quest({"id": "a16_memoires", "titre": "Mémoires d'Aether, de Nyx et de la Couronne", "donneur": DON, "offre": "", "etapes": [
        talk(ARC, dialogue="a16_aether_nyx", texte="Confronter les archives sur Aether et Nyx"),
        go(*L["pierres"], "Comparer les représentations de la Couronne, près des pierres marquées", dialogue="a16_couronne", r=6),
        talk(SIL, dialogue="a16_gardiens", texte="Classer les témoignages des porteurs de sceaux avec le clan du silence")]}, niveau=90)
    A.finale({"id": "a16_lieu", "titre": "Le lieu de mémoire", "donneur": DON, "offre": "", "etapes": [
        go(*L["aire"], "Débattre avec les compagnons", dialogue="a16_division", r=6), go(*L["memoire"], "Entrer dans le lieu de mémoire", dialogue="a16_lieu", r=6)]}, niveau=90)
    return A


def arc17():
    A = Arc(17, "Le Premier Souffle")
    S = (12, 294)
    A.dlg("a17_seuil", [("Narration", "Les témoins ne racontent pas la même histoire. Les archives se confirment, se contredisent, ont été altérées."),
                        ("Édran, archiviste", "Je garde les divergences. Les lisser serait mentir."),
                        ("Maître Odran", "Voici ce que je sais. Et voici, plus long, ce que j'ignore.")], fonction="Bible 17.01-17.05.")
    A.dlg("a17_souffle", [("Narration", "Des représentations antérieures aux royaumes. Deux forces au-dessus d'un monde en formation ; leur disposition change selon les copies."),
                          ("Narration", "Naissance, rupture, éveil, première séparation : les traditions ne s'accordent pas."),
                          ("Narration", "Une lecture se dessine : le Premier Souffle pourrait être le premier moment où l'existence devient différenciée. Aucune force ne peut se dire propriétaire de toute existence."),
                          ("Narration", "L'origine absolue reste inconnue.")], fonction="Bible 17.06-17.10 (proposition validée selon la Bible ; l'origine absolue reste À ARBITRER).")
    A.dlg("a17_deux", [("Narration", "Aether : ce qui demeure. Les formes, les liens, la continuité. Ce qui protège, et qui peut figer l'injuste."),
                       ("Narration", "Nyx : ce qui se transforme. La rupture des limites, la libération d'un état imposé. Ce qui ouvre, et qui peut détruire."),
                       ("Narration", "Aucun camp n'est pur. La parole d'Azhar reste un témoignage. Ce que sont vraiment Aether et Nyx, personne ne le dit.")], fonction="Bible 17.11-17.15 (nature ontologique À ARBITRER).")
    A.dlg("a17_couronne", [("Narration", "Les fragments sont comparés à leurs représentations. Ressemblance n'est pas identité."),
                           ("Bérick, marchand ambulant", "Ce médaillon… je ne savais pas qu'il comptait autant. Je l'ai seulement gardé."),
                           ("Narration", "La Couronne d'Aube pourrait être une mémoire, pas un sceptre : un lien entre peuples et lignées. Sa fonction exacte reste inconnue.")], fonction="Bible 17.16-17.20 ; le médaillon suit le choix de Q058.")
    A.dlg("a17_sceaux", [("Narration", "Zahrak, Kragh, Mère Grisebrume, Ignaroth, Morne : les sceaux ont eu des conséquences concrètes sur des peuples et des territoires."),
                         ("Narration", "Les Gardiens auraient gardé les sceaux ; les Veilleurs, observé et averti. Deux groupes distincts."),
                         ("Narration", "Maintenir un sceau protège et enferme. Le détruire libère et expose.")], fonction="Bible 17.21-17.25 (fonction première des sceaux À ARBITRER).")
    A.dlg("a17_oui", [("Narration", "« Je n'étais… que le premier… à dire oui… »"),
                      ("Narration", "Malvorak aurait accepté une solution proposée par un intermédiaire ancien, au milieu d'une crise. L'ordre promis a coûté la liberté d'autres êtres."),
                      ("Narration", "Il reste responsable d'avoir dit oui. Il n'est pas le seul. Qui lui a posé la question, personne ne peut le dire.")], fonction="Bible 17.26-17.30 (identité de l'intermédiaire À ARBITRER).")
    A.dlg("a17_aldaran", [("Narration", "Certains accusent Aldaran d'avoir provoqué la catastrophe ; d'autres disent qu'il a voulu empêcher une injustice."),
                          ("Kaelor, chevalier repenti", "J'étais là. Je n'ai vu qu'un morceau. Ne me prends pas pour un juge.")], fonction="Bible 17.31-17.35 (chaîne causale À ARBITRER).")
    A.dlg("a17_sans_nom", [("Narration", "Un nom gratté partout. L'effacement est prouvé ; pas l'identité."),
                           ("Narration", "« Le Sans-Nom m'a demandé l'avenir. Je le lui ai donné. » La parole de l'Oracle ne suffit pas à le reconnaître."),
                           ("Narration", "Le Sans-Nom pourrait représenter un premier refus : celui de laisser une seule autorité décider du monde. Ce n'est qu'une hypothèse.")], fonction="Bible 17.36-17.40 (identité À ARBITRER).")
    A.dlg("a17_veille", [("Narration", "Les mécanismes anciens réagissent. Chaque région le manifeste à sa façon. Les alliés ne partagent pas le même diagnostic."),
                         ("Narration", "La menace n'a pas un visage : c'est l'accumulation des déséquilibres. Repousser la décision ne fera rien disparaître.")], fonction="Bible 17.41-17.45.")
    A.dlg("a17_choix", [("Narration", "La manifestation est arrêtée. Le système, lui, attend une décision."),
                        ("Narration", "Restaurer un ordre centralisé. Détruire les mécanismes anciens. Préserver un équilibre réparti. Chacune répond à une peur et à un espoir légitimes."),
                        ("Narration", "Personne ne peut décider à ta place."),
                        {"choix": [("Restaurer l'ordre centralisé", [{"choose": "voie_finale", "v": "ordre"}]),
                                   ("Détruire les mécanismes", [{"choose": "voie_finale", "v": "destruction"}]),
                                   ("Préserver un équilibre réparti", [{"choose": "voie_finale", "v": "equilibre"}])]}], fonction="Bible 17.51-17.55.")
    A.dlg("a17_fin_ordre", [("Narration", "Les phénomènes sont contenus vite. Les grandes décisions reviennent à une autorité supérieure. Certains compagnons respirent ; d'autres y voient une domination qui revient.")], fonction="Bible 17.52 et 17.56-17.58.")
    A.dlg("a17_fin_destruction", [("Narration", "Les contraintes anciennes tombent. Des êtres choisissent enfin leur avenir. Des protections disparaissent, et des régions affrontent ce qu'elles ne savent pas encore gérer.")], fonction="Bible 17.53 et 17.56-17.58.")
    A.dlg("a17_fin_equilibre", [("Narration", "Les décisions reviennent aux peuples. Rien n'est harmonieux d'office : il faudra négocier, réparer, se disputer, et tenir ensemble.")], fonction="Bible 17.54 et 17.56-17.58.")
    A.dlg("a17_brumeval", [("Ancien Théobald", "Tu es revenu."),
                           ("Liora, herboriste", "Les plantes de la source ont repoussé. Pas toutes."),
                           ("Édran, archiviste", "J'ai gardé une page blanche. Elle n'est pas pour moi."),
                           ("Narration", "Le monde n'avait pas besoin d'un maître pour lui donner un avenir. Il avait besoin que chacun puisse enfin choisir le sien.")], fonction="Bible 17.59-17.60 ; dernière phrase (bible).")
    A.quest({"id": "a17_verite", "titre": "Le seuil de la vérité", "donneur": ["odran"], "offre": "", "etapes": [
        go(*S, "Réunir les témoins au seuil", dialogue="a17_seuil", r=8),
        place("p_fresque", "Contempler la fresque des deux puissances, au Temple Enfoui", dialogue="a17_souffle"),
        place("p_lampe", "Relire la lampe d'Azhar", dialogue="a17_deux")]}, niveau=90)
    A.quest({"id": "a17_preuves", "titre": "La Couronne, les sceaux et le premier oui", "donneur": ["odran"], "offre": "", "etapes": [
        place("p_couronne", "Comparer les fragments à l'éclat de la Couronne", dialogue="a17_couronne"),
        place("p_autel_nyx", "Revenir à l'autel renversé", dialogue="a17_sceaux"),
        place("p_banniere", "Revenir à la Citadelle", dialogue="a17_oui"),
        go(240, 108, "Retrouver Kaelor", dialogue="a17_aldaran", r=6),
        place("p_crypte", "Descendre à la crypte du dernier bastion", dialogue="a17_sans_nom")]}, niveau=90)
    A.quest({"id": "a17_combat", "titre": "La dernière menace", "donneur": ["odran"], "offre": "", "etapes": [
        go(246, 400, "Rejoindre les alliés aux Terres Corrompues", dialogue="a17_veille", r=10),
        kill(["horreur"], 3, "Première phase : tenir", at=(250, 404)),
        kill(["cultiste_nyx"], 3, "Deuxième phase : s'adapter", at=(256, 410)),
        kill(["loup_corrompu"], 3, "Troisième phase : choisir ses appuis", at=(262, 414))]}, niveau=90)
    A.quest({"id": "a17_choix", "titre": "Le choix du monde", "donneur": ["odran"], "offre": "", "etapes": [go(262, 414, "Décider de l'avenir du système", dialogue="a17_choix", r=12)]}, niveau=90)
    A.finale({"id": "a17_retour", "titre": "Le dernier souffle", "donneur": ["odran"], "offre": "", "etapes": [go(48, 58, "Revenir à Brumeval", dialogue="a17_brumeval", r=14)],
              "fin_effets": [{"set": "saga_conclue"}]}, niveau=90)
    for v in ("ordre", "destruction", "equilibre"):
        A.event("a17_ev_" + v, {"all": [{"quest": "a17_choix", "st": "done"}, {"choice": "voie_finale", "is": v}]}, [{"fondu": 1.5}, {"dialogue": "a17_fin_" + v}], source="Bible 17.56-17.58")
    return A


ARCS = [arc12, arc13, arc14, arc15, arc16, arc17]
