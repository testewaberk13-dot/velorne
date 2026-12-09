# -*- coding: utf-8 -*-
"""Génère Content/Data/fiches/arsenal.json : les 7 familles d'armes de Vélorne (dossiers du créateur, 09/12/2026).

Sources : Partie 3 (arbres et combos des huit familles), Dossier intégral Katana V2.0 + V2.1 (arbitrages validés),
Épée classique V1.1, Épée lourde V1.0, Dagues V2.0, Lance V1.0, Faux V1.0, Bouclier V1.0.
Les noms, attaques, combos, techniques, arbres et rangs viennent des dossiers. Les durées, portées et multiplicateurs
non chiffrés dans les dossiers sont des valeurs de prototypage (CHOIX_A_VALIDER.md, entrée 177).

Notation des combos (Partie 3, § 2) : L légère, H lourde, C chargée (maintenir puis relâcher), R attaque de course,
A attaque aérienne légère, J attaque aérienne lourde ; jetons de contexte (sans attaque) : D esquive, P parade parfaite
ou interception, V déviation (bouclier), B blocage réussi (bouclier), G posture de dégainage (katana).
Lancer : python3 generer_arsenal.py  (échoue si deux combos demandent deux attaques différentes pour la même entrée).
"""
import json, os, sys

ICI = os.path.dirname(os.path.abspath(__file__))
SORTIE = os.path.join(ICI, "..", "Velorne", "Content", "Data", "fiches", "arsenal.json")

# ---------------------------------------------------------------- valeurs communes (Partie 3 § 13, Katana Parties V, VII, XI, XII)
COUTS = {"leger": 6, "lourd": 16, "charge": 22, "esquive": 25, "parade_reussie": 8, "parade_impact": 12, "sprint": 6}
MULT = {"leger": 0.80, "combo": 0.90, "final": 1.10, "lourd": 1.50, "charge": 1.90, "riposte": 1.35, "aerien": 1.20}
# durées de base (s) : préparation, fenêtre active, récupération, fenêtre d'enchaînement (Katana § 5.3 : légère 180–280 ms,
# lourde 120–200 ms, chargée 100–180 ms, riposte 200–300 ms, dégainage 150–250 ms)
BASE = {
    "leger":     (0.12, 0.08, 0.26, 0.23),
    "lourd":     (0.30, 0.10, 0.45, 0.16),
    "charge":    (0.18, 0.12, 0.55, 0.14),
    "course":    (0.10, 0.10, 0.34, 0.20),
    "esquive":   (0.08, 0.08, 0.30, 0.22),
    "aerien":    (0.12, 0.12, 0.34, 0.20),
    "riposte":   (0.06, 0.08, 0.30, 0.25),
    "degainage": (0.08, 0.06, 0.32, 0.20),
    "special":   (0.35, 0.12, 0.55, 0.15),
}
MULT_TYPE = {"leger": MULT["leger"], "lourd": MULT["lourd"], "charge": MULT["charge"], "course": MULT["combo"], "esquive": MULT["combo"],
             "aerien": MULT["aerien"], "riposte": MULT["riposte"], "degainage": 1.20, "special": 2.0}
RECUL = {"leger": 110, "lourd": 220, "charge": 260, "course": 150, "esquive": 120, "aerien": 160, "riposte": 180, "degainage": 160, "special": 240}
ETOURDIT = {"leger": 0.0, "lourd": 0.15, "charge": 0.3, "course": 0.0, "esquive": 0.0, "aerien": 0.1, "riposte": 0.2, "degainage": 0.1, "special": 0.3}
PRESSION = {"leger": 10, "lourd": 30, "charge": 45, "course": 14, "esquive": 12, "aerien": 20, "riposte": 28, "degainage": 22, "special": 50}
SEUILS_MAITRISE = [0, 300, 900, 2000, 4500]   # proposition (Partie 3 § 11.2 : « seuils à définir »)

def A(i, nom, t, forme="arc", tags="", **o):
    return dict(id=i, nom=nom, type=t, forme=forme, tags=[x for x in tags.split() if x], **o)

def C(i, nom, seq, attaques, cat="fondamental", rang=1, **o):
    return dict(id=i, nom=nom, sequence=seq.split("-"), attaques=attaques, categorie=cat, rang=rang, **o)

def T(i, nom, rang, cout, texte, attaque=None, recharge=8.0, **o):
    return dict(id=i, nom=nom, rang=rang, cout=cout, texte=texte, attaque=attaque, recharge=recharge, **o)

def N(i, nom, texte, effets):
    return dict(id=i, nom=nom, texte=texte, effets=effets)

FAMILLES = []

# ================================================================ KATANA (Partie 3 § 3, Dossier V2.0, arbitrages V2.1)
FAMILLES.append(dict(
    id="katana", nom="Katana", style="katana",
    identite="Précision, contre, dégainage, enchaînement.",
    signature="Dégainage libre, parade de précision, deux prises (une main / deux mains).",
    forces="Punition des ouvertures, ripostes, dégainage.",
    faiblesses="Moins efficace encerclé ; lecture des attaques exigée ; une parade ratée laisse une ouverture.",
    affinite_force=0.70, affinite_secondaire="Agilité", vitesse=0.9, portee=1.5, angle=0.9, longueur=1.5,
    parade=dict(parfaite=0.12, normale=0.25, recuperation=0.45, garde=0.35, deplacement=0.45),
    couts={}, configurations=["deux_mains", "une_main"], postures=["neutre", "degainage"],
    rangs=["Découverte", "Initié", "Confirmé", "Expert", "Maître"],
    branches=["Coupe", "Dégainage", "Contre"],
    attaques=[
        A("KAT-A01", "Coupe horizontale droite", "leger", tags="coupe", sens=1),
        A("KAT-A02", "Coupe horizontale inversée", "leger", tags="coupe", sens=-1),
        A("KAT-A03", "Coupe diagonale descendante", "leger", tags="coupe"),
        A("KAT-A04", "Coupe diagonale ascendante", "leger", tags="coupe"),
        A("KAT-A05", "Coupe remontante", "leger", tags="coupe"),
        A("KAT-A06", "Estoc court", "leger", "ligne", "estoc", portee=1.7, largeur=0.6),
        A("KAT-A07", "Coupe inversée", "leger", tags="coupe", sens=-1),
        A("KAT-H01", "Coupe descendante puissante", "lourd", tags="coupe", angle=0.7),
        A("KAT-H02", "Coupe horizontale puissante", "lourd", tags="coupe", angle=1.3, recuperation=0.55),
        A("KAT-H03", "Frappe concentrée", "lourd", tags="coupe deux_mains"),
        A("KAT-H04", "Estoc puissant", "lourd", "ligne", "estoc", portee=1.9, largeur=0.6),
        A("KAT-H05", "Coupe de rupture", "lourd", tags="coupe rupture", pression=60),
        A("KAT-C01", "Coupe concentrée", "charge", tags="coupe"),
        A("KAT-C02", "Dégainage chargé", "charge", tags="degainage coupe", posture="degainage"),
        A("KAT-C03", "Frappe descendante chargée", "charge", tags="coupe engage", angle=0.7, recuperation=0.7),
        A("KAT-M01", "Attaque de course", "course", tags="coupe", avance=1.0),
        A("KAT-M02", "Attaque après esquive latérale", "esquive", tags="coupe"),
        A("KAT-M03", "Attaque de poursuite", "esquive", tags="coupe", avance=1.4, mult=1.0),
        A("KAT-M04", "Attaque de retrait", "esquive", tags="coupe", avance=-0.9),
        A("KAT-J01", "Coupe aérienne horizontale", "aerien", tags="coupe"),
        A("KAT-J02", "Coupe aérienne descendante", "aerien", tags="coupe"),
        A("KAT-J03", "Double coupe aérienne", "aerien", tags="coupe", coups=2, mult=0.75),
        A("KAT-J04", "Frappe d'atterrissage", "aerien", "cercle", "coupe", portee=1.6, mult=1.4, recuperation=0.45),
        A("KAT-R01", "Riposte horizontale", "riposte", tags="coupe"),
        A("KAT-R02", "Riposte verticale", "riposte", tags="coupe"),
        A("KAT-R03", "Riposte avec dégainage", "riposte", tags="coupe degainage", mult=1.5),
        A("KAT-R04", "Riposte lourde", "riposte", tags="coupe", mult=1.6, recuperation=0.4),
        A("KAT-D01", "Dégainage rapide", "degainage", tags="degainage coupe rapide", posture="degainage"),
        A("KAT-D02", "Coupe silencieuse", "degainage", tags="degainage coupe", posture="degainage", mult=1.6, preparation=0.14),
        A("KAT-D03", "Dégainage de poursuite", "degainage", tags="degainage coupe", posture="degainage", avance=2.0, mult=1.3),
        A("KAT-D04", "Double dégainage", "degainage", tags="degainage coupe", coups=2, mult=0.9),
        A("K-S01", "Issen — la ligne décisive", "special", "ligne", "coupe degainage", portee=4.0, largeur=1.0, mult=2.2, avance=3.5, preparation=0.45),
        A("K-S02", "Danse des lames", "special", tags="coupe", coups=5, mult=0.7, preparation=0.2, active=0.6),
        A("K-S03", "Sentence", "special", tags="coupe engage rupture", angle=0.7, mult=2.6, pression=80, preparation=0.55, recuperation=0.75),
        A("K-S04", "Retour du silence", "special", tags="coupe riposte", mult=2.0, preparation=0.08),
        A("K-S05", "Dernier Horizon", "special", tags="coupe engage", portee=3.0, angle=1.4, mult=3.5, preparation=0.9, recuperation=0.9, pression=90),
    ],
    combos=[
        C("K-C01", "Les quatre coupes", "L-L-L-L", ["KAT-A01", "KAT-A02", "KAT-A05", "KAT-A03"]),
        C("K-C02", "Conclusion lourde", "L-L-H", ["KAT-A01", "KAT-A02", "KAT-H01"]),
        C("K-C03", "Variation", "L-H-L", ["KAT-A01", "KAT-H04", "KAT-A07"], "avancé", 2, noeud="KC-03"),
        C("K-C04", "Engagement", "H-L-L", ["KAT-H03", "KAT-A04", "KAT-A06"], "avancé", 2, config="deux_mains"),
        C("K-C05", "Riposte", "P-L-H", [None, "KAT-R01", "KAT-R04"], "avancé", 2),
        C("K-C06", "Danse du sabre", "D-L-L-H", [None, "KAT-M02", "KAT-A03", "KAT-H01"], "avancé", 2),
        C("K-C07", "Rupture du fourreau", "C-L-H", ["KAT-C01", "KAT-A06", "KAT-H05"], "avancé", 3),
        C("K-C08", "Attaque de course", "R-L-H", ["KAT-M01", "KAT-A02", "KAT-H02"], "avancé", 2),
        C("K-C09", "Chute du dragon", "A-A-J", ["KAT-J02", "KAT-J03", "KAT-J04"], "avancé", 2),
        C("K-C10", "Contre expert", "P-L-C", [None, "KAT-R01", "KAT-C03"], "expert", 4, noeud="KR-04"),
        C("K-C11", "Interruption et déplacement", "L-D-L", ["KAT-A01", None, "KAT-M04"], "avancé", 3, config="une_main"),
        C("K-C12", "Combo mobile", "L-L-D-H", ["KAT-A01", "KAT-A02", None, "KAT-M03"], "expert", 4, config="une_main"),
        C("K-C13", "Dégainage offensif", "G-L-H", [None, "KAT-D01", "KAT-H04"], "avancé", 2),
        C("K-C14", "Coupe préparée", "G-C", [None, "KAT-C02"], "fondamental", 1),
        C("K-C15", "Contre du maître", "P-H-L-L", [None, "KAT-R02", "KAT-A03", "KAT-A05"], "expert", 3, noeud="KR-03"),
        C("K-D02", "Coupe silencieuse", "G-H", [None, "KAT-D02"], "avancé", 2, noeud="KD-02"),
        C("K-D04", "Dégainage de poursuite", "G-R", [None, "KAT-D03"], "avancé", 3, noeud="KD-04"),
        C("K-D05", "Double dégainage", "G-L-L", [None, "KAT-D01", "KAT-D04"], "expert", 3, noeud="KD-05"),
        C("K-R03", "Riposte du fourreau", "P-H-H", [None, "KAT-R02", "KAT-R03"], "avancé", 2),
    ],
    techniques=[
        T("K-S04", "Retour du silence", 2, 18, "Riposte après une parade parfaite compatible.", "K-S04", 4.0, riposte=True),
        T("K-S01", "Issen — la ligne décisive", 3, 20, "Concentration brève puis coupe précise en ligne (ne traverse pas les murs).", "K-S01", 8.0),
        T("K-S02", "Danse des lames", 3, 28, "Plusieurs coupes enchaînées ; interruptible.", "K-S02", 10.0),
        T("K-S03", "Sentence", 4, 32, "Frappe descendante qui met la garde sous pression.", "K-S03", 10.0),
        T("K-S05", "Dernier Horizon", 5, 45, "Technique de maîtrise : préparation concentrée puis coupe puissante.", "K-S05", 20.0),
    ],
    arbre={
        "Coupe": [
            N("KC-01", "Coupe nette", "Améliore la précision de l'attaque fondamentale.", ["mult:coupe:0.06"]),
            N("KC-02", "Double entaille", "Débloque une deuxième coupe dans une transition.", ["fenetre:leger:0.05"]),
            N("KC-03", "Coupe inversée", "Débloque le combo Variation (L-H-L).", ["combo:K-C03"]),
            N("KC-04", "Tranchant prolongé", "Améliore légèrement la portée de certaines coupes.", ["portee:coupe:0.2"]),
            N("KC-05", "Coupe de rupture", "Met davantage la garde adverse sous pression.", ["pression:lourd:0.4"]),
            N("KC-06", "Dernière ligne", "Renforce la coupe qui conclut un combo complet.", ["mult:final:0.15"]),
        ],
        "Dégainage": [
            N("KD-01", "Dégainage rapide", "Réduit la préparation des attaques de dégainage.", ["preparation:degainage:-0.25"]),
            N("KD-02", "Coupe silencieuse", "Attaque de dégainage puissante depuis la posture (G-H).", ["combo:K-D02"]),
            N("KD-03", "Retour du fourreau", "Après une coupe de dégainage, retour en posture de dégainage.", ["retour_fourreau"]),
            N("KD-04", "Dégainage de poursuite", "Attaque de suivi contre un ennemi en recul (G-R).", ["combo:K-D04"]),
            N("KD-05", "Double dégainage", "Deux frappes de dégainage successives (G-L-L).", ["combo:K-D05"]),
            N("KD-06", "Maîtrise du fourreau", "Élargit la fenêtre du dégainage parfait et renforce le dégainage.", ["parfait:0.06", "mult:degainage:0.10"]),
        ],
        "Contre": [
            N("KR-01", "Lecture du mouvement", "Fenêtre de parade parfaite un peu plus large.", ["parade:0.02"]),
            N("KR-02", "Riposte précise", "Fenêtre de riposte plus longue après une parade parfaite.", ["riposte:0.10"]),
            N("KR-03", "Contre tranchant", "Débloque le Contre du maître (P-H-L-L).", ["combo:K-C15"]),
            N("KR-04", "Punition immédiate", "Débloque le Contre expert (P-L-C) et renforce les ripostes.", ["combo:K-C10", "mult:riposte:0.10"]),
            N("KR-05", "Garde inversée", "Les parades coûtent moins d'endurance.", ["cout:parade:-0.25"]),
            N("KR-06", "Maître du contre", "Chaîne parade-riposte plus fluide.", ["riposte:0.10", "fenetre:riposte:0.05"]),
        ],
    },
))

