# -*- coding: utf-8 -*-
"""Outils de la refonte des missions (12/12/2026). Reconstruit les étapes à partir des données figées
(tests_core/reference_godot_narratif) : le script est rejouable, il ne lit jamais ses propres sorties."""
import json, os, copy
RACINE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = os.path.join(RACINE, 'tests_core', 'reference_godot_narratif', 'quetes')
SORTIE = os.path.join(RACINE, 'Velorne', 'Content', 'Data', 'narratif', 'quetes')

def charger(n):
    with open(os.path.join(BASE, 'arc%02d.json' % n), encoding='utf-8-sig') as f: return json.load(f)

def ecrire(n, d):
    with open(os.path.join(SORTIE, 'arc%02d.json' % n), 'w', encoding='utf-8-sig', newline='\n') as f:
        json.dump(d, f, ensure_ascii=False, indent=1); f.write('\n')

def G(at, texte, trouve=None, lieu=None, r=4.0, dialogue=None):
    s = {"type": "go", "at": list(at), "r": r, "texte": texte}
    if trouve: s["trouve"] = trouve
    if lieu: s["lieu"] = lieu
    if dialogue: s["dialogue"] = dialogue
    return s

def K(kind, n, texte, at):
    return {"type": "kill", "cible": [kind], "n": n, "texte": texte, "apparition": {"at": list(at), "kind": kind}}

def T(cible, texte, dialogue=None):
    s = {"type": "talk", "cible": cible, "texte": texte}
    if dialogue: s["dialogue"] = dialogue
    return s

class Q:
    """Accès aux quêtes d'un arc et reconstruction de leurs étapes."""
    def __init__(self, n):
        self.n = n; self.d = charger(n); self.par_id = {q['id']: q for q in self.d['quetes']}
    def vieux(self, qid): return copy.deepcopy(self.par_id[qid]['etapes'])
    def set(self, qid, etapes, niveau=None, dispo=None, titre=None):
        q = self.par_id[qid]; q['etapes'] = etapes
        if niveau is not None: q['niveau'] = niveau
        if dispo is not None: q['dispo'] = dispo
        if titre: q['titre'] = titre
    def ajouter(self, q, apres=None):
        q.setdefault('arc', self.n); q.setdefault('runtime', 'narr')
        L = self.d['quetes']
        if apres is None: L.append(q)
        else: L.insert([x['id'] for x in L].index(apres) + 1, q)
        self.par_id[q['id']] = q
    def fin(self): ecrire(self.n, self.d)

def apres(qid): return {"all": [{"quest": qid, "st": "done"}]}
def flag_et(flag, *quetes):
    return {"all": [{"flag": flag}] + [{"quest": x, "st": "done"} for x in quetes]}

def kinds_valides():
    p = os.path.join(RACINE, 'Velorne', 'Content', 'Data', 'fiches', 'ennemis.json')
    with open(p, encoding='utf-8-sig') as f: return {x['id'] for x in json.load(f)}

def verifier(arcs):
    ok = kinds_valides(); err = []
    for a in arcs:
        for q in a.d['quetes']:
            for e in q['etapes']:
                if e['type'] == 'kill':
                    for k in e['cible']:
                        if k not in ok: err.append((q['id'], k))
                    if 'apparition' in e and e['apparition']['kind'] not in ok: err.append((q['id'], e['apparition']['kind']))
    return err

def DEF(at, texte, duree, r=8.0):
    return {"type": "defend", "at": list(at), "r": r, "duree": duree, "texte": texte}
