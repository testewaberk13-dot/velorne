#!/usr/bin/env python3
"""Génère echanges/dialogues/CATALOGUE_PNG_DIALOGUES.md : tous les PNG du jeu, leur lore, leurs emplacements,
leur utilité, pour construire les dialogues. LECTURE SEULE des données du dépôt (godot/data/brut/*.json,
assets/*.json, godot/data/**). Toute information absente des données est marquée PROPOSITION ou « à écrire »."""
import json, glob, os, re, sys
from collections import defaultdict, Counter
from PIL import Image

R = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
os.chdir(R)
J = lambda p: json.load(open(p, encoding="utf-8"))

PNJ = J("godot/data/brut/pnj.json")
QU = J("godot/data/brut/quetes.json")
EN = J("godot/data/brut/ennemis.json")
ZO = J("godot/data/brut/zones.json")
MO = J("godot/data/monde/regions.json")
VIE = J("godot/data/brumeval_v4/vie/vie.json")
ENVJ = J("assets/env.json")
SHEETS = J("assets/demo/sheets.json")

# ---------------------------------------------------------------- géographie
RECTS = {}
for f in glob.glob("godot/data/regions/*/region.json"):
    d = J(f); RECTS[d["id"]] = (d["rect"], d["name"])
RECTS["forest"] = ([0, 0, 96, 72], "Forêt de Sylvemousse / Brumeval")
RNAME = {k: v[1] for k, v in RECTS.items()}
ZONES = ZO["WORLD.zones"]

def region_of(tx, ty):
    for i, (r, n) in RECTS.items():
        if r[0] <= tx < r[2] and r[1] <= ty < r[3]: return i
    return "?"

def zone_name(tx, ty):
    best = None
    for z in ZONES:
        if z["x0"] <= tx < z["x1"] and z["y0"] <= ty < z["y1"]:
            a = (z["x1"] - z["x0"]) * (z["y1"] - z["y0"])
            if best is None or a < best[0]: best = (a, z["name"])
    return best[1] if best else RNAME.get(region_of(tx, ty), "?")

def clean(t):
    t = re.sub(r"<br\s*/?>", " ", str(t)); t = re.sub(r"</?b[^>]*>", "**", t); t = re.sub(r"<[^>]+>", "", t)
    return t.replace("|", "/").strip()

def fn(v, n=150):
    if isinstance(v, dict) and "__fn__" in v:
        s = re.sub(r"\s+", " ", v["__fn__"]).strip(); return s if len(s) <= n else s[:n] + "…"
    return str(v)

# ---------------------------------------------------------------- inventaire PNG
ALL = sorted(p for p in glob.glob("**/*.png", recursive=True))
ALL = [p for p in ALL if not p.startswith(".git/")]
GAME = [p for p in ALL if not p.startswith("echanges/")]
CAPT = [p for p in ALL if p.startswith("echanges/")]

def dims(p):
    try:
        with Image.open(p) as im: return f"{im.width}×{im.height}"
    except Exception: return "?"
def kb(p): return f"{os.path.getsize(p)/1024:.0f} Ko"

used_in_index = set()

# ---------------------------------------------------------------- rôles
ROLE_UTIL = {
    "shop": "Marchand : ouvre la boutique (achat/vente). Dialogue : accueil, négociation, refus faute d'or, adieux.",
    "smith": "Forgeron : forge, amélioration d'armes et d'armures. Dialogue : accueil atelier, explication des améliorations, échec/réussite.",
    "alchimie": "Alchimiste : potions et transmutations. Dialogue : recettes, mise en garde sur les ingrédients.",
    "runique": "Maître runique : runes et enchâssements. Dialogue : explication des runes, coût, avertissements.",
    "reliques": "Spécialiste des reliques : identification, échange, effets des reliques.",
    "archmage": "Maître Mage : magie, affinités, rituel d'éveil. Dialogue : éveil de la magie, familles, conseils de progression.",
    "mage": "Mage/érudit : lore magique et conseils de sorts.",
    "master": "Maître d'armes : enseigne un style de combat (niveau requis). Dialogue : salutation, conditions, leçon, fin d'apprentissage.",
    "guard": "Garde : sécurité du village, informations de ronde.",
    "quest": "Donneur de quêtes principal du village.",
    "artisan": "Artisane : fabrication d'objets.",
    "saga": "Chef de saga régionale : introduit le boss de la région, récompense à la victoire.",
    "south": "Chef de refuge régional : accueil du voyageur, présentation de la région, quêtes secondaires de la région.",
    "narr": "PNJ narratif : porte un arc d'histoire (missions, indices, indices de lore).",
    "cahier": "PNJ du cahier des charges : action dédiée (livraison, chasse, troc…) + bio.",
    "stable": "Écurie : monture volante (Griffon d'Aether).",
    "stable2": "Écurie : monture régionale.",
}
ROLE_TONE = {  # PROPOSITION de ton, d'après le sprite et le rôle
    "npc_elder": "voix âgée, posée, mémoire longue",
    "npc_smith": "voix rude, concrète, vocabulaire d'atelier",
    "npc_merchant": "bavard, chaleureux, parle de prix et de routes",
    "npc_mage": "mesurée, savante, un peu mystérieuse",
    "npc_guard": "direct, vigilant, phrases courtes",
    "npc_artisan": "pragmatique, fier de son travail",
    "npc_alchemist": "curieux, précis sur les ingrédients, humour sec",
    "npc_runemaster": "solennel, parle en formules et en symboles",
    "npc_relic": "passionné, parle d'histoires d'objets",
    "npc_archmage": "autorité calme, pédagogue",
    "npc_m_epee": "discipline, exigeante",
    "npc_m_katana": "économe de mots, exigeant",
    "npc_m_arc": "calme, concentré, nature",
    "npc_m_faux": "sombre, philosophe de la mort",
    "npc_m_bouclier": "stoïque, protecteur",
    "npc_m_dagues": "ironique, chuchoté, ombre",
    "npc_m_lance": "patient, rusé",
}

LOOK_DESC = {
    "npc_elder": "Vieillard/ancien (robe sobre, barbe). Donneurs de quêtes et mémoire du lieu.",
    "npc_merchant": "Marchand/colporteur. Boutiques et voyageurs.",
    "npc_guard": "Garde en armure légère. Chefs de refuge, gardes, saga.",
    "npc_alchemist": "Alchimiste/herboriste. Potions, plantes.",
    "npc_smith": "Forgeron (tablier). Forge, bûcherons.",
    "npc_artisan": "Artisan. Fabrication, troc.",
    "npc_mage": "Mage/érudit. Magie, savoirs.",
    "npc_relic": "Spécialiste des reliques / archéologue. Histoires d'objets.",
    "npc_runemaster": "Maître runique / archiviste / prêtre. Runes, archives, rites.",
    "npc_archmage": "Maître Mage (robe longue, autorité).",
    "npc_m_epee": "Maître d'armes — style épée.",
    "npc_m_katana": "Maître d'armes — style katana.",
    "npc_m_arc": "Maître d'armes — style arc (aussi éclaireurs et chasseurs).",
    "npc_m_faux": "Maître d'armes — style faux.",
    "npc_m_bouclier": "Maître d'armes — style bouclier.",
    "npc_m_dagues": "Maître d'armes — style dagues.",
    "npc_m_lance": "Maître d'armes — style lance.",
    "goblin_rogue": "Gobelin voleur (ennemi).",
    "orc_warrior": "Guerrier orc (ennemi, aussi géants et seigneurs de guerre).",
    "orc_chief": "Chef orc (boss de la forêt : Grakhul).",
    "wolf_brute": "Loup brute (ennemi, aussi compagnon Panthère d'ombre).",
    "skeleton_archer": "Squelette archer (ennemi, morts-vivants).",
    "dark_mage": "Mage noir (ennemi, lanceurs de sorts, sirènes, cultistes).",
    "demon_brute": "Brute démoniaque (ennemi, démons, magma).",
    "king_specter": "Spectre royal (ennemi, esprits et gardiens).",
    "lizard_spearman": "Homme-lézard lancier (ennemi, tribus des sables et marais).",
}

