"""Vérifie l'export des données pour Unreal sans passer par Godot : relit chaque fichier .tres d'origine (texte)
et compare ses champs simples (nombres, textes, booléens) à la ligne JSON exportée. Code de sortie 1 si un écart."""
import glob, json, os, re, sys

RACINE = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
RES = os.path.join(RACINE, "godot", "data", "res")
OUT = os.path.join(RACINE, "ue5", "Velorne", "Content", "Data", "fiches")

def champs_simples(texte):
    """Champs « nom = valeur » de la ressource principale ([resource]) dont la valeur est un nombre, un texte ou un booléen."""
    bloc = texte.split("[resource]", 1)[-1]
    r = {}
    for m in re.finditer(r'^(\w+) = (".*?(?<!\\)"|-?\d+(?:\.\d+)?(?:e-?\d+)?|true|false)\s*$', bloc, re.M | re.S):
        k, v = m.group(1), m.group(2)
        if v.startswith('"'): r[k] = json.loads(v.replace("\n", "\\n"))
        elif v in ("true", "false"): r[k] = v == "true"
        else: r[k] = float(v)
    return r

ecarts = 0; verifs = 0; lignes = {}
for f in glob.glob(os.path.join(OUT, "*.json")):
    if os.path.basename(f).startswith("_"): continue
    for l in json.load(open(f)):
        if "_source" in l: lignes[l["_source"].replace("res://data/", "")] = l
DATA = os.path.dirname(RES)
tres = sorted(glob.glob(os.path.join(RES, "**", "*.tres"), recursive=True) + glob.glob(os.path.join(DATA, "monde", "**", "*.tres"), recursive=True))
for t in tres:
    rel = os.path.relpath(t, DATA)
    if rel not in lignes: print("absent de l'export :", rel); ecarts += 1; continue
    ligne = lignes[rel]
    for k, v in champs_simples(open(t, encoding="utf-8").read()).items():
        if k not in ligne: continue
        verifs += 1; e = ligne[k]
        ok = (abs(float(e) - v) < 1e-6 * max(1, abs(v))) if isinstance(v, float) else (e == v)
        if not ok:
            ecarts += 1
            if ecarts < 20: print("écart", rel, k, repr(v)[:60], "→", repr(e)[:60])
ids = [l["Name"] for l in json.load(open(os.path.join(OUT, "competences.json")))]
fam = json.load(open(os.path.join(OUT, "familles.json")))
manquants = [s for f in fam for s in f["skills"] if s not in ids]
print("%d fichiers .tres, %d lignes exportées, %d champs comparés, %d écarts ; %d compétences (%d uniques), %d références de famille manquantes"
      % (len(tres), len(lignes), verifs, ecarts, len(ids), len(set(ids)), len(manquants)))
sys.exit(1 if ecarts or manquants or len(tres) != len(lignes) else 0)
