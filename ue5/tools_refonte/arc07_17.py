# -*- coding: utf-8 -*-
from _outils import *

def arc07():
    a = Q(7); v = a.vieux
    o = v('a7_traversee'); a.set('a7_traversee', [o[0], K('serpent_mer', 2, "Acte II — Serpents de mer sur la route des courants", (38, 396)), o[1]])
    o = v('a7_courants'); a.set('a7_courants', [o[0], G((36, 388), "Acte II — Suivre le courant ouest : repérer la balise", "Le courant tire à l'ouest ; la balise clignote à intervalles réguliers."), o[1]])
    o = v('a7_grotte'); a.set('a7_grotte', [o[0], K('crabe_geant', 2, "Acte II — Crabes géants dans la grotte à marée", (31, 426)),
        G((32, 428), "Acte III — La salle basse : traverser à marée basse", "La marée remonte : il faut agir vite."), o[2]])
    o = v('q022'); a.set('q022', [G((38, 412), "Acte I — Atteindre l'île du boss, courants contraires", "La marée change la route."),
        K('sirene', 2, "Acte II — Sirènes qui brouillent la passe", (40, 414)), o[0]])
    # q024 : revisite niveau 48, après l'arc 12 (validé)
    q = a.par_id['q024']; q['niveau'] = 48
    q['dispo'] = {"all": [{"flag": "arc12_termine"}]}
    a.fin()

def arc08():
    a = Q(8); v = a.vieux
    o = v('a8_comptes'); a.set('a8_comptes', [o[0], G((152, 177), "Acte II — Fouiller les registres de la maison de commerce", "Un registre double, signé d'une main qui n'est pas la sienne."), o[1]])
    o = v('a8_familles'); a.set('a8_familles', [o[0], K('brigand', 3, "Acte II — Brigands qui rançonnent les familles", (112, 202)), o[1]])
    o = v('a8_relais'); a.set('a8_relais', [o[0], K('brigand', 3, "Acte II — Défendre le relais contre les brigands", (146, 154)),
        DEF((146, 154), "Acte II — Tenir le relais jusqu'au départ des brigands", 35), o[1]])
    o = v('q026'); a.set('q026', [G((130, 210), "Acte I — La route du camp : tours de guet", "Des patrouilles de brigands sur la route."),
        K('brigand', 4, "Acte II — Garde du camp", (132, 212)), o[0]])
    a.par_id['a8_relais']['fin_effets'] = a.par_id['a8_relais'].get('fin_effets', []) + [{'set': 'monture_apprise'}, {'log': 'Tu peux désormais monter à dos de monture en courant en terrain ouvert.', 'kind': 'histoire'}]
    a.fin()

def arc09():
    a = Q(9); v = a.vieux
    o = v('a9_balises'); a.set('a9_balises', [o[0], o[1], o[2], G((240, 168), "Acte III — Aligner les balises au centre de la galerie", "Les prismes s'accordent : un chemin de lumière s'ouvre.")])
    o = v('a9_recolteurs'); a.set('a9_recolteurs', [o[0], K('golem_cristal', 2, "Acte II — Golems de cristal gardent les veines", (256, 202)), o[1]])
    # a9_envol v2 : épreuve aérienne contre sylphes célestes (sans notes de musique)
    o = v('a9_envol')
    a.set('a9_envol', [
        G((262, 205), "Acte I — Se présenter au cercle des sylphes",
          "Le cercle des sylphes : un anneau de cristal ouvert sur le ciel. Les sylphes célestes vous observent, sans parole."),
        K('sylphe_celeste', 2, "Acte II — Épreuve du vent : repousser les sylphes célestes", (270, 205)),
        {"type": "choice", "cible": "sylphe", "cle": "envol", "texte": "Acte III — Choisir ce que vous donnez au ciel",
         "question": "Les sylphes se placent en cercle autour de vous. Le vent attend votre réponse.",
         "options": [["Offrir un souffle de courage", "courage", "Le vent s'ouvre sans bruit."],
                     ["Promettre de revenir", "promesse", "Les sylphes s'inclinent ; le ciel vous reconnaît."],
                     ["Demander ce que le ciel garde", "question", "Un sylphe murmure un nom que vous n'entendrez qu'une fois."]]},
        K('sylphe_celeste', 3, "Acte IV — Épreuve finale : la danse des sylphes célestes", (270, 213))] + [o[-2], o[-1]],
        niveau=36)
    a.fin()

