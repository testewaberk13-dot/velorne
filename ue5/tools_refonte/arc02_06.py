# -*- coding: utf-8 -*-
from _outils import *

def arc02():
    a = Q(2)
    v = a.vieux
    # M1 route
    o = v('a2_route')
    a.set('a2_route', [o[0], G((118, 20), "Acte II — Traverser les dunes jusqu'au camp d'Arkhan",
          "Une tempête de sable courte : seuls les cairns indiquent la route. Les pas d'un chacal creusent le sable derrière vous."),
          K('chacal', 3, "Repousser les chacals de poursuite", (116, 28)), o[1]])
    # M2 outres
    o = v('a2_outres')
    a.set('a2_outres', [K('pillard', 3, "Acte I — Chasser les pillards de la caravane ensablée", (132, 30)),
          G((126, 26), "Acte II — Première outre, derrière la dune (sable mouvant)", "Une outre éventrée, à demi enfouie ; le sable se dérobe sous les pieds."),
          K('serpent_sable', 3, "Acte II — Deuxième outre : un nid de serpents des sables", (134, 34)),
          K('guerrier_sable', 1, "Acte II — Troisième outre : un guerrier des sables la garde", (138, 28)),
          o[2], o[3]])
    # M3 borne
    o = v('a2_borne')
    a.set('a2_borne', [o[0], G((128, 44), "Acte I — Fouiller les traces autour de la borne",
          "Des marques de pioche et les traces larges d'une charrette de fouille. Quelqu'un a déplacé la borne à dessein."),
          K('pillard', 2, "Acte II — Une embuscade payée pour se taire", (130, 46)),
          K('guerrier_sable', 1, "Acte II — Le guerrier qui commande l'embuscade", (132, 46)), o[1]])
    # M4 puits
    o = v('a2_puits')
    a.set('a2_puits', [o[0], G((146, 52), "Acte II — Explorer la réserve souterraine",
          "Des jarres vides alignées, d'autres cachées derrière un éboulis. Des traces humaines récentes."),
          o[1], K('guerrier_sable', 1, "Acte III — Un guerrier embusqué dans le coin sombre", (150, 54)), o[2]])
    # M5 itinéraires
    o = v('a2_itineraires')
    a.set('a2_itineraires', [o[0], o[1], K('pillard', 3, "Acte II — Embuscade sur la corniche du nord", (170, 14)),
          o[2], K('djinn', 2, "Acte II — Deux djinns dans les marais de sel du sud", (110, 62)), o[3]])
    # M6 chambre
    o = v('a2_chambre')
    a.set('a2_chambre', [o[0], G((172, 47), "Acte II — Fouiller les salles de fouilles illégales",
          "Outils, plans et cartes de fouille. La chambre est ancienne : ses gardes ne le sont pas des pillards."),
          K('momie_archere', 4, "Acte II — Les gardes anciennes de la chambre", (174, 48)),
          K('pillard', 3, "Acte III — Poursuite sur les toits du relais : les renforts", (176, 40)), o[1]])
    # M7 sultan
    o = v('saga_desert')
    a.set('saga_desert', [K('guerrier_sable', 4, "Acte I — La patrouille de la route du palais", (180, 30)),
          K('djinn', 1, "Acte I — Un djinn garde le portail", (184, 28)),
          G((188, 26), "Acte II — Les cours du palais en ruines : rallumer les fontaines",
            "Trois fontaines taries. Quand l'eau revient, la peur des gardes diminue."),
          G((190, 22), "Acte III — Les cachots : mettre les civils à l'abri",
            "Des civils captifs, un convoi de matériel. Nadir couvre l'un d'eux d'un geste sec, et prend le coup à sa place."),
          o[0], o[1]])
    a.set('a2_reserves', v('a2_reserves'))
    a.par_id['q063']['niveau'] = 10   # tranche de l'arc 2 (validé 12/12)
    a.fin()