# ================================================================ ÉPÉE CLASSIQUE (Partie 3 § 4, Dossier V1.1)
FAMILLES.append(dict(
    id="epee", nom="Épée classique", style="epee",
    identite="Polyvalence, adaptation, équilibre : couper, estoquer, contrôler, riposter.",
    signature="Transitions libres entre coupes, estocs et frappes ; défense active directionnelle.",
    forces="Répond à presque toutes les situations ; ripostes variées.",
    faiblesses="N'excelle pas automatiquement dans une spécialité ; dépend du choix des techniques.",
    affinite_force=0.85, affinite_secondaire="", vitesse=1.0, portee=1.4, angle=1.0, longueur=1.4,
    parade=dict(parfaite=0.12, normale=0.25, recuperation=0.45, garde=0.30, deplacement=0.45),
    couts={}, rangs=["Découverte", "Initié", "Confirmé", "Expert", "Maître"],
    branches=["Coupes", "Estoc", "Défense"],
    attaques=[
        A("EP-L1", "Coupe horizontale droite", "leger", tags="coupe", sens=1),
        A("EP-L2", "Coupe horizontale inversée", "leger", tags="coupe", sens=-1),
        A("EP-L3", "Coupe diagonale descendante", "leger", tags="coupe"),
        A("EP-L4", "Coupe diagonale montante", "leger", tags="coupe"),
        A("EP-L5", "Estoc direct", "leger", "ligne", "estoc", portee=1.8, largeur=0.6),
        A("EP-L6", "Estoc décalé", "leger", "ligne", "estoc", portee=1.7, largeur=0.6),
        A("EP-L7", "Coupe circulaire courte", "leger", "cercle", "coupe circulaire", portee=1.2, recuperation=0.34),
        A("EP-L8", "Frappe au pommeau", "leger", tags="frappe", portee=0.8, pression=30, etourdit=0.2),
        A("EP-H1", "Grande coupe descendante", "lourd", tags="coupe", angle=0.7),
        A("EP-H2", "Coupe horizontale puissante", "lourd", tags="coupe", angle=1.4),
        A("EP-H3", "Estoc lourd", "lourd", "ligne", "estoc", portee=2.0, largeur=0.6),
        A("EP-H4", "Coupe ascendante lourde", "lourd", tags="coupe"),
        A("EP-H5", "Frappe avec la garde", "lourd", tags="frappe interruption", portee=0.9, etourdit=0.35, pression=45),
        A("EP-H6", "Coupe tournante engagée", "lourd", "cercle", "coupe circulaire", portee=1.5, recuperation=0.6),
        A("EP-C1", "Estoc de rupture", "charge", "ligne", "estoc rupture", portee=2.1, largeur=0.6, pression=70),
        A("EP-C2", "Grande coupe verticale", "charge", tags="coupe", angle=0.7),
        A("EP-C3", "Double coupe chargée", "charge", tags="coupe", coups=2, mult=1.1),
        A("EP-C4", "Frappe de conclusion", "charge", tags="coupe", recuperation=0.7),
        A("EP-M1", "Coupe d'approche", "course", tags="coupe", avance=1.0),
        A("EP-M2", "Estoc en avancée", "course", "ligne", "estoc", avance=1.2, portee=1.8, largeur=0.6),
        A("EP-M3", "Coupe latérale", "esquive", tags="coupe"),
        A("EP-M4", "Attaque après esquive", "esquive", tags="coupe", mult=1.2, angle=1.3),
        A("EP-J1", "Coupe descendante aérienne", "aerien", tags="coupe"),
        A("EP-J2", "Estoc aérien", "aerien", "ligne", "estoc", portee=1.8, largeur=0.6),
        A("EP-J3", "Coupe ascendante de lancement", "aerien", tags="coupe"),
        A("EP-J4", "Frappe d'atterrissage", "aerien", "cercle", "coupe", portee=1.5, mult=1.35, recuperation=0.45),
        A("EP-R1", "Contre-estoc", "riposte", "ligne", "estoc", portee=1.8, largeur=0.6),
        A("EP-R2", "Riposte tranchante", "riposte", tags="coupe", mult=1.5),
        A("EP-S1", "Brèche royale", "special", "ligne", "estoc rupture", portee=2.2, largeur=0.7, mult=2.0, pression=80),
        A("EP-S2", "Danse des quatre coupes", "special", tags="coupe", coups=4, mult=0.8, active=0.5),
        A("EP-S4", "Sentence", "special", tags="coupe execution", mult=2.2, preparation=0.4),
        A("EP-S5", "Lame souveraine", "special", tags="coupe estoc", coups=5, mult=0.85, active=0.7, recuperation=0.7),
    ],
    combos=[
        C("E-C01", "Les trois temps", "L-L-L", ["EP-L1", "EP-L2", "EP-L5"]),
        C("E-C11", "Enchaînement équilibré", "L-L-H", ["EP-L1", "EP-L2", "EP-H1"]),
        C("E-C02", "Brèche (garde brisée)", "H-L-H", ["EP-H5", "EP-L3", "EP-H3"], "avancé", 2),
        C("E-C03", "Croisée", "L-H-H", ["EP-L1", "EP-H4", "EP-H1"], "avancé", 3),
        C("E-C04", "Chasseur", "R-L-H", ["EP-M1", "EP-L6", "EP-H3"], "avancé", 2),
        C("E-C12", "Percée", "R-H-L", ["EP-M1", "EP-M2", "EP-L5"], "avancé", 3),
        C("E-C05", "Tourbillon", "D-H-H", [None, "EP-M4", "EP-H6"], "avancé", 3),
        C("E-C06", "Contre-attaque", "P-L-L", [None, "EP-R1", "EP-L1"], "avancé", 2),
        C("E-C13", "Riposte du chevalier", "P-L-H", [None, "EP-R1", "EP-H1"], "avancé", 2),
        C("E-C07", "Punition", "D-L-H-C", [None, "EP-M3", "EP-H1", "EP-C4"], "expert", 4),
        C("E-C08", "Briseur", "H-H-C", ["EP-H5", "EP-H3", "EP-C2"], "expert", 4),
        C("E-C09", "Duel", "D-L-L-L", [None, "EP-M3", "EP-L2", "EP-L5"], "expert", 4),
        C("E-C10", "Dernier mot", "L-H-C", ["EP-L1", "EP-H4", "EP-C4"], "expert", 4),
        C("E-C14", "Combat aérien", "A-A-J", ["EP-J1", "EP-J3", "EP-J4"], "avancé", 2),
        C("E-C15", "Riposte lourde", "P-H", [None, "EP-R2"], "avancé", 2),
        C("E-C16", "Pommeau et estoc", "L-L-L-H", ["EP-L1", "EP-L2", "EP-L5", "EP-H3"], "avancé", 3, noeud="EB-04"),
    ],
    techniques=[
        T("EP-S1", "Brèche royale", 2, 20, "Attaque directe qui ouvre la défense adverse.", "EP-S1", 8.0),
        T("EP-S2", "Danse des quatre coupes", 3, 28, "Quatre attaques sur des trajectoires différentes.", "EP-S2", 10.0),
        T("EP-S3", "Rempart d'acier", 3, 18, "Garde renforcée 4 s : dégâts encaissés en garde réduits de moitié.", None, 12.0, buff="rempart", duree=4.0),
        T("EP-S4", "Sentence", 4, 32, "Frappe de conclusion sur une ouverture importante.", "EP-S4", 10.0),
        T("EP-S5", "Lame souveraine", 5, 40, "Enchaînement alternant coupes et estocs.", "EP-S5", 18.0),
    ],
    arbre={
        "Coupes": [
            N("EA-01", "Coupe affûtée", "Améliore les attaques de coupe.", ["mult:coupe:0.06"]),
            N("EA-02", "Double trajectoire", "Transition plus longue entre deux coupes.", ["fenetre:leger:0.05"]),
            N("EA-03", "Coupe de poursuite", "Renforce les attaques après déplacement.", ["mult:course:0.15", "mult:esquive:0.15"]),
            N("EA-04", "Rotation maîtrisée", "Meilleure exploitation de la coupe circulaire.", ["portee:circulaire:0.3", "recuperation:circulaire:-0.15"]),
            N("EA-05", "Coupe de rupture", "Pression accrue sur les gardes.", ["pression:coupe:0.3"]),
            N("EA-06", "Grand final", "Renforce l'attaque de conclusion.", ["mult:final:0.15"]),
        ],
        "Estoc": [
            N("EB-01", "Pointe précise", "Améliore l'estoc direct.", ["mult:estoc:0.08"]),
            N("EB-02", "Estoc décalé", "Portée des estocs accrue.", ["portee:estoc:0.2"]),
            N("EB-03", "Percée", "Pression des estocs sur une défense vulnérable.", ["pression:estoc:0.4"]),
            N("EB-04", "Contre-estoc", "Débloque Pommeau et estoc (L-L-L-H).", ["combo:E-C16"]),
            N("EB-05", "Poursuite", "Estocs après déplacement plus rapides.", ["preparation:course:-0.2"]),
            N("EB-06", "Ligne parfaite", "Estocs chargés renforcés.", ["mult:charge:0.12"]),
        ],
        "Défense": [
            N("EC-01", "Garde stable", "Garde moins coûteuse en endurance.", ["cout:garde:-0.2"]),
            N("EC-02", "Parade précise", "Fenêtre de parade parfaite plus large.", ["parade:0.02"]),
            N("EC-03", "Déviation", "Fenêtre de parade normale plus large.", ["parade_normale:0.04"]),
            N("EC-04", "Contre immédiat", "Fenêtre de riposte plus longue.", ["riposte:0.10"]),
            N("EC-05", "Riposte maîtrisée", "Ripostes renforcées.", ["mult:riposte:0.12"]),
            N("EC-06", "Duelliste", "Parades moins coûteuses.", ["cout:parade:-0.25"]),
        ],
    },
))

