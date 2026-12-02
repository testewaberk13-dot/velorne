"""Arcs 2 à 6 (Bible scénaristique). Répliques « bible » : mot pour mot ; « claude » : à relire."""
from narr_dsl import *

NADIR, ZAIRA, HAKIM, ORAZ, TAREK, BERICK = "Nadir, chef caravanier", "Zaïra la marchande", "Hakim le forgeron", "Oraz, dresseur de bêtes", "Tarek, garde caravanier", "Bérick, marchand ambulant"


def arc02():
    A = Arc(2, "Les sables qui se souviennent")
    A.dlg("a2_paquet", [
        ("Édran, archiviste", "Ce ne sont que des copies. L'original reste ici : un registre ne voyage pas, il témoigne."),
        ("Édran, archiviste", "Compare les pages avec ce que tu verras là-bas. Jamais interprétées trop vite. Promets-le-moi."),
        ("Joueur", "Promis."),
        ("Édran, archiviste", "Alors va. Et écris-moi ce que tu as vu, pas ce que tu as entendu dire.")],
        fonction="Bible 2.03 — Le paquet d'Édran.", fin=[{"set": "a2_paquet_edran"}])
    A.dlg("a2_nadir", [
        (NADIR, "Je connais le désert. Ça ne veut pas dire que je le commande. Si je te dis de t'arrêter, regarde d'abord le sol."),
        ("Joueur", "Combien de jours jusqu'à Arkhan ?"),
        (NADIR, "Autant que le vent voudra. Je ne promets pas d'arriver vite. Je promets d'arriver.")],
        fonction="Bible 2.07 — Nadir, le guide ; réplique repère (bible).", auteur="bible")
    A.quest({"id": "a2_route", "titre": "La route d'Arkhan", "donneur": ["edran"], "offre": "", "etapes": [
        talk("edran", dialogue="a2_paquet", texte="Recevoir le paquet d'Édran"),
        go(113, 38, "Rejoindre la caravane de Nadir, au camp d'Arkhan", dialogue="a2_nadir", r=6)],
        "fin_effets": [{"log": "La caravane de Nadir accepte de te guider. Rien n'est promis, sauf d'arriver.", "kind": "histoire"}]},
        dialogue_offre="", niveau=6)
    A.quetes[-1]["dialogue_offre"] = A.dlg("a2_route_offre", [
        ("Édran, archiviste", "Tu pars vers Arkhan ? Attends. J'ai préparé quelque chose pour toi."),
        {"choix": [("Je t'écoute.", [{"quest_start": "a2_route"}]), ("Plus tard.", [])]}], unique=False)

    A.dlg("a2_zaira_eau", [
        (ZAIRA, "Une outre vide, c'est un problème. Une règle injuste, c'est un problème qui se répète. Aide-moi à éviter les deux.")], auteur="bible",
        fonction="Bible, réplique repère de Zaïra.")
    A.quest({"id": "a2_outres", "titre": "Les outres perdues", "donneur": [NADIR], "offre": "Des pillards ont crevé nos outres et emporté le reste près de la caravane ensablée. Sans eau, personne ne repart. Ramène ce que tu peux.", "etapes": [
        kill(["pillard"], 3, "Chasser les pillards de la caravane ensablée", at=(132, 30)),
        place("p_caravane", "Récupérer les trois outres dispersées"),
        talk(ZAIRA, dialogue="a2_zaira_eau", texte="Rapporter les outres à Zaïra"),
        choice(ZAIRA, "a2_eau", "Trois outres. À qui vont-elles ?", [
            ["À la caravane de Nadir", "caravane", "Les voyageurs boiront ce soir. Les habitants s'en souviendront aussi."],
            ["Aux habitants du camp", "habitants", "Les familles ont soif depuis trois jours. La caravane devra rationner."],
            ["À Zaïra, pour une distribution contrôlée", "zaira", "« Une règle, pas un cadeau. » Zaïra note chaque gorgée."]])],
        "fin_effets": [{"do": "reward", "arg": {"gold": 120, "xp": 300}}], "source": "Bible A2-01 (mission) ; récompense : PROPOSITION"}, niveau=7)

    A.dlg("a2_hakim", [
        (HAKIM, "Je peux te dire comment elle a été gravée. Je ne peux pas te dire qui l'a tenue. Ce sont deux questions différentes.")], auteur="bible")
    A.quest({"id": "a2_borne", "titre": "La borne renversée", "donneur": [TAREK], "offre": "Une borne de la route a été retournée. Le vent ne retourne pas une pierre de ce poids. Va voir.", "etapes": [
        go(124, 41, "Examiner la borne renversée", trouve="La borne a été déplacée avec des outils : les marques sont nettes. Dessous, une petite plaque porte un motif incomplet : un cercle brisé."),
        talk(HAKIM, dialogue="a2_hakim", texte="Montrer la plaque à Hakim")],
        "fin_effets": [{"set": "indice_plaque_borne"}, {"log": "Une plaque au cercle brisé sous la borne d'Arkhan. Le motif rappelle Brumeval ; rien ne prouve une même main.", "kind": "indice"}],
        "source": "Bible A2-02"}, niveau=7)

    A.quest({"id": "a2_puits", "titre": "Le fond du puits et la salle des jarres", "donneur": [NADIR], "offre": "Le puits du sud a le fond humide mais on ne l'atteint plus. Il nous faut savoir pourquoi l'eau baisse.", "etapes": [
        go(142, 50, "Descendre au fond du puits asséché", trouve="Un coffret de mesures et des outils rouillés : le niveau de l'eau a baissé peu à peu, des années durant. Rien n'en dit la cause."),
        kill(["serpent_sable"], 4, "Traverser la réserve souterraine (salle des jarres)", at=(160, 24)),
        choice(NADIR, "a2_butin", "Dans la réserve, un objet rare porte encore le nom de son propriétaire. Qu'en fais-tu ?", [
            ["Le garder", "garder", "Nadir ne dit rien. Il le note, pourtant."],
            ["Le remettre à la communauté", "communaute", "Zaïra le place dans la réserve commune."],
            ["Le rendre à son propriétaire", "proprietaire", "Une vieille caravanière le serre contre elle sans un mot."]])],
        "fin_effets": [{"do": "reward", "arg": {"gold": 150, "xp": 350}}], "source": "Bible A2-03 et A2-04"}, niveau=8)

    A.quest({"id": "a2_bete", "titre": "La bête des dunes rouges", "donneur": [ORAZ], "offre": "Une bête des dunes rouges suit les caravanes et change de profondeur dès qu'on la frappe. Je veux savoir ce qu'elle est avant qu'on la tue.", "etapes": [
        kill(["guerrier_sable"], 1, "Affronter la bête des dunes rouges (forme provisoire : modèle à créer)", at=(150, 60)),
        choice(ORAZ, "a2_bete", "La bête est tombée. Les voyageurs veulent ses plaques ; d'autres disent qu'elle gardait son territoire.", [
            ["Prélever les plaques pour l'équipement", "plaques", "Hakim saura en faire quelque chose."],
            ["Laisser le corps aux dunes", "laisser", "Oraz hoche la tête : « Le désert reprendra ce qui est à lui. »"]])],
        "fin_effets": [{"do": "reward", "arg": {"xp": 400}}], "source": "Bible A2-05 (chasse facultative) ; la créature est une PROPOSITION de la Bible, représentée par un ennemi existant"},
        principale=False, niveau=9)

    A.dlg("a2_oraz", [
        (ORAZ, "Tu as des fragments. Ne les transforme pas en verdict parce que tu veux une réponse.")], auteur="bible")
    A.quest({"id": "a2_itineraires", "titre": "Les trois itinéraires", "donneur": [ZAIRA], "offre": "Plusieurs convois ont disparu, sur des routes différentes. Je ne te parle pas de malédiction : je te demande une enquête qu'on puisse vérifier.", "etapes": [
        go(132, 30, "Première route : la caravane ensablée", trouve="Des caisses de fouille, vides. Les traces partent vers le nord."),
        go(170, 12, "Deuxième route : la piste du nord", trouve="Un campement de prospecteurs vide, outils rangés. Le départ semble organisé : aucune trace de lutte."),
        go(108, 60, "Troisième route : les relevés du sud", trouve="Des relevés topographiques : on cherchait un accès sous les dunes. Une page manque, arrachée proprement."),
        talk(ORAZ, dialogue="a2_oraz", texte="Confronter Oraz")],
        "fin_effets": [{"set": "a2_point_commun"}, {"log": "Les convois disparus transportaient tous du matériel de fouille.", "kind": "indice"}], "source": "Bible A2-06"}, niveau=9)

    A.quest({"id": "a2_chambre", "titre": "La chambre enfouie", "donneur": [TAREK], "offre": "J'ai retrouvé la page manquante dans un abri de patrouille. Quelqu'un l'avait cachée pour la protéger. Elle montre un ancien ouvrage sous les dunes.", "etapes": [
        go(170, 45, "Descendre dans la chambre enfouie", trouve="Des outils de relevé, une fresque trop érodée pour dire qui elle montre, et sur une pièce rapportée, un cercle brisé. Tu fais copier la fresque plutôt que de l'emporter."),
        choice(TAREK, "a2_masque", "Une silhouette masquée arrache la plaque et s'enfuit par les toits du relais. Que fais-tu ?", [
            ["Poursuivre", "poursuivre", "Elle t'échappe. Tu gardes un lambeau de cape grise."],
            ["Protéger le témoin", "temoin", "Le témoin est sauf. Il a vu une main gantée, rien de plus."],
            ["Sécuriser la plaque restante", "plaque", "La moitié de la plaque est sauvée. L'autre est partie."]])],
        "fin_effets": [{"log": "Quelqu'un a voulu récupérer un relevé précis. Rien ne prouve un chef unique.", "kind": "indice"}], "source": "Bible A2-07 ; l'adversaire masqué reste non identifié (Bible 2.55)"}, niveau=10)

    A.dlg("a2_nadir_blesse", [
        (NADIR, "Ce n'est rien. J'ai couvert un enfant, c'est tout."),
        (NADIR, "J'ai déjà mal conduit une expédition. Je ne cherche pas à me faire pardonner. J'ai appris à reconnaître mes limites. Aujourd'hui, elles saignent un peu.")],
        fonction="Bible 2.22 et 2.59 — l'erreur de Nadir, sa blessure.")
    A.quest(dict(src_saga("desert", [NADIR]), etapes=[kill(["boss_sultan"], 1, "Vaincre le sultan Zahrak, au palais en ruines"), talk(NADIR, dialogue="a2_nadir_blesse", texte="Revenir auprès de Nadir")]), niveau=10)
    A.quest(src_mission("q063", [BERICK], kill_at={0: (128, 50)}), principale=False, extra_dispo=[{"quest": "q058", "st": "done"}])

    A.dlg("a2_reserves", [
        (ZAIRA, "Gouverner une ressource rare, c'est souvent choisir qui sera déçu. Ne fais pas de moi un mentor infaillible : je me trompe aussi."),
        (TAREK, "Une caravane de matériel a été vue vers les cols de Givrenuit. Même caisses. Même silence."),
        ("Joueur", "Alors c'est là que je vais."),
        (TAREK, "Prends une copie des relevés. L'original reste à Arkhan : ce sont leurs archives, pas les nôtres.")],
        fonction="Bible 2.61 à 2.66 — réserves communes, départ, route vers Givrenuit.")
    A.finale({"id": "a2_reserves", "titre": "Les réserves communes", "donneur": [ZAIRA], "offre": "La réserve d'urgence doit être organisée. Ta décision sur l'eau compte encore.", "etapes": [
        talk(ZAIRA, dialogue="a2_reserves", texte="Organiser la réserve commune avec Zaïra")],
        "fin_effets": [{"log": "Arkhan n'a pas livré de réponse cosmique : il t'a appris à enquêter, négocier, voyager.", "kind": "histoire"}], "source": "Bible A2-08"}, niveau=10)
    A.repliques("a2_zaira_choix_zaira", [ZAIRA], ["Chaque gorgée est notée. Personne ne m'aime pour ça. Personne ne meurt de soif non plus."], {"choice": "a2_eau", "is": "zaira"})
    A.repliques("a2_nadir_apres", [NADIR], ["La route est longue jusqu'aux cols. Regarde le sol avant de regarder l'horizon."], {"flag": "arc02_termine"})
    return A


