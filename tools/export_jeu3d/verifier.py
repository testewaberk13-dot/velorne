#!/usr/bin/env python3
"""G-02 — Vérification d'intégrité des exports godot/data/brut/*.json.

1. Empreintes : chaque fichier correspond à l'empreinte SHA-256 du manifeste.
2. Aller-retour : dans une page jeu3d NEUVE (monde régénéré), chaque table exportée est relue et comparée
   en profondeur à la table vivante du jeu (valeurs, ordre des clés, code source des fonctions, octets des tableaux typés).
   Cela prouve à la fois la fidélité de l'export et son caractère reproductible.
3. Contrôles de cohérence : nombres attendus, identifiants uniques, renvois entre tables, canon du Magic Spin.
Usage : python3 tools/export_jeu3d/verifier.py   (code de sortie 0 = tout est conforme)
"""
import asyncio, base64, collections, hashlib, json, os, sys, tempfile
ICI = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, ICI)
import tables
from export import SORTIE, extraire, servir, ouvrir, async_playwright

ERREURS, AVERTISSEMENTS, OK = [], [], []
def verif(cond, msg):
    (OK if cond else ERREURS).append(msg)
def avert(msg): AVERTISSEMENTS.append(msg)

def charger():
    man = json.load(open(os.path.join(SORTIE, "manifeste.json"), encoding="utf-8"))
    data = {}
    for f, info in man["fichiers"].items():
        octets = open(os.path.join(SORTIE, f), "rb").read()
        verif(hashlib.sha256(octets).hexdigest() == info["sha256"], f"empreinte SHA-256 de {f}")
        data[f[:-5]] = json.loads(octets.decode("utf-8"))
    verif(man["source_commit"] == tables.SOURCE_COMMIT, "commit source du manifeste = commit gelé")
    verif(set(data) == set(tables.FICHIERS), "tous les fichiers prévus sont présents")
    return man, data

async def aller_retour(data):
    with tempfile.TemporaryDirectory() as tmp:
        extraire(tmp); port = servir(tmp)
        async with async_playwright() as p:
            b, pg, errs = await ouvrir(p, "/usr/bin/google-chrome", port)
            n = 0
            for fichier, contenu in data.items():
                for nom, valeur in contenu.items():
                    diff = await pg.evaluate("([n,v])=>{let live;try{live=eval(n)}catch(e){return 'table absente'} return window.__velEq(live, window.__velDeser(v), n)}", [nom, valeur])
                    verif(diff is None, f"aller-retour {fichier}/{nom}" + (f" — écart : {diff}" if diff else ""))
                    n += 1
            verif(not errs, f"aucune erreur JavaScript dans la page ({len(errs)})")
            await b.close()
    return n

