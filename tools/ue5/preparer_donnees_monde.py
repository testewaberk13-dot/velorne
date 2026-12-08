"""Prépare les données du monde pour Unreal : copie region.json et instances.json de chaque région
(godot/data/regions/<id>/) dans ue5/Velorne/Content/Data/monde/regions/<id>/ (non versionné : déjà dans godot/),
et écrit l'index léger Content/Data/monde/regions_index.json (versionné) : identifiant, nom, rectangle, voyage.
Usage : python tools/ue5/preparer_donnees_monde.py"""
import json, os, shutil, glob
RACINE = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SRC = os.path.join(RACINE, "godot", "data", "regions")
DEST = os.path.join(RACINE, "ue5", "Velorne", "Content", "Data", "monde")
index = []
for p in sorted(glob.glob(os.path.join(SRC, "*", "region.json"))):
    rid = os.path.basename(os.path.dirname(p))
    r = json.load(open(p, encoding="utf-8"))
    d = os.path.join(DEST, "regions", rid); os.makedirs(d, exist_ok=True)
    shutil.copy(p, d)
    inst = os.path.join(os.path.dirname(p), "instances.json")
    if os.path.exists(inst): shutil.copy(inst, d)
    t = r.get("travel") or {}
    index.append({"id": rid, "nom": r.get("name", rid), "rect": r["rect"], "voyage": t.get("id"), "voyage_nom": t.get("n"),
                  "voyage_xy": [t["x"], t["y"]] if t else None, "procedural": bool(r.get("procedural", False)), "music": r.get("music", "")})
with open(os.path.join(DEST, "regions_index.json"), "w", encoding="utf-8") as f: json.dump(index, f, ensure_ascii=False, indent=1)
print(len(index), "régions préparées")
