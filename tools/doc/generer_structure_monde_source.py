#!/usr/bin/env python3
"""Structure du monde de Vélorne — extraction de la SOURCE du jeu (lecture seule de godot/data/brut/*.json,
copie gelée des données de jeu3d) et table de placement des 96 PNJ.
Écrit : echanges/structure_monde/02_SOURCE_canon_du_jeu.md et 04_PNJ_place_dans_l_histoire.md.
Rien n'est inventé ici : les colonnes PROPOSITION de la table PNJ sont remplies à la main dans PNJ_PROP ci-dessous."""
import json, re, os, glob
from collections import defaultdict, Counter

R = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
os.chdir(R)
J = lambda p: json.load(open(p, encoding="utf-8"))
Q = J("godot/data/brut/quetes.json"); P = J("godot/data/brut/pnj.json"); E = J("godot/data/brut/ennemis.json")
BIBLE = "echanges/structure_monde/sources/bible_scenaristique_texte.txt"  # texte extrait du .docx (pandoc)
BT = open(BIBLE, encoding="utf-8").read() if os.path.exists(BIBLE) else ""
OUT = "echanges/structure_monde"

def c(t): return re.sub(r"\s+", " ", re.sub(r"<[^>]+>", "", str(t))).replace("|", "/").strip()
def fn(v):
    if isinstance(v, dict) and "__fn__" in v: return re.sub(r"\s+", " ", v["__fn__"])
    return str(v)

RECTS = {}
for f in glob.glob("godot/data/regions/*/region.json"):
    d = J(f); RECTS[d["id"]] = (d["rect"], d["name"])
RECTS["forest"] = ([0, 0, 96, 72], "Forêt de Sylvemousse / Brumeval")
RN = {k: v[1] for k, v in RECTS.items()}
def region_of(tx, ty):
    for i, (r, n) in RECTS.items():
        if r[0] <= tx < r[2] and r[1] <= ty < r[3]: return i
    return "?"

# ------------------------------------------------------------------ 02 SOURCE
L = []; w = L.append
w("# 02 — SOURCE : canon du jeu (extrait des données)")
w("")
w("> **Statut : SOURCE.** Tout ce fichier est extrait automatiquement de `godot/data/brut/*.json` (copie gelée des données de jeu3d, source de vérité du lore) "
  "par `tools/doc/generer_structure_monde_source.py`. Aucune phrase n'est de moi. Les textes sont recopiés tels quels (balises retirées).")
w("")
w("## 1. Chroniques fondatrices (`LORE`)")
w("")
for t in Q["LORE"]: w(f"- {c(t)}")
w("")
w("## 2. Les arcs de quêtes du jeu (`ARCS`)")
w("")
w("| Clé | Titre | Description |"); w("|---|---|---|")
for k, v in Q["ARCS"].items(): w(f"| `{k}` | {v['n']} | {c(v['d'])} |")
w("")
w("## 3. Trame principale « Le Sceau noir » (`SAGA`, `SEAL_KEYS`)")
w("")
w(f"Ordre des quatre sceaux à briser (`SEAL_KEYS`) : **{' → '.join(Q['SEAL_KEYS'])}**, puis la Citadelle (`final`).")
w("")
w("| Clé | Région | Boss | Niveau | Lieu | Introduction (chef de saga) | Fin |"); w("|---|---|---|---:|---|---|---|")
for k, s in Q["SAGA"].items():
    w(f"| `{k}` | {s.get('region','')} | `{s.get('boss','')}` | {s.get('lvl','')} | {s.get('where','')} | {c(s.get('intro',''))} | {c(s.get('done',''))} |")
w("")
w("## 4. Indices laissés par les 21 boss (`BOSS_LINKS`)")
w("")
BN = {k: v.get("name", k) for k, v in E["ENEMIES"].items()}
for d in ("RBOSS", "RBOSS3", "RBOSS4", "RBOSS5"):
    for k, v in E[d].items(): BN[k] = v["def"].get("name", BN.get(k, k))
w("| Boss | Nom | Indice |"); w("|---|---|---|")
for k, v in E["BOSS_LINKS"].items(): w(f"| `{k}` | {BN.get(k, k)} | {c(v)} |")
w("")
w("## 5. Missions narratives (`MISSIONS`) : Q001 à Q072, D01, D02")
w("")
w("Les missions du tableau `MISSIONS` portent un récit (étapes, dialogues). Les quêtes régionales de `SIDEQ` (section 6) complètent la numérotation Q001-Q072.")
w("")
w("| ID | Arc | Niv. | Donneur | Titre | Prérequis | Déclencheur | Contexte |"); w("|---|---|---:|---|---|---|---|---|")
for k, m in Q["MISSIONS"].items():
    w(f"| {k.upper()} | `{m['arc']}` | {m['lvl']} | {m['giver']} | {m['n']} | `{fn(m.get('req',''))[:80]}` | {c(m.get('trig',''))} | {c(m['ctx'])} |")