# ---------------------------------------------------------------- dialogues déjà portés dans Godot (Brumeval)
TALK = {}
_t = open("godot/scripts/phase2/p2_bru_talk.gd", encoding="utf-8").read()
_parts = re.split(r'\n\t\t"(\w+)":', _t)
for _i in range(1, len(_parts) - 1, 2):
    _lines = []
    for m in re.findall(r'"((?:[^"\\]|\\.)*)"', _parts[_i + 1]):
        if " " in m and len(m) > 18 and not m.startswith("res://"): _lines.append(m.replace("\\\"", '"').replace("|", "/"))
    TALK[_parts[_i]] = _lines

# ---------------------------------------------------------------- PNJ : agrégation
W = PNJ["WORLD.npcs"]
NNPC = PNJ["NNPC"]; NEWN = {n["name"]: n for n in PNJ["NEW_NPC"]}; MAS = PNJ["MASTERS"]
MIS = QU["MISSIONS"]; SIDE = QU["SIDEQ"]; CTX = QU["CTX_LINES"]; SAGA = QU["SAGA"]; PLACES = QU["PLACES"]
SOUTH = PNJ["SOUTH_TALK"]
VIE_N = {n["id"]: n for n in VIE["npcs"]}
MERGE = VIE["merge"]
BOSSES = MO["bosses"]; RBOSS = {}
for k in ("RBOSS", "RBOSS3", "RBOSS4", "RBOSS5"): RBOSS.update(EN[k])
BLINK = EN["BOSS_LINKS"]

def boss_region(b):
    return region_of(b["x"], b["y"])

def sprite_files(look):
    out = []
    for p in (f"assets/looks/{look}.png", f"assets/demo/{look}_walk.png", f"assets/demo/{look}_slash.png",
              f"godot/data/brumeval_v4/vie/{look}_walk.png", f"godot/data/brumeval_v4/vie/{look}_slash.png"):
        if os.path.exists(p): out.append(p); used_in_index.add(p)
    return out

def npc_record(n):
    tx, ty = n["x"] / 32, n["y"] / 32
    r = region_of(tx, ty)
    rec = dict(name=n["name"], look=n["look"], role=n["role"], tx=round(tx, 1), ty=round(ty, 1), region=r,
               zone=zone_name(tx, ty), raw=n)
    return rec

NPCS = [npc_record(n) for n in W]

def keys_of(rec):
    n = rec["raw"]; ks = {rec["name"]}
    for k in ("narr", "key", "saga", "cahier", "style"):
        if n.get(k): ks.add(n[k])
    return ks

def missions_for(rec):
    ks = keys_of(rec); out = []
    for mid, m in MIS.items():
        if m.get("giver") in ks and not (rec["raw"].get("saga") and m["giver"] == rec["raw"]["saga"]):
            out.append((mid, m))
    return out

def ctx_for(rec):
    ks = keys_of(rec); out = []
    for c in CTX:
        if c["who"] in ks: out.append(c)
    return out

def txt_of(v):
    """Texte d'une ligne contextuelle : chaîne, ou fonction jeu3d qui renvoie une chaîne (on en extrait la phrase)."""
    if isinstance(v, dict) and "__fn__" in v:
        m = re.search(r"=>\s*'((?:[^'\\]|\\.)*)'", v["__fn__"]) or re.search(r'=>\s*"((?:[^"\\]|\\.)*)"', v["__fn__"])
        return (m.group(1).replace("\\'", "'") if m else "(texte calculé par le jeu : " + fn(v, 120) + ")")
    return str(v)

def side_for(rec):
    n = rec["raw"]; key = n.get("saga") or n.get("key")
    if rec["role"] == "saga" or rec["role"] == "south":
        return [s for s in SIDE if s["npc"] == key]
    return []

# ---------------------------------------------------------------- région : dossier lore
def region_bosses(rid):
    out = []
    for b in BOSSES:
        if boss_region(b) == rid: out.append(b)
    return out

def region_places(rid):
    return [p for p in PLACES if p["z"] == rid or (rid == "forest" and p["z"] in ("forest", "ruins", "camp", "village", "boss"))]

SPAWNS = EN["WORLD.spawns"]; ENEM = EN["ENEMIES"]
def region_enemies(rid):
    c = Counter()
    for s in SPAWNS:
        if region_of(s["x"] / 32, s["y"] / 32) == rid: c[s["kind"]] += s.get("n", 1)
    return c

# ---------------------------------------------------------------- écriture
L = []
def w(s=""): L.append(s)

REGION_ORDER = ["forest", "desert", "neige", "marais", "volcan", "citadelle", "cote", "plaines", "cristal", "jungle", "oasis",
                "monts", "hurlevents", "ombres", "fjord", "archipel", "aether", "corrompues", "mines", "lave", "temple"]

w("# Vélorne — Catalogue des PNG, lore, emplacements et utilité")
w()
w("> **DOCUMENT DE TRAVAIL — POUR CONSTRUIRE LES DIALOGUES.** Ce fichier réunit chaque PNG du jeu (personnages, PNJ, monstres, animaux, équipements, décors, effets, interface) "
  "avec son lore, son emplacement dans le monde et son utilité. Il sert de base pour écrire les dialogues : chaque fiche PNJ indique ce qui existe déjà et ce qui reste **à écrire**.")
w()
w("- Généré le 02/12/2026 par `tools/doc/generer_catalogue_png_dialogues.py` à partir des données du dépôt (jeu3d.html reste en lecture seule).")
w("- **Source de vérité du lore** : `godot/data/brut/*.json` (copie des données de jeu3d). Tout ce qui est marqué **PROPOSITION** vient de moi, pas du jeu : à valider par le créateur avant usage (règle : lore non validé = PROPOSITION).")
w("- Coordonnées : **tuiles** du monde (1 tuile = 1 m). Carte 288 × 504, 21 régions de 96 × 72. Brumeval : centre ≈ (48, 58).")
w("- Les noms de chefs de primes (Garrik Bras-d'Enclume, Aldous le Sergent Déchu…) et Ulrik Braisefer suivent les décisions déjà prises.")
w()

