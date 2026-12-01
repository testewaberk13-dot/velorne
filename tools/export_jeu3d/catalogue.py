#!/usr/bin/env python3
"""G-03 — Lecture des deux catalogues de conception et rattachement aux 402 compétences.

Sources (copies exactes, dans docs/catalogue/) :
- Velorne_Catalogue_Complet_270_Competences.md : 27 familles historiques × 10 (fiches en 11 rubriques) ;
- Velorne_12_Nouvelles_Magies_132_Competences.md : 12 nouvelles familles × 11 (Fonctionnement, Direction visuelle / animation).
Rattachement par famille et position, puis contrôle du nom :
- « conforme » : même nom que dans jeu3d ;
- « ecart_nom » : la compétence du jeu a été renommée/refondue depuis (refonte « attaques à distance » du 25/11) ;
  sur décision du créateur (01/12), ces fiches deviennent « proposition_maj » : texte mis à jour d'après le jeu
  (fiches_maj_proposition.json, PROPOSITION), ancien nom et ancien texte gardés dans « archive ».
Les textes sont recopiés mot pour mot, sans réécriture.
Sortie : godot/data/catalogue/catalogue_competences.json
"""
import hashlib, json, os, re, sys, unicodedata
ICI = os.path.dirname(os.path.abspath(__file__))
DEPOT = os.path.abspath(os.path.join(ICI, "..", ".."))
CAT = os.path.join(DEPOT, "docs", "catalogue")
F270 = "Velorne_Catalogue_Complet_270_Competences.md"
F132 = "Velorne_12_Nouvelles_Magies_132_Competences.md"
RUB270 = {"Concept": "concept", "Mécanique": "mechanic", "Fonctionnement": "function", "Visuel": "visual", "Animation": "animation",
          "VFX": "vfx", "SFX": "sound", "Impact": "impact", "Impact ennemis": "impact", "Environnement": "environment",
          "Améliorations": "upgrades", "Interactions": "interactions"}

def norm(s): return "".join(c for c in unicodedata.normalize("NFD", s.lower()) if c.isalnum())

def ligne(txt, pos): return txt.count("\n", 0, pos) + 1

