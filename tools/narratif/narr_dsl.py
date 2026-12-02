"""Petit langage de construction des arcs (quêtes, dialogues, événements) pour godot/data/narratif/.
Chaque arc (tools/narratif/arcs/arcNN.py) décrit son contenu ; ce module produit les trois fichiers JSON.
Marques : auteur « bible » (texte de la Bible, mot pour mot), « jeu3d » (données du jeu), « claude » (à relire)."""
import json, os, re

R = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
DATA = os.path.join(R, "godot/data/narratif")
_Q = json.load(open(os.path.join(R, "godot/data/brut/quetes.json"), encoding="utf-8"))
MISSIONS = _Q["MISSIONS"]
SIDEQ = {s["id"]: s for s in _Q["SIDEQ"]}
SAGA_SRC = _Q["SAGA"]
_A = json.load(open(os.path.join(R, "godot/data/brumeval_v4/aventure/arc_a1.json"), encoding="utf-8"))
PLACES = {p["id"]: (p["tx"], p["ty"], p["n"], p.get("txt", "")) for p in _A["places"]}
# lieux « n_ » de jeu3d (épreuves, îles) : coordonnées des lieux de lore correspondants (PLACES de jeu3d)
PLACES.update({
    "n_glacame": (212, 50, "Glaçâme", ""), "n_sable_rouge": (150, 62, "Sable Rouge", ""),
    "n_foret_astrale": (278, 152, "La Forêt Astrale", ""), "n_dragons": (12, 294, "Le seuil du Monde des Dragons", ""),
    "n_ile_neant": (182, 424, "L'Île du Néant", ""), "n_marais_ames": (12, 134, "Le Marais des Âmes", ""),
    "n_volcan_endormi": (274, 222, "Le Volcan Endormi", ""),
})


def clean(t):
    return re.sub(r"\s+", " ", str(t)).strip()


# ------------------------------------------------------------------ étapes
def talk(npc, dit="", dialogue="", texte=""):
    s = {"type": "talk", "cible": npc, "texte": texte or "Parler à %s" % (npc if isinstance(npc, str) else npc[0]).split(",")[0]}
    if dialogue: s["dialogue"] = dialogue
    else: s["dit"] = dit
    return s


def go(x, z, texte, dialogue="", trouve="", r=4.0, lieu=""):
    s = {"type": "go", "at": [x, z], "r": r, "texte": texte}
    if dialogue: s["dialogue"] = dialogue
    if trouve: s["trouve"] = trouve; s["lieu"] = lieu or texte
    return s


def place(pid, texte="", dialogue="", trouve=""):
    x, z, n, txt = PLACES[pid]
    return go(x, z, texte or "Se rendre : %s" % n, dialogue=dialogue, trouve=trouve or txt, lieu=n)


def kill(kinds, n=1, texte="", at=None, kind=None):
    s = {"type": "kill", "cible": kinds if isinstance(kinds, list) else [kinds], "n": n, "texte": texte or "Vaincre"}
    if at is not None: s["apparition"] = {"at": list(at), "kind": kind or (kinds[0] if isinstance(kinds, list) else kinds)}
    return s


def choice(npc, cle, question, options, texte=""):
    return {"type": "choice", "cible": npc, "cle": cle, "question": question, "options": [list(o) for o in options], "texte": texte or "Décider"}


def wait(cond, texte):
    return {"type": "wait", "quand": cond, "texte": texte}


# ------------------------------------------------------------------ conversion des quêtes du jeu
def _conv(s, region_hint=None):
    t = s["t"]
    if t == "talk": return talk(s["who"], dit=s.get("say", ""), texte=s.get("hint", ""))
    if t in ("read", "visit"):
        pid = s["place"]
        if pid not in PLACES: raise KeyError("lieu inconnu %s" % pid)
        x, z, n, txt = PLACES[pid]
        return go(x, z, s.get("hint", n), trouve=clean(s.get("found", "")) or txt, lieu=n)
    if t == "kill":
        st = kill(s["kinds"], int(s.get("c", 1)), s.get("hint", ""))
        sp = s.get("spawn")
        if sp and sp.get("place") in PLACES:
            x, z = PLACES[sp["place"]][:2]; st["apparition"] = {"at": [x, z], "kind": sp["kind"]}
        return st
    if t == "item": return wait({"fact": "item_gte", "arg": [s["id"], int(s.get("c", 1))]}, s.get("hint", ""))
    if t == "choice": return choice(s["who"], s["key"], s["q"], s["opts"], s.get("hint", ""))
    if t == "wait": return wait({"fact": "jamais"}, s.get("hint", ""))
    raise ValueError(t)


def src_mission(qid, donneur=None, kill_at=None):
    """Quête narrative de jeu3d (MISSIONS), textes mot pour mot. kill_at : {index d'étape: (x, z)} pour faire apparaître les ennemis."""
    m = MISSIONS[qid]
    et = [_conv(s) for s in m["steps"]]
    for i, at in (kill_at or {}).items():
        et[i]["apparition"] = {"at": list(at), "kind": et[i]["cible"][0]}
    return {"id": qid, "titre": m["n"], "niveau": m.get("lvl"), "donneur": donneur or [m["giver"]],
            "offre": m.get("intro", ""), "contexte": m.get("ctx", ""), "etapes": et,
            "fin_effets": [{"do": "reward", "arg": m.get("reward", {})}, {"log": m.get("outro", ""), "kind": "histoire"}],
            "consequence": m.get("cons", ""), "source": "jeu3d MISSIONS.%s" % qid}