# ---- 0. sommaire chiffres
cat = Counter()
def category(p):
    if p.startswith("assets/items/"): return "Équipements & apparence (assets/items)"
    if p.startswith("assets/env/"): return "Décors & terrains (assets/env)"
    if p.startswith("assets/demo/"): return "Feuilles de personnages animées (assets/demo)"
    if p.startswith("assets/looks/"): return "Looks de personnages composés (assets/looks)"
    if p.startswith("assets/fx/"): return "Effets de sorts (assets/fx)"
    if p.startswith("assets/mon/"): return "Petits monstres animés (assets/mon)"
    if p.startswith("assets/ui/"): return "Interface (assets/ui)"
    if p.startswith("icons/") or p.startswith("godot_web/"): return "Icônes d'application et vignette web"
    if p.startswith("godot/addons/"): return "Outil de test GUT (hors jeu)"
    if "/vie/animal_" in p: return "Animaux du village (godot/data/brumeval_v4/vie)"
    if "/vie/npc_" in p: return "Feuilles de PNJ du village (godot/data/brumeval_v4/vie)"
    if p.startswith("godot/data/"): return "Textures cuites des modèles 3D (godot/data)"
    return "Autre"
for p in GAME: cat[category(p)] += 1

w("## 0. Vue d'ensemble")
w()
w(f"Le dépôt contient **{len(ALL)} PNG** : **{len(GAME)} sont des fichiers du jeu** (catalogués ci-dessous un par un, annexe A) et **{len(CAPT)} sont des captures de preuve** de rapports (`echanges/rapports/**`), qui ne sont pas des assets de jeu : elles sont comptées par dossier en annexe B.")
w()
w("| Catégorie | PNG | Rôle pour les dialogues |")
w("|---|---:|---|")
UTIL_CAT = {
    "Équipements & apparence (assets/items)": "Décrire la tenue, les armes et l'allure d'un PNJ ; noms d'objets citables.",
    "Décors & terrains (assets/env)": "Lieux et accessoires que les PNJ peuvent mentionner (forge, fontaine, puits, tente…).",
    "Feuilles de personnages animées (assets/demo)": "Sprites des PNJ, ennemis et héros : identité visuelle de chaque personnage parlant.",
    "Looks de personnages composés (assets/looks)": "Fiche d'apparence de chaque archétype de PNJ/monstre : base de la voix et du ton.",
    "Effets de sorts (assets/fx)": "Vocabulaire de magie : les maîtres et mages décrivent ces sorts.",
    "Petits monstres animés (assets/mon)": "Créatures de la forêt : cris, plaintes de villageois, quêtes de chasse.",
    "Interface (assets/ui)": "Icônes de sorts et d'objets : textes d'aide, noms de sorts.",
    "Icônes d'application et vignette web": "Aucun dialogue.",
    "Outil de test GUT (hors jeu)": "Aucun dialogue.",
    "Animaux du village (godot/data/brumeval_v4/vie)": "Ambiance du village : remarques des PNJ sur les bêtes.",
    "Feuilles de PNJ du village (godot/data/brumeval_v4/vie)": "Les PNJ de Brumeval tels qu'ils apparaissent dans Godot (14 feuilles).",
    "Textures cuites des modèles 3D (godot/data)": "Aucun dialogue direct : textures de bâtiments, sols et décors 3D (lieux citables).",
}
for k, v in sorted(cat.items(), key=lambda x: -x[1]): w(f"| {k} | {v} | {UTIL_CAT.get(k, '')} |")
w(f"| **Total fichiers de jeu** | **{len(GAME)}** | |")
w(f"| Captures de rapports (hors jeu) | {len(CAPT)} | Preuves de tests ; aucun usage de dialogue. |")
w()
w("**À savoir avant d'écrire** :")
w()
w("1. Les PNG de `assets/` appartiennent à **jeu3d.html (gelé)**. C'est la **source de vérité du lore** (noms, rôles, lieux, quêtes) ; Godot reprend ces données. Les 14 feuilles de PNJ de `godot/data/brumeval_v4/vie/` sont celles que le village de Brumeval utilise déjà dans Godot.")
w("2. La direction artistique officielle est « stylisé 3D HD » : les sprites 2D servent surtout de **référence d'identité** (qui est qui, quelle tenue) tant que les modèles 3D définitifs ne sont pas faits.")
w(f"3. `jeu3d` référence aussi des PNG « gen/ » (cactus, palmier, pilier, ossements, portail sombre…) **générés à l'exécution et absents du dépôt** : ils ne sont pas comptés ici ; leurs noms apparaissent dans les fiches de décors.")
w()

# ---- 1. légende fiches
w("## 1. Mode d'emploi des fiches PNJ")
w()
w("Chaque fiche donne : le sprite (PNG), le rôle, le lieu exact, **ce qui existe déjà** dans le jeu (biographie, répliques de repos, quêtes données, lignes contextuelles) et **ce qui reste à écrire**.")
w()
w("Statuts utilisés :")
w()
w("- ✅ **existant** : texte déjà dans le jeu (copié tel quel).")
w("- ✍️ **à écrire** : rien n'existe encore, à construire avec le créateur.")
w("- 🟡 **PROPOSITION** : suggestion de ma part, non validée.")
w()
w("**Grille d'une fiche dialogue complète** (à remplir pour chaque PNJ) :")
w()
w("1. Première rencontre (accueil).  2. Rencontres suivantes (3 répliques de repos minimum).  3. Service (boutique, forge, leçon…) : ouverture, succès, refus, adieux.  4. Quêtes : proposition, rappel, réussite, échec.  5. Réaction à la réputation (7 rangs) et à la relation (6 niveaux).  6. Réactions au monde : jour/nuit, météo, après la mort du boss de la région, après un évènement.  7. Réplique de voyageur qui renvoie vers un autre PNJ.")
w()
w("**Réputation (7 rangs, seuils 0/100/300/700/1500/3000/6000)** : " + ", ".join(PNJ["REP_RANKS"]) + ".")
w()
w("Phrases d'accueil existantes selon le rang de réputation (déjà dans le jeu) :")
w()
for i, (rk, ln) in enumerate(zip(PNJ["REP_RANKS"], PNJ["REP_LINE"])):
    w(f"- ✅ Rang {i} — {rk} : {'*(rien)*' if not ln else '« ' + ln + ' »'}")
w()
w("**Relation avec un PNJ (6 niveaux)** : " + ", ".join(PNJ["REL_LV"]) + ".")
w()
w("**Factions (9)** :")
w()
for k, v in PNJ["FACTIONS"].items(): w(f"- `{k}` — **{v['n']}** : {v['d']}")
w()

