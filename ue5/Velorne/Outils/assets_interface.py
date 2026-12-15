# Liste officielle des images d'interface de Vélorne : noms, tailles, transparence, usage.
# Source de vérité unique : le code (VelorneHUD.cpp) charge ces fichiers dans ../Interface/<nom>.png.
#
# Usage :
#   python assets_interface.py --verifier            contrôle les fichiers de ../Interface (présence, taille, transparence)
#   python assets_interface.py --ajuster DEPOT [--cle R,G,B]
#                                                    prend les images brutes du dossier DEPOT (nom = nom du fichier voulu),
#                                                    retire un fond uni (--cle), recadre, met à la taille exacte, écrit dans ../Interface
#   python assets_interface.py --markdown            affiche les tableaux de la liste (pour LISTE_ASSETS_INTERFACE.md)
import os, sys, argparse
from PIL import Image

ICI = os.path.dirname(os.path.abspath(__file__))
DEST = os.path.join(ICI, '..', 'Interface')

# (nom, largeur, hauteur, mode, tranche, usage)
#   mode : 'alpha' = RGBA fond transparent ; 'opaque' = RGB sans transparence ; 'vignette' = RGBA, centre transparent
#   tranche : pixels de bord fixes si l'image est étirée en 9 tranches par le code (sinon 0)
GROUPES = [
    ('Structure : cadres, cases, boutons, barres (étirés par le code)', [
        ('ui_cadre', 256, 256, 'alpha', 64, 'Cadre de tous les panneaux. Coins 64 px ornés ; bords unis ou à motif répétable ; centre sombre uni.'),
        ('ui_case', 128, 128, 'alpha', 32, 'Case d\'objet, d\'équipement et de magie. Lisible à 42 px à l\'écran.'),
        ('ui_bouton', 128, 128, 'alpha', 32, 'Bouton et pastille de touche, état normal. Bord fin sur l\'écran (10 px).'),
        ('ui_bouton_actif', 128, 128, 'alpha', 32, 'Même bouton, état sélectionné ou survolé : liseré doré allumé.'),
        ('ui_barre_cadre', 128, 32, 'alpha', 12, 'Cadre des barres PV / PM / Endurance / boss. Centre sombre (la jauge se dessine par-dessus).'),
        ('ui_barre_eclat', 256, 32, 'opaque', 0, 'Remplissage des jauges : gris clair NEUTRE, reflet vitreux. La couleur (rouge, bleu, jaune) est appliquée par le code.'),
        ('ui_embout', 96, 48, 'alpha', 0, 'Embout ornemental gauche de la barre de boss. Le code le retourne pour le côté droit.'),
        ('ui_coin', 64, 64, 'alpha', 0, 'Ornement d\'angle HAUT-GAUCHE. Le code le retourne pour les trois autres coins.'),
        ('ui_medaillon', 64, 64, 'alpha', 0, 'Médaillon rond de touche (centre libre : la lettre est dessinée par le code). Métal neutre.'),
        ('ui_anneau', 128, 128, 'alpha', 0, 'Anneau doré du portrait. Ouverture centrale transparente d\'au moins 88 % de la largeur.'),
        ('ui_halo', 128, 128, 'alpha', 0, 'Lueur radiale blanche douce, centre opaque, bord transparent (mode additif, teintée par le code).'),
        ('ui_puce', 48, 48, 'alpha', 0, 'Puce de liste (petit losange ou éclat doré).'),
        ('ui_embleme', 128, 160, 'alpha', 0, 'Bannière verticale de la fiche personnage : tissu bleu nuit, emblème d\'arbre argenté (voir image 6).'),
        ('ui_vignette', 960, 540, 'vignette', 0, 'Assombrissement des bords, centre entièrement transparent (derrière les panneaux de la fiche).'),
        ('ui_fond', 1920, 1080, 'opaque', 0, 'Fond peint plein écran des menus : citadelle et ciel de nuit, flou, sombre, peu contrasté (le texte doit rester lisible).'),
    ]),
    ('Icônes de navigation (barre d\'onglets, bas d\'écran)', [
        ('icone_perso', 128, 128, 'alpha', 0, 'Personnage : silhouette de chevalier ou casque.'),
        ('icone_sac', 128, 128, 'alpha', 0, 'Inventaire : sac ou besace.'),
        ('icone_carte', 128, 128, 'alpha', 0, 'Carte : parchemin ou rose des vents.'),
        ('icone_quetes', 128, 128, 'alpha', 0, 'Quêtes : parchemin avec sceau ou point d\'exclamation.'),
        ('icone_groupe', 128, 128, 'alpha', 0, 'Social / groupe : deux ou trois silhouettes.'),
        ('icone_reglages', 128, 128, 'alpha', 0, 'Réglages : engrenage.'),
        ('icone_menu', 128, 128, 'alpha', 0, 'Menu : sceau ou blason.'),
        ('icone_epee', 128, 128, 'alpha', 0, 'Compétences, attaque : épée.'),
    ]),
    ('Familles de magie (barre de compétences, écran Magies)', [
        ('icone_feu', 256, 256, 'alpha', 0, 'Feu : flamme ou phénix stylisé, rouge-orange.'),
        ('icone_glace', 256, 256, 'alpha', 0, 'Glace : cristal, bleu givre.'),
        ('icone_foudre', 256, 256, 'alpha', 0, 'Foudre : éclair, jaune-blanc.'),
        ('icone_ombre', 256, 256, 'alpha', 0, 'Ombre : volutes violettes (voir Dix Ombres, image 5).'),
        ('icone_lumiere', 256, 256, 'alpha', 0, 'Lumière : soleil ou étoile, or clair.'),
        ('icone_vent', 256, 256, 'alpha', 0, 'Vent : spirale ou aile, vert-bleu pâle. Sert aussi pour « Lévitation ».'),
        ('icone_nature', 256, 256, 'alpha', 0, 'Nature / terre : feuille, racine ou pierre, vert.'),
        ('icone_arcane', 256, 256, 'alpha', 0, 'Arcane : rune ou sceau violet-bleu. Icône par défaut de toute magie sans famille connue.'),
    ]),
    ('Attributs, ressources, statistiques', [
        ('attr_force', 128, 128, 'alpha', 0, 'Force : poing rouge.'),
        ('attr_magie', 128, 128, 'alpha', 0, 'Magie : étoile ou orbe violet.'),
        ('attr_intelligence', 128, 128, 'alpha', 0, 'Intelligence : livre ouvert bleu.'),
        ('attr_vitalite', 128, 128, 'alpha', 0, 'Vitalité : cœur vert.'),
        ('attr_agilite', 128, 128, 'alpha', 0, 'Agilité : aile dorée.'),
        ('res_pv', 128, 128, 'alpha', 0, 'Points de vie : cœur rouge.'),
        ('res_pm', 128, 128, 'alpha', 0, 'Points de magie : cristal bleu.'),
        ('res_end', 128, 128, 'alpha', 0, 'Endurance : éclair jaune ou doré.'),
        ('stat_defphys', 128, 128, 'alpha', 0, 'Défense physique : bouclier acier.'),
        ('stat_defmag', 128, 128, 'alpha', 0, 'Défense magique : bouclier bleu runique.'),
    ]),
    ('Équipement (une icône par emplacement ; le code choisit selon l\'emplacement de l\'objet)', [
        ('slot_arme', 128, 128, 'alpha', 0, 'Arme : épée (image 6).'),
        ('slot_tete', 128, 128, 'alpha', 0, 'Tête : casque.'),
        ('slot_torse', 128, 128, 'alpha', 0, 'Torse : plastron.'),
        ('slot_gants', 128, 128, 'alpha', 0, 'Mains : gantelets.'),
        ('slot_jambes', 128, 128, 'alpha', 0, 'Jambes : jambières.'),
        ('slot_bottes', 128, 128, 'alpha', 0, 'Pieds : bottes.'),
        ('slot_acc1', 128, 128, 'alpha', 0, 'Accessoire 1 : collier à pendentif.'),
        ('slot_acc2', 128, 128, 'alpha', 0, 'Accessoire 2 : bague à gemme.'),
        ('slot_acc3', 128, 128, 'alpha', 0, 'Accessoire 3 : ceinture.'),
        ('slot_acc4', 128, 128, 'alpha', 0, 'Accessoire 4 : gemme ou talisman.'),
    ]),
    ('Consommables, objets, portrait', [
        ('conso_vie', 128, 128, 'alpha', 0, 'Potion de soin : fiole rouge.'),
        ('conso_mana', 128, 128, 'alpha', 0, 'Potion de magie : fiole bleue.'),
        ('conso_autre', 128, 128, 'alpha', 0, 'Autre consommable : fiole ou ration, teinte neutre verte ou ambrée.'),
        ('item_materiau', 128, 128, 'alpha', 0, 'Matériau : minerai, cuir ou herbe.'),
        ('item_quete', 128, 128, 'alpha', 0, 'Objet de quête : lettre ou clé scellée.'),
        ('portrait_rond', 256, 256, 'alpha', 0, 'Portrait du héros, recadré en cercle, coins transparents (l\'anneau est ajouté par le code).'),
    ]),
]