# ================================================================ ÉPÉE LOURDE (Partie 3 § 5, Dossier V1.0)
FAMILLES.append(dict(
    id="epee_lourde", nom="Épée lourde", style="epee_lourde",
    identite="Puissance, engagement, inertie et domination de l'espace.",
    signature="Inertie : préparation, engagement non annulable, impact, récupération.",
    forces="Impacts, pression sur la garde, contrôle de plusieurs adversaires proches.",
    faiblesses="Récupération plus longue ; cible mobile difficile ; attaque ratée risquée ; vulnérable pendant les charges.",
    affinite_force=1.00, affinite_secondaire="", vitesse=1.4, portee=1.8, angle=1.1, longueur=1.8,
    parade=dict(parfaite=0.10, normale=0.22, recuperation=0.50, garde=0.30, deplacement=0.40),
    couts={"leger": 8, "lourd": 20, "charge": 26},
    rangs=["Porteur", "Combattant", "Briseur", "Colosse", "Maître d'acier"],
    branches=["Destruction", "Domination", "Résistance"],
    attaques=[
        A("EL-L1", "Coupe latérale droite", "leger", tags="coupe", sens=1),
        A("EL-L2", "Coupe latérale gauche", "leger", tags="coupe", sens=-1),
        A("EL-L3", "Coupe diagonale descendante", "leger", tags="coupe"),
        A("EL-L4", "Coupe diagonale montante", "leger", tags="coupe"),
        A("EL-L5", "Frappe courte de proximité", "leger", tags="frappe", portee=1.0, pression=25),
        A("EL-L6", "Poussée de lame", "leger", "ligne", "poussee interruption", portee=1.4, largeur=0.9, recul=320, etourdit=0.3),
        A("EL-H1", "Fendeur de pierre", "lourd", tags="coupe engage", angle=0.6, mult=1.7, recuperation=0.6),
        A("EL-H2", "Grande coupe latérale", "lourd", tags="coupe engage", angle=1.5),
        A("EL-H3", "Briseur de garde", "lourd", tags="coupe engage rupture", angle=0.7, pression=75),
        A("EL-H4", "Coupe ascendante", "lourd", tags="coupe engage"),
        A("EL-H5", "Balayage circulaire", "lourd", "cercle", "coupe engage circulaire", portee=1.9, recuperation=0.7),
        A("EL-H6", "Frappe de pommeau renforcée", "lourd", tags="frappe interruption", portee=0.9, etourdit=0.35, pression=50),
        A("EL-H7", "Coupe de poursuite", "lourd", tags="coupe engage", avance=1.2),
        A("EL-H8", "Frappe de conclusion", "lourd", tags="coupe engage", mult=1.8, recuperation=0.65),
        A("EL-C1", "Écrasement du titan", "charge", tags="coupe engage rupture", angle=0.7, pression=80),
        A("EL-C2", "Faille terrestre", "charge", "ligne", "coupe engage", portee=3.5, largeur=1.0),
        A("EL-C3", "Marée d'acier", "charge", tags="coupe engage interruption", angle=1.6, etourdit=0.4),
        A("EL-C4", "Percée colossale", "charge", "ligne", "estoc engage", portee=2.0, largeur=0.9, avance=2.0),
        A("EL-C5", "Sentence du géant", "charge", tags="coupe engage", mult=2.3, recuperation=0.95),
        A("EL-M1", "Charge tranchante", "course", tags="coupe", avance=1.2),
        A("EL-M2", "Frappe d'interception", "esquive", tags="coupe interruption", etourdit=0.3, mult=1.1),
        A("EL-M3", "Coupe après esquive", "esquive", tags="coupe", mult=1.2),
        A("EL-M4", "Balayage de recul", "esquive", "cercle", "coupe circulaire", portee=1.7, avance=-0.8),
        A("EL-J1", "Écrasement aérien", "aerien", tags="coupe", angle=0.7, mult=1.4),
        A("EL-J2", "Coupe plongeante", "aerien", tags="coupe"),
        A("EL-J3", "Frappe ascendante", "aerien", tags="coupe"),
        A("EL-J4", "Impact d'atterrissage", "aerien", "cercle", "coupe", portee=1.6, mult=1.5, recuperation=0.6),
        A("EL-R1", "Contre puissant", "riposte", tags="frappe", mult=1.3, etourdit=0.3),
        A("EL-R2", "Fendeur de riposte", "riposte", tags="coupe", mult=1.7, recuperation=0.5),
        A("EL-S1", "Jugement du colosse", "special", tags="coupe engage rupture", angle=0.7, mult=2.4, pression=90, preparation=0.6, recuperation=0.8),
        A("EL-S2", "Tremblement d'acier", "special", "cercle", "frappe engage", portee=2.5, mult=1.6, etourdit=0.5, preparation=0.5),
        A("EL-S4", "Charge du titan", "special", "ligne", "coupe engage", portee=2.0, largeur=1.1, avance=3.5, mult=1.9),
        A("EL-S5", "Apocalypse d'acier", "special", tags="coupe engage", portee=2.4, angle=1.2, mult=3.6, preparation=1.0, recuperation=1.1, pression=100),
    ],
    combos=[
        C("EL-C01", "Le Colosse", "L-L-H", ["EL-L1", "EL-L2", "EL-H1"]),
        C("EL-C02", "Brise-roc (brise-armure)", "H-H", ["EL-H3", "EL-H8"], "avancé", 2),
        C("EL-C03", "Rempart offensif", "L-H-H", ["EL-L1", "EL-H4", "EL-H2"], "avancé", 2),
        C("EL-C04", "Avalanche", "R-H-C", ["EL-M1", "EL-H5", "EL-C5"], "expert", 4),
        C("EL-C05", "Punition", "D-H-H", [None, "EL-M3", "EL-H1"], "avancé", 3),
        C("EL-C06", "Brèche", "H-L-H", ["EL-H3", "EL-L5", "EL-H4"], "avancé", 3),
        C("EL-C07", "Destructeur", "L-H-H-C", ["EL-L1", "EL-H4", "EL-H2", "EL-C1"], "expert", 4),
        C("EL-C08", "Dernière frontière", "D-L-H-C", [None, "EL-M2", "EL-H7", "EL-C5"], "expert", 4),
        C("EL-C09", "Frappe de guerre", "C-H", ["EL-C1", "EL-H1"], "avancé", 2),
        C("EL-C10", "Repositionnement brutal", "D-H-L", [None, "EL-M3", "EL-L4"], "avancé", 2),
        C("EL-C11", "Chute du colosse", "J", ["EL-J1"], "fondamental", 1),
        C("EL-C12", "Contre puissant", "P-L-H", [None, "EL-R1", "EL-H1"], "avancé", 2),
        C("EL-C13", "Repousser", "L-L-L", ["EL-L1", "EL-L2", "EL-L6"], "fondamental", 1),
        C("EL-C14", "Colosse contrôlé", "L-L-L-H", ["EL-L1", "EL-L2", "EL-L6", "EL-H5"], "avancé", 3, noeud="EM-06"),
    ],
    techniques=[
        T("EL-S1", "Jugement du colosse", 2, 26, "Frappe verticale très puissante ; un boss n'est pas renversé automatiquement.", "EL-S1", 10.0),
        T("EL-S2", "Tremblement d'acier", 3, 30, "Frappe au sol : impact localisé, perturbe les ennemis proches.", "EL-S2", 12.0),
        T("EL-S3", "Mur de fer", 3, 18, "Garde renforcée 4 s : meilleure stabilité défensive.", None, 12.0, buff="rempart", duree=4.0),
        T("EL-S4", "Charge du titan", 4, 32, "Avancée arme engagée ; pas d'invulnérabilité.", "EL-S4", 12.0),
        T("EL-S5", "Apocalypse d'acier", 5, 48, "Technique de conclusion : préparation visible, forte récupération.", "EL-S5", 22.0),
    ],
    arbre={
        "Destruction": [
            N("ED-01", "Fendeur amélioré", "Amélioration de l'attaque verticale.", ["mult:engage:0.06"]),
            N("ED-02", "Briseur", "Pression accrue sur les gardes.", ["pression:rupture:0.4"]),
            N("ED-03", "Impact renforcé", "Réactions d'impact plus fortes.", ["etourdit:lourd:0.1"]),
            N("ED-04", "Coupe colossale", "Nouvelle transition offensive (fenêtre des lourdes).", ["fenetre:lourd:0.06"]),
            N("ED-05", "Écrasement", "Attaques chargées renforcées.", ["mult:charge:0.12"]),
            N("ED-06", "Apocalypse", "Technique finale renforcée.", ["mult:special:0.12"]),
        ],
        "Domination": [
            N("EM-01", "Balayage maîtrisé", "Balayage circulaire plus large et plus court.", ["portee:circulaire:0.3", "recuperation:circulaire:-0.15"]),
            N("EM-02", "Poussée puissante", "Poussée de lame renforcée.", ["mult:poussee:0.2", "etourdit:poussee:0.15"]),
            N("EM-03", "Contrôle de zone", "Attaques de groupe renforcées.", ["mult:circulaire:0.1"]),
            N("EM-04", "Charge maîtrisée", "Meilleure transition après une attaque d'approche.", ["fenetre:course:0.08"]),
            N("EM-05", "Pression", "Réactions ennemies accrues.", ["pression:*:0.15"]),
            N("EM-06", "Colosse", "Débloque Colosse contrôlé (L-L-L-H).", ["combo:EL-C14"]),
        ],
        "Résistance": [
            N("ER-01", "Garde renforcée", "Dégâts encaissés en garde réduits.", ["garde:-0.1"]),
            N("ER-02", "Stabilité", "Garde moins coûteuse en endurance.", ["cout:garde:-0.2"]),
            N("ER-03", "Parade lourde", "Fenêtre de parade parfaite plus large.", ["parade:0.02"]),
            N("ER-04", "Déviation maîtrisée", "Fenêtre de parade normale plus large.", ["parade_normale:0.04"]),
            N("ER-05", "Contre puissant", "Ripostes renforcées.", ["mult:riposte:0.15"]),
            N("ER-06", "Rempart", "Parades moins coûteuses.", ["cout:parade:-0.25"]),
        ],
    },
))