# ---- 2. looks
w("## 2. Les PNG de personnages (looks) : qui les utilise")
w()
w("Chaque « look » est un archétype visuel. Voici pour chacun : ses fichiers PNG, ce qu'il représente, et les personnages qui le portent.")
w()
byl = defaultdict(list)
for r in NPCS: byl[r["look"]].append(r)
for b in NNPC.values(): pass
look_files = sorted(os.path.basename(p)[:-4] for p in glob.glob("assets/looks/*.png"))
for look in look_files:
    fs = sprite_files(look)
    w(f"### `{look}`")
    w()
    w(f"- **Fichiers PNG** : " + ", ".join(f"`{f}` ({dims(f)})" for f in fs))
    w(f"- **Représente** : {LOOK_DESC.get(look, '—')}")
    if look in byl:
        names = [f"{r['name']} ({RNAME.get(r['region'], '?')})" for r in byl[look]]
        w(f"- **Porté par {len(names)} PNJ** : " + " ; ".join(names))
        w(f"- **Ton de voix** : 🟡 {ROLE_TONE.get(look, '—')}")
    else:
        used = [k for k, v in ENEM.items() if (v.get('look') == look)]
        w(f"- **Utilisé par {len(used)} types d'ennemis** (voir section 5).")
    w()

# ---- 3. PNJ par région
w("## 3. Les PNJ (96) : fiches par région")
w()
w("Avant chaque série de fiches, le **dossier de région** rassemble le lore existant qu'un PNJ de cette région peut évoquer : boss, lieux de lore, monstres, paroles de refuge.")
w()

def pnj_card(rec):
    n = rec["raw"]; role = rec["role"]
    w(f"#### {rec['name']}")
    w()
    sp = sprite_files(rec["look"])
    w(f"- **PNG** : `{rec['look']}` — " + ", ".join(f"`{s}`" for s in sp))
    w(f"- **Rôle** : `{role}`" + (f" (style `{n['style']}`)" if n.get("style") else "") + " — " + ROLE_UTIL.get(role, ""))
    w(f"- **Emplacement** : {RNAME.get(rec['region'], '?')} — zone « {rec['zone']} » — tuile ({rec['tx']}, {rec['ty']})")
    have = []; todo = []
    # bio / idle / hello
    bio = idle = hello = None
    if n.get("narr") and n["narr"] in NNPC:
        d = NNPC[n["narr"]]; bio = d.get("bio"); idle = d.get("idle")
        if "when" in d: w(f"- **Présence conditionnelle** : `{fn(d['when'])}`")
    if rec["name"] in NEWN:
        d = NEWN[rec["name"]]; bio = d.get("bio"); act = d.get("act")
        if act:
            extra = ""
            if act.get("offers"): extra += f" ; échanges {json.dumps(act['offers'], ensure_ascii=False)}"
            if act.get("items"): extra += f" ; livraison {json.dumps(act['items'], ensure_ascii=False)}"
            if act["type"] == "hunt": extra += f" ; chasse {act.get('n')} cibles"
            if act["type"] == "collect": extra += f" ; paliers {act.get('steps')} {act.get('unit', '')}"
            rw = act.get("reward")
            rwt = json.dumps(rw, ensure_ascii=False) if isinstance(rw, dict) and "__fn__" not in rw else "calculée par le jeu selon le palier"
            w(f"- ✅ **Action du cahier** : type `{act['type']}`" + (f" — « {act['label']} »" if act.get("label") else "") + f" — récompense {rwt}{extra}")
        if d.get("roam"): w(f"- ✅ **Itinérant** : change de lieu chaque jour parmi {', '.join(d['roam'])} (zone de départ : {d.get('zone')}).")
    if n.get("style") and n["style"] in MAS:
        d = MAS[n["style"]]; hello = d.get("hello")
        w(f"- ✅ **Enseigne** : style `{n['style']}` — niveau requis {d['lvl']} — lieu : {d['place']}")
    if rec["raw"].get("key") and rec["raw"]["key"] in SOUTH and role == "south":
        w(f"- ✅ **Parole de refuge** : « {clean(SOUTH[rec['raw']['key']])} »")
        have.append("parole")
    if bio: w(f"- ✅ **Biographie** : {clean(bio)}"); have.append("bio")
    if hello: w(f"- ✅ **Salutation** : « {clean(hello)} »"); have.append("accueil")
    if idle:
        w(f"- ✅ **Répliques de repos ({len(idle)})** :")
        for i in idle: w(f"  - « {clean(i)} »")
        have.append(f"repos×{len(idle)}")
    if role == "saga" and n.get("saga") in SAGA:
        s = SAGA[n["saga"]]
        if s.get("intro"): w(f"- ✅ **Introduction de la saga ({s['region']})** : {clean(s['intro'])}")
        if s.get("done"): w(f"- ✅ **Fin de saga** : {clean(s['done'])}")
        w(f"  - Boss `{s['boss']}` — niveau {s['lvl']} — lieu : {s['where']} — butin {s['gold']} or"); have.append("saga")
    for c in ctx_for(rec):
        w(f"- ✅ **Ligne contextuelle** (condition `{fn(c['when'])}`) : « {clean(txt_of(c['txt']))} »"); have.append("contexte")
    for mid, m in missions_for(rec):
        w(f"- ✅ **Mission donnée {mid.upper()}** — {m['n']} (arc {m['arc']}, niveau {m['lvl']}) : {clean(m['ctx'])}")
        w(f"  - Déclencheur : {clean(m['trig'])}")
        w(f"  - Proposition (déjà écrite) : « {clean(m['intro'])[:420]}{'…' if len(clean(m['intro'])) > 420 else ''} »"); have.append("mission")
    for s in side_for(rec):
        w(f"- ✅ **Quête secondaire** — {s['n']} : {clean(s['desc'])} (récompense {s['gold']} or, {s['xp']} XP)"); have.append("quête")
    # vie.json
    mk = None
    for k, v in MERGE.items():
        if k == rec["name"] or k.split(",")[0] == rec["name"].split(",")[0]: mk = v
    if mk and mk in VIE_N:
        v = VIE_N[mk]
        if v["sheet"] != rec["look"] + "_walk":
            w(f"- ⚠️ **Deux apparences** : sa fiche de PNJ du monde utilise `{rec['look']}`, mais sa version « habitant du village » utilise `{v['sheet']}`. Voir 11.4.")
        w(f"- ✅ **Habitant du village (routine)** : « {v['name']} {v['title']} » — domicile `{v['home'] or '—'}` — feuille `{v['sheet']}` — emploi du temps : " + " ; ".join(f"{int(h) if h == int(h) else h} h {a} ({act})" for h, a, act in [e[:3] for e in v["sched"]]))
    if mk and mk in TALK:
        w(f"- ✅ **Répliques déjà portées dans Godot** (`p2_bru_talk.gd`, reprises de jeu3d ; elles changent selon l'heure et les secrets trouvés ; chaque réplique est précédée d'un « Bonjour ! », « Bonsoir. » ou « Bonne journée. » selon l'heure) :")
        for t in TALK[mk]: w(f"  - « {t} »")
        have.append("accueil"); have.append("repos")
    # à écrire
    todo = []
    if "accueil" not in have and "bio" not in have and "parole" not in have and "saga" not in have: todo.append("accueil + biographie (rien n'existe)")
    if role in ("shop", "smith", "alchimie", "runique", "reliques", "artisan", "archmage", "mage") : todo.append("textes de service (ouverture, succès, refus, adieux)")
    if role == "master": todo.append("texte de leçon, fin d'apprentissage")
    if not idle and "repos" not in have and role not in ("saga",): todo.append("3 répliques de repos")
    if role in ("south", "saga"): todo.append("réaction après la mort du boss régional")
    todo.append("réactions jour/nuit et réputation")
    w("- ✍️ **À écrire** : " + " ; ".join(todo) + ".")
    w(f"- 🟡 **Ton de voix (PROPOSITION)** : {ROLE_TONE.get(rec['look'], '—')}")
    w()