def arc10():
    a = Q(10); v = a.vieux
    o = v('a10_cueilleurs'); a.set('a10_cueilleurs', [o[0], o[1], o[2], K('serpent_jungle', 2, "Acte III — Serpents du sous-bois autour des cueilleurs", (28, 232))])
    o = v('a10_pieges'); a.set('a10_pieges', [o[0], o[1], o[2], K('serpent_jungle', 2, "Acte II — Désamorcer les pièges, serpents en embuscade", (22, 262))])
    o = v('q034'); a.set('q034', [G((36, 252), "Acte I — La route vers le gardien de la jungle", "Lianes lourdes, sol meuble."), K('panthere', 2, "Acte II — Panthères du sous-bois", (38, 254)), o[0]])
    a.fin()

def arc11():
    a = Q(11); v = a.vieux
    o = v('a11_canal'); a.set('a11_canal', [o[0], K('scorpion_mirage', 2, "Acte II — Scorpions des mirages près du canal", (152, 237)), o[1]])
    o = v('a11_jarres'); a.set('a11_jarres', [o[0], K('serpent_sable', 3, "Acte II — Serpents dans les jarres", (122, 234)), o[1]])
    o = v('q028'); a.set('q028', [G((130, 262), "Acte I — Traverser le mirage de l'oasis", "Les dunes bougent : fiez-vous aux cairns."),
        K('scorpion_mirage', 3, "Acte II — Gardes de l'oasis", (132, 264)), o[0]])
    a.fin()

def arc12():
    a = Q(12); v = a.vieux
    o = v('a12_invitation'); a.set('a12_invitation', [o[0], o[1]])
    o = v('a12_arene'); a.set('a12_arene', [o[0], o[1], o[2], K('loup_dore', 2, "Acte III — Deuxième vague de l'arène", (146, 184)), o[3]])
    o = v('q030'); a.set('q030', [G((240, 252), "Acte I — Monter vers le boss des monts", "Vent froid, pente raide."), K('harpie', 3, "Acte II — Harpies sur la crête", (242, 254)), o[0], o[1]])
    # q032 : retirée de l'arc 12, disponible après l'arc 8 (validé)
    a.par_id['q032']['dispo'] = {"all": [{"flag": "arc08_termine"}]}
    a.par_id['q032']['niveau'] = 38
    a.fin()

def arc13():
    a = Q(13); v = a.vieux
    o = v('a13_chevaliers'); a.set('a13_chevaliers', [o[0], G((216, 102), "Acte II — Le vieux couloir des chevaliers", "Des armures à genoux dans l'ombre."), o[1], o[2]])
    o = v('a13_echos'); a.set('a13_echos', [G((228, 98), "Acte I — Entrer dans la nécropole : écho de pas", "Votre propre pas vous revient avec un décalage."), o[0]])
    o = v('a13_malvorak'); a.set('a13_malvorak', [G((244, 106), "Acte I — L'antichambre de Malvorak", "Un silence de pierre."), o[0], o[1]])
    a.fin()

def arc14():
    a = Q(14); v = a.vieux
    o = v('a14_sauvetage'); a.set('a14_sauvetage', [G((130, 310), "Acte I — Les ruelles de l'ombre", "Des cris venus d'un entrepôt."), o[0], o[1]])
    o = v('a14_vaelor'); a.set('a14_vaelor', o)
    o = v('a14_attaque'); a.set('a14_attaque', [G((150, 322), "Acte I — Le mur extérieur", "Les chevaliers déchus attaquent par la brèche."), o[0], o[1]])
    a.par_id['q010']['niveau'] = 58   # Skald des Hurlevents : niveau ajouté pour l'équilibrage
    a.fin()