# ================================================================ DAGUES (Partie 3 § 6, Dossier V2.0)
FAMILLES.append(dict(
    id="dagues", nom="Dagues", style="dagues",
    identite="Mobilité, pression, attaques rapides ; deux dagues simultanées.",
    signature="Rythme croisé : alternance, croisement, accélération, rupture.",
    forces="Vitesse d'exécution, variété des angles, mobilité, exploitation des ouvertures.",
    faiblesses="Portée courte, prise de risque, adversaires massifs, faible encaissement frontal.",
    affinite_force=0.45, affinite_secondaire="Agilité", vitesse=0.65, portee=0.95, angle=0.85, longueur=0.95,
    parade=dict(parfaite=0.10, normale=0.20, recuperation=0.40, garde=0.40, deplacement=0.55),
    couts={"leger": 4, "lourd": 14, "charge": 20},
    rangs=["Initié", "Combattant", "Expert", "Maître", "Légende"],
    branches=["Vitesse et enchaînements", "Précision et ouvertures", "Mobilité et opportunisme"],
    attaques=[
        A("DA-L1", "Entaille droite", "leger", tags="coupe", main="D"),
        A("DA-L2", "Entaille gauche", "leger", tags="coupe", main="G"),
        A("DA-L3", "Double entaille", "leger", tags="coupe", main="2", coups=2, mult=0.55),
        A("DA-L4", "Estoc direct", "leger", "ligne", "estoc", main="D", portee=1.2, largeur=0.5),
        A("DA-L5", "Entaille montante", "leger", tags="coupe", main="G"),
        A("DA-L6", "Entaille descendante", "leger", tags="coupe", main="D"),
        A("DA-L7", "Croisement court", "leger", tags="coupe croisement", main="2"),
        A("DA-L8", "Retour inversé", "leger", tags="coupe", main="G", angle=1.4),
        A("DA-H1", "Estoc profond", "lourd", "ligne", "estoc", main="D", portee=1.3, largeur=0.5),
        A("DA-H2", "Double perforation", "lourd", "ligne", "estoc", main="2", coups=2, mult=0.85, portee=1.2, largeur=0.5),
        A("DA-H3", "Entaille circulaire", "lourd", "cercle", "coupe circulaire", main="2", portee=1.1),
        A("DA-H4", "Frappe croisée descendante", "lourd", tags="coupe croisement", main="2"),
        A("DA-H5", "Attaque de flanc", "lourd", tags="coupe", main="G", avance=0.8),
        A("DA-H6", "Percée inversée", "lourd", "ligne", "estoc", main="G", portee=1.2, largeur=0.5),
        A("DA-C1", "Estoc concentré", "charge", "ligne", "estoc", main="D", portee=1.3, largeur=0.5),
        A("DA-C2", "Double perforation synchronisée", "charge", "ligne", "estoc croisement", main="2", coups=2, mult=1.05, portee=1.2, largeur=0.5),
        A("DA-C3", "Entaille de rupture", "charge", tags="coupe rupture", main="2", pression=60),
        A("DA-C4", "Frappe d'exécution", "charge", tags="estoc execution", main="2"),
        A("DA-M1", "Esquive avant perforante", "course", "ligne", "estoc", main="D", avance=1.0, portee=1.2, largeur=0.5),
        A("DA-M2", "Esquive arrière avec frappe", "esquive", tags="coupe", main="G", avance=-0.8),
        A("DA-M3", "Pas latéral droit avec entaille", "esquive", tags="coupe", main="D"),
        A("DA-M4", "Pas latéral gauche avec estoc", "esquive", "ligne", "estoc", main="G", portee=1.2, largeur=0.5),
        A("DA-M5", "Passage derrière l'adversaire", "course", tags="coupe dos", main="2", avance=1.4, mult=1.1),
        A("DA-M6", "Retraite circulaire", "esquive", "cercle", "coupe circulaire", main="2", portee=1.1, avance=-0.6),
        A("DA-J1", "Estoc plongeant", "aerien", "ligne", "estoc", main="D", portee=1.3, largeur=0.5),
        A("DA-J2", "Double entaille descendante", "aerien", tags="coupe", main="2", coups=2, mult=0.7),
        A("DA-J3", "Rotation aérienne", "aerien", "cercle", "coupe circulaire", main="2", portee=1.1),
        A("DA-J4", "Frappe croisée en chute", "aerien", tags="coupe croisement", main="2", mult=1.4),
        A("DA-J5", "Attaque de réception", "aerien", "cercle", "coupe", main="2", portee=1.2, mult=1.3),
        A("DA-R1", "Contre du serpent", "riposte", tags="coupe", main="2", coups=2, mult=0.8),
        A("DA-R2", "Riposte croisée", "riposte", tags="coupe croisement", main="2"),
        A("DA-S1", "Danse des lames", "special", tags="coupe", main="2", coups=6, mult=0.5, active=0.7),
        A("DA-S2", "Pas du prédateur", "special", "ligne", "estoc", main="D", portee=1.4, largeur=0.6, avance=4.0, mult=1.8),
        A("DA-S3", "Mille entailles", "special", tags="coupe", main="2", coups=8, mult=0.35, active=0.8, recuperation=0.7),
        A("DA-S4", "Lame fantôme", "special", "ligne", "coupe", main="D", portee=2.2, largeur=0.7, mult=1.7),
        A("DA-S5", "Exécution silencieuse", "special", tags="estoc execution", main="2", mult=2.0, preparation=0.25),
    ],
    combos=[
        C("D-C01", "Double morsure", "L-L-L", ["DA-L1", "DA-L2", "DA-L4"]),
        C("D-C11", "Rafale", "L-L-L-L", ["DA-L1", "DA-L2", "DA-L4", "DA-L7"]),
        C("D-C12", "Double perforation", "L-H-L", ["DA-L1", "DA-H2", "DA-L2"], "avancé", 2),
        C("D-C02", "Danse inversée", "L-L-H-L", ["DA-L1", "DA-L2", "DA-H4", "DA-L8"], "avancé", 2),
        C("D-C03", "Percée du prédateur", "R-H", ["DA-M1", "DA-H2"], "avancé", 2),
        C("D-C04", "Ouverture brisée", "P-L-L-H", [None, "DA-R1", "DA-L2", "DA-H1"], "avancé", 3),
        C("D-C05", "Cercle sanglant", "L-H-H", ["DA-L1", "DA-H2", "DA-H3"], "avancé", 3),
        C("D-C06", "Faille silencieuse", "D-L-H-L", [None, "DA-M3", "DA-H6", "DA-L7"], "avancé", 3),
        C("D-C13", "Pas du prédateur", "D-L-L-H", [None, "DA-M3", "DA-M4", "DA-H1"], "avancé", 2),
        C("D-C07", "Exécution jumelle", "L-L-C", ["DA-L1", "DA-L2", "DA-C2"], "expert", 4),
        C("D-C08", "Recul du serpent", "L-D-L-L", ["DA-L1", None, "DA-M6", "DA-L4"], "avancé", 3),
        C("D-C09", "Rupture de garde", "L-L-H-H", ["DA-L1", "DA-L2", "DA-H4", "DA-H2"], "expert", 4),
        C("D-C10", "Danse des ombres", "D-L-L-L-D-L", [None, "DA-M3", "DA-M4", "DA-L7", None, "DA-M2"], "expert", 4),
        C("D-C14", "Harcèlement", "R-L-L-D-L", ["DA-M1", "DA-M5", "DA-L2", None, "DA-M3"], "expert", 4),
        C("D-C15", "Attaque aérienne", "A-A", ["DA-J1", "DA-J2"], "fondamental", 1),
        C("D-C16", "Rotation aérienne", "A-A-A", ["DA-J1", "DA-J2", "DA-J3"], "avancé", 2),
        C("D-C17", "Chute croisée", "A-J", ["DA-J1", "DA-J5"], "avancé", 2),
        C("D-C18", "Contre croisé", "P-H", [None, "DA-R2"], "avancé", 2, noeud="DB-05"),
    ],
    techniques=[
        T("DA-S1", "Danse des lames", 2, 24, "Séquence de frappes alternées ; vulnérable si interrompue.", "DA-S1", 8.0),
        T("DA-S2", "Pas du prédateur", 3, 20, "Avancée contrôlée vers une cible ; ne traverse pas les obstacles.", "DA-S2", 8.0),
        T("DA-S3", "Mille entailles", 4, 30, "Frappes très rapprochées ; durée et récupération lisibles.", "DA-S3", 12.0),
        T("DA-S4", "Lame fantôme", 4, 22, "Attaque prolongée ; reste physique sans magie équipée.", "DA-S4", 8.0),
        T("DA-S5", "Exécution silencieuse", 5, 34, "Sur une vraie ouverture (cible étourdie ou déséquilibrée) ; jamais d'élimination instantanée d'un boss.", "DA-S5", 14.0),
    ],
    arbre={
        "Vitesse et enchaînements": [
            N("DA-01", "Alternance maîtrisée", "L'accélération du rythme vient une alternance plus tôt.", ["rythme:1"]),
            N("DA-02", "Double cadence", "Transitions légères plus longues.", ["fenetre:leger:0.05"]),
            N("DA-03", "Frappe de liaison", "Transition attaque-déplacement facilitée.", ["fenetre:esquive:0.08"]),
            N("DA-04", "Rupture fluide", "Récupération plus courte après les attaques légères.", ["recuperation:leger:-0.12"]),
            N("DA-05", "Danse accélérée", "Danse des lames renforcée.", ["mult:special:0.1"]),
            N("DA-06", "Maîtrise du rythme", "Croisements renforcés.", ["mult:croisement:0.12"]),
        ],
        "Précision et ouvertures": [
            N("DB-01", "Estoc précis", "Estocs renforcés.", ["mult:estoc:0.08"]),
            N("DB-02", "Lecture de garde", "Fenêtre de parade parfaite plus large.", ["parade:0.02"]),
            N("DB-03", "Déviation experte", "Fenêtre de parade normale plus large.", ["parade_normale:0.04"]),
            N("DB-04", "Frappe ciblée", "Pression accrue.", ["pression:*:0.2"]),
            N("DB-05", "Contre du serpent", "Débloque le Contre croisé (P-H).", ["combo:D-C18"]),
            N("DB-06", "Exécution maîtrisée", "Exécutions renforcées.", ["mult:execution:0.15"]),
        ],
        "Mobilité et opportunisme": [
            N("DC-01", "Pas léger", "Esquive moins coûteuse.", ["cout:esquive:-0.12"]),
            N("DC-02", "Esquive offensive", "Attaques après esquive renforcées.", ["mult:esquive:0.12"]),
            N("DC-03", "Passage latéral", "Attaques de course plus rapides.", ["preparation:course:-0.2"]),
            N("DC-04", "Retraite tactique", "Fenêtre après les attaques de course.", ["fenetre:course:0.08"]),
            N("DC-05", "Prédateur mobile", "Attaques dans le dos renforcées.", ["mult:dos:0.2"]),
            N("DC-06", "Maître des ouvertures", "Ripostes renforcées.", ["mult:riposte:0.12"]),
        ],
    },
))