def arc03():
    a = Q(3); v = a.vieux
    o = v('a3_relais')
    a.set('a3_relais', [o[0], K('loup_neiges', 2, "Acte I — Deux loups attirés par la lumière du relais", (212, 42)), o[1]])
    o = v('a3_cordes')
    a.set('a3_cordes', [o[0], G((232, 24), "Acte I — Grimper sur la corniche glacée", "La glace est lisse : chaque pas compte."),
          K('loup_neiges', 3, "Acte II — Repousser les loups attirés par le bruit", (230, 22)),
          K('harpie', 1, "Acte II — Une harpie plonge depuis les hauteurs", (232, 18)), o[2]])
    o = v('a3_signaux')
    a.set('a3_signaux', [o[0], G((226, 32), "Acte I — Comparer la seconde série de cairns",
          "Les pierres ont été déplacées à la main, pas par l'avalanche."),
          T('Tavik le colporteur', "Acte II — Interroger Tavik, gardien de la cloche"),
          K('squelette_gele', 3, "Acte III — Défendre les vivres pendant le faux signal", (228, 30)),
          DEF((228, 30), "Acte III — Tenir les vivres jusqu'à la fin du faux signal", 30), o[2]])
    o = v('a3_vivres')
    a.set('a3_vivres', [o[0], K('mage_givre', 2, "Acte I — Deux mages du givre dans la cavité", (250, 47)), o[1], o[2]])
    o = v('a3_brisecrete')
    a.set('a3_brisecrete', o)
    o = v('saga_neige')
    a.set('saga_neige', [G((236, 20), "Acte I — La traque dans les cimes", "Des traces de grande meute ; les loups rôdent."),
          K('loup_neiges', 3, "Acte I — La meute de Kragh", (238, 22)),
          G((240, 26), "Acte II — La tanière : ponts de glace", "Un pont de glace luisant ; au fond de la tanière, une forme blanche se redresse."),
          o[0]], niveau=14)
    o = v('a3_convoi')
    a.set('a3_convoi', [o[0], K('ours_glace', 1, "Acte I — Un ours des glaces attiré par l'avalanche", (222, 62)),
          G((221, 61), "Acte II — Fouiller le convoi : le registre des passages",
            "Le registre mentionne une destination : Grisebrume."),
          o[1], K('echo_givre', 1, "Acte IV — L'écho sous la glace", (218, 58))])
    a.fin()

def arc04():
    a = Q(4); v = a.vieux
    o = v('a4_lanternes')
    a.set('a4_lanternes', [o[0], K('moustique', 3, "Acte I — Nuée de moustiques au premier support", (37, 100)), o[1], o[2]])
    o = v('a4_source')
    a.set('a4_source', [o[0], K('ombre_marais', 2, "Acte I — Deux ombres du marais dans la clairière", (26, 96)),
          o[1], K('sirene_brume', 2, "Acte II — Des sirènes des brumes brouillent l'étang", (56, 126)), o[2], o[3]])
    o = v('a4_pieux')
    a.set('a4_pieux', [o[0], G((50, 116), "Acte II — Examiner les marques : de la cire noire sur les pieux",
          "De la cire noire, fondue puis durcie ; une barque abandonnée avec un témoin qui ne dit rien."), o[1]])
    o = v('a4_remedes')
    a.set('a4_remedes', [o[0], G((32, 112), "Acte I — Fouiller la cave de la cabane", "Un registre retiré, des remèdes incomplets."), o[1]])
    o = v('a4_digue')
    a.set('a4_digue', [G((50, 95), "Acte I — Renforcer la digue (trois postes)", "Trois postes à garnir ; Brin pose des pièges à sel."),
          K('revenant', 4, "Acte II — Première et deuxième vagues contre la digue", (50, 93)),
          DEF((50, 94), "Acte II — Tenir la digue jusqu'à la fin de la marée", 40),
          K('ombre_marais', 2, "Acte II — Troisième vague : des ombres du marais", (52, 92)), o[1]])
    o = v('saga_marais')
    a.set('saga_marais', [G((30, 130), "Acte I — Le chemin du sud : vase et brume", "La brume réduit tout ; des lanternes anciennes marquent la route."),
          K('lezard_marais', 3, "Acte I — Chasseurs des marais embusqués", (32, 128)),
          G((34, 134), "Acte II — Rallumer les lanternes anciennes", "Chaque lanterne rallumée affaiblit la brume autour de la reine."),
          o[0]])
    a.fin()