def coherence(d):
    C, E, Q, O, P, Z, PE, M = (d[k] for k in ("competences", "ennemis", "quetes", "objets", "pnj", "zones", "personnage", "monde"))
    G, MD = C["GRIMOIRE"], C["MAGIC_DATA"]
    nouvelles = {"orochi", "phenix", "titan", "kitsune", "dixombres", "arsenal", "architecte", "energie", "decoupe", "possession", "dragon", "leviathan"}
    comp = [s for v in G.values() for s in v]
    verif(len(G) == 39, f"39 familles de magie ({len(G)})")
    verif(len(comp) == 402, f"402 compétences ({len(comp)})")
    verif(list(G) == list(MD), "GRIMOIRE et MAGIC_DATA : mêmes familles, même ordre")
    verif(all(len(G[f]) == (11 if f in nouvelles else 10) for f in G), "10 compétences par famille historique, 11 par nouvelle famille")
    verif(set(G) >= nouvelles, "les 12 nouvelles familles sont présentes")
    ids = [s["id"] for s in comp]
    verif(len(set(ids)) == 402, "identifiants de compétences uniques")
    verif(all(isinstance(s.get("cast"), dict) and "__fn__" in s["cast"] for s in comp), "chaque compétence a son code d'effet (cast)")
    verif(all(isinstance(s.get("n"), str) and s["n"] and isinstance(s.get("mp"), (int, float)) and isinstance(s.get("cd"), (int, float)) for s in comp), "nom, mana et recharge présents pour les 402")
    verif(all(sum(1 for s in G[f] if s.get("ult")) == 1 for f in G), "exactement une ultime par famille")
    verif({MD[f]["tier"] for f in MD} == {1, 2, 3, 4, 5}, "chaque rareté 1 à 5 a au moins une famille")
    verif(all(MD[f]["el"] in C["ELEMENTS"] for f in MD), "élément de chaque famille connu")
    verif([C["MAGIC_TIERS"][k]["rate"] for k in "12345"] == [5, 25, 35, 25, 10], "Magic Spin : taux 5/25/35/25/10")
    verif(C["MAGIC_PITY_AT"] == 5 and C["MAGIC_PITY_MIN_TIER"] == 4 and C["DOUBLE_MAGIC_RATE"] == 0.005, "Magic Spin : garantie au 5ᵉ, Épique, double 0,5 %")
    verif(len(C["SYNERGIES"]) == 14 and all(k.split(":")[0] in PE["STYLES"] and k.split(":")[1] in G for k in C["SYNERGIES"]), "14 synergies arme:famille valides")
    # Ennemis
    EN = E["ENEMIES"]
    verif(len(EN) == 122, f"122 ennemis ({len(EN)})")
    verif(all(e["hp"] > 0 and e["dmg"] >= 0 for e in EN.values()), "PV > 0 et dégâts ≥ 0")
    res_hors = {k: sorted(set(e.get("res", {})) - set(C["ELEMENTS"])) for k, e in EN.items() if set(e.get("res", {})) - set(C["ELEMENTS"])}
    if res_hors: avert("résistances à des éléments hors de la liste ELEMENTS du jeu (donnée d'origine, conservée telle quelle) : " + ", ".join(f"{k} → {v}" for k, v in res_hors.items()))
    verif(all(set(e.get("res", {})) <= set(C["ELEMENTS"]) | set(G) for e in EN.values()), "résistances des ennemis : élément ou famille de magie connus")
    verif(all(s["kind"] in EN for s in E["WORLD.spawns"]), f"les {len(E['WORLD.spawns'])} points d'apparition renvoient à un ennemi existant")
    manq_loot = [k for k in E["LOOT"] if k not in EN]
    verif(not manq_loot, "tables de butin rattachées à des ennemis existants" + (f" (inconnus : {manq_loot})" if manq_loot else ""))
    # Quêtes
    MI, SQ = Q["MISSIONS"], Q["SIDEQ"]
    verif(len(MI) == 44 and len(SQ) == 42, f"86 quêtes : 44 missions + 42 secondaires ({len(MI)} + {len(SQ)})")
    verif(len({s["id"] for s in SQ}) == 42, "identifiants de quêtes secondaires uniques")
    types_etapes = {"read", "talk", "kill", "item", "choice", "visit", "wait", "riddle"}
    etapes = [s for m in MI.values() for s in m["steps"]]
    verif(all(s["t"] in types_etapes for s in etapes), f"{len(etapes)} étapes, toutes d'un des 8 types")
    lieux = {p["id"] for p in Q["PLACES"]}
    verif(all(s["place"] in lieux for s in etapes if "place" in s), "lieux des étapes (read, visit, riddle) définis dans PLACES")
    verif(all(any(k in EN for k in s["kinds"]) for s in etapes if s["t"] == "kill"), "chaque étape « kill » vise au moins un ennemi existant")
    alt = sorted({k for s in etapes if s["t"] == "kill" for k in s["kinds"] if k not in EN})
    if alt: avert("variantes d'ennemis citées dans des étapes « kill » sans fiche dans ENEMIES (l'étape reste faisable avec les autres) : " + ", ".join(alt))
    verif(all(k in EN for s in SQ if s["t"] == "kill" for k in s["k"]), "ennemis des quêtes secondaires existants")
    verif(all(m.get("arc") in Q["ARCS"] for m in MI.values()), "chaque mission appartient à un arc défini")
    verif(all(set(m) >= {"context", "trig", "intro", "goal", "steps", "outro"} or set(m) >= {"ctx", "trig", "intro", "goal", "steps", "outro"} for m in MI.values()), "missions : parties narratives présentes")
    noms_pnj = {n["name"] for n in P["WORLD.npcs"]} | set(P["NNPC"]) | {n.get("key") for n in P["NARR_NPCS"]} | {n["name"] for n in P["NEW_NPC"]}
    inconnus = sorted({s["who"] for s in etapes if "who" in s} - noms_pnj) + sorted({m["giver"] for m in MI.values()} - noms_pnj)
    verif(not inconnus, "interlocuteurs et donneurs de missions présents parmi les PNJ" + (f" (inconnus : {inconnus})" if inconnus else ""))
    connus = set(O["REG"]) | {x["id"] for k in ("WEAPON_LIST", "ARMOR_LIST", "ACCESSORY_LIST", "MATERIAL_LIST", "MISC_LIST") for x in O[k] if "id" in x}
    connus |= {m[0] for l in E["LOOT"].values() for m in l.get("mats", [])}
    obj_q = {s["id"] for s in etapes if s["t"] == "item"} | {s["i"] for s in SQ if s["t"] == "item"} | {i[0] for m in MI.values() for i in (m["reward"].get("items") or [])} | {s["it"][0] for s in SQ if s.get("it")}
    hors = sorted(obj_q - connus)
    if hors: avert("objets cités par les quêtes et absents des listes d'objets exportées (définis ailleurs dans le code du jeu) : " + ", ".join(hors))
    # Objets
    R = O["REG"]
    verif(len(R) == 156, f"156 objets dans REG ({len(R)})")
    verif(all(k == v["id"] for k, v in R.items()), "clé de chaque objet = son id")
    verif(all(v["kind"] in {"weapon", "armor", "accessory", "material", "consumable", "grimoire", "relic", "relicraw", "quest", "lore", "upgrade"} for v in R.values()), "catégorie de chaque objet connue")
    verif(all(v["style"] in PE["STYLES"] for v in R.values() if v["kind"] == "weapon"), "chaque arme a un style de combat canon")
    verif(len(O["WORLD.chests"]) == 64 and len({c["id"] for c in O["WORLD.chests"]}) == 64, "64 coffres aux identifiants uniques")
    # PNJ, zones, personnage, monde
    W, H = M["MW"], M["MH"]
    verif(len(P["WORLD.npcs"]) == 96, f"96 PNJ placés ({len(P['WORLD.npcs'])})")
    verif(all(0 <= n["x"] < W * 32 and 0 <= n["y"] < H * 32 for n in P["WORLD.npcs"]), "PNJ à l'intérieur du monde")
    verif(len(Z["WORLD.zones"]) == 26, "26 zones")
    dbl = [k for k, n in collections.Counter(z["id"] for z in Z["WORLD.zones"]).items() if n > 1]
    if dbl: avert("identifiants de zone en double dans le jeu d'origine (rectangles distincts, même identifiant) : " + ", ".join(dbl))
    verif(all(0 <= z["x0"] < z["x1"] <= W and 0 <= z["y0"] < z["y1"] <= H for z in Z["WORLD.zones"]), "rectangles des zones valides et dans le monde")
    verif(list(PE["RACES"]) == ["humain", "elfe", "orc", "lezard", "demi_demon"], "5 races canon")
    verif(sorted(PE["STYLES"]) == sorted(["epee", "katana", "arc", "faux", "bouclier", "dagues", "lance"]), "7 styles de combat canon")
    verif((W, H) == (288, 504) and len(M["WORLD.cells"]) == W * H, "grille du monde : 288 × 504 cases")
    for k in ("WORLD.solid", "WORLD.region"):
        verif(len(base64.b64decode(M[k]["b64"])) == W * H, f"{k} : une valeur par case")
    verif(len(M["WORLD.props"]) == 7839, f"7 839 décors placés ({len(M['WORLD.props'])})")

def main():
    man, data = charger()
    coherence(data)
    n = asyncio.run(aller_retour(data))
    print(f"Contrôles réussis : {len(OK)} ; échecs : {len(ERREURS)} ; avertissements : {len(AVERTISSEMENTS)} ; tables relues : {n}")
    for e in ERREURS: print("ÉCHEC  ", e)
    for a in AVERTISSEMENTS: print("AVERT. ", a)
    if "-v" in sys.argv:
        for o in OK: print("ok     ", o)
    sys.exit(1 if ERREURS else 0)

if __name__ == "__main__":
    main()