# ================================================================ LANCE (Partie 3 § 7, Dossier V1.0)
FAMILLES.append(dict(
    id="lance", nom="Lance", style="lance",
    identite="Portée, précision, interception et contrôle de l'espace.",
    signature="Ligne de contrôle : zone optimale, zone rapprochée, zone intérieure ; interception.",
    forces="Grande portée frontale, précision, interception, contrôle des approches.",
    faiblesses="Difficulté dans la zone intérieure ; vulnérable après une attaque manquée ; dépend du placement.",
    affinite_force=0.75, affinite_secondaire="Agilité", vitesse=1.1, portee=2.4, angle=0.6, longueur=2.4,
    parade=dict(parfaite=0.11, normale=0.22, recuperation=0.45, garde=0.35, deplacement=0.45),
    couts={}, rangs=["Porte-lance", "Lancier", "Vétéran", "Maître d'armes", "Maître de guerre"],
    branches=["Maîtrise de la portée", "Interception et défense", "Balayage et mobilité"],
    attaques=[
        A("LA-L1", "Estoc direct", "leger", "ligne", "estoc interception", largeur=0.5),
        A("LA-L2", "Estoc inversé", "leger", "ligne", "estoc interception", largeur=0.5),
        A("LA-L3", "Double estoc", "leger", "ligne", "estoc", largeur=0.6, coups=2, mult=0.55),
        A("LA-L4", "Pointe montante", "leger", "ligne", "estoc", largeur=0.5),
        A("LA-L5", "Pointe descendante", "leger", "ligne", "estoc", largeur=0.5),
        A("LA-L6", "Balayage horizontal court", "leger", tags="hampe balayage", portee=1.7, angle=1.2),
        A("LA-L7", "Retour de hampe", "leger", tags="hampe interieur", portee=1.0, angle=1.0, recul=220),
        A("LA-L8", "Estoc décalé", "leger", "ligne", "estoc", largeur=0.5),
        A("LA-H1", "Estoc de rupture", "lourd", "ligne", "estoc rupture", largeur=0.6, pression=60),
        A("LA-H2", "Balayage circulaire", "lourd", "cercle", "hampe balayage circulaire", portee=2.0, recuperation=0.6),
        A("LA-H3", "Frappe descendante de hampe", "lourd", tags="hampe", portee=1.5, angle=0.7),
        A("LA-H4", "Percée avancée", "lourd", "ligne", "estoc", largeur=0.6, avance=1.2),
        A("LA-H5", "Balayage inversé", "lourd", tags="hampe balayage", portee=2.0, angle=1.4, sens=-1),
        A("LA-H6", "Estoc traversant", "lourd", "ligne", "estoc interception", largeur=0.6, mult=1.6),
        A("LA-C1", "Grande perforation", "charge", "ligne", "estoc", portee=3.2, largeur=0.6),
        A("LA-C2", "Frappe de domination", "charge", tags="hampe rupture", portee=1.6, angle=0.8, pression=80, etourdit=0.5),
        A("LA-C3", "Balayage de zone", "charge", "cercle", "hampe balayage circulaire", portee=2.4),
        A("LA-C4", "Percée du rempart", "charge", "ligne", "estoc rupture", portee=2.6, largeur=0.7, avance=1.8, pression=70, recuperation=0.8),
        A("LA-M1", "Avancée perforante", "course", "ligne", "estoc", largeur=0.5, avance=1.0),
        A("LA-M2", "Retraite défensive", "esquive", "ligne", "estoc", largeur=0.5, avance=-0.8),
        A("LA-M3", "Pas latéral droit", "esquive", "ligne", "estoc", largeur=0.6),
        A("LA-M4", "Pas latéral gauche", "esquive", "ligne", "estoc", largeur=0.6, mult=1.1),
        A("LA-M5", "Pivot de repositionnement", "esquive", tags="hampe balayage", portee=2.0, angle=1.3),
        A("LA-J1", "Estoc plongeant", "aerien", "ligne", "estoc", largeur=0.6),
        A("LA-J2", "Frappe verticale", "aerien", tags="hampe", portee=2.0, angle=0.7, mult=1.4),
        A("LA-J3", "Rotation aérienne", "aerien", "cercle", "hampe circulaire", portee=2.0),
        A("LA-J4", "Percée d'atterrissage", "aerien", "ligne", "estoc", largeur=0.6, mult=1.4, recuperation=0.45),
        A("LA-R1", "Contre-estoc", "riposte", "ligne", "estoc", largeur=0.6),
        A("LA-R2", "Mur de pointe", "riposte", "ligne", "estoc rupture", largeur=0.6, mult=1.5, pression=50),
        A("LA-S1", "Percée du rempart", "special", "ligne", "estoc rupture", portee=3.5, largeur=0.7, avance=1.5, mult=2.4, pression=80, preparation=0.5, recuperation=0.8),
        A("LA-S2", "Cercle de guerre", "special", "cercle", "hampe balayage circulaire", portee=2.6, mult=1.6),
        A("LA-S4", "Chasseur de colosses", "special", "ligne", "estoc colosse", portee=3.0, largeur=0.6, mult=2.0, pression=70, preparation=0.5),
        A("LA-S5", "Foudre de guerre", "special", "ligne", "estoc", largeur=0.8, coups=6, mult=0.6, active=0.7, recuperation=0.7),
    ],
    combos=[
        C("LA-C01", "Ligne droite (triple estoc)", "L-L-L", ["LA-L1", "LA-L3", "LA-L2"]),
        C("LA-C02", "Percée", "L-H", ["LA-L1", "LA-H4"]),
        C("LA-C03", "Mur de pointes", "L-L-L-D-L", ["LA-L1", "LA-L3", "LA-L2", None, "LA-M2"], "avancé", 2),
        C("LA-C04", "Cercle de guerre", "D-H-H", [None, "LA-M5", "LA-H5"], "avancé", 3),
        C("LA-C05", "Percée du rempart", "L-C", ["LA-L1", "LA-C1"], "avancé", 2),
        C("LA-C06", "Interception", "P-L", [None, "LA-R1"], "avancé", 2),
        C("LA-C07", "Mur de pointe", "P-H-L", [None, "LA-R2", "LA-L8"], "avancé", 2),
        C("LA-C08", "Danse de la hampe", "D-L-L-L", [None, "LA-M3", "LA-L8", "LA-L7"], "avancé", 3),
        C("LA-C09", "Chasse au géant", "L-D-H-H", ["LA-L1", None, "LA-M4", "LA-H6"], "expert", 4),
        C("LA-C10", "Ligne brisée", "L-L-H-L", ["LA-L1", "LA-L3", "LA-H2", "LA-L8"], "avancé", 3),
        C("LA-C11", "Contre du rempart", "P-D-H-H", [None, None, "LA-M5", "LA-H1"], "expert", 4),
        C("LA-C12", "Maîtrise de la distance", "D-L-H-H", [None, "LA-M3", "LA-H4", "LA-H2"], "expert", 4),
        C("LA-C13", "Poursuite", "R-H-L", ["LA-M1", "LA-H4", "LA-L1"], "avancé", 2),
        C("LA-C14", "Descente de lance", "J", ["LA-J2"], "fondamental", 1),
        C("LA-C15", "Chute tournante", "A-A", ["LA-J1", "LA-J3"], "avancé", 2),
        C("LA-C16", "Pointe souveraine", "L-L-L-L", ["LA-L1", "LA-L3", "LA-L2", "LA-L4"], "expert", 3, noeud="LA-A05"),
    ],
    techniques=[
        T("LA-S1", "Percée du rempart", 2, 24, "Poussée frontale très puissante ; ne traverse pas les murs ni les ennemis.", "LA-S1", 9.0),
        T("LA-S2", "Cercle de guerre", 3, 26, "Rotation ample : contrôle d'un encerclement, vulnérable en récupération.", "LA-S2", 10.0),
        T("LA-S3", "Gardien de la ligne", 3, 16, "Posture 5 s : les estocs interceptent toute approche frontale qui s'arme ; pas d'invulnérabilité.", None, 12.0, buff="gardien", duree=5.0),
        T("LA-S4", "Chasseur de colosses", 4, 28, "Attaque précise contre les adversaires imposants.", "LA-S4", 10.0),
        T("LA-S5", "Foudre de guerre", 5, 40, "Plusieurs estocs dans des directions contrôlées ; physique par défaut.", "LA-S5", 18.0),
    ],
    arbre={
        "Maîtrise de la portée": [
            N("LA-A01", "Pointe disciplinée", "Améliore la précision des attaques directes.", ["mult:estoc:0.06"]),
            N("LA-A02", "Ligne tendue", "Transition supplémentaire entre les estocs.", ["fenetre:leger:0.05"]),
            N("LA-A03", "Percée contrôlée", "Avancées perforantes renforcées.", ["mult:course:0.15", "portee:estoc:0.15"]),
            N("LA-A04", "Estoc de précision", "Meilleure exploitation des ouvertures.", ["pression:estoc:0.3"]),
            N("LA-A05", "Pointe souveraine", "Débloque une séquence avancée d'estocs (L-L-L-L).", ["combo:LA-C16"]),
            N("LA-A06", "Maître de la ligne", "La zone rapprochée pénalise moins les estocs.", ["zone:0.5"]),
        ],
        "Interception et défense": [
            N("LA-B01", "Garde frontale", "Garde moins coûteuse.", ["cout:garde:-0.2"]),
            N("LA-B02", "Lecture de l'approche", "Fenêtre de parade parfaite plus large.", ["parade:0.02"]),
            N("LA-B03", "Déviation experte", "Fenêtre de parade normale plus large.", ["parade_normale:0.04"]),
            N("LA-B04", "Contre-estoc", "Ripostes renforcées.", ["mult:riposte:0.12"]),
            N("LA-B05", "Gardien de la ligne", "Gardien de la ligne dure plus longtemps.", ["buff:gardien:2"]),
            N("LA-B06", "Maître intercepteur", "Interceptions plus longues à punir.", ["interception:0.3"]),
        ],
        "Balayage et mobilité": [
            N("LA-C01N", "Balayage court", "Balayages plus larges.", ["portee:balayage:0.25"]),
            N("LA-C02N", "Pivot contrôlé", "Transition après repositionnement.", ["fenetre:esquive:0.08"]),
            N("LA-C03N", "Retraite tactique", "Esquive moins coûteuse.", ["cout:esquive:-0.12"]),
            N("LA-C04N", "Rotation de guerre", "Attaques circulaires plus rapides.", ["recuperation:circulaire:-0.15"]),
            N("LA-C05N", "Contrôle du cercle", "Attaques circulaires renforcées.", ["mult:circulaire:0.12"]),
            N("LA-C06N", "Danse du lancier", "Attaques de hampe renforcées.", ["mult:hampe:0.12"]),
        ],
    },
))