def arc05():
    a = Q(5); v = a.vieux
    o = v('a5_conduite')
    a.set('a5_conduite', [o[0], G((127, 102), "Acte I — Ouvrir les deux vannes dans l'ordre", "Deux vannes : la première relâche la pression, la seconde ouvre la dérivation."), o[1]])
    o = v('a5_marteau')
    a.set('a5_marteau', [o[0], K('chauve_ardente', 2, "Acte I — Chauves-souris ardentes dans la galerie", (141, 91)),
          K('orc_forge', 2, "Acte II — Deux orcs de la forge squattent la galerie", (143, 92)), o[1]])
    o = v('a5_scorie')
    a.set('a5_scorie', [o[0], G((152, 97), "Acte II — Suivre la trace du basalte brisé", "Un sillon de basalte fendu : quelque chose de lourd est passé."),
          o[1], G((153, 98), "Acte IV — Ramasser les débris étrangers", "Une pièce métallique qui n'est pas d'ici.")])
    o = v('a5_noms')
    a.set('a5_noms', [o[0], K('salamandre', 2, "Acte II — Salamandres dans la galerie des disparus", (178, 132)),
          K('mage_cendre', 1, "Acte II — Un mage de cendre garde la salle", (180, 134)), o[1]])
    o = v('a5_sabotage')
    a.set('a5_sabotage', [o[0], G((135, 96), "Acte II — Poursuivre Ember sur les ponts de lave", "Ember file devant vous, la forge menace de surchauffer."), o[1]])
    o = v('a5_coeur')
    a.set('a5_coeur', [o[0], G((138, 118), "Acte II — L'atelier clandestin", "Plans, pièces étrangères : un atelier caché sous la chambre thermique."), o[1]])
    o = v('saga_volcan')
    a.set('saga_volcan', [G((165, 112), "Acte I — La route du cratère : le pont de lave", "Le pont de lave s'étire au-dessus de la coulée ; des salamandres rôdent."),
          K('salamandre', 3, "Acte I — Salamandres du cratère", (166, 112)),
          K('elementaire', 2, "Acte II — Galeries : élémentaires de braise", (168, 114)), o[0]])
    a.fin()

def arc06():
    a = Q(6); v = a.vieux
    o = v('a6_signal')
    a.set('a6_signal', [o[0], o[1], K('pirate_noye', 3, "Acte II — Pirates noyés à bord du bateau sans équipage", (22, 190)), o[2],
          G((12, 198), "Acte IV — Rentrer avec le marin : il parle d'un navire aux voiles grises", "Il parle d'un navire aux voiles grises, sans pavillon.")])
    o = v('a6_epaves')
    a.set('a6_epaves', [o[0], o[1], K('crabe_epave', 3, "Acte II — Crabes des épaves dans l'épave récente", (56, 206)),
          G((22, 158), "Acte III — Lire le registre du phare éteint", "Un registre où certains manifestes ont été grattés."),
          G((60, 200), "Acte IV — Comparer les manifestes", "Les manifestes ne concordent pas. Aucun nom de signataire.")])
    o = v('a6_neria')
    a.set('a6_neria', [o[0], o[1], K('pirate_noye', 3, "Acte III — Embuscades pendant l'escorte", (24, 160)),
          K('pirate_noye', 3, "Acte IV — Défendre l'escalier du phare", (22, 158)),
          DEF((22, 158), "Acte IV — Tenir l'escalier du phare jusqu'à l'aube", 45)])
    o = v('q018')
    a.set('q018', [G((60, 196), "Acte I — Naviguer vers l'épave à l'est du port", "Récifs et brume : le port est loin derrière."),
          K('pirate_noye', 4, "Acte II — Les noyés sur le pont", (62, 198)), o[0]])
    o = v('a6_cap')
    a.set('a6_cap', [o[0], G((22, 190), "Acte II — Prendre la carte des courants de Sira", "Sira trace une route vers le sud-est."),
          G((10, 200), "Acte III — La note qui parle de Séraphel et de l'île noire", "Une note : « le dernier gardien d'Aether désigne l'île noire au sud-est ».")])
    a.fin()