def arc15():
    a = Q(15); v = a.vieux
    niv = {'q062': 56, 'a15_odran': 60, 'a15_grand_dragon': 62, 'q067': 66, 'q068': 70, 'q069': 74,
           'dr_varkharys': 80, 'q070': 82, 'q071': 85, 'dr_neragor': 88, 'q072': 90}
    for k, n in niv.items(): a.par_id[k]['niveau'] = n
    # trois entraînements d'Odran, optionnels et répétables
    for i, (t, kind, n, at) in enumerate([("Entraînement d'Odran : la meute", 'loup_corrompu', 4, (18, 296)),
                                          ("Entraînement d'Odran : l'ombre", 'ombre_errante', 3, (20, 298)),
                                          ("Entraînement d'Odran : le souffle", 'horreur', 2, (22, 300))], 1):
        a.ajouter({"id": "a15_odran_e%d" % i, "titre": t, "donneur": ["odran"], "principale": False, "niveau": 60 + 4 * (i - 1),
                   "dispo": {"all": [{"quest": "a15_odran", "st": "done"}]}, "repetable": True,
                   "contexte": "Odran propose un entraînement facultatif et répétable.", "but": "Terminer l'entraînement.",
                   "etapes": [T("odran", "Parler à Odran", dialogue="a15_odran_e%d" % i), K(kind, n, "Combattre : " + t, at), T("odran", "Rendre compte à Odran")],
                   "fin_effets": [{"do": "reward", "arg": {"gold": 120 + 60 * i, "xp": 400 * i}}],
                   "source": "Refonte missions 12/12/2026 (arc 15, dossier arc15_refonte.md)"}, apres='a15_odran')
    a.fin()

def arc16(): 
    a = Q(16); a.fin()