# ================================================================ FAUX (Partie 3 § 8, Dossier V1.0)
FAMILLES.append(dict(
    id="faux", nom="Faux", style="faux",
    identite="Amplitude, trajectoires courbes, fauchages, rotations et domination de zone.",
    signature="Inertie circulaire : l'élan se conserve d'une trajectoire à l'autre ; une grande rotation ne change pas de sens instantanément.",
    forces="Grande amplitude, gestion des groupes, trajectoires difficiles à anticiper.",
    faiblesses="Inertie des attaques engagées ; récupération des grandes rotations ; espaces étroits.",
    affinite_force=0.70, affinite_secondaire="", vitesse=1.2, portee=2.1, angle=1.5, longueur=2.1,
    parade=dict(parfaite=0.10, normale=0.22, recuperation=0.45, garde=0.35, deplacement=0.45),
    couts={"lourd": 18, "charge": 24},
    rangs=["Porte-faux", "Faucheur", "Expert", "Maître", "Légende"],
    branches=["Maîtrise des trajectoires", "Amplitude et contrôle de zone", "Mobilité et rupture"],
    attaques=[
        A("FX-L1", "Fauchage horizontal", "leger", tags="coupe balayage", sens=1),
        A("FX-L2", "Retour circulaire", "leger", tags="coupe balayage", sens=-1),
        A("FX-L3", "Coupe montante", "leger", tags="coupe", angle=0.8),
        A("FX-L4", "Coupe descendante", "leger", tags="coupe", angle=0.7),
        A("FX-L5", "Traction latérale", "leger", tags="coupe traction", sens=-1, angle=1.2, recul=-80),
        A("FX-L6", "Rotation courte", "leger", tags="coupe balayage", sens=1, angle=2.2, recuperation=0.32),
        A("FX-L7", "Coupe inversée", "leger", tags="coupe", sens=-1),
        A("FX-L8", "Fauchage diagonal", "leger", tags="coupe", sens=1),
        A("FX-H1", "Grande moisson", "lourd", tags="coupe balayage", sens=1, angle=1.9, portee=2.4),
        A("FX-H2", "Rotation complète", "lourd", "cercle", "coupe balayage circulaire", sens=1, portee=2.2, recuperation=0.65),
        A("FX-H3", "Frappe de hampe", "lourd", tags="hampe interieur interruption", portee=1.0, angle=0.9, etourdit=0.3),
        A("FX-H4", "Descente du faucheur", "lourd", tags="coupe", angle=0.7, mult=1.7),
        A("FX-H5", "Traction de guerre", "lourd", tags="coupe traction", sens=-1, angle=1.3, recul=-120),
        A("FX-H6", "Fauchage inversé", "lourd", tags="coupe balayage", sens=-1, angle=1.7),
        A("FX-C1", "Grande rotation", "charge", "cercle", "coupe balayage circulaire", sens=1, portee=2.6, recuperation=0.8),
        A("FX-C2", "Moisson descendante", "charge", tags="coupe", angle=0.7, portee=2.4),
        A("FX-C3", "Double fauchage", "charge", tags="coupe balayage", coups=2, mult=1.1, angle=1.6),
        A("FX-C4", "Sentence du faucheur", "charge", tags="coupe execution", angle=0.8, mult=2.1),
        A("FX-M1", "Pas circulaire", "esquive", tags="coupe balayage", sens=1),
        A("FX-M2", "Avancée fauchante", "course", tags="coupe", avance=1.0),
        A("FX-M3", "Retraite tournante", "esquive", "cercle", "coupe circulaire", portee=1.9, avance=-0.8),
        A("FX-M4", "Pivot du faucheur", "esquive", tags="coupe", angle=1.4, mult=1.1),
        A("FX-M5", "Passage latéral", "course", tags="coupe", avance=1.2, angle=1.4),
        A("FX-J1", "Fauchage plongeant", "aerien", tags="coupe"),
        A("FX-J2", "Rotation aérienne", "aerien", "cercle", "coupe circulaire", portee=2.0),
        A("FX-J3", "Descente du croissant", "aerien", tags="coupe", angle=1.2, mult=1.45),
        A("FX-J4", "Frappe de réception", "aerien", "cercle", "coupe", portee=1.8, mult=1.3, recuperation=0.5),
        A("FX-R1", "Contre-fauchage", "riposte", tags="coupe balayage", angle=1.4),
        A("FX-S1", "Grande Moisson", "special", "cercle", "coupe balayage circulaire", portee=2.6, mult=1.8, recuperation=0.8),
        A("FX-S2", "Cercle du Faucheur", "special", "cercle", "coupe balayage circulaire", portee=2.4, coups=3, mult=0.9, active=0.9, recuperation=0.8),
        A("FX-S3", "Extraction", "special", tags="coupe traction", angle=1.1, mult=1.8, recul=-160),
        A("FX-S4", "Lune brisée", "special", tags="coupe balayage", angle=1.6, coups=2, mult=1.3),
        A("FX-S5", "Dernier Fauchage", "special", tags="coupe balayage engage", portee=2.8, angle=1.6, mult=3.4, preparation=0.9, recuperation=1.0),
    ],
    combos=[
        C("F-C01", "Premier croissant", "L-L-L", ["FX-L1", "FX-L2", "FX-L4"]),
        C("F-C02", "La moisson (arc de mort)", "L-L-H", ["FX-L1", "FX-L2", "FX-H1"]),
        C("F-C03", "Cercle funeste", "H-H-H", ["FX-H1", "FX-H2", "FX-H3"], "avancé", 3),
        C("F-C04", "Faux inversée", "H-L-H", ["FX-H1", "FX-L2", "FX-H6"], "avancé", 2),
        C("F-C05", "Traction du destin", "L-D-L-H", ["FX-L1", None, "FX-M1", "FX-H6"], "avancé", 3),
        C("F-C06", "Sentence verticale", "L-C", ["FX-L1", "FX-C2"], "avancé", 2),
        C("F-C07", "Danse des croissants", "L-D-L-L-L", ["FX-L1", None, "FX-M1", "FX-L2", "FX-L8"], "expert", 4),
        C("F-C08", "Moisson tournante", "L-L-C", ["FX-L1", "FX-L2", "FX-C1"], "avancé", 3),
        C("F-C09", "Rupture circulaire", "H-D-L", ["FX-H1", None, "FX-M4"], "avancé", 2),
        C("F-C10", "Dernier fauchage", "C-H-C", ["FX-C1", "FX-H5", "FX-C4"], "expert", 4),
        C("F-C11", "Cercle brisé", "H-L-L", ["FX-H1", "FX-L2", "FX-L8"], "avancé", 2),
        C("F-C12", "Moisson", "C-H", ["FX-C1", "FX-H5"], "avancé", 2),
        C("F-C13", "Tourbillon", "D-L-H", [None, "FX-M1", "FX-H6"], "avancé", 2),
        C("F-C14", "Fauche aérienne", "A-J", ["FX-J1", "FX-J3"], "fondamental", 1),
        C("F-C15", "Rotation aérienne", "A-A", ["FX-J1", "FX-J2"], "avancé", 2),
        C("F-C16", "Maîtrise du croissant", "L-L-L-H", ["FX-L1", "FX-L2", "FX-L4", "FX-H6"], "expert", 3, noeud="FA-05"),
    ],
    techniques=[
        T("FX-S1", "Grande Moisson", 2, 26, "Rotation ample : ne frappe que les cibles réellement traversées.", "FX-S1", 9.0),
        T("FX-S3", "Extraction", 3, 22, "Attaque courbe puis traction ; sans déplacement forcé des ennemis massifs.", "FX-S3", 8.0),
        T("FX-S2", "Cercle du Faucheur", 3, 34, "Plusieurs rotations successives, interruptibles.", "FX-S2", 12.0),
        T("FX-S4", "Lune brisée", 4, 30, "Deux attaques en arcs opposés.", "FX-S4", 10.0),
        T("FX-S5", "Dernier Fauchage", 5, 46, "Technique signature : préparation visible, impact important, récupération conséquente.", "FX-S5", 20.0),
    ],
    arbre={
        "Maîtrise des trajectoires": [
            N("FA-01", "Coupe disciplinée", "Améliore les attaques courbes.", ["mult:coupe:0.05"]),
            N("FA-02", "Retour maîtrisé", "Transition supplémentaire après un fauchage.", ["fenetre:leger:0.05"]),
            N("FA-03", "Rotation fluide", "L'élan s'accumule plus vite.", ["elan:0.3"]),
            N("FA-04", "Lame inversée", "Tractions renforcées.", ["mult:traction:0.15"]),
            N("FA-05", "Maîtrise du croissant", "Débloque une séquence de trajectoires opposées (L-L-L-H).", ["combo:F-C16"]),
            N("FA-06", "Art du faucheur", "Attaques chargées renforcées.", ["mult:charge:0.12"]),
        ],
        "Amplitude et contrôle de zone": [
            N("FB-01", "Grande amplitude", "Balayages plus larges.", ["portee:balayage:0.25"]),
            N("FB-02", "Cercle contrôlé", "Récupération des rotations plus courte.", ["recuperation:circulaire:-0.15"]),
            N("FB-03", "Moisson avancée", "Balayages renforcés.", ["mult:balayage:0.08"]),
            N("FB-04", "Contrôle du cercle", "Pression accrue des rotations.", ["pression:circulaire:0.4"]),
            N("FB-05", "Grande rotation", "Rotations renforcées.", ["mult:circulaire:0.12"]),
            N("FB-06", "Domination de zone", "Techniques renforcées.", ["mult:special:0.1"]),
        ],
        "Mobilité et rupture": [
            N("FC-01", "Pivot léger", "Transition après un déplacement circulaire.", ["fenetre:esquive:0.08"]),
            N("FC-02", "Retraite tournante", "Esquive moins coûteuse.", ["cout:esquive:-0.12"]),
            N("FC-03", "Rupture maîtrisée", "Récupération plus courte des attaques légères.", ["recuperation:leger:-0.1"]),
            N("FC-04", "Passage latéral", "Attaques de course renforcées.", ["mult:course:0.15"]),
            N("FC-05", "Contre-fauchage", "Ripostes renforcées.", ["mult:riposte:0.15"]),
            N("FC-06", "Danse du faucheur", "Attaques après esquive renforcées.", ["mult:esquive:0.15"]),
        ],
    },
))

