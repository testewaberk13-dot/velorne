#!/usr/bin/env python3
"""Génère narratif/arcs/arcNN_*.md (arcs 2-17) à partir des données Godot — fiche lisible de chaque arc."""
import json, re, unicodedata, pathlib
R = pathlib.Path(__file__).resolve().parents[2]
D = R / "godot/data/narratif"
def slug(s):
    s = unicodedata.normalize("NFKD", s).encode("ascii", "ignore").decode().lower()
    return re.sub(r"[^a-z0-9]+", "_", s).strip("_")
TYPES = {"talk": "Parler", "go": "Se rendre", "visit": "Visiter", "inspect": "Examiner", "kill": "Vaincre", "collect": "Récolter", "choice": "Choisir", "flag": "Condition", "wait": "Attendre"}
def step_txt(s):
    t = TYPES.get(s["type"], s["type"]); x = s.get("texte") or s.get("dit") or ""
    if s["type"] == "go": x = f'{x} — point ({s["at"][0]}, {s["at"][1]})'
    if s["type"] == "kill": x = f'{x} — {s.get("n",1)} × {", ".join(s["cible"])}' + (f' (apparition {s["apparition"]["kind"]})' if s.get("apparition") else "")
    if s["type"] == "choice": x = f'{s.get("question","")} → ' + " / ".join(o[0] for o in s["options"])
    if s["type"] in ("talk", "choice"): x = f'[{s["cible"] if isinstance(s["cible"], str) else ", ".join(s["cible"])}] {x}'
    return f"{t} : {x}"
saga = json.load(open(D / "saga.json"))
for a in saga["arcs"]:
    n = a["n"]
    if n < 2: continue
    q = json.load(open(D / f"quetes/arc{n:02d}.json")); dl = json.load(open(D / f"dialogues/arc{n:02d}.json"))
    ev = json.load(open(D / f"evenements/arc{n:02d}.json"))
    L = [f"# Arc {n} — {a['titre']}", "", f"> Généré par `tools/narratif/generer_docs_arcs.py` à partir de `godot/data/narratif/*/arc{n:02d}.json` (source des données : `tools/narratif/arcs_*.py`).",
         "> Marquage des répliques : **bible** = texte de la Bible scénaristique ; **jeu3d** = repris du jeu ; **claude** = écrit pour relier, **à relire par le créateur**.", "",
         f"- Entrée : `{json.dumps(a.get('entree'), ensure_ascii=False)}` — Sortie : `{json.dumps(a.get('sortie'), ensure_ascii=False)}`",
         f"- Région(s) : {', '.join(a.get('regions', [])) or '—'}", ""]
    if a.get("resume"): L += [a["resume"], ""]
    L += ["## Quêtes", ""]
    for Q in q["quetes"]:
        dn = Q["donneur"] if isinstance(Q["donneur"], str) else " / ".join(Q["donneur"])
        L += [f"### `{Q['id']}` — {Q.get('titre','')}" + ("" if Q.get("principale", True) else " *(secondaire)*"), "",
              f"Donneur : {dn} · niveau conseillé : {Q.get('niveau','—')} · source : {Q.get('source','—')}", ""]
        if Q.get("description"): L += [Q["description"], ""]
        for i, s in enumerate(Q["etapes"], 1): L.append(f"{i}. {step_txt(s)}")
        L.append("")
    L += ["## Dialogues", ""]
    au = {}
    for d in dl.get("dialogues", []):
        k = d.get("auteur", "?"); au[k] = au.get(k, 0) + 1
        L.append(f"- `{d['id']}` [{k}] — {d.get('fonction', '')}" + (" (unique)" if d.get("unique") else ""))
    L += ["", "Dialogues par origine : " + ", ".join(f"{k} {v}" for k, v in sorted(au.items())), ""]
    if ev.get("evenements"): L += ["## Événements", ""] + [f"- `{e['id']}` — déclencheur {e['declencheur']['type']}" for e in ev["evenements"]] + [""]
    (R / f"narratif/arcs/arc{n:02d}_{slug(a['titre'])}.md").write_text("\n".join(L), encoding="utf-8")
    print(n, len(q["quetes"]), au)