for rid in REGION_ORDER:
    group = [r for r in NPCS if r["region"] == rid or (rid == "forest" and r["region"] == "?")]
    if not group: continue
    w(f"### Région : {RNAME[rid]}")
    w()
    w("**Dossier de région (lore existant à évoquer)**")
    w()
    zs = [z for z in ZONES if z["id"] == rid or (rid == "forest" and z["id"] in ("village", "boss", "ruins", "camp", "forest"))]
    if zs: w("- Zones : " + " ; ".join(sorted({z["name"] for z in zs})))
    for b in region_bosses(rid) if rid != "forest" else [bb for bb in BOSSES if bb["kind"] == "boss_orc_chief"]:
        rb = RBOSS.get(b["kind"])
        line = f"- Boss : **{b['name']}** (`{b['kind']}`) en ({b['x']}, {b['y']})"
        if rb: line += f" — sbires : {', '.join(rb['def'].get('minion', []))}"
        w(line)
        if b["kind"] in BLINK: w(f"  - ✅ Indice de lore sur sa dépouille : {clean(BLINK[b['kind']])}")
    if rid != "forest" and rid in SOUTH: w(f"- ✅ Parole du refuge : « {clean(SOUTH[rid])} »")
    en = region_enemies(rid)
    if en: w("- Monstres rencontrés : " + ", ".join(f"{ENEM.get(k, {}).get('name', k)} ×{c}" for k, c in en.most_common()))
    pl = region_places(rid)
    if pl:
        w(f"- Lieux de lore ({len(pl)}) :")
        for p in pl: w(f"  - **{p['n']}** ({p['tx']}, {p['ty']}) — {clean(p['txt'])}")
    w()
    for rec in group: pnj_card(rec)

# PNJ hors liste WORLD.npcs
w("### Habitants du village absents de la liste de PNJ du monde")
w()
w("Trois habitants du village existent dans Godot (données de vie `vie.json` et répliques de `p2_bru_talk.gd`) mais ne figurent pas dans la liste des 96 PNJ de jeu3d : ils sont bien présents dans le jeu, ce n'est pas une erreur.")
w()
mer_vals = set(MERGE.values())
for v in VIE["npcs"]:
    if v["id"] in mer_vals: continue
    w(f"#### {v['name']} — {v['title']}")
    w()
    w(f"- **PNG** : `{v['sheet']}` — `godot/data/brumeval_v4/vie/{v['sheet']}.png`")
    sp = f"godot/data/brumeval_v4/vie/{v['sheet']}.png"
    if os.path.exists(sp): used_in_index.add(sp)
    w(f"- **Emplacement** : village de Brumeval — domicile `{v['home'] or '— (aucun : il patrouille)'}`")
    w("- ✅ **Emploi du temps** : " + " ; ".join(f"{int(h) if h == int(h) else h} h {a} ({act})" for h, a, act in [e[:3] for e in v["sched"]]))
    if v["id"] in TALK:
        w("- ✅ **Répliques déjà portées dans Godot** (`p2_bru_talk.gd`) :")
        for t in TALK[v["id"]]: w(f"  - « {t} »")
    w("- ✍️ **À écrire** : biographie (aucune dans les données), répliques de repos supplémentaires, réactions à la réputation.")
    w("- 🟡 **Ton de voix (PROPOSITION)** : à définir avec le créateur.")
    w()

# Voyageurs
w("### Voyageurs aléatoires (rencontres sur les routes)")
w()
w("Des voyageurs apparaissent sur les routes : leurs noms, leurs sprites et leurs phrases existent déjà.")
w()
w("- ✅ **Noms** : " + " ; ".join(PNJ["TRAVELER_NAMES"]))
w("- ✅ **Sprites** : " + ", ".join(f"`{x}`" for x in PNJ["TRAVELER_LOOKS"]))
w("- ✅ **Phrases** (`{dir}` = direction du lieu évoqué) :")
for t in PNJ["TRAVELER_LINES"]: w(f"  - « {t} »")
w("- ✍️ **À écrire** : phrases par région, selon la météo et l'heure, rumeurs sur les primes (Garrik Bras-d'Enclume…).")
w()

# ---- 3b. maîtres d'armes table
w("### Tableau récapitulatif : les maîtres d'armes")
w()
w("| Maître | Style | Niveau | Lieu (jeu3d) | PNG |")
w("|---|---|---:|---|---|")
for k, d in MAS.items(): w(f"| {d['name']} | {k} | {d['lvl']} | {d['place']} | `{d['look']}` |")
w()

# ---- 3c. Montures & compagnons
w("### Montures et compagnons (dialogues d'acquisition)")
w()
for k, d in PNJ["MOUNTS"].items(): w(f"- **{d['n']}** (`{k}`, {d['kind']}) — prix {d['price']} or — {d['d']} Condition : `{fn(d.get('req'))}`")
for k, d in PNJ["COMPANIONS"].items(): w(f"- **{d['n']}** (`{k}`, sprite `{d['look']}`) — {d['desc']} Déblocage : {d['how']}")
w()

# ---- 4. quêtes (liens PNJ)
w("## 4. Missions et quêtes liées aux PNJ (vue d'ensemble)")
w()
w("Pour chaque mission déjà écrite : qui la donne, où, de quoi elle parle. Les textes complets d'introduction sont dans les fiches PNJ ci-dessus.")
w()
w("| ID | Titre | Arc | Niveau | Donneur | Contexte |")
w("|---|---|---|---:|---|---|")
for mid, m in MIS.items():
    w(f"| {mid.upper()} | {m['n']} | {m['arc']} | {m['lvl']} | {m['giver']} | {clean(m['ctx'])[:140]} |")
w()
w("Arcs :")
w()
for k, v in QU["ARCS"].items(): w(f"- `{k}` — **{v['n']}** : {clean(v['d'])}")
w()
w("Chroniques fondatrices (existantes, à citer dans les dialogues d'érudits) :")
w()
for t in QU["LORE"]: w(f"- ✅ {t}")
w()

# ---- 5. monstres
w("## 5. Monstres, boss et créatures : PNG, lore, emplacements")
w()
w("Les ennemis n'ont pas de dialogue d'interlocuteur, mais ils portent du texte : **embuscades, indices de boss, plaintes de villageois, cris de combat**. Les PNG de monstres servent aussi de base aux répliques des PNJ (« Gare aux gelées ! »).")
w()
w("### Embuscades (✅ phrases existantes, à garder ou enrichir)")
w()
for k, v in EN["AMBUSH"].items(): w(f"- `{k}` — « {v['say']} » — ennemis : {', '.join(v['k'])}")
w()
w("### Petits monstres animés (`assets/mon/`)")
w()
w("| PNG | Créature | Taille d'une image | Mort | Utilisée pour |")
w("|---|---|---|---|---|")
MONUSE = defaultdict(list)
for k, v in ENEM.items():
    if v.get("mon"): MONUSE[v["mon"]].append(v["name"])