def arc17():
    a = Q(17); v = a.vieux
    def Q_(i, t, niv, dispo, et, contexte, but, principale=True, **kw):
        d = {"id": i, "titre": t, "donneur": ["selyne"], "principale": principale, "niveau": niv, "dispo": dispo,
             "contexte": contexte, "but": but, "etapes": et,
             "fin_effets": [{"do": "reward", "arg": {"gold": 900, "xp": 6000}}],
             "source": "Refonte missions 12/12/2026 (arc 17, dossier arc17_refonte.md, arc17_region_confins.md)"}
        d.update(kw); return d
    a.ajouter(Q_("a17_breche", "La brèche des cendres", 90, apres("a17_preuves"),
        [G((240, 480), "Acte I — Entrer dans la brèche au sud du Temple enfoui", "Une faille de cendres blanches ; au-delà, l'air est immobile.", dialogue="a17_breche_seuil"),
         K('horreur', 3, "Acte II — Les horreurs de la lisière", (240, 500)),
         G((240, 512), "Acte III — Atteindre le Seuil des Cendres blanches", "Le Seuil : une plaine de cendres blanches sans vent.")],
        "Au sud du Temple enfoui, une brèche mène à une région que personne n'a cartographiée.", "Franchir la brèche."), apres='a17_preuves')
    a.ajouter(Q_("a17_confins", "La mer des reflets", 90, apres("a17_breche"),
        [G((214, 538), "Acte I — Traverser la Mer des Reflets", "L'eau montre ce que vous avez affronté.", dialogue="a17_reflets"),
         K('ombre_errante', 3, "Acte II — Des reflets d'ombres errantes sortent de l'eau", (216, 540)),
         K('cultiste_nyx', 3, "Acte III — Des reflets de cultistes", (220, 548)),
         G((262, 545), "Acte IV — Rejoindre l'Escalier des Sceaux", "Un escalier de pierre noire, quatre paliers.")],
        "La mer des reflets défie les voyageurs avec leurs propres victoires.", "Traverser la mer des reflets."), apres='a17_breche')
    a.ajouter(Q_("a17_escalier", "L'escalier des sceaux", 90, apres("a17_confins"),
        [G((262, 548), "Acte I — Premier palier : les premiers sceaux", "Un sceau noir fendu, encore tiède."),
         K('loup_corrompu', 3, "Acte II — Deuxième palier : la meute des sceaux", (264, 552)),
         G((258, 556), "Acte III — Pierre gravée 1 : le signe du seuil", "Le premier signe : un trait horizontal."),
         G((254, 558), "Acte III — Pierre gravée 2 : le signe du souffle", "Le deuxième signe : un cercle ouvert."),
         G((250, 560), "Acte III — Pierre gravée 3 : le signe du sceau", "Le troisième signe : deux lignes brisées."),
         G((246, 562), "Acte III — Pierre gravée 4 : le signe du Foyer", "Le quatrième signe : un cercle plein. La porte répond.", dialogue="a17_escalier_porte"),
         K('horreur', 2, "Acte IV — Quatrième palier : les gardiens du Foyer", (250, 564)),
         G((240, 566), "Acte V — Atteindre le Foyer", "Le Foyer : l'origine des sceaux noirs. Quelque chose y attend.")],
        "L'escalier des Sceaux monte au Foyer du Premier Souffle, où Nyrathos est né.", "Gravir l'escalier."), apres='a17_confins')
    a.ajouter(Q_("a17_oracle", "L'Oracle enfoui", 92, flag_et("arc15_termine", "a17_combat"),
        [G((272, 480), "Acte I — Retrouver l'Oracle enfoui au Temple", "L'Oracle enfoui dort sous le Temple.", dialogue="a17_oracle"),
         K('boss_temple', 1, "Acte II — Affronter l'Oracle enfoui", (272, 484)),
         G((206, 560), "Acte III — La Salle des Absents (Confins)", "Les mains des donneurs de dons, gravées dans la pierre.", dialogue="a17_absents")],
        "Une épreuve facultative réservée à ceux qui ont tout vu.", "Vaincre l'Oracle enfoui.", principale=False,
        fin_effets=[{"do": "reward", "arg": {"gold": 3000, "xp": 20000}}]), apres='a17_retour')
    c = a.par_id['a17_combat']
    c['dispo'] = {"all": [{"flag": "arc16_termine"}, {"quest": "a17_escalier", "st": "done"}]}
    c['etapes'] = [G((240, 566), "Acte I — Le Foyer : se préparer", "Le Foyer attend.", dialogue="a17_foyer"),
                   DEF((240, 564), "Acte II — Tenir le Foyer pendant que les sceaux se rouvrent", 30, 10),
                   K('horreur', 3, "Acte II — Les horreurs du Foyer", (244, 562)),
                   K('cultiste_nyx', 3, "Acte II — Les cultistes du Foyer", (236, 562)),
                   K('loup_corrompu', 3, "Acte II — La meute du Foyer", (240, 558)),
                   K('boss_corrompues', 1, "Acte III — Affronter Nyrathos : Le Voilé, La Rupture, Les Visages, Le Sans-Visage", (240, 566))]
    a.fin()

def arc01():
    a = Q(1); v = a.vieux
    o = v('q005')
    a.set('q005', [G((74, 33), "Acte I — Remonter vers la lisière est de la forêt", "Des traces de charrette et de bottes ferrées : le camp est proche."),
        K('goblin_rogue', 3, "Acte II — Éclaireurs gobelins sur la piste", (76, 33)),
        K('orc_warrior', 3, "Acte III — Le camp fortifié : la garde de Grakhul", (80, 33)),
        o[0],
        G((48, 7), "Acte IV — La clairière du chef", "Le chef orque vous attend dans la clairière."),
        K('boss_orc_chief', 1, "Acte IV — Affronter Grakhul", (48, 8)),
        G((49, 9), "Acte V — Fouiller les restes de Grakhul", "Sur le bouclier, un cercle brisé gravé ; à côté, une fiole vide : quelqu'un lui avait donné du courage en bouteille."),
        o[1]])
    o = v('q008')
    a.set('q008', [G((21, 15), "Acte I — La stèle de l'Éclipse", "La brume y est plus dense."), G((9, 19), "Acte II — L'ossuaire : la brume se resserre", "Les pierres vibrent faiblement."),
        o[0], o[1], o[2]])
    for st in a.par_id['q064']['etapes']:
        if st['type'] == 'kill': st['cible'] = ['wolf_brute']
    a.fin()