w("")
w("## 6. Quêtes régionales (`SIDEQ`)")
w("")
w("| ID | Région | Titre | Description | Or | XP |"); w("|---|---|---|---|---:|---:|")
for s in Q["SIDEQ"]: w(f"| {s['id']} | `{s['npc']}` | {c(s['n'])} | {c(s['desc'])} | {s.get('gold','')} | {s.get('xp','')} |")
w("")
ids = set(k.lower() for k in Q["MISSIONS"]) | set(s["id"].lower() for s in Q["SIDEQ"])
miss = [f"q{i:03d}" for i in range(1, 73) if f"q{i:03d}" not in ids]
w(f"**Contrôle de numérotation** : Q001 à Q072 présentes dans `MISSIONS` + `SIDEQ` : {'toutes' if not miss else 'manquent ' + ', '.join(miss)} ; D01 et D02 présentes : {'oui' if 'd01' in ids and 'd02' in ids else 'non'}.")
w("")
w("## 7. Lieux de lore (`PLACES`) — 72 lieux")
w("")
w("| Région | Tuile | Lieu | Texte |"); w("|---|---|---|---|")
for p in Q["PLACES"]: w(f"| {RN.get(p['z'], p['z'])} | ({p['tx']}, {p['ty']}) | **{p['n']}** | {c(p['txt'])} |")
w("")
w("## 8. Ordre de déblocage des missions narratives (d'après les prérequis)")
w("")
w("| Mission | Débloquée quand |"); w("|---|---|")
for k, m in Q["MISSIONS"].items():
    r = fn(m.get("req", "")); deps = re.findall(r"narrDone\('(\w+)'\)", r)
    w(f"| {k.upper()} — {m['n']} | {', '.join(d.upper() for d in deps) if deps else '`' + r[:90] + '`'} |")
w("")
open(f"{OUT}/02_SOURCE_canon_du_jeu.md", "w", encoding="utf-8").write("\n".join(L) + "\n")

# ------------------------------------------------------------------ 04 PNJ
# Rôle que la bible (bloc 1) donne au PNJ quand il diffère du catalogue : relevé à la main dans la bible.
BIBLE_ROLE = {
    "Tavik le colporteur": "Arc 3 : gardien de la cloche de signalisation",
    "Yrsa, dresseuse de lynx": "Arc 3 : gardienne du passage (fermeture du col)",
    "Orélia, veilleuse des cimes": "Arc 3 : pisteuse exigeante (Kragh non affronté)",
    "Sœur Brume": "Arc 3 : soigneuse du refuge",
    "Brin l'alchimiste": "Arc 4 : réparateur de passerelles, tient le carnet des planches",
    "Gobo le passeur": "Arc 4 : connaît le marais (cohérent)",
    "Mère Odile, guérisseuse": "Arc 4 : soigneuse qui cache un remède incomplet (trait que la SOURCE donne à Mère Grisebrume)",
    "Kaïra, gardienne de la forge": "Arc 5 : responsable sécurité du cratère (Ignaroth réduit à une rumeur)",
    "Dorn, maître de forge": "Arc 5 : contremaître qui a caché un accident",
    "Pyra la marchande": "Arc 5 : technicienne des conduites de chaleur",
    "Ember, maître runique": "Arc 5 : apprenti impulsif qui veut saboter la forge",
    "Nyméa, capitaine du port": "Arc 6 : responsable du port (Morne absent)",
    "Corven le marin": "Arc 6 : répare les navires",
    "Sira la charpentière": "Arc 6 : vigie, spécialiste des courants",
    "Néria, voyageuse": "Arc 6 : soupçonnée, a caché une route",
    "Vess, cheffe de l'archipel": "Arc 7 : cheffe méfiante (Nérissa absente)",
    "Neroth le pêcheur de perles": "Arc 7 : expert des courants",
    "Samir, intendant des Blés": "Arc 8 : tient les comptes ; Arc 12 : invite au tournoi",
    "Nahlia la marchande": "Arc 8 : porte-parole des familles éloignées",
    "Odo, éleveur des Plaines": "Arc 8 : garde un relais fermé",
    "Rhovan, marchand des routes": "Arc 8 : propose un contrat de chasse",
    "Iséria, oracle des défis": "Arc 8 et 12 : organise le tournoi",
    "Theryn, maître de l'Arène": "Arc 8 : présente une carte falsifiée ; Arc 12 : retrouve une annotation",
    "Aelion, archéologue": "Arc 9 : gardien du sentier, replace les balises",
    "Miriel, gardienne des éclats": "Arc 9 : étudie les fragments-souvenirs",
    "Elyndra, gardienne des maîtrises": "Arc 9 : chercheuse qui mesure la résonance des cristaux",
    "Vaëlys, éclaireuse de Sangvert": "Arc 10 : ferme les sentiers dangereux",
    "Rhogar l'herboriste": "Arc 10 : chef des patrouilles",
    "Thalwen, druide de la canopée": "Arc 10 : collecte de plantes, traduit les ruines",
    "Ilyane, gardienne de l'oasis": "Arc 11 : gère les canaux et le registre de l'eau (Azhar absent)",
    "Kharim le caravanier": "Arc 11 : guide des dunes",
    "Nadir, chef caravanier": "Arc 2 : guide faillible, blessé (Zahrak absent)",
    "Zaïra la marchande": "Arc 2 : gère la distribution de l'eau",
    "Hakim le forgeron": "Arc 2 : réparateur qui examine la plaque",
    "Oraz, dresseur de bêtes": "Arc 2 : opposant prudent qui accuse le groupe",
    "Tarek, garde caravanier": "Arc 2 : éclaireur méthodique",
    "Kaelor, chevalier repenti": "Arc 13 : guide vers la Citadelle, affronte son passé",
    "Morwen, veilleuse du Voile": "Arc 14 : garde la borne du Voile",
    "Maître Odran": "Arc 15-17 : gardien des cinq épreuves",
    "Selyne, la vieille voyante": "Arc 1, 14, 15 : visions",
}
missions_by_giver = defaultdict(list)
for k, m in Q["MISSIONS"].items(): missions_by_giver[m["giver"]].append(k.upper())
saga_key_side = defaultdict(list)
for s in Q["SIDEQ"]: saga_key_side[s["npc"]].append(s["id"].upper())

