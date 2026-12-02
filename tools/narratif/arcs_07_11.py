"""Arcs 7 à 11 (Bible scénaristique). « bible » : mot pour mot ; « claude » : à relire."""
from narr_dsl import *

VESS, NEROTH = "Vess, cheffe de l'archipel", "Neroth le pêcheur de perles"


def arc07():
    A = Arc(7, "Les voix sous les vagues")
    A.dlg("a7_chant", [
        ("Un marin", "Tu l'entends ? Là-bas. Non, là-bas."),
        ("Un autre marin", "Ça vient de l'île masquée. Ou de la mer. Ou de nos têtes."),
        ("Joueur", "On change de cap."),
        ("Un marin", "… Il s'est tu. Personne ne peut dire si c'était un appel, la mer, ou une ruse.")], fonction="Bible 7.06-7.10.")
    A.dlg("a7_vess", [
        (VESS, "Je ne te demande pas de me raconter ce que tu comptes faire. Raconte-moi ce que tu as déjà fait quand personne ne te regardait."),
        ("Joueur", "J'ai aidé les naufragés de la côte."),
        (VESS, "Je reconnais les faits. Ça ne garantit pas ma confiance. Une reconnaissance des sentiers submergés, d'abord.")], auteur="bible", fonction="Réplique repère de Vess (bible) et 7.11-7.15.")
    A.quest({"id": "a7_traversee", "titre": "La traversée", "donneur": ["Sira la charpentière"], "offre": "Le navire est prêt, avec ce que tu as choisi d'emporter. En route pour l'archipel.", "etapes": [
        go(40, 392, "Accoster à l'archipel", dialogue="a7_chant", r=8),
        talk(VESS, dialogue="a7_vess", texte="Se présenter à Vess")], "source": "Bible 7.01-7.15"}, niveau=27)
    A.dlg("a7_neroth", [(NEROTH, "La mer ne ment pas. C'est nous qui regardons trop vite et qui appelons certitude ce que nous n'avons pas vérifié.")], auteur="bible")
    A.quest({"id": "a7_courants", "titre": "Les règles de mer et le bateau immobilisé", "donneur": [NEROTH], "offre": "Avant d'explorer, apprends les courants. Puis va aider le petit bateau coincé sur la langue de roche.", "etapes": [
        talk(NEROTH, dialogue="a7_neroth", texte="Écouter Neroth sur les courants"),
        go(33, 384, "Ancrer une corde et libérer la cabine du bateau immobilisé", trouve="La coque tient. Les blessés ne se relèvent pas d'un coup : il faut les escorter.")], "source": "Bible 7.16-7.25"}, niveau=27)
    A.quest(src_side("q021", [VESS], at=(47, 388)), principale=False)
    A.dlg("a7_rescape", [("Un rescapé", "Je suis vivant. Ça ne veut pas dire que je vais bien. Laisse-moi un peu de temps avant de me demander d'être reconnaissant.")], auteur="bible")
    A.quest({"id": "a7_grotte", "titre": "La grotte des marées", "donneur": [NEROTH], "offre": "La grotte ne s'ouvre qu'à marée basse. Quelque chose de lourd passe par là.", "etapes": [
        go(30, 424, "Entrer dans la grotte par les récifs Corailnoir", trouve="Des griffes sur la roche. Une caisse de matériel des pêcheurs. Un bruit profond fait vibrer l'eau : personne n'y entend une voix."),
        kill(["crabe_geant"], 2, "Repousser ce qui garde la grotte", at=(31, 428)),
        talk("Neroth le pêcheur de perles", dialogue="a7_rescape", texte="Ramener les pêcheurs")], "source": "Bible 7.26-7.35"}, niveau=28)
    A.quest(src_mission("q024", [VESS], kill_at={1: (50, 400)}), principale=False)
    A.quest(src_side("q022", [VESS]), niveau=29)
    A.dlg("a7_conseil", [
        (VESS, "Le manifeste ne correspond pas aux caisses. Les signatures sont effacées par le sel. Je ne nommerai personne sur ce papier."),
        (NEROTH, "Voici les passages sûrs, avec leurs heures de marée. Et là où ma carte n'est plus fiable."),
        (VESS, "Les îles décident elles-mêmes des réparations. Tu n'es pas notre chef. Tu es quelqu'un qui est venu aider.")], fonction="Bible 7.46-7.57.")
    A.finale({"id": "a7_conseil", "titre": "Le conseil des îles", "donneur": [VESS], "offre": "", "etapes": [talk(VESS, dialogue="a7_conseil", texte="Assister au conseil des îles")]}, niveau=30)
    return A