for k, d in ENVJ["mon"].items():
    p = "assets/" + d["img"]; used_in_index.add(p)
    if d.get("death"): used_in_index.add("assets/" + d["death"])
    w(f"| `{p}` | {k} | {d['fw']}×{d['fh']} | {'`assets/'+d['death']+'`' if d.get('death') else '—'} | {', '.join(MONUSE.get(k, [])) or '—'} |")
w()
w("### Ennemis par PNG (`assets/looks/`)")
w()
w("Pour chaque sprite : tous les types d'ennemis qui l'utilisent, leur élément, leurs points de vie, et les **régions où ils apparaissent** (d'après les points d'apparition du monde).")
w()
spawn_regions = defaultdict(Counter)
for s in SPAWNS: spawn_regions[s["kind"]][region_of(s["x"] / 32, s["y"] / 32)] += s.get("n", 1)
byl2 = defaultdict(list)
for k, v in ENEM.items():
    if v.get("look"): byl2[v["look"]].append((k, v))
for look in sorted(byl2):
    w(f"#### `{look}` — {LOOK_DESC.get(look, '')}")
    w()
    w("| Clé | Nom | Élément | PV | Dégâts | IA | Régions d'apparition | Boss |")
    w("|---|---|---|---:|---:|---|---|---|")
    for k, v in sorted(byl2[look], key=lambda x: x[1]["hp"]):
        regs = ", ".join(f"{RNAME.get(r, r)} ({c})" for r, c in spawn_regions[k].most_common(4)) or "—"
        w(f"| `{k}` | {v['name']} | {v.get('el', '—')} | {v['hp']} | {v['dmg']} | {v.get('ai', '—')} | {regs} | {'oui' if v.get('boss') else ''} |")
    w()
w("### Les 21 boss : lore et phrases")
w()
w("| Boss | Région | Position | Sprite | PV | Sbires | Indice de lore (✅ existant) |")
w("|---|---|---|---|---:|---|---|")
for b in BOSSES:
    rb = RBOSS.get(b["kind"]); e = ENEM.get(b["kind"], {})
    look = (rb["def"]["look"] if rb else e.get("look")) or "orc_chief"
    hp = (rb["def"]["hp"] if rb else e.get("hp")) or "?"
    mins = ", ".join((rb["def"].get("minion", []) if rb else e.get("minion", []) or []))
    w(f"| {b['name']} | {RNAME.get(boss_region(b), '?')} | ({b['x']}, {b['y']}) | `{look}` | {hp} | {mins or '—'} | {clean(BLINK.get(b['kind'], '—'))} |")
w()
w("### Chambres de donjon à lore (✅)")
w()
for r in EN["DUNGEON_ROOMS"]: w(f"- **{r[1]}** — région `{r[2]}` ({r[3]}, {r[4]}) — {clean(r[6])}")
w()
w("### Compagnons de monstres et alphas (ajouts Godot P12)")
w()
w("Cinq alphas (Gorrak, Mère Grisebrume, Chef Taupe-Fer, Grand Cerf Cendré, Roi des Récifs) ont été ajoutés pendant la construction Godot : leurs noms et rôles sont de **PROPOSITION** non encore validée en lore ; leurs répliques d'appel/de meute sont ✍️ à écrire.")
w()

# ---- 6. animaux
w("## 6. Animaux du village")
w()
w("| PNG | Animal | Variantes | Taille (px) | Où | Utilité pour les dialogues |")
w("|---|---|---:|---|---|---|")
ANI_USE = {"poule": "poulailler / places", "mouton": "enclos / pâtures", "cheval": "écurie (lien avec les montures)", "canard": "étang, fontaine", "oiseau": "ciel du village", "chat": "ruelles, auberge", "chien": "ruelles, gardes", "renard": "lisière de la forêt"}
for k, d in VIE["animals"].items():
    p = f"godot/data/brumeval_v4/vie/animal_{k}.png"; used_in_index.add(p)
    w(f"| `{p}` | {k} | {d['n']} | {d['w']}×{d['h']} | Brumeval ({ANI_USE.get(k, '')}) | Ambiance : remarque d'un PNJ (Oraz tient la ménagerie des caravanes), nom d'animal à inventer 🟡 |")
w()

# ---- 7. équipements
w("## 7. Équipements et apparence (`assets/items/`)")
w()
w("Ces PNG sont des **calques** superposés pour composer un personnage (système LPC). Les fichiers `@f` sont les variantes féminines. Pour les dialogues : ils fournissent les mots pour décrire une tenue (« cape en lambeaux », « heaume cornu ») et les noms d'armes citables.")
w()
GROUPS = [
    ("Corps et visage", r"^(body|head_|hd_|ears_|nose_|brows_|horns_|tail_|wings_)"),
    ("Cheveux", r"^hair_"),
    ("Barbes et moustache", r"^(beard|mustache)"),
    ("Casques et couvre-chefs", r"^(helm_|hood|bandana|wizard_hat)"),
    ("Vêtements et armures", r"^(arms_plate|feet_plate|legs_plate|pauldrons|plate|chainmail|leather|legion|robe|shirt|shortsleeve|pants|shorts|skirt|scarf|cape|boots|shoes|gloves|bracers|belt|necklace)"),
    ("Boucliers", r"^shield_"),
    ("Armes et projectiles", r"^w_"),
]
items = sorted(os.path.basename(p) for p in glob.glob("assets/items/*.png"))
seen = set()
FR = {"w_arming": "épée d'armes", "w_bow": "arc", "w_katana": "katana", "w_scythe": "faux", "w_dagger": "dague", "w_longsword": "épée longue",
      "w_mace": "masse", "w_rapier": "rapière", "w_saber": "sabre", "w_scimitar": "cimeterre", "w_spear": "lance", "w_longspear": "pique",
      "w_staff": "bâton", "w_trident": "trident", "w_wand": "baguette", "w_waraxe": "hache de guerre", "w_halberd": "hallebarde",
      "w_crystal": "cristal", "w_arrow": "flèche", "w_dragonspear": "lance-dragon", "w_glow_blue": "lueur bleue", "w_glow_red": "lueur rouge"}
for title, rx in GROUPS:
    fl = [f for f in items if re.search(rx, f) and f not in seen]
    for f in fl: seen.add(f)
    if not fl: continue
    w(f"**{title}** ({len(fl)})")
    w()
    w("| PNG | Dimensions | Poids | Note |")
    w("|---|---|---|---|")
    for f in fl:
        p = "assets/items/" + f; used_in_index.add(p)
        base = f[:-4].replace("@f", "")
        note = ("variante féminine ; " if "@f" in f else "") + (FR.get(base, "") or "")
        w(f"| `{p}` | {dims(p)} | {kb(p)} | {note} |")
    w()
