"""Petit langage pour écrire les données de boss (Content/Data/boss/*.json) à partir du dossier PvE v1.2.
Les valeurs sont des PROTOTYPES à régler en jeu ; les noms, codes, phases et télégraphes suivent le dossier."""
import json, os

def arc(L, ang, **o): return dict(forme="arc", longueur=L, angle=ang, **o)
def cone(L, ang, **o): return dict(forme="cone", longueur=L, angle=ang, **o)
def ligne(L, w, **o): return dict(forme="ligne", longueur=L, largeur=w, **o)
def cercle(r, **o): return dict(forme="cercle", rayon=r, **o)
def anneau(r, ri, **o): return dict(forme="anneau", rayon=r, rayon_int=ri, **o)

def T(nom, a, act, rec, suivi=90, vol=(), **o):
    d = dict(nom=nom, anticipation=a, actif=act, recuperation=rec, suivi=suivi, volumes=list(vol))
    d.update(o); return d

def P(id, nom, phases, temps, **o):
    d = dict(id=id, nom=nom, phases=list(phases), temps=list(temps))
    d.update(o); return d

def boss(fichier, id, nom, ennemi, patterns, statut, non_programme=(), **o):
    d = dict(id=id, nom=nom, ennemi=ennemi, _statut=statut, _non_programme=list(non_programme))
    d.update(o); d["patterns"] = list(patterns)
    chemin = os.path.join(os.path.dirname(__file__), "..", "Velorne", "Content", "Data", "boss", fichier)
    with open(chemin, "w", encoding="utf-8") as f: json.dump(d, f, ensure_ascii=False, indent=1)
    return chemin