SAMIR, NAHLIA, ODO, RHOVAN, ISERIA, THERYN = "Samir, intendant des Blés", "Nahlia la marchande", "Odo, éleveur des Plaines", "Rhovan, marchand des routes", "Iséria, oracle des défis", "Theryn, maître de l'Arène"


def arc08():
    A = Arc(8, "L'or n'efface pas les dettes")
    A.dlg("a8_samir", [(SAMIR, "Un chiffre faux peut ruiner une famille aussi sûrement qu'une lame. Alors on vérifie avant d'accuser.")], auteur="bible")
    A.quest({"id": "a8_comptes", "titre": "Samir et les comptes", "donneur": [SAMIR], "offre": "Les stocks annoncés et les stocks livrés ne correspondent pas. Compare les reçus avec les ballots.", "etapes": [
        go(150, 175, "Inspecter le convoi arrêté", trouve="Roues brisées, sacs éventrés. Rien ne prouve à lui seul une attaque organisée."),
        talk(SAMIR, dialogue="a8_samir", texte="Rapporter à Samir")],
        "fin_effets": [{"log": "Une erreur de pesée corrigée publiquement ; un second écart reste inexpliqué.", "kind": "indice"}], "source": "Bible 8.01-8.10"}, niveau=31)
    A.quest({"id": "a8_familles", "titre": "Nahlia et les familles", "donneur": [NAHLIA], "offre": "Des médicaments et des pièces agricoles pour un relais isolé, avant la tempête. Les familles ne sont pas un décor : elles ont besoin de ça.", "etapes": [
        go(110, 200, "Livrer le relais isolé", trouve="Les familles prennent les colis. La gratitude est mesurée, individuelle."),
        kill(["loup_dore"], 3, "Protéger la route du retour", at=(115, 195))], "source": "Bible 8.11-8.15"}, niveau=31)
    A.quest({"id": "a8_relais", "titre": "Odo et le relais fermé", "donneur": [ODO], "offre": "Mon relais est barré depuis les vols de nuit. Trouve ce qui se passe.", "etapes": [
        go(144, 152, "Relever les traces autour des écuries", trouve="Une partie des pertes vient d'animaux attirés par les réserves. Une autre a été déplacée par un employé qui voulait éviter une saisie injuste."),
        choice(ODO, "a8_employe", "L'employé a caché des biens pour éviter une saisie. Ce n'est pas un vol pour s'enrichir.", [["Le défendre devant Odo", "defendre", "Le relais rouvre avec un inventaire partagé."], ["Laisser Odo trancher", "odo", "Odo le garde, sous surveillance."]])], "source": "Bible 8.16-8.20"}, niveau=32)
    A.quest(src_side("q025", [SAMIR], at=(160, 190)), principale=False)
    A.dlg("a8_iseria", [(ISERIA, "Tu peux gagner le duel et perdre le respect des gens. Ici, on regarde aussi ce que tu fais quand l'arbitre détourne les yeux.")], auteur="bible")
    A.quest({"id": "a8_tournoi", "titre": "Le tournoi d'Iséria", "donneur": [ISERIA], "offre": "Précision, déplacement, duel contrôlé. Les règles sont affichées. Tu peux perdre sans que rien ne s'arrête.", "etapes": [
        talk(ISERIA, dialogue="a8_iseria", texte="S'inscrire auprès d'Iséria"),
        kill(["brigand"], 3, "Remporter les manches (adversaires d'entraînement)", at=(150, 182))], "source": "Bible 8.26-8.30"}, principale=False, niveau=32)
    A.quest({"id": "a8_carte", "titre": "Theryn et la piste falsifiée", "donneur": [THERYN], "offre": "Cette carte accuse un groupe de voyageurs. Compare l'encre et les dates avant de me croire.", "etapes": [
        talk(SAMIR, dit="Les reçus disent autre chose. Cette annotation a été ajoutée après les faits.", texte="Comparer la carte aux reçus de Samir"),
        talk(THERYN, dit="J'ai vu ce que j'ai vu. Les conclusions d'un autre, je ne les signe pas.", texte="Revenir voir Theryn")],
        "fin_effets": [{"log": "Une carte falsifiée pour détourner les soupçons. L'auteur reste inconnu.", "kind": "indice"}], "source": "Bible 8.31-8.35"}, niveau=33)
    A.dlg("a8_rhovan", [(RHOVAN, "Une prime se compte en pièces. Une décision, elle, se compte parfois en saisons.")], auteur="bible")
    A.quest({"id": "a8_bete", "titre": "La bête des herbes hautes", "donneur": [RHOVAN], "offre": "Une grande bête suit les troupeaux. Mon contrat : protéger les éleveurs, éviter les civils, rapporter une preuve.", "etapes": [
        kill(["loup_dore"], 1, "Affronter la bête des herbes hautes (forme provisoire)", at=(170, 160)),
        talk(RHOVAN, dialogue="a8_rhovan", texte="Revenir voir Rhovan")], "source": "Bible 8.36-8.40 (PROPOSITION de monstre)"}, principale=False, niveau=33)
    A.quest(src_side("q026", [SAMIR]), niveau=34)
    A.quest(src_mission("q031", ["Kharim le caravanier"]), principale=False)
    A.dlg("a8_registre", [
        (SAMIR, "Registre commun, reçus individuels, ou contrôle tournant des convois. Aucune solution n'est parfaite."),
        {"choix": [("Un registre commun", [{"choose": "a8_registre", "v": "commun"}]), ("Des reçus individuels", [{"choose": "a8_registre", "v": "recus"}]), ("Un contrôle tournant", [{"choose": "a8_registre", "v": "tournant"}])]},
    ], fonction="Bible 8.51-8.55 : les habitants décident ; le joueur expose les preuves.")
    A.finale({"id": "a8_registre", "titre": "Le choix du registre", "donneur": [SAMIR], "offre": "", "etapes": [talk(SAMIR, dialogue="a8_registre", texte="Présenter les preuves au conseil")]}, niveau=34)
    return A