rest = [f for f in items if f not in seen]
if rest:
    w("**Autres**")
    w()
    for f in rest:
        p = "assets/items/" + f; used_in_index.add(p); w(f"- `{p}` ({dims(p)})")
    w()

# ---- 8. décors
w("## 8. Décors, terrains et accessoires (`assets/env/`)")
w()
w("Les PNG de décor n'ont pas de dialogue propre, mais chaque lieu est une **source de répliques** (« va voir Borin à la forge », « rendez-vous à la fontaine »). La colonne *Props* donne les identifiants de décor de jeu3d qui utilisent le PNG (donc où ils se retrouvent dans le monde).")
w()
P = ZO["PROPS"]; propby = defaultdict(list)
for k, v in P.items():
    if v.get("im"): propby[v["im"]].append(k)
ENV_DESC = {
    "terrain_summer": "Tuiles de sol d'été (herbe, terre, eau) — tous les biomes non neigeux.", "terrain_winter": "Tuiles de sol d'hiver — Pics de Givrenuit.",
    "trees_summer": "Arbres (chênes, sombres, pins) — forêts.", "plants_summer": "Buissons, fougères, herbes hautes.", "wildflowers_summer": "Fleurs sauvages.",
    "rocks": "Rochers, autels, cercles arcaniques, minerai de fer.", "cliff_summer": "Falaises.", "house_a": "Maison type A — villages.", "house_b": "Maison type B — villages.",
    "house_c": "Maison type C — villages.", "fountain": "Fontaine — place de Brumeval (lieu de rendez-vous des habitants).", "barrel": "Tonneaux.", "crate": "Caisses.",
    "chest": "Coffres et caches.", "lamp": "Lampadaires.", "campfire": "Feux de camp.", "anvils": "Enclumes — forges.", "forge": "Forge.", "splash": "Écran d'accueil.",
    "fence": "Barrières.", "sot_lava": "Lave — Cratère de Cendrefeu, Cavernes de Lave.", "sot_lavarock": "Roches de lave.", "sot_sand": "Sable — Désert d'Arkhan.",
    "sot_dungeon": "Intérieurs de donjon.", "sot_castle_outside": "Remparts — Citadelle de Malvorak.", "sot_gravestones": "Tombes — Cimetière oublié.",
    "sot_whitheredtree1": "Arbre mort.", "sot_evilchurch": "Église maudite.", "sot_shrine": "Sanctuaire — Temple Enfoui.", "sot_mountains": "Montagnes.",
    "sot_grass_night": "Herbe de nuit.", "sot_dirt_night": "Terre de nuit.", "sot_chests": "Coffres variés.", "sot_signpost": "Panneaux de signalisation.", "sot_bridges": "Ponts.",
    "sot_well": "Puits.", "sot_tent": "Tentes — Camp gobelin, Camp d'Arkhan.", "sot_mushrooms": "Champignons — Marais.", "sot_treetop": "Cimes d'arbres.",
    "sot_trunk": "Troncs.", "sot_water_anim": "Eau animée.", "sot_waterfall": "Cascade (cascade de la forêt).", "sot_town_buildings": "Bâtiments de ville.", "sot_cement": "Dallage.",
}
w("| PNG | Dimensions | Contenu et lieux | Props jeu3d |")
w("|---|---|---|---|")
for f in sorted(glob.glob("assets/env/*.png")):
    used_in_index.add(f); k = os.path.basename(f)[:-4]
    pr = ", ".join(f"`{x}`" for x in propby.get("env/" + k + ".png", [])[:10]) or "—"
    w(f"| `{f}` | {dims(f)} | {ENV_DESC.get(k, '—')} | {pr} |")
w()
gen = sorted({v["im"] for v in P.values() if v.get("im", "").startswith("gen/")})
w("PNG « gen/ » référencés par jeu3d mais **absents du dépôt** (générés à l'exécution) : " + ", ".join(f"`{g}`" for g in gen) + ".")
w()

# ---- 9. fx / ui / icons
w("## 9. Effets de sorts et interface")
w()
w("### Effets (`assets/fx/`)")
w()
w("| PNG | Dimensions | Ce que c'est | Utilité pour les dialogues |")
w("|---|---|---|---|")
FX = {"firelion": "Lion de feu (sort de Feu, 4 directions)", "icetacle": "Tentacule de glace", "torrentacle": "Tentacule d'eau", "tornado": "Tornade", "lightning1": "Éclair", "lightningclaw": "Griffe de foudre",
      "iceshield": "Bouclier de glace", "turtleshell_front": "Carapace de tortue (défense)", "snakebite_down": "Morsure de serpent", "rock_spikes": "Pointes de roche", "quake": "Séisme",
      "bomb_explosion": "Explosion", "flash": "Éclair lumineux", "effects01": "Planche d'effets divers"}
for f in sorted(glob.glob("assets/fx/*.png")):
    used_in_index.add(f); k = os.path.basename(f)[:-4]
    d = next((v for kk, v in FX.items() if k.startswith(kk)), "Effet de sort")
    w(f"| `{f}` | {dims(f)} | {d} | Les maîtres/mages le décrivent (leçons, conseils de sorts) |")
w()
w("### Interface (`assets/ui/`) et icônes")
w()
w("| PNG | Dimensions | Ce que c'est |")
w("|---|---|---|")
for f in sorted(glob.glob("assets/ui/*.png")):
    used_in_index.add(f); k = os.path.basename(f)[:-4]
    w(f"| `{f}` | {dims(f)} | " + ("Planche d'icônes d'objets (armes, armures, consommables)" if k == "icons" else "Icône de sort « " + k.replace('spell_', '') + " »") + " |")
for f in sorted(glob.glob("icons/*.png")): used_in_index.add(f); w(f"| `{f}` | {dims(f)} | Icône d'application (PWA) |")
for f in sorted(glob.glob("godot_web/*.png")): used_in_index.add(f); w(f"| `{f}` | {dims(f)} | Vignette/icône de la build web Godot |")
w()

# ---- 10. textures cuites
w("## 10. Textures cuites des modèles 3D (Godot)")
w()
w("Ces PNG sont extraits des modèles `.glb` (bâtiments, sol, décors, objets). Ils n'ont pas de lore individuel, mais ils définissent **les lieux du monde** que les dialogues peuvent nommer.")
w()
groups = defaultdict(list)
for p in GAME:
    if p.startswith("godot/data/") and "/vie/" not in p: groups[os.path.dirname(p)].append(p)
w("| Dossier | PNG | Lieu / contenu |")
w("|---|---:|---|")
DESC_DIR = {"godot/data/brumeval_v4": "Village de Brumeval : bâtiments, toits, terrain, instances, évolution", "godot/data/brumeval_v4/monde": "Monde autour du village : décors, objets, sol",
            "godot/data/regions": "Kits communs de décor partagés par les régions"}
for d, fl in sorted(groups.items()):
    for p in fl: used_in_index.add(p)
    rid = os.path.basename(d)
    w(f"| `{d}` | {len(fl)} | {DESC_DIR.get(d, RNAME.get(rid, 'Région ' + rid) + ' : sol et objets')} |")
w()