def main():
    G = json.load(open(os.path.join(DEPOT, "godot/data/brut/competences.json"), encoding="utf-8"))["GRIMOIRE"]
    fams = list(G)
    hist, new = fams[:27], fams[27:]
    out = {"sources": {}, "familles": {}, "competences": {}}
    # --- 270 historiques ---
    t = open(os.path.join(CAT, F270), encoding="utf-8").read()
    out["sources"][F270] = hashlib.sha256(t.encode()).hexdigest()
    blocs = [m for m in re.finditer(r"^## (\d+)\. (.+)$", t, re.M)]
    assert len(blocs) == 27, len(blocs)
    for i, m in enumerate(blocs):
        fam = hist[i]; fin = blocs[i + 1].start() if i + 1 < 27 else t.find("**Fin du catalogue")
        sec = t[m.start():fin]
        ident = re.search(r"^\*\*Identité\*\* : (.+)$", sec, re.M)
        out["familles"][fam] = {"source": f"{F270} l.{ligne(t, m.start())}", "titre_document": m.group(2).strip(),
                                "identity": ident.group(1).strip() if ident else ""}
        comps = list(re.finditer(r"^### (\d+)\. (.+)$", sec, re.M))
        assert len(comps) == 10, (fam, len(comps))
        for j, c in enumerate(comps):
            corps = sec[c.end(): comps[j + 1].start() if j + 1 < 10 else len(sec)]
            champs = {}
            for r in re.finditer(r"^- \*\*([^*]+)\*\* : (.*)$", corps, re.M):
                cle = RUB270[r.group(1).strip()]
                champs[cle] = r.group(2).strip()
            assert len(champs) == 11, (fam, j, champs.keys())
            s = G[fam][j]
            out["competences"][s["id"]] = {"famille": fam, "nom_document": c.group(2).strip(), "nom_jeu": s["n"],
                                           "statut": "conforme" if norm(c.group(2)) == norm(s["n"]) else "ecart_nom",
                                           "source": f"{F270} l.{ligne(t, m.start() + c.start())}", "champs": champs}
    # --- 132 nouvelles ---
    t = open(os.path.join(CAT, F132), encoding="utf-8").read()
    out["sources"][F132] = hashlib.sha256(t.encode()).hexdigest()
    d3 = re.search(r"^## 3\. ", t, re.M).start(); d4 = re.search(r"^## 4\. ", t, re.M).start()
    blocs = list(re.finditer(r"^### (\d+)\. (.+)$", t[d3:d4], re.M))
    assert len(blocs) == 12, len(blocs)
    apparences = {int(m.group(1)): (m, t[m.end(): (re.compile(r"^#{2,3} ", re.M).search(t, m.end()) or re.search(r"\Z", t)).start()].strip())
                  for m in re.finditer(r"^### 8\.(\d+) .+$", t, re.M)}
    assert len(apparences) == 12
    for i, m in enumerate(blocs):
        fam = new[i]; a = d3 + m.start(); b = d3 + blocs[i + 1].start() if i + 1 < 12 else d4
        sec = t[a:b]
        def champ(lbl):
            r = re.search(r"^\*\*" + re.escape(lbl) + r" :\*\* (.+)$", sec, re.M); return r.group(1).strip() if r else ""
        am, atxt = apparences[i + 1]
        out["familles"][fam] = {"source": f"{F132} l.{ligne(t, a)}", "titre_document": m.group(2).strip(),
                                "rarity_category": champ("Rareté / catégorie"), "signature": champ("Mécanique signature"),
                                "resource": champ("Ressource et progression"),
                                "appearance": atxt, "appearance_source": f"{F132} l.{ligne(t, am.start())}"}
        comps = list(re.finditer(r"^#### (?:Compétence (\d+)|Ultime) — (.+)$", sec, re.M))
        assert len(comps) == 11, (fam, len(comps))
        byid = {s["id"]: s for s in G[fam]}
        for j, c in enumerate(comps):
            corps = sec[c.end(): comps[j + 1].start() if j + 1 < 11 else len(sec)]
            sid = f"NM-{fam}-{int(c.group(1)):02d}" if c.group(1) else f"NM-{fam}-U"
            nom = re.sub(r"^Ultime — ", "", c.group(2).strip())
            s = byid[sid]
            f1 = re.search(r"^\*\*Fonctionnement :\*\* (.+)$", corps, re.M); f2 = re.search(r"^\*\*Direction visuelle / animation :\*\* (.+)$", corps, re.M)
            out["competences"][sid] = {"famille": fam, "nom_document": nom, "nom_jeu": s["n"],
                                       "statut": "conforme" if norm(nom) == norm(s["n"]) else "ecart_nom",
                                       "source": f"{F132} l.{ligne(t, a + c.start())}",
                                       "champs": {"function": f1.group(1).strip(), "visual": f2.group(1).strip()}}
    assert len(out["competences"]) == 402 and set(out["competences"]) == {s["id"] for v in G.values() for s in v}
    # Arbitrage du créateur (01/12, 13 h 03) : fiches « ecart_nom » mises à jour d'après le jeu, en PROPOSITION,
    # ancien nom et anciens textes du document conservés dans « archive ».
    maj = json.load(open(os.path.join(DEPOT, "godot/data/catalogue/fiches_maj_proposition.json"), encoding="utf-8"))["fiches"]
    for sid, v in out["competences"].items():
        if v["statut"] == "ecart_nom" and sid in maj:
            v["archive"] = {"nom_document": v["nom_document"], "source": v["source"], "champs": v["champs"]}
            v["champs"] = maj[sid]; v["statut"] = "proposition_maj"
            v["source"] = "godot/data/catalogue/fiches_maj_proposition.json (PROPOSITION) ; ancien texte : " + v["archive"]["source"]
    assert all(v["statut"] != "ecart_nom" for v in out["competences"].values()), "fiche en écart sans mise à jour"
    dest = os.path.join(DEPOT, "godot/data/catalogue"); os.makedirs(dest, exist_ok=True)
    json.dump(out, open(os.path.join(dest, "catalogue_competences.json"), "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    st = {}
    for v in out["competences"].values(): st[(v["famille"] in hist, v["statut"])] = st.get((v["famille"] in hist, v["statut"]), 0) + 1
    print("rattachées : 402 ;", {("historiques" if k[0] else "nouvelles") + " " + k[1]: n for k, n in sorted(st.items())})
    print("écarts de nom :", [(k, v["nom_document"], v["nom_jeu"]) for k, v in out["competences"].items() if v["statut"] != "conforme"][:60])

if __name__ == "__main__":
    main()