ORELIA, TAVIK, BRUME, YRSA = "Orélia, veilleuse des cimes", "Tavik le colporteur", "Sœur Brume", "Yrsa, dresseuse de lynx"


def arc03():
    A = Arc(3, "Le col des serments")
    A.dlg("a3_orelia", [
        (ORELIA, "Montre-moi tes chaussures. Tes cordes. Ton arme. Ta réputation ne m'intéresse pas : la montagne ne la lira pas."),
        (ORELIA, "La montagne ne se soucie pas de ton courage. Elle vérifie seulement si tu as préparé tes appuis.")],
        fonction="Bible 3.03 et réplique repère d'Orélia.", auteur="bible")
    A.quest({"id": "a3_relais", "titre": "Le relais des cols", "donneur": [ORELIA], "offre": "Tu viens d'Arkhan avec des questions sur des caisses ? D'abord, aide le relais : ses volets ne tiendront pas la nuit.", "etapes": [
        go(210, 40, "Réparer les volets du relais", trouve="Les volets tiennent. Le relais te laisse une place près du feu."),
        talk(ORELIA, dialogue="a3_orelia", texte="Laisser Orélia juger tes préparatifs")]}, niveau=11)
    A.quest({"id": "a3_cordes", "titre": "Les cordes gelées", "donneur": [YRSA], "offre": "Le sentier est fermé depuis la chute de pierres. Si tu veux passer, récupère les cordes prises dans la corniche et ancre-les.", "etapes": [
        go(230, 22, "Récupérer les cordes de la corniche", trouve="Tu ancres les pitons entre deux rafales. Les cordes tiennent."),
        kill(["loup_neiges"], 3, "Repousser les loups attirés par le bruit", at=(232, 24)),
        choice(ORELIA, "a3_ravin", "Une passerelle cède : deux membres du groupe sont séparés. Quel côté sécuriser d'abord ?", [
            ["Le blessé au fond du ravin", "blesse", "Tu descends à la corde. Il vivra. L'autre côté a eu froid, longtemps."],
            ["Le groupe resté en haut", "groupe", "Le groupe est sauf. Le blessé t'en voudra un peu ; il vivra aussi."]])],
        "source": "Bible A3-01, 3.10-3.12"}, niveau=11)
    A.dlg("a3_tavik", [
        (TAVIK, "J'ai couru parce que j'ai cru entendre quelqu'un appeler. Je ne veux plus qu'un autre coureur arrive trop tard.")], auteur="bible")
    A.quest({"id": "a3_signaux", "titre": "Les pierres déplacées et le faux signal", "donneur": [TAVIK], "offre": "La cloche a sonné à une heure impossible. Et les cairns ne sont plus à leur place. Quelqu'un joue avec nos signaux.", "etapes": [
        place("p_cairn", "Comparer les cairns du col", trouve="Certains cairns sont naturels. D'autres ont été déplacés récemment, avec des outils."),
        kill(["squelette_gele"], 3, "Défendre les vivres pendant le faux signal", at=(238, 34)),
        talk(TAVIK, dialogue="a3_tavik", texte="Parler à Tavik")],
        "fin_effets": [{"log": "Des assaillants payés pour détourner les patrouilles. Le commanditaire n'est pas nommé.", "kind": "indice"}], "source": "Bible A3-02, 3.17-3.20"}, niveau=12)
    A.dlg("a3_brume", [
        (BRUME, "Soigner quelqu'un ne signifie pas approuver ce qu'il a fait. Cela signifie qu'il est encore vivant.")], auteur="bible")
    A.quest({"id": "a3_vivres", "titre": "Les vivres disparus", "donneur": [BRUME], "offre": "Les vivres volés sont dans une cavité au-dessus du refuge. Ramène ce qui n'a pas gelé. Et l'assaillant blessé, ramène-le aussi.", "etapes": [
        go(250, 45, "Fouiller la cavité", trouve="Une partie des vivres a gelé. Le reste est récupérable."),
        talk(BRUME, dialogue="a3_brume", texte="Revenir auprès de Sœur Brume"),
        choice(ORELIA, "a3_vivres", "Les vivres retrouvés ne suffisent pas pour tout le monde.", [
            ["Au refuge", "refuge", "Le refuge tiendra l'hiver."], ["À la patrouille", "patrouille", "La patrouille repart dès l'aube."],
            ["Aux voyageurs bloqués", "voyageurs", "Les voyageurs peuvent attendre l'ouverture du col."]])], "source": "Bible A3-03"}, niveau=12)
    A.quest({"id": "a3_brisecrete", "titre": "La chasse au Brise-crête", "donneur": [ORELIA], "offre": "Des traces gigantesques près d'un nid abandonné. Les chasseurs ne s'accordent pas sur la bête.", "etapes": [
        kill(["ogre_glace"], 1, "Affronter le Brise-crête sur les corniches (forme provisoire : modèle à créer)", at=(256, 50)),
        choice(ORELIA, "a3_brisecrete", "Blessée, la bête protège son nid. Que fais-tu ?", [
            ["L'achever", "achever", "Les chasseurs se taisent. Le col est sûr."], ["La repousser loin du col", "repousser", "Orélia note l'endroit sur sa carte : « On saura où ne pas passer. »"]])],
        "source": "Bible A3-04 (PROPOSITION de monstre, représenté par un ennemi existant)"}, principale=False, niveau=13)
    A.quest(dict(src_saga("neige", [ORELIA])), niveau=14)
    A.dlg("a3_registre", [
        (ORELIA, "Le registre des passages : plusieurs convois avec des outils de fouille et des caisses scellées."),
        (ORELIA, "Une ligne dit « Grisebrume ». Une direction. Pas une explication."),
        (TAVIK, "Brûlons-le. Ce registre attirera une autre attaque."),
        (ORELIA, "Non. On le garde."),
        {"choix": [("Garder une copie et montrer le registre aux personnes concernées", [{"choose": "a3_registre", "v": "copie"}]),
                   ("Laisser Tavik le brûler", [{"choose": "a3_registre", "v": "brule"}])]}],
        fonction="Bible 3.43-3.46, 3.52.")
    A.finale({"id": "a3_convoi", "titre": "Le convoi enseveli", "donneur": [ORELIA], "offre": "Un chariot coincé dans la neige, sur la route de la descente. Dégage-le avant la tempête.", "etapes": [
        go(220, 60, "Dégager le convoi enseveli", trouve="Les caisses sont vides. Il ne reste qu'une poussière sombre."),
        talk(ORELIA, dialogue="a3_registre", texte="Décider du registre avec Orélia et Tavik")],
        "fin_effets": [{"log": "Le col est rouvert. Destination des convois : Grisebrume.", "kind": "histoire"}], "source": "Bible A3-06"}, niveau=14)
    return A