# ================================================================ BOUCLIER (Partie 3 § 9, Dossier V1.0)
FAMILLES.append(dict(
    id="bouclier", nom="Bouclier", style="bouclier",
    identite="Défense active, protection, interception, percussion et contre-attaque.",
    signature="Défense active (blocage, déviation, parade, esquive) et stabilité défensive.",
    forces="Excellente défense, contrôle des attaques frontales, contre-attaques, tenir une position.",
    faiblesses="Mobilité réduite selon la catégorie ; attaques qui contournent la garde ; perte de stabilité ; dégâts plus faibles.",
    affinite_force=0.50, affinite_secondaire="Vitalité", vitesse=1.0, portee=1.0, angle=0.8, longueur=1.0,
    parade=dict(parfaite=0.13, normale=0.26, recuperation=0.40, garde=0.15, deplacement=0.65),
    couts={}, rangs=["Porte-bouclier", "Gardien", "Vétéran", "Maître du rempart", "Bastion légendaire"],
    branches=["Défense et stabilité", "Parade et contre-attaque", "Percussion et contrôle"],
    boucliers={
        "petit": dict(nom="Petit bouclier", bloque=0.45, stabilite=60, parfaite=0.15, normale=0.28, deplacement=0.80),
        "rond": dict(nom="Bouclier rond", bloque=0.30, stabilite=90, parfaite=0.13, normale=0.26, deplacement=0.65),
        "moyen": dict(nom="Bouclier moyen", bloque=0.22, stabilite=120, parfaite=0.12, normale=0.24, deplacement=0.55),
        "grand": dict(nom="Grand bouclier", bloque=0.12, stabilite=160, parfaite=0.10, normale=0.22, deplacement=0.45),
        "tour": dict(nom="Bouclier tour", bloque=0.06, stabilite=220, parfaite=0.08, normale=0.20, deplacement=0.35),
    },
    objets_boucliers={"bo_bois": "rond", "bo_rondache": "petit", "egide": "moyen", "bo_bastion": "grand", "bo_pavois": "tour"},
    attaques=[
        A("BO-L1", "Percussion frontale", "leger", "ligne", "percussion", portee=1.1, largeur=0.9),
        A("BO-L2", "Coup de bordure", "leger", tags="percussion", angle=0.9),
        A("BO-L3", "Frappe montante", "leger", tags="percussion"),
        A("BO-L4", "Frappe descendante", "leger", tags="percussion"),
        A("BO-L5", "Poussée courte", "leger", "ligne", "percussion poussee", largeur=0.9, avance=0.4, recul=260),
        A("BO-L6", "Percussion latérale", "leger", tags="percussion", angle=1.2),
        A("BO-L7", "Retour de bouclier", "leger", tags="percussion"),
        A("BO-L8", "Coup de protection", "leger", tags="percussion protection"),
        A("BO-H1", "Charge de bouclier", "lourd", "ligne", "percussion poussee", largeur=1.0, avance=1.2, recul=320),
        A("BO-H2", "Percussion écrasante", "lourd", tags="percussion", etourdit=0.35),
        A("BO-H3", "Coup de bordure renforcé", "lourd", tags="percussion", angle=1.1),
        A("BO-H4", "Poussée de rupture", "lourd", "ligne", "percussion poussee rupture", largeur=1.0, recul=380, pression=55),
        A("BO-H5", "Double percussion", "lourd", tags="percussion", coups=2, mult=0.85),
        A("BO-H6", "Impact du rempart", "lourd", "ligne", "percussion", largeur=1.0, mult=1.6),
        A("BO-C1", "Charge du rempart", "charge", "ligne", "percussion poussee", largeur=1.0, avance=2.0, recul=360),
        A("BO-C2", "Sentence du bouclier", "charge", tags="percussion execution"),
        A("BO-C3", "Percussion circulaire", "charge", "cercle", "percussion circulaire", portee=1.3),
        A("BO-C4", "Brise-posture", "charge", tags="percussion rupture", pression=95),
        A("BO-M1", "Avancée protégée", "course", "ligne", "percussion protection", largeur=0.9, avance=1.0),
        A("BO-M2", "Retraite défensive", "esquive", tags="percussion protection", avance=-0.6),
        A("BO-M3", "Pivot de protection", "esquive", "cercle", "percussion protection", portee=1.1),
        A("BO-M4", "Charge latérale", "esquive", tags="percussion", avance=0.8, mult=1.1),
        A("BO-M5", "Percée du rempart", "course", "ligne", "percussion", largeur=1.0, avance=1.4, mult=1.2),
        A("BO-J1", "Percussion plongeante", "aerien", tags="percussion"),
        A("BO-J2", "Impact de réception", "aerien", "cercle", "percussion", portee=1.4, mult=1.35),
        A("BO-J3", "Frappe aérienne de bordure", "aerien", tags="percussion", angle=1.1),
        A("BO-R1", "Riposte frontale", "riposte", "ligne", "percussion", largeur=0.9),
        A("BO-R2", "Coup de bouclier", "riposte", tags="percussion", mult=1.5, etourdit=0.3),
        A("BO-S2", "Charge du rempart", "special", "ligne", "percussion poussee interruption", largeur=1.1, avance=3.5, mult=1.7, etourdit=0.5),
        A("BO-S3", "Jugement du gardien", "special", tags="percussion riposte", mult=2.4, etourdit=0.6, preparation=0.08),
        A("BO-S5", "Impact du colosse", "special", tags="percussion interruption rupture", mult=2.8, etourdit=1.0, pression=90, preparation=0.7, recuperation=0.9),
    ],
    combos=[
        C("B-C01", "Premier rempart", "L-L-L", ["BO-L1", "BO-L2", "BO-L5"]),
        C("B-C11", "Pression frontale", "L-L-H", ["BO-L1", "BO-L2", "BO-H6"]),
        C("B-C02", "Ligne brisée", "B-L-L", [None, "BO-L1", "BO-L4"], "avancé", 2),
        C("B-C12", "Rempart", "B-H", [None, "BO-H6"], "fondamental", 1),
        C("B-C03", "Mur d'acier", "V-L-H", [None, "BO-L5", "BO-H6"], "avancé", 2),
        C("B-C04", "Reprise de terrain", "D-L-L-L", [None, "BO-M2", "BO-M4", "BO-L1"], "avancé", 3),
        C("B-C05", "Briseur de garde", "L-H-H", ["BO-L1", "BO-H5", "BO-H4"], "avancé", 3),
        C("B-C06", "Contre du gardien", "P-L-H", [None, "BO-R1", "BO-H2"], "avancé", 2),
        C("B-C13", "Riposte défensive", "P-H", [None, "BO-R2"], "fondamental", 1),
        C("B-C07", "Rempart tournant", "D-H-L-L", [None, "BO-M3", "BO-L6", "BO-L7"], "avancé", 3),
        C("B-C08", "Charge souveraine", "R-H-L", ["BO-M1", "BO-H1", "BO-L4"], "avancé", 2),
        C("B-C09", "Rupture défensive", "B-D-L", [None, None, "BO-M4"], "avancé", 3),
        C("B-C10", "Sentence du rempart", "V-D-L-C", [None, None, "BO-M4", "BO-C2"], "expert", 4),
        C("B-C14", "Chute du rempart", "J", ["BO-J2"], "fondamental", 1),
        C("B-C15", "Bordure aérienne", "A-A", ["BO-J1", "BO-J3"], "avancé", 2),
        C("B-C16", "Domination du rempart", "L-L-L-H", ["BO-L1", "BO-L2", "BO-L5", "BO-H4"], "expert", 3, noeud="BC-06"),
    ],
    techniques=[
        T("BO-S1", "Forteresse mobile", 2, 16, "Posture de protection 6 s : stabilité renforcée, déplacement en garde amélioré ; dos et flancs exposés.", None, 12.0, buff="forteresse", duree=6.0),
        T("BO-S2", "Charge du rempart", 3, 24, "Avancée bouclier en avant ; peut être interrompue par une attaque puissante.", "BO-S2", 9.0),
        T("BO-S3", "Jugement du gardien", 3, 20, "Contre-attaque après une parade de précision.", "BO-S3", 4.0, riposte=True),
        T("BO-S4", "Mur inébranlable", 4, 18, "Position renforcée 5 s : dégâts bloqués réduits de moitié, mobilité limitée.", None, 14.0, buff="mur", duree=5.0),
        T("BO-S5", "Impact du colosse", 5, 40, "Percussion très puissante qui interrompt et crée une ouverture.", "BO-S5", 18.0),
    ],
    arbre={
        "Défense et stabilité": [
            N("BA-01", "Garde disciplinée", "Dégâts bloqués réduits.", ["garde:-0.1"]),
            N("BA-02", "Position stable", "Récupération de stabilité plus rapide.", ["stabilite_regen:0.3"]),
            N("BA-03", "Déviation experte", "Fenêtre de déviation plus large.", ["parade_normale:0.04"]),
            N("BA-04", "Mur renforcé", "Forteresse mobile dure plus longtemps.", ["buff:forteresse:2"]),
            N("BA-05", "Défense maîtrisée", "Stabilité maximale accrue.", ["stabilite:0.2"]),
            N("BA-06", "Maître du rempart", "Stabilité maximale accrue.", ["stabilite:0.2"]),
        ],
        "Parade et contre-attaque": [
            N("BB-01", "Lecture des impacts", "Fenêtre de parade parfaite plus large.", ["parade:0.02"]),
            N("BB-02", "Parade précise", "Parades moins coûteuses.", ["cout:parade:-0.25"]),
            N("BB-03", "Contre immédiat", "Fenêtre de riposte plus longue.", ["riposte:0.10"]),
            N("BB-04", "Riposte du gardien", "Ripostes renforcées.", ["mult:riposte:0.15"]),
            N("BB-05", "Déviation souveraine", "Fenêtre après blocage et déviation plus longue.", ["fenetre:riposte:0.08"]),
            N("BB-06", "Maître du contre", "Techniques renforcées.", ["mult:special:0.1"]),
        ],
        "Percussion et contrôle": [
            N("BC-01", "Percussion rapide", "Percussions renforcées.", ["mult:percussion:0.06"]),
            N("BC-02", "Charge contrôlée", "Transition après une charge.", ["fenetre:course:0.08"]),
            N("BC-03", "Poussée renforcée", "Poussées renforcées.", ["mult:poussee:0.15", "pression:poussee:0.3"]),
            N("BC-04", "Impact maîtrisé", "Transition après percussion lourde.", ["fenetre:lourd:0.06"]),
            N("BC-05", "Briseur de posture", "Pression accrue.", ["pression:rupture:0.4"]),
            N("BC-06", "Domination du rempart", "Débloque Domination du rempart (L-L-L-H).", ["combo:B-C16"]),
        ],
    },
))