SPEC = [(n, w, h, m, b, u) for _, L in GROUPES for (n, w, h, m, b, u) in L]


def verifier():
    ok = True
    for n, w, h, m, b, u in SPEC:
        p = os.path.join(DEST, n + '.png')
        if not os.path.exists(p):
            print('MANQUE   ', n); ok = False; continue
        im = Image.open(p)
        pb = []
        if im.size != (w, h): pb.append('taille %dx%d (attendu %dx%d)' % (im.size[0], im.size[1], w, h))
        if m in ('alpha', 'vignette'):
            if im.mode != 'RGBA': pb.append('mode %s (RGBA attendu)' % im.mode)
            else:
                lo, hi = im.getchannel('A').getextrema()
                if lo == 255: pb.append('aucune transparence (fond plein)')
                if m == 'vignette':
                    c = im.crop((w // 4, h // 4, 3 * w // 4, 3 * h // 4)).getchannel('A').getextrema()[1]
                    if c > 40: pb.append('centre pas assez transparent')
        else:
            if im.mode == 'RGBA' and im.getchannel('A').getextrema()[0] < 255: pb.append('fond censé être opaque')
        if pb: print('A CORRIGER', n, '-', '; '.join(pb)); ok = False
        else: print('ok       ', n)
    print('\nRésultat :', 'tout est conforme' if ok else 'des fichiers sont à corriger')
    return ok


def ajuster(depot, cle):
    spec = {n: (w, h, m, b) for n, w, h, m, b, u in SPEC}
    for f in sorted(os.listdir(depot)):
        n, ext = os.path.splitext(f)
        if ext.lower() not in ('.png', '.jpg', '.jpeg', '.webp') or n not in spec:
            if ext.lower() in ('.png', '.jpg', '.jpeg', '.webp'): print('IGNORÉ (nom inconnu)', f)
            continue
        w, h, m, b = spec[n]
        im = Image.open(os.path.join(depot, f)).convert('RGBA')
        if cle and m != 'opaque':
            px = im.load(); r0, g0, b0 = cle
            for y in range(im.height):
                for x in range(im.width):
                    r, g, b, a = px[x, y]
                    d = max(abs(r - r0), abs(g - g0), abs(b - b0))
                    if d < 40: px[x, y] = (r, g, b, 0)
                    elif d < 90: px[x, y] = (r, g, b, int(255 * (d - 40) / 50))
        if m == 'alpha':   # recadre sur le contenu, centre dans un carré aux proportions voulues
            bb = im.getchannel('A').getbbox()
            if bb: im = im.crop(bb)
            if b:   # image étirée en 9 tranches : le dessin remplit toute l'image
                im = im.resize((w, h), Image.LANCZOS); im.save(os.path.join(DEST, n + '.png')); print('écrit', n, im.size); continue
            s = min(w / im.width, h / im.height) * 0.96
            nw, nh = max(1, round(im.width * s)), max(1, round(im.height * s))
            im = im.resize((nw, nh), Image.LANCZOS)
            c = Image.new('RGBA', (w, h), (0, 0, 0, 0)); c.paste(im, ((w - nw) // 2, (h - nh) // 2), im); im = c
        else:
            im = im.resize((w, h), Image.LANCZOS)
            if m == 'opaque': im = im.convert('RGB')
        im.save(os.path.join(DEST, n + '.png')); print('écrit', n, im.size)


def markdown():
    for titre, L in GROUPES:
        print('\n### ' + titre + '\n')
        print('| Fichier | Taille (px) | Fond | 9 tranches | Rôle et contenu |')
        print('|---|---|---|---|---|')
        for n, w, h, m, b, u in L:
            fond = {'alpha': 'transparent', 'opaque': 'opaque', 'vignette': 'centre transparent'}[m]
            print('| `%s.png` | %d × %d | %s | %s | %s |' % (n, w, h, fond, ('bord %d px' % b) if b else '—', u))


if __name__ == '__main__':
    ap = argparse.ArgumentParser()
    ap.add_argument('--verifier', action='store_true'); ap.add_argument('--markdown', action='store_true')
    ap.add_argument('--ajuster'); ap.add_argument('--cle')
    a = ap.parse_args()
    if a.markdown: markdown()
    elif a.ajuster: ajuster(a.ajuster, tuple(int(v) for v in a.cle.split(',')) if a.cle else None)
    else: sys.exit(0 if verifier() else 1)