AELION, MIRIEL, ELYNDRA = "Aelion, archéologue", "Miriel, gardienne des éclats", "Elyndra, gardienne des maîtrises"


def arc09():
    A = Arc(9, "Le reflet qui se brise")
    A.quest({"id": "a9_balises", "titre": "Aelion, gardien du sentier", "donneur": [AELION], "offre": "Une chute de cristaux a déplacé les balises. Des voyageurs s'y sont déjà perdus. Replace-les en suivant les troncs sombres.", "etapes": [
        go(225, 170, "Replacer la première balise"), go(235, 190, "Replacer la deuxième balise"),
        kill(["oeil_prisme"], 3, "Dégager le sentier", at=(232, 185))], "source": "Bible 9.06-9.10"}, niveau=35)
    A.dlg("a9_miriel", [(MIRIEL, "Ce reflet montre une forme. Il ne te dit ni son nom, ni son intention, ni ce qui s'est passé avant.")], auteur="bible")
    A.quest({"id": "a9_reflets", "titre": "Miriel et les souvenirs", "donneur": [MIRIEL], "offre": "Ces fragments gardent des motifs quand la lumière les traverse. Ce ne sont pas des souvenirs complets.", "etapes": [
        place("p_couronne", "Observer l'éclat de la Couronne"),
        talk(MIRIEL, dialogue="a9_miriel", texte="Revenir voir Miriel")], "source": "Bible 9.11-9.15 ; lieu jeu3d « L'éclat de la Couronne »"}, niveau=35)
    A.quest(src_side("q041", [AELION], at=(250, 180)), principale=False)
    A.quest({"id": "a9_recolteurs", "titre": "Les récolteurs clandestins", "donneur": [ELYNDRA], "offre": "Des cristaux arrachés sans mesure. Certains veulent payer des soins, d'autres revendent. Je veux les quantités exactes.", "etapes": [
        go(255, 200, "Suivre la piste des récolteurs", trouve="Des outils, des sacs vides. Certains récolteurs cherchent à payer des soins ; un autre revend."),
        choice(ELYNDRA, "a9_recolteurs", "Comment traiter les récolteurs ?", [["Les laisser partir avec leurs outils confisqués", "clemence", "Elyndra soupire, mais note les quantités."], ["Les remettre au village", "village", "Le village jugera. Les soins attendront."]])], "source": "Bible 9.26-9.30"}, niveau=36)
    A.dlg("a9_galerie", [
        (ELYNDRA, "Si nous remplissons chaque morceau manquant avec notre imagination, nous ne restaurons pas l'histoire. Nous la remplaçons."),
        (MIRIEL, "Deux silhouettes qui tendent les mains au-dessus d'un monde en formation. Je décris ce que je vois. Rien de plus."),
        (ELYNDRA, "Un panneau est brisé. Ce qui manque, nous ne le reconstituerons pas.")], auteur="bible",
        fonction="Bible 9.41-9.45 ; réplique repère d'Elyndra. Aucune morale imposée à Aether ou Nyx.")
    A.quest({"id": "a9_galerie", "titre": "La galerie des images", "donneur": [MIRIEL], "offre": "L'épreuve des prismes a ouvert une salle d'archives. Viens, sans rien toucher.", "etapes": [
        place("p_sylphes", "Passer par le cercle des sylphes (quatre notes)"),
        go(262, 175, "Entrer dans la galerie des images", dialogue="a9_galerie")],
        "fin_effets": [{"set": "indice_panneau_deux_puissances"}], "source": "Bible 9.31-9.45 ; lieu jeu3d « Le cercle des sylphes »"}, niveau=36)
    A.quest(src_side("q042", [AELION]), niveau=37)
    A.dlg("a9_depart", [(AELION, "La forêt ne t'a pas révélé tous ses chemins. Elle t'a appris à reconnaître ceux que tu ne connais pas.")], auteur="bible")
    A.finale({"id": "a9_depart", "titre": "Départ vers la Jungle Sangvert", "donneur": [AELION], "offre": "", "etapes": [talk(AELION, dialogue="a9_depart", texte="Dire au revoir à Aelion")]}, niveau=37)
    return A