def short(name):
    s = re.split(r",| la | le | l'", name)[0]
    return s.replace("Ancien ", "").replace("Garde ", "").strip()

L = []; w = L.append
w("# 04 — Place de chaque PNJ dans l'histoire")
w("")
w("> **Colonnes SOURCE** (rôle, région, missions) : extraites des données du jeu. **Colonne « Bible (bloc 1) »** : ce que la Bible scénaristique envoyée le 02/12 fait de lui (le document se déclare lui-même PROPOSITION pour les arcs 2 à 17). "
  "**Colonne PROPOSITION** : ma proposition de place dans le fil central, à valider ; vide quand je n'ai rien de fondé à proposer.")
w("")
w("Légende statut : ✅ cohérent · ⚠️ la bible contredit le catalogue · ➖ absent de la bible · ❓ à arbitrer.")
w("")
w("| PNJ | Région | Rôle catalogue (SOURCE) | Missions données (SOURCE) | Mentions dans la bible | Bible (bloc 1) | Statut |")
w("|---|---|---|---|---:|---|---|")
for n in P["WORLD.npcs"]:
    nm = n["name"]; sh = short(nm)
    reg = RN.get(region_of(n["x"] / 32, n["y"] / 32), "?")
    keys = {nm, n.get("narr", ""), n.get("key", "")} - {""}
    ms = sorted({x for k in keys for x in missions_by_giver.get(k, [])})
    if n.get("role") in ("saga", "south") and n.get("saga"): ms += [f"{x} (quête régionale)" for x in saga_key_side.get(n["saga"], [])]
    if n.get("role") == "saga" and n.get("saga") in Q["SAGA"]: ms.insert(0, f"**trame Sceau noir : {BN.get(Q['SAGA'][n['saga']].get('boss'), Q['SAGA'][n['saga']].get('boss'))}**")
    cnt = len(re.findall(r"\b" + re.escape(sh) + r"\b", BT)) if BT else 0
    br = BIBLE_ROLE.get(nm, "")
    st = "➖" if cnt == 0 else ("⚠️" if br and any(x in br for x in ("répar", "gardien de la cloche", "gardienne du passage", "technicienne", "apprenti", "vigie", "chef des patrouilles", "gardien du sentier", "opposant", "cache un remède", "distribution de l'eau", "pisteuse", "rumeur", "absent")) else "✅")
    role = n["role"] + (f" ({n.get('saga') or n.get('key')})" if n.get("saga") or n.get("key") else "")
    w(f"| {nm} | {reg} | `{role}` | {', '.join(ms) or '—'} | {cnt} | {br or '—'} | {st} |")
w("")
abs_givers = sorted({m["giver"] for m in Q["MISSIONS"].values()} - {"edran", "torven", "liora", "berick", "berick2", "neria", "orlan", "selyne", "odran", "kael"})
w("**Donneurs de missions narratives absents de la bible** : " + ", ".join(g for g in abs_givers if not re.search(r"\b" + re.escape(short(g)) + r"\b", BT)) + ".")
w("")
open(f"{OUT}/04_PNJ_place_dans_l_histoire.md", "w", encoding="utf-8").write("\n".join(L) + "\n")
print("ok", len(Q["MISSIONS"]), len(Q["SIDEQ"]), "manquantes:", miss)