ODILE, BRIN, GOBO = "Mère Odile, guérisseuse", "Brin l'alchimiste", "Gobo le passeur"


def arc04():
    A = Arc(4, "La brume des dettes")
    A.quest({"id": "a4_lanternes", "titre": "Les lanternes noyées", "donneur": [GOBO], "offre": "Trois lanternes de balisage ont disparu sous l'eau. Sans elles, on se perd. Retrouve leurs supports.", "etapes": [
        go(36, 100, "Chercher le premier support", trouve="Le support a été arraché, pas rongé."),
        go(60, 110, "Chercher le deuxième support", trouve="Même chose : une main, pas l'eau."),
        kill(["lezard_marais"], 3, "Écarter les lézards du troisième support", at=(40, 120))],
        "source": "Bible A4-01"}, niveau=15)
    A.dlg("a4_odile_remede", [
        (ODILE, "Ce remède soulage. Il ne guérit pas. Je ne le présenterai pas comme une guérison."),
        (ODILE, "Celui-ci, je l'ai gardé de ma maîtresse. Sa dernière préparation. Je n'ai jamais osé l'ouvrir.")],
        fonction="Bible 4.11 ; raccord avec le « remède inachevé » de Mère Grisebrume (jeu3d) — PROPOSITION de raccord, à valider.")
    A.quest({"id": "a4_source", "titre": "La source trouble", "donneur": [ODILE], "offre": "Les herbes se raréfient près d'un bras d'eau. Prélève l'eau à trois endroits et rapporte-moi les échantillons.", "etapes": [
        go(25, 95, "Premier prélèvement"), go(55, 125, "Deuxième prélèvement"), go(75, 105, "Troisième prélèvement"),
        talk(ODILE, dialogue="a4_odile_remede", texte="Remettre les échantillons à Mère Odile")],
        "fin_effets": [{"log": "Contamination confirmée. Mère Odile garde un remède incomplet.", "kind": "indice"}], "source": "Bible A4-02"}, niveau=15)
    A.dlg("a4_brin", [
        (BRIN, "Le bois ne ment pas. Mais il ne raconte pas tout non plus. Il faut regarder qui l'a posé et pourquoi.")], auteur="bible")
    A.quest({"id": "a4_pieux", "titre": "Les pieux sous l'eau", "donneur": [BRIN], "offre": "J'ai noté chaque planche remplacée. Certaines l'ont été avant les premières plaintes. Va voir les pieux sous la passerelle, à marée basse.", "etapes": [
        go(48, 115, "Examiner les pieux à marée basse", trouve="Les pieux détournent un courant. Dans une barque abandonnée, des outils de prélèvement et de la cire noire."),
        talk(BRIN, dialogue="a4_brin", texte="Montrer les pieux à Brin")],
        "fin_effets": [{"log": "Cire noire dans la barque sans nom. Indice matériel, pas une preuve d'appartenance.", "kind": "indice"}], "source": "Bible A4-03"}, niveau=16)
    A.dlg("a4_gobo", [
        (GOBO, "Un chemin n'est pas à moi. Mais si tout le monde l'emprunte, demain il n'existera plus.")], auteur="bible")
    A.quest({"id": "a4_veilleur", "titre": "La chasse au Veilleur des vasières", "donneur": [GOBO], "offre": "Une bête cuirassée attaque les pêcheurs dans les roseaux. Je connais un passage pour l'approcher. Ne le montre à personne.", "etapes": [
        talk(GOBO, dialogue="a4_gobo", texte="Écouter Gobo"),
        kill(["ombre_marais"], 1, "Affronter le Veilleur des vasières (forme provisoire : modèle à créer)", at=(70, 128)),
        choice(GOBO, "a4_veilleur", "La bête défendait une zone de ponte.", [["La tuer", "tuer", "Les pêcheurs reprennent la zone. Certaines espèces pulluleront."], ["Détruire ce qui l'attirait et protéger les pêcheurs", "repousser", "La bête s'éloigne. Gobo sourit, pour une fois."]])],
        "source": "Bible A4-04 (PROPOSITION de monstre)"}, principale=False, niveau=16)
    A.dlg("a4_registre", [
        (ODILE, "J'ai voulu éviter la peur. J'ai seulement laissé les autres porter une peur qu'ils ne pouvaient pas comprendre."),
        {"choix": [("Rendre publique la chaîne de livraison, noms des patients protégés", [{"choose": "a4_divulgation", "v": "chaine"}]),
                   ("Tout publier", [{"choose": "a4_divulgation", "v": "tout"}])]}], auteur="bible", fonction="Bible A4-05 et réplique repère de Mère Odile.")
    A.quest({"id": "a4_remedes", "titre": "Le registre des remèdes", "donneur": [ODILE], "offre": "Mon registre de soins. Une livraison a été détournée. Compare les dates, les lieux, les remèdes.", "etapes": [
        go(30, 110, "Comparer le registre dans la cabane de la guérisseuse", trouve="Des pots alignés, la même écriture soignée. Le dernier pot est vide : « pour moi »."),
        talk(ODILE, dialogue="a4_registre", texte="Décider avec Mère Odile")], "source": "Bible A4-05 ; lieu jeu3d « la cabane de la guérisseuse »"}, niveau=17)
    A.quest({"id": "a4_digue", "titre": "L'attaque sur la digue", "donneur": [BRIN], "offre": "Des hommes armés veulent détruire la digue pour effacer les traces. Les ouvriers sont dessus.", "etapes": [
        kill(["revenant"], 4, "Défendre la digue", at=(58, 100)),
        choice(BRIN, "a4_passeur", "Le passeur a transporté les caisses sans connaître leur contenu. Un habitant veut le frapper.", [
            ["L'en empêcher", "proteger", "Le passeur te devra une information. Sa responsabilité reste entière."], ["Le laisser répondre seul devant le village", "village", "Le village décidera. Le passeur ne te regarde plus."]])],
        "source": "Bible 4.28-4.36"}, niveau=17)
    A.quest(dict(src_saga("marais", [ODILE])), niveau=18)
    A.dlg("a4_veille", [
        (ODILE, "Le remède de ma maîtresse… Elle le tenait encore dans sa main. Je comprends maintenant pourquoi je n'osais pas l'ouvrir."),
        (BRIN, "Une caisse vide, une trace de métal fondu. Les livraisons vont vers Cendrefeu."),
        (GOBO, "La brume se lève. Regarde : on voit le cratère d'ici.")], fonction="Bible 4.44-4.51 ; raccord claude avec la chute de Grisebrume.")
    A.finale({"id": "a4_veille", "titre": "Un soir de veille", "donneur": [ODILE], "offre": "Les habitants veillent sur la digue réparée. Viens.", "etapes": [
        go(50, 95, "Rejoindre la veille sur la digue", dialogue="a4_veille")], "source": "Bible 4.44, 4.51"}, niveau=18)
    return A