VAELYS, RHOGAR, THALWEN = "Vaëlys, éclaireuse de Sangvert", "Rhogar l'herboriste", "Thalwen, druide de la canopée"


def arc10():
    A = Arc(10, "La jungle ne pardonne pas l'orgueil")
    A.dlg("a10_vaelys", [(VAELYS, "Je ne ferme pas cette route pour te défier. Je la ferme parce que je sais ce qu'elle coûte à ceux qui y tombent.")], auteur="bible")
    A.quest({"id": "a10_cueilleurs", "titre": "Les cueilleurs absents", "donneur": [VAELYS], "offre": "Un groupe de cueilleurs n'est pas rentré. Suis leurs rubans. Et respecte mes sentiers fermés.", "etapes": [
        talk(VAELYS, dialogue="a10_vaelys", texte="Écouter Vaëlys"),
        go(30, 230, "Suivre les rubans des cueilleurs", trouve="Un panier renversé, des plantes encore fraîches. Une voix répond depuis une plateforme."),
        kill(["serpent_jungle"], 3, "Dégager l'accès à la plateforme", at=(28, 232))], "source": "Bible 10.06-10.15"}, niveau=38)
    A.quest(src_side("q033", [VAELYS], at=(70, 265)), principale=False)
    A.quest(src_mission("q035", [RHOGAR]), niveau=38)
    A.dlg("a10_thalwen", [(THALWEN, "Soigner ne veut pas dire promettre que tout disparaîtra. Ça veut dire donner au corps une chance de continuer.")], auteur="bible")
    A.quest({"id": "a10_plantes", "titre": "Thalwen et les plantes", "donneur": [THALWEN], "offre": "Trois espèces, à reconnaître par ce qu'on voit. Laisse une part sur place pour la repousse.", "etapes": [
        go(55, 250, "Récolter les plantes saines"),
        talk(THALWEN, dialogue="a10_thalwen", texte="Rapporter la récolte à Thalwen")], "source": "Bible 10.21-10.25"}, niveau=39)
    A.quest(src_mission("q036", [VAELYS]), niveau=39)
    A.dlg("a10_rhogar", [(RHOGAR, "Un piège ne choisit pas sa victime. Celui qui le pose doit répondre de ce qu'il ne contrôle plus.")], auteur="bible",
        fonction="Rhogar est herboriste dans le jeu ; il mène les patrouilles dans la Bible (CHOIX n° 94).")
    A.quest({"id": "a10_pieges", "titre": "Le piège qui n'aurait pas dû être là", "donneur": [RHOGAR], "offre": "Des pièges près d'un passage des habitants. Le chasseur blessé dit qu'il n'a pas posé ceux-là.", "etapes": [
        go(45, 270, "Désamorcer la ligne de pièges", trouve="Plusieurs pièges ont été déplacés après la crue. La piste de leur auteur reste incomplète."),
        talk(RHOGAR, dialogue="a10_rhogar", texte="Rapporter à Rhogar"),
        go(20, 260, "Explorer les ruines sous les racines", trouve="Une inscription fragmentaire évoque « un passage » et « une veille ». Le sujet de la phrase manque. Thalwen refuse de deviner.")],
        "source": "Bible 10.36-10.50"}, niveau=40)
    A.quest(src_side("q034", [VAELYS]), niveau=40)
    A.dlg("a10_conseil", [
        (VAELYS, "Zones protégées, couloirs de patrouille. Ce sont les habitants qui décident, pas toi, pas moi."),
        (THALWEN, "Voici les plantes à ne pas confondre avec celles des plaines."),
        (VAELYS, "Merci. La jungle n'est pas sans danger pour autant.")], fonction="Bible 10.51-10.59.")
    A.finale({"id": "a10_conseil", "titre": "Le conseil vert", "donneur": [VAELYS], "offre": "", "etapes": [talk(VAELYS, dialogue="a10_conseil", texte="Assister au conseil vert")]}, niveau=41)
    return A