def src_side(qid, donneur, at=None):
    """Quête régionale de jeu3d (SIDEQ) : vaincre des ennemis ou un boss."""
    s = SIDEQ[qid]
    st = kill(s["k"], int(s.get("c", 1)), clean(s["desc"]))
    if at is not None and not str(s["k"][0]).startswith("boss_"): st["apparition"] = {"at": list(at), "kind": s["k"][0]}
    return {"id": qid, "titre": clean(s["n"]).split("— ")[-1], "donneur": donneur, "offre": clean(s["desc"]), "etapes": [st],
            "fin_effets": [{"do": "reward", "arg": {"gold": s.get("gold", 0), "xp": s.get("xp", 0), "items": [s["it"]] if s.get("it") else []}}],
            "source": "jeu3d SIDEQ.%s" % qid}


def src_saga(key, donneur):
    """Boss de la trame du Sceau noir (SAGA de jeu3d)."""
    s = SAGA_SRC[key]
    return {"id": "saga_" + key, "titre": "Le sceau de %s" % s["region"], "niveau": s.get("lvl"), "donneur": donneur,
            "offre": clean(s.get("intro", "")), "etapes": [kill([s["boss"]], 1, "Vaincre le porteur du sceau : %s" % s.get("where", ""))],
            "fin_effets": [{"log": clean(s.get("done", "")), "kind": "histoire"}, {"set": "sceau_" + key + "_brise"}],
            "source": "jeu3d SAGA.%s" % key}


# ------------------------------------------------------------------ arc
class Arc:
    def __init__(self, n, titre):
        self.n, self.titre = n, titre
        self.quetes, self.dialogues, self.events, self.noms = [], [], [], {}
        self.entree = {"flag": "arc%02d_termine" % (n - 1)} if n > 1 else {}
        self._last = None

    def dlg(self, id, lignes, auteur="claude", fin=None, unique=True, pnj=None, quand=None, priorite=0, fonction=""):
        """lignes : [(qui, texte)] ; qui == "Joueur" : réplique du joueur, proposée comme choix ; un dict
        {"choix": [(libellé, effets)]} termine le dialogue sur une décision."""
        nid = lambda i: "debut" if i == 0 else "n%d" % i
        nodes = {}; idx = 0; prev = None; pending = []
        for ln in lignes:
            if isinstance(ln, dict):
                nodes[prev]["choix"] = [{"label": lab, "va": "", "effets": eff} for lab, eff in ln["choix"]]
                continue
            who, txt = ln
            if who == "Joueur":
                if prev is None: raise ValueError("%s : commence par le joueur" % id)
                pending.append(txt); continue
            cur = nid(idx); idx += 1
            nodes[cur] = {"qui": who, "texte": txt}
            if prev is not None:
                if pending: nodes[prev]["choix"] = [{"label": t, "va": cur} for t in pending]; pending = []
                elif "choix" not in nodes[prev]: nodes[prev]["suite"] = cur
            prev = cur
        if pending: nodes[prev]["choix"] = [{"label": t, "va": ""} for t in pending]
        d = {"id": id, "auteur": auteur, "pnj": pnj or [], "unique": unique, "priorite": priorite, "noeuds": nodes}
        if fonction: d["fonction"] = fonction
        if fin: d["fin_effets"] = fin
        if quand: d["quand"] = quand
        self.dialogues.append(d)
        return id

    def repliques(self, id, pnj, lignes, quand, auteur="claude", priorite=5):
        self.dialogues.append({"id": id, "auteur": auteur, "type": "repliques", "pnj": pnj, "quand": quand, "priorite": priorite, "lignes": lignes})

    def quest(self, q, dialogue_offre="", principale=True, niveau=None, extra_dispo=None, titre=None):
        q = dict(q); q["arc"] = self.n; q["runtime"] = "narr"
        if titre: q["titre"] = titre
        if niveau is not None: q["niveau"] = niveau
        if isinstance(q.get("donneur"), str): q["donneur"] = [q["donneur"]]
        dispo = [self.entree] if self.entree else []
        if principale and self._last: dispo.append({"quest": self._last, "st": "done"})
        if extra_dispo: dispo += extra_dispo
        q["dispo"] = {"all": dispo}
        q["principale"] = principale
        if dialogue_offre: q["dialogue_offre"] = dialogue_offre
        self.quetes.append(q)
        if principale: self._last = q["id"]
        return q["id"]

    def finale(self, q, **kw):
        """Dernière quête principale : pose arcNN_termine."""
        qid = self.quest(q, **kw)
        self.quetes[-1].setdefault("fin_effets", []).extend([
            {"set": "arc%02d_termine" % self.n},
            {"log": "Arc %d terminé : %s." % (self.n, self.titre), "kind": "histoire"},
            {"do": "message", "arg": "Arc %d terminé — %s" % (self.n, self.titre)}])
        return qid

    def event(self, id, quand, sequence, zone=None, source=""):
        e = {"id": id, "unique": True, "quand": quand, "sequence": sequence, "source": source,
             "declencheur": {"type": "zone", "at": list(zone[:2]), "r": zone[2]} if zone else {"type": "etat"}}
        self.events.append(e)

    def write(self):
        for sub, key, items in (("quetes", "quetes", self.quetes), ("dialogues", "dialogues", self.dialogues), ("evenements", "evenements", self.events)):
            os.makedirs(os.path.join(DATA, sub), exist_ok=True)
            out = {"arc": self.n, "titre": self.titre, key: items}
            if sub == "dialogues": out["noms"] = self.noms
            json.dump(out, open(os.path.join(DATA, sub, "arc%02d.json" % self.n), "w", encoding="utf-8"), ensure_ascii=False, indent=1)
        return len(self.quetes), len(self.dialogues), len(self.events)