KAIRA, DORN, PYRA, EMBER = "Kaïra, gardienne de la forge", "Dorn, maître de forge", "Pyra la marchande", "Ember, maître runique"


def arc05():
    A = Arc(5, "Le cœur qui brûle")
    A.quest({"id": "a5_conduite", "titre": "La conduite fendue", "donneur": [KAIRA], "offre": "Tu suis des caisses jusqu'ici ? Commence par ne pas faire exploser mes conduites. Pyra en a une qui fuit.", "etapes": [
        go(125, 100, "Repérer la fissure et installer une dérivation", trouve="La dérivation tient. Pyra note la pression, sans un mot de trop."),
        kill(["salamandre"], 4, "Chasser les salamandres des conduites", at=(130, 110))], "source": "Bible A5-01 ; jeu3d « Salamandres »"}, niveau=19)
    A.quest({"id": "a5_marteau", "titre": "Retrouver le marteau", "donneur": [DORN], "offre": "Un marteau a disparu et la réparation s'est arrêtée. Je n'ai pas le temps de chercher. Toi, si.", "etapes": [
        go(140, 90, "Suivre la suie jusqu'à la galerie abandonnée", trouve="Le marteau est là. Un mineur l'avait emporté pour étayer un abri."),
        choice(DORN, "a5_marteau", "La forge attend le marteau ; l'abri menace de céder.", [["Rendre le marteau à la forge", "forge", "La forge reprend."], ["Sécuriser d'abord l'abri", "abri", "L'abri tient. La forge a perdu une journée."]])],
        "source": "Bible A5-02"}, niveau=19)
    A.quest({"id": "a5_scorie", "titre": "Les traces dans la scorie", "donneur": [KAIRA], "offre": "Les ouvriers parlent d'Ignaroth et d'un sceau fondu. Je ne lancerai pas mes mineurs sur une rumeur. Rapporte-moi une preuve.", "etapes": [
        place("p_enclume", "Examiner l'enclume brisée"),
        kill(["elementaire"], 1, "Affronter le Fendeur de basalte (forme provisoire : modèle à créer)", at=(160, 115))],
        "fin_effets": [{"set": "a5_preuve_ignaroth"}], "source": "Bible A5-03 ; lieu jeu3d « L'enclume brisée »"}, niveau=20)
    A.dlg("a5_dorn", [
        (DORN, "J'ai signé le rapport. Je ne peux pas prétendre que la main qui l'a écrit n'était pas la mienne."),
        {"choix": [("Publier le registre complet", [{"choose": "a5_publier", "v": "complet"}]), ("Remettre les noms aux familles en privé", [{"choose": "a5_publier", "v": "prive"}]), ("Demander une enquête indépendante", [{"choose": "a5_publier", "v": "enquete"}])]}], auteur="bible")
    A.quest({"id": "a5_noms", "titre": "Les noms effacés", "donneur": [PYRA], "offre": "Un vieux registre d'accidents. Des noms rayés. Je veux savoir pourquoi.", "etapes": [
        place("p_coulee", "Comparer les noms aux traces de la coulée pétrifiée"),
        talk(DORN, dialogue="a5_dorn", texte="Confronter Dorn")], "source": "Bible A5-04"}, niveau=20)
    A.dlg("a5_ember", [
        (EMBER, "Si personne ne paie pour ce qu'il a fait, alors c'est nous qui payons encore."),
        ("Joueur", "Arrête. Pas comme ça."),
        (EMBER, "… J'ai préparé une surcharge. Je ne suis pas innocent parce que tu m'as arrêté. Je le sais.")], auteur="bible",
        fonction="Réplique repère (bible) et 5.29. Ember est maître runique dans le jeu : son rôle d'apprenti vengeur suit la Bible (CHOIX n° 94).")
    A.quest({"id": "a5_sabotage", "titre": "Éteindre sans détruire", "donneur": [KAIRA], "offre": "Ember est parti vers la forge avec de quoi la faire sauter. Rattrape-le.", "etapes": [
        talk(EMBER, dialogue="a5_ember", texte="Rattraper Ember"),
        kill(["chauve_ardente"], 4, "Stabiliser la forge pendant la surchauffe", at=(118, 104))], "source": "Bible A5-05"}, niveau=21)
    A.dlg("a5_piece", [
        (PYRA, "Elle a été réparée après avoir été fabriquée. Ce détail compte. Il nous dit qu'elle a vécu plus d'une histoire.")], auteur="bible")
    A.quest({"id": "a5_coeur", "titre": "Le cœur de la conduite", "donneur": [PYRA], "offre": "Une pièce étrangère dérègle la chambre thermique. Il faut l'extraire sans tout faire sauter.", "etapes": [
        kill(["mage_cendre"], 3, "Descendre à la chambre thermique", at=(150, 100)),
        talk(PYRA, dialogue="a5_piece", texte="Montrer la pièce à Pyra")],
        "fin_effets": [{"set": "indice_piece_reparee"}], "source": "Bible A5-06"}, niveau=21)
    A.quest(dict(src_saga("volcan", [KAIRA])), niveau=22)
    A.dlg("a5_route", [
        (KAIRA, "La forge tourne à régime réduit. Les réparations se verront longtemps."),
        (PYRA, "Les carnets de livraison parlent de la côte. Les pièces ont voyagé par la mer. Je garde une copie des relevés.")], fonction="Bible 5.49-5.51.")
    A.finale({"id": "a5_route", "titre": "Vers la Côte des Épaves", "donneur": [KAIRA], "offre": "", "etapes": [talk(KAIRA, dialogue="a5_route", texte="Parler à Kaïra")]}, niveau=22)
    return A