ILYANE, KHARIM = "Ilyane, gardienne de l'oasis", "Kharim le caravanier"


def arc11():
    A = Arc(11, "Les mirages ont une mémoire")
    A.dlg("a11_ilyane", [(ILYANE, "L'eau ne devient pas juste parce qu'elle coule. Il faut encore décider comment on la partage.")], auteur="bible")
    A.quest({"id": "a11_canal", "titre": "Ilyane et la source", "donneur": [ILYANE], "offre": "Le débit du canal a baissé. Suis l'eau jusqu'à la vanne.", "etapes": [
        go(150, 235, "Dégager la vanne ensablée", trouve="La vanne a été manipulée récemment. Rien ne dit par qui."),
        talk(ILYANE, dialogue="a11_ilyane", texte="Rapporter à Ilyane")], "source": "Bible 11.06-11.10"}, niveau=42)
    A.dlg("a11_kharim", [(KHARIM, "Une route effacée n'est pas forcément une route perdue. Mais il faut cesser de prétendre qu'on la voit encore.")], auteur="bible")
    A.quest({"id": "a11_routes", "titre": "Kharim et les routes mouvantes", "donneur": [KHARIM], "offre": "Un cairn renversé, avant la nuit. Après, le vent aura tout effacé.", "etapes": [
        go(170, 255, "Retrouver le cairn renversé"),
        kill(["scorpion_mirage"], 3, "Traverser la tempête de sable", at=(168, 252)),
        talk(KHARIM, dialogue="a11_kharim", texte="Revenir voir Kharim")], "source": "Bible 11.11-11.15"}, niveau=42)
    A.quest(src_side("q027", [ILYANE], at=(125, 235)), principale=False)
    A.quest({"id": "a11_jarres", "titre": "Les réserves disparues", "donneur": [ILYANE], "offre": "Des jarres ont disparu du dépôt. Les habitants accusent déjà les voyageurs.", "etapes": [
        place("p_puitssel", "Inspecter le dépôt près du puits de sel", trouve="Un tuyau fissuré a vidé une partie des réserves. Seules quelques jarres ont été déplacées, cachées par peur de la pénurie."),
        choice(ILYANE, "a11_jarres", "La personne qui a caché les jarres avait peur. Comment l'annoncer ?", [["En privé", "prive", "Elle rend les jarres. La méfiance baisse un peu."], ["Devant le conseil", "conseil", "Elle avoue publiquement. Personne ne l'humilie ; personne n'oublie."]])], "source": "Bible 11.16-11.20"}, niveau=43)
    A.dlg("a11_mirage", [
        ("Un enfant", "C'est lui ! C'est mon oncle, là, au-dessus du bassin !"),
        (ILYANE, "La lumière basse déplace l'image. Je peux expliquer ce qu'on voit. Je ne peux pas expliquer ce qu'il ressent."),
        ("Joueur", "(Rester près de l'enfant et écouter.)")], fonction="Bible 11.31-11.35 : ne pas confirmer une apparition.")
    A.quest({"id": "a11_mirage", "titre": "Le mirage au bassin", "donneur": [ILYANE], "offre": "", "etapes": [go(142, 240, "Observer le bassin au coucher du soleil", dialogue="a11_mirage")]}, principale=False, niveau=43)
    A.quest({"id": "a11_cartes", "titre": "La chambre des cartes", "donneur": [KHARIM], "offre": "Le caravansérail silencieux garde des cartes. Relève-les, ne les emporte pas toutes.", "etapes": [
        go(110, 270, "Entrer dans le caravansérail", trouve="Une route a été volontairement omise d'une carte publique. Sur une autre, un symbole ressemble à un cercle brisé : ressemblance notée, origine non conclue."),
        kill(["momie_ancienne"], 3, "Repousser ce qui hante le caravansérail", at=(112, 268))], "source": "Bible 11.26-11.30, 11.41-11.45"}, niveau=44)
    A.quest(src_side("q028", [ILYANE]), niveau=44)
    A.dlg("a11_conseil", [
        (ILYANE, "Contrôle partagé des vannes. Registre consultable par tous les quartiers. Révision dans une saison."),
        ("Un habitant", "On n'a pas réparé toutes nos disputes. Pour la première fois, au moins, on sait où les regarder."),
        (KHARIM, "La route des Monts de Fer est praticable jusqu'au pied des montagnes. Méfie-toi du vent dans les cols.")], fonction="Bible 11.46-11.58 ; réplique repère d'un habitant (bible).")
    A.finale({"id": "a11_conseil", "titre": "La confrontation du conseil", "donneur": [ILYANE], "offre": "", "etapes": [talk(ILYANE, dialogue="a11_conseil", texte="Présenter les preuves au conseil")]}, niveau=45)
    return A


ARCS = [arc07, arc08, arc09, arc10, arc11]