# ---- 11. spécificités
w("## 11. Spécificités à prendre en compte pour les dialogues (ajouts)")
w()
w("Éléments du jeu qui doivent influencer l'écriture. Tout ce qui est marqué 🟡 est une proposition à valider.")
w()
w("### 11.1 Heures, météo, saisons")
w()
w("- ✅ Le village a un cycle jour/nuit et les habitants suivent un emploi du temps (voir leurs fiches) : un PNJ peut être endormi, au travail ou assis à l'auberge. 🟡 Prévoir 2 variantes de réplique par PNJ : jour et soir.")
w("- ✅ Météo par région (proposée dans Godot) : une réplique peut réagir à la pluie, au brouillard, à la tempête en mer.")
w("- ✅ Marais de Grisebrume : marée de 8 minutes ; l'île n'apparaît qu'à marée basse, la nuit. Gobo le passeur et Mère Odile peuvent en parler. 🟡")
w()
w("### 11.2 Systèmes qui déclenchent du texte")
w()
w("- **Primes et bandes criminelles** (Godot P4/P5) : 5 bandes ; chefs de prime : Aldous le Sergent Déchu, Rashid au Crochet, **Garrik Bras-d'Enclume** (Bande du Scorie Noir), Capitaine Morue-Noire, Hrolf Coupe-Givre. Rowan, chasseur de primes (Brumeval) et les chefs de refuge peuvent en parler. Textes de primes : 🟡 PROPOSITION.")
w("- **Routes nommées** : Grande Route Royale, Route des Caravanes d'Arkhan, Voie des Métaux, Voie du Sel, Souterrains. Les caravaniers (Nadir, Kharim, Zaïra) peuvent les citer.")
w("- **Armes cachées (7) et reliques (7)** : leurs textes sont 🟡 PROPOSITION ; Séraphine (reliques), Althéa (collectionneuse) et Sareth/Eshara (archéologues d'Aether) sont les PNJ naturels pour en parler.")
w("- **Mines (3 niveaux)** : Brann (Mines de Mithral) et Varn (minerai) pour les alertes d'éboulement ; Durgrim est le boss des mines.")
w("- **Océan** : Nyméa (port), Maelor (fjord), Vess (archipel), Neroth, Olyss. Zones sûres marines : Port-Baleine, Phare de la Vigie, Atoll des Navigateurs 🟡 (noms proposés, attachés aux ports existants — décision en attente).")
w("- **Alphas de meute** : cris d'appel et réactions des chasseurs (Vaëlys, Sylwen, Oraz) ✍️ à écrire.")
w()
w("### 11.3 Règles de monde à respecter dans les textes")
w()
w("- Aucun PNJ ne justifie une mort sans signal préalable ; les zones sûres restent sûres (un PNJ peut y rassurer le joueur).")
w("- Ne jamais inventer de lore validé : tout nom, événement ou personnage nouveau est marqué PROPOSITION et soumis au créateur.")
w("- Le jeu reste solo : pas de répliques multijoueur ni PvP.")
w("- Une option d'assistance doit exister pour chaque système : les PNJ peuvent proposer des conseils (« Aide »).")
w()
w("### 11.4 Incohérences relevées et leur traitement")
w()
w("- ✅ **Corrigé** — PNJ empilés sur la même case dans jeu3d : Oraz et Tarek (désert, 144,5 / 36,5) ; Rhovan, Iséria et Theryn (Plaines d'Or, 144,5 / 180,5). Godot les écarte désormais d'au moins 1,5 m à la pose (`RegionNode`), test `test_pnj_de_region_jamais_empiles` (échoue sans la correction, réussit avec). Les données brutes de jeu3d restent intactes.")
w("- 🟡 **Pas encore placés dans Godot** — Eolan (barde, itinérant : il change de village chaque jour) et Althéa (collectionneuse) ont la même case de départ (49,5 / 60,5) à Brumeval dans jeu3d ; les PNJ « cahier » de la forêt ne sont pas encore posés dans Godot. La même règle d'écart devra s'appliquer à leur pose.")
mism = [(k, v) for k, v in MERGE.items() if v in VIE_N and next((r for r in NPCS if r["name"] == k), None) and VIE_N[v]["sheet"] != next(r for r in NPCS if r["name"] == k)["look"] + "_walk"]
for k, v in mism:
    r = next(r for r in NPCS if r["name"] == k)
    w(f"- ⚠️ **Deux apparences pour {k}** : `{r['look']}` (PNJ du monde) contre `{VIE_N[v]['sheet']}` (habitant du village). Dans Godot, le village affiche la seconde. À trancher par le créateur (visuel) : je n'ai rien changé.")
w("- ✅ **Pas une erreur** — « Bérick, marchand ambulant » et « Néria » apparaissent deux fois : ce sont deux états du même personnage (avant et après sa quête : Q005 pour Bérick, voyage pour Néria), un seul visible à la fois.")
w("- ✅ **Pas une erreur** — Hugues, Gwenna et Frère Anselme sont des habitants du village présents dans Godot (voir plus haut), absents seulement de la liste des 96 PNJ de jeu3d.")
w("- ✍️ **Reste à écrire (contenu, pas incohérence)** — la plupart des régions hors Brumeval n'ont que des noms et un « Bienvenue » générique ; les PNJ « cahier » (Thalwen, Griv, Oraz, Tarek, Sareth, Amon, Veyra, Kaelor, Eolan, Rhovan, Iséria, Theryn, Althéa, Varkos, Elyndra) ont une action et une biographie, mais pas de dialogue d'ouverture/de clôture.")
w()

# ---- Annexe A : index complet
w("## Annexe A — Index complet des PNG du jeu")
w()
w(f"Les {len(GAME)} fichiers de jeu, un par ligne : chemin, dimensions, poids, catégorie. Le total est vérifié par le script (aucun PNG oublié).")
w()
w("| # | Chemin | Dimensions | Poids | Catégorie |")
w("|---:|---|---|---|---|")
for i, p in enumerate(GAME, 1): w(f"| {i} | `{p}` | {dims(p)} | {kb(p)} | {category(p)} |")
w()
w("## Annexe B — Captures de preuve (hors jeu)")
w()
w(f"{len(CAPT)} PNG sous `echanges/rapports/**` : captures de tests et de rapports, sans usage de dialogue. Répartition par dossier :")
w()
cc = Counter(os.path.dirname(p) for p in CAPT)
w("| Dossier | PNG |")
w("|---|---:|")
for d, c in sorted(cc.items()): w(f"| `{d}` | {c} |")
w()

out = "echanges/dialogues/CATALOGUE_PNG_DIALOGUES.md"
os.makedirs(os.path.dirname(out), exist_ok=True)
txt = "\n".join(L) + "\n"
open(out, "w", encoding="utf-8").write(txt)
# contrôles
missing = [p for p in GAME if f"`{p}`" not in txt]
print("PNG total", len(ALL), "jeu", len(GAME), "captures", len(CAPT), "| absents du document:", len(missing))
print("PNJ du monde", len(NPCS), "| fiches:", txt.count("\n#### "), "| lignes", len(L), "| octets", len(txt.encode()))