# ---------------------------------------------------------------- construction
RANG_NOEUD = [1, 2, 3, 3, 4, 5]   # rang de maîtrise exigé par position dans la branche (proposition)
COUT_NOEUD = [1, 1, 1, 2, 2, 3]

def construire(f):
    k = f["vitesse"]
    for a in f["attaques"]:
        t = a["type"]
        p, ac, r, w = BASE[t]
        a.setdefault("preparation", round(p * k, 3))
        a.setdefault("active", round(ac, 3))
        a.setdefault("recuperation", round(r * k, 3))
        a.setdefault("fenetre", w)
        a.setdefault("mult", MULT_TYPE[t])
        a.setdefault("portee", f["portee"] if a["forme"] != "cercle" else round(f["portee"] * 0.8, 2))
        a.setdefault("angle", f["angle"])
        a.setdefault("largeur", 0.7)
        a.setdefault("recul", RECUL[t])
        a.setdefault("etourdit", ETOURDIT[t])
        a.setdefault("pression", PRESSION[t] + (15 if "frappe" in a["tags"] or "percussion" in a["tags"] else 0))
        a.setdefault("coups", 1)
        a.setdefault("avance", 0.0)
        a.setdefault("sens", 0)
        a.setdefault("posture", "neutre")
        a.setdefault("config", "*")
    noeuds = []
    for b in f["branches"]:
        for i, n in enumerate(f["arbre"][b]):
            n2 = dict(n); n2["branche"] = b; n2["rang"] = RANG_NOEUD[i]; n2["cout"] = COUT_NOEUD[i]
            n2["prerequis"] = f["arbre"][b][i - 1]["id"] if i > 0 else ""
            noeuds.append(n2)
    f["noeuds"] = noeuds
    del f["arbre"]
    return f

def verifier(f):
    ids = {a["id"] for a in f["attaques"]}
    erreurs = []
    trie = {}
    for c in f["combos"]:
        if len(c["sequence"]) != len(c["attaques"]):
            erreurs.append(f"{c['id']} : séquence et attaques de longueurs différentes")
            continue
        for i, (tok, at) in enumerate(zip(c["sequence"], c["attaques"])):
            ctx = tok in "DPVBG"
            if ctx and at is not None: erreurs.append(f"{c['id']} : le jeton {tok} n'a pas d'attaque")
            if not ctx and at is None: erreurs.append(f"{c['id']} : le jeton {tok} demande une attaque")
            if at is not None and at not in ids: erreurs.append(f"{c['id']} : attaque inconnue {at}")
            cle = "-".join(c["sequence"][: i + 1])
            if at is not None:
                if cle in trie and trie[cle] != at:
                    erreurs.append(f"conflit sur {cle} : {trie[cle]} ({f['id']}) contre {at} ({c['id']})")
                trie[cle] = at
    tech = {t["attaque"] for t in f["techniques"] if t["attaque"]}
    erreurs += [f"technique sans attaque {t}" for t in tech if t not in ids]
    noeuds = {n["id"] for n in f["noeuds"]}
    for c in f["combos"]:
        if c.get("noeud") and c["noeud"] not in noeuds: erreurs.append(f"{c['id']} : nœud inconnu {c['noeud']}")
    for n in f["noeuds"]:
        for e in n["effets"]:
            if e.startswith("combo:") and e[6:] not in {c["id"] for c in f["combos"]}: erreurs.append(f"{n['id']} : combo inconnu {e}")
    return erreurs

def main():
    familles = [construire(f) for f in FAMILLES]
    erreurs = []
    for f in familles: erreurs += [f"{f['id']} : {e}" for e in verifier(f)]
    if erreurs:
        print("\n".join(erreurs)); sys.exit(1)
    doc = {
        "version": 1,
        "source": "Dossiers d'armes du créateur (09/12/2026) — Partie 3, Katana V2.0/V2.1, Épée V1.1, Épée lourde V1.0, Dagues V2.0, Lance V1.0, Faux V1.0, Bouclier V1.0",
        "statut": "Conception proposée ; seules les décisions Katana V2.1 sont validées. Valeurs numériques non chiffrées dans les dossiers : prototypage (CHOIX_A_VALIDER 177).",
        "couts": COUTS, "multiplicateurs": MULT, "seuils_maitrise": SEUILS_MAITRISE,
        "fenetre_riposte": 0.30, "delai_enchainement": 0.60, "charge_min": 0.30, "charge_pleine": 1.10,
        "degainage_concentre": 0.35, "degainage_parfait": [0.90, 1.05],
        "familles": familles,
    }
    os.makedirs(os.path.dirname(SORTIE), exist_ok=True)
    with open(SORTIE, "w", encoding="utf-8") as fh:
        json.dump(doc, fh, ensure_ascii=False, indent=1)
    n_a = sum(len(f["attaques"]) for f in familles); n_c = sum(len(f["combos"]) for f in familles)
    n_t = sum(len(f["techniques"]) for f in familles); n_n = sum(len(f["noeuds"]) for f in familles)
    print(f"arsenal.json : {len(familles)} familles, {n_a} attaques, {n_c} combos, {n_t} techniques, {n_n} nœuds")

if __name__ == "__main__":
    main()