NYMEA, CORVEN, SIRA, NERIA2 = "Nyméa, capitaine du port", "Corven le marin", "Sira la charpentière", "Néria, voyageuse"


def arc06():
    A = Arc(6, "Les épaves n'ont pas oublié")
    A.dlg("a6_nymea", [(NYMEA, "En mer, la bravoure ne remplace pas une corde bien nouée.")], auteur="bible")
    A.quest({"id": "a6_signal", "titre": "Le signal dans la brume", "donneur": [NYMEA], "offre": "Un feu de détresse près des récifs. Prends une corde et vérifie la marée avant de partir.", "etapes": [
        talk(NYMEA, dialogue="a6_nymea", texte="Écouter Nyméa"),
        go(22, 190, "Rejoindre le bateau sans équipage", trouve="Des traces de lutte, aucune victime. Les cordages ont été coupés de l'intérieur. Un carnet de cargaison, une liste de noms à demi effacée."),
        go(10, 200, "Sauver le marin réfugié sur un îlot", trouve="Le marin refuse de rentrer tant qu'il ne sait pas qui l'a trahi.")], "source": "Bible A6-01"}, niveau=23)
    A.quest(src_side("q017", [NYMEA], at=(40, 190)), principale=False)
    A.quest({"id": "a6_epaves", "titre": "Les trois épaves", "donneur": [CORVEN], "offre": "Trois épaves, trois époques. Une seule a été réparée comme la caisse que tu traînes depuis Cendrefeu.", "etapes": [
        place("p_epave", "Inspecter l'épave de la Fortune grise"),
        go(55, 205, "Inspecter l'épave récente", trouve="Une cloison cache des outils d'atelier et des caisses vides. Sous le goudron, un cercle brisé, de forme proche, de facture différente.")],
        "fin_effets": [{"log": "Deux marques, deux artisans : le signe commun ne suffit pas à établir un lien.", "kind": "indice"}], "source": "Bible A6-02"}, niveau=23)
    A.quest(src_side("q018", [NYMEA]), niveau=24)
    A.quest(src_mission("q023", [NYMEA]), principale=False)
    A.dlg("a6_neria", [
        (NERIA2, "J'ai caché une route, pas vendu des vies. Tu peux me reprocher le silence. Ne m'invente pas un crime pour rendre ton enquête plus simple."),
        {"choix": [("Je te crois. Tu as protégé un témoin.", [{"choose": "a6_neria", "v": "confiance"}, {"rel": "neria", "d": 1}]),
                   ("Tu aurais dû le dire.", [{"choose": "a6_neria", "v": "reproche"}])]}], auteur="bible")
    A.repliques("a6_neria_promesse", [NERIA2], ["Tu m'avais promis de ne pas mentir, à Brumeval. Je n'ai pas oublié. Moi non plus, je ne te mens pas."], {"choice": "promesse_neria", "is": "ne_pas_mentir"}, priorite=4)
    A.quest({"id": "a6_neria", "titre": "Le doute envers Néria", "donneur": [NYMEA], "offre": "Le capitaine capturé parle d'itinéraires connus d'une voyageuse. Le port veut expulser Néria. Interroge-la d'abord.", "etapes": [
        talk(NERIA2, dialogue="a6_neria", texte="Interroger Néria sans l'accuser"),
        go(22, 158, "Escorter le témoin jusqu'au phare et le rallumer", trouve="Le phare était éteint volontairement. Tu remplaces la lentille fissurée. La lumière revient."),
        kill(["pirate_noye"], 3, "Repousser ceux qui veulent capturer le témoin", at=(24, 160))], "source": "Bible A6-04, 6.29-6.31"}, niveau=25)
    A.quest({"id": "a6_croc", "titre": "La chasse au Croc-de-marée", "donneur": [SIRA], "offre": "Une bête à carapace plate se fixe sous les coques. Observe les marées avant de l'affronter.", "etapes": [
        kill(["crabe_epave"], 1, "Affronter le Croc-de-marée entre les rochers (forme provisoire)", at=(30, 205))], "source": "Bible A6-05 (PROPOSITION de monstre)"}, principale=False, niveau=25)
    A.dlg("a6_seraphel", [
        (CORVEN, "Une note de route, coincée dans une boîte vide marquée du cercle brisé. Elle parle de Séraphel. Et d'une île noire, au sud-est."),
        (SIRA, "Voici la carte des courants. Plusieurs routes mènent à l'Archipel des Sirènes. Une seule est sûre en cette saison."),
        (NYMEA, "Les routes de secours seront publiques. Les itinéraires commerciaux, non. Tu peux me le reprocher.")],
        fonction="Bible 6.40-6.47 ; l'île noire et Séraphel restent conformes à l'indice du jeu (« le dernier gardien d'Aether désigne l'île noire au sud-est »).")
    A.finale({"id": "a6_cap", "titre": "Le cap vers l'archipel", "donneur": [SIRA], "offre": "", "etapes": [
        talk(CORVEN, dialogue="a6_seraphel", texte="Rassembler les derniers indices avec Corven")], "source": "Bible 6.40-6.52"}, niveau=26)
    return A


ARCS = [arc02, arc03, arc04, arc05, arc06]
