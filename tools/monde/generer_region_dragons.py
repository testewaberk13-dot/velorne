#!/usr/bin/env python3
"""Génère la région « Monde des Dragons » (arc 16) : godot/data/regions/dragons/region.json.

Région propre à Godot (absente de jeu3d) : relief, cases bloquées, eau, cases atteignables, décors procéduraux,
PNJ dragons, monstres, coffres, point de voyage. Hors de la grille des 21 régions : on y entre par le seuil de
Hurlevents (portail), comme dans un autre monde. Lieux d'après la Bible, arc 16 (16.01-16.60) ; disposition,
noms des lieux et décors : PROPOSITION. Déterministe (graine fixe).
"""
import base64, json, math, os, random
from collections import deque

R = os.path.dirname(os.path.abspath(__file__)) + "/../.."
OUT = R + "/godot/data/regions/dragons/region.json"
RECT = (-320, 250, -200, 340)
STEP = 0.5
M = 6
X0, Z0 = RECT[0] - M, RECT[1] - M
NX = int((RECT[2] - RECT[0] + 2 * M) / STEP) + 1
NZ = int((RECT[3] - RECT[1] + 2 * M) / STEP) + 1
rnd = random.Random(16016)

# ------------------------------------------------------------------ lieux (Bible arc 16)
LIEUX = {
    "seuil":      {"at": (-208, 295), "n": "Seuil du Monde des Dragons", "bible": "16.01"},
    "gardien":    {"at": (-224, 292), "n": "Plateau du Gardien", "bible": "16.06-16.10"},
    "pierres":    {"at": (-236, 281), "n": "Pierres marquées", "bible": "16.06"},
    "nids":       {"at": (-286, 267), "n": "Nids du clan du silence", "bible": "16.11-16.15"},
    "chants":     {"at": (-252, 263), "n": "Salle des chants", "bible": "16.16-16.20"},
    "aire":       {"at": (-254, 326), "n": "Aire de la révélation", "bible": "16.21-16.25"},
    "passage":    {"at": (-309, 298), "n": "Passage ancien", "bible": "16.26-16.30"},
    "memoire":    {"at": (-298, 329), "n": "Lieu de mémoire", "bible": "16.56-16.60"},
    "lac":        {"at": (-266, 298), "n": "Lac des brumes", "bible": "PROPOSITION"},
}

def noise(x, z):
    return (math.sin(x * 0.11) * 0.5 + math.sin(z * 0.09 + 1.3) * 0.45 + math.sin((x + z) * 0.05) * 0.6
            + math.sin(x * 0.31 + z * 0.27) * 0.15)

def bump(x, z, cx, cz, r, h):
    d = math.hypot(x - cx, z - cz)
    if d >= r: return 0.0
    t = d / r
    return h * (1 - t * t) ** 2

def height(x, z):
    y = 0.35 * noise(x, z)
    y += bump(x, z, *LIEUX["aire"]["at"], 16, 2.6)       # plateau de l'aire (rampe douce)
    y += bump(x, z, *LIEUX["nids"]["at"], 13, 1.6)
    y += bump(x, z, *LIEUX["memoire"]["at"], 10, -0.9)   # cuvette du lieu de mémoire
    y += bump(x, z, *LIEUX["gardien"]["at"], 9, 0.8)
    y -= bump(x, z, *LIEUX["lac"]["at"], 9, 1.2)
    return round(y, 2)

# ------------------------------------------------------------------ obstacles
blocked = bytearray(NX * NZ)
water = bytearray(NX * NZ)
def idx(i, j): return j * NX + i
def cell(x, z): return int(round((x - X0) / STEP)), int(round((z - Z0) / STEP))
def disc(arr, cx, cz, r):
    i0, j0 = cell(cx - r, cz - r); i1, j1 = cell(cx + r, cz + r)
    for j in range(max(0, j0), min(NZ, j1 + 1)):
        for i in range(max(0, i0), min(NX, i1 + 1)):
            if math.hypot(X0 + i * STEP - cx, Z0 + j * STEP - cz) <= r: arr[idx(i, j)] = 1
def ridge(pts, r, gaps=()):
    for (ax, az), (bx, bz) in zip(pts, pts[1:]):
        n = int(math.hypot(bx - ax, bz - az) / 0.5) + 1
        for k in range(n + 1):
            x = ax + (bx - ax) * k / n; z = az + (bz - az) * k / n
            if any(math.hypot(x - gx, z - gz) < gr for gx, gz, gr in gaps): continue
            disc(blocked, x, z, r)

decor = []
def deco(t, x, z, s=1.0, **kw):
    d = {"type": t, "x": round(x, 2), "z": round(z, 2), "s": round(s, 2), "rot": round(rnd.uniform(0, 6.28), 2)}; d.update(kw); decor.append(d)

# bord : falaises de basalte
for j in range(NZ):
    for i in range(NX):
        x = X0 + i * STEP; z = Z0 + j * STEP
        if x < RECT[0] + 2 or x > RECT[2] - 2 or z < RECT[1] + 2 or z > RECT[3] - 2: blocked[idx(i, j)] = 1
for k in range(0, 120, 4):
    for z in (RECT[1] + 1.5, RECT[3] - 1.5): deco("falaise", RECT[0] + k + rnd.uniform(0, 3), z, rnd.uniform(1.6, 2.6))
for k in range(0, 90, 4):
    for x in (RECT[0] + 1.5, RECT[2] - 1.5):
        if x == RECT[2] - 1.5 and abs(RECT[1] + k - 295) < 6: continue
        deco("falaise", x, RECT[1] + k + rnd.uniform(0, 3), rnd.uniform(1.6, 2.6))
# crêtes qui structurent le territoire (avec des cols)
ridge([(-232, 252), (-240, 274), (-262, 280), (-278, 284)], 1.2, gaps=[(-250, 278, 4.5)])
ridge([(-232, 338), (-236, 312), (-270, 308), (-290, 312)], 1.2, gaps=[(-250, 309, 5.0), (-283, 311, 4.0)])
ridge([(-300, 252), (-302, 290)], 1.3)
ridge([(-302, 306), (-300, 338)], 1.3)    # le passage ancien s'ouvre entre les deux
for seg in ([(-232, 252), (-240, 274), (-262, 280), (-278, 284)], [(-232, 338), (-236, 312), (-270, 308), (-290, 312)], [(-300, 252), (-302, 290)], [(-302, 306), (-300, 338)]):
    for (ax, az), (bx, bz) in zip(seg, seg[1:]):
        n = int(math.hypot(bx - ax, bz - az) / 2.6)
        for k in range(n + 1):
            x = ax + (bx - ax) * k / max(1, n); z = az + (bz - az) * k / max(1, n)
            if not blocked[idx(*cell(x, z))]: continue
            deco("rocher", x, z, rnd.uniform(1.1, 1.8))
# pierres marquées (16.06 : ne pas les toucher)
px, pz = LIEUX["pierres"]["at"]
for k in range(7):
    a = k / 7 * 6.28; x = px + math.cos(a) * 4.5; z = pz + math.sin(a) * 4.5
    disc(blocked, x, z, 0.6); deco("menhir", x, z, 1.0, glow=[0.55, 0.85, 1.0])
# nids (16.13-16.14 : défendre les couvées)
nx_, nz_ = LIEUX["nids"]["at"]
for k, (dx, dz) in enumerate([(-6, -3), (5, -4), (0, 5), (-9, 6), (8, 5)]):
    x = nx_ + dx; z = nz_ + dz
    disc(blocked, x, z, 1.1); deco("nid", x, z, 1.0, oeufs=3 if k % 2 == 0 else 2)
deco("grotte", nx_ - 12, nz_ - 10, 2.2); disc(blocked, nx_ - 12, nz_ - 10, 2.6)
# salle des chants : cercle de pierres gravées (fresques)
cx, cz = LIEUX["chants"]["at"]
for k in range(10):
    a = k / 10 * 6.28; x = cx + math.cos(a) * 7; z = cz + math.sin(a) * 7
    if abs(math.sin(a)) > 0.9 and math.sin(a) > 0: continue  # entrée au sud
    disc(blocked, x, z, 0.7); deco("stele", x, z, 1.2)
# aire de la révélation : piliers à perchoirs, vue sur les routes aériennes
ax_, az_ = LIEUX["aire"]["at"]
for k in range(6):
    a = k / 6 * 6.28 + 0.3; x = ax_ + math.cos(a) * 9; z = az_ + math.sin(a) * 7
    disc(blocked, x, z, 0.9); deco("pilier", x, z, 1.6)
# passage ancien : gorge, ossements, antre de la créature
gx, gz = LIEUX["passage"]["at"]
for k in range(4): deco("os", gx + rnd.uniform(-4, 4), gz + rnd.uniform(-5, 5), rnd.uniform(0.9, 1.4))
# lieu de mémoire : amphithéâtre et fresque des deux puissances (Temple Enfoui)
mx, mz = LIEUX["memoire"]["at"]
for k in range(12):
    a = math.pi + k / 11 * math.pi; x = mx + math.cos(a) * 8; z = mz + math.sin(a) * 6
    deco("gradin", x, z, 1.0)
deco("fresque", mx, mz - 6.5, 1.8); disc(blocked, mx, mz - 6.5, 1.6)
# lac des brumes
lx, lz = LIEUX["lac"]["at"]; disc(water, lx, lz, 6.0)
# rochers et cristaux épars (jamais sur un lieu)
def libre(x, z, d=7.0): return all(math.hypot(x - L["at"][0], z - L["at"][1]) > d for L in LIEUX.values())
for _ in range(70):
    x = rnd.uniform(RECT[0] + 5, RECT[2] - 5); z = rnd.uniform(RECT[1] + 5, RECT[3] - 5)
    if not libre(x, z): continue
    s = rnd.uniform(0.6, 1.5)
    if rnd.random() < 0.3: deco("cristal", x, z, s, glow=rnd.choice([[0.6, 0.4, 1.0], [0.4, 0.8, 1.0], [1.0, 0.6, 0.3]]))
    else: deco("rocher", x, z, s)
    if s > 0.9: disc(blocked, x, z, 0.45 * s)
# dragons perchés et en vol (16.03 : routes aériennes, nids, rassemblements) — décor, sans combat
TEINTES_DRAGONS = [[0.35, 0.3, 0.45], [0.55, 0.25, 0.2], [0.25, 0.4, 0.38], [0.6, 0.55, 0.4], [0.3, 0.33, 0.5]]
for (x, z) in [(-279, 259), (-293, 272), (-259, 333), (-246, 321), (-305, 262), (-216, 266)]:
    deco("dragon", x, z, rnd.uniform(0.9, 1.3), col=rnd.choice(TEINTES_DRAGONS))
    disc(blocked, x, z, 1.6)
for (x, z, r, h) in [(-260, 290, 28, 14), (-280, 320, 18, 11), (-240, 270, 22, 16)]:
    decor.append({"type": "vol", "x": x, "z": z, "r": r, "h": h, "s": 1.0, "rot": 0.0, "col": rnd.choice(TEINTES_DRAGONS)})

# les lieux et le seuil restent dégagés
for L in LIEUX.values():
    if L["n"] in ("Lac des brumes",): continue
    x, z = L["at"]
    i0, j0 = cell(x - 2.5, z - 2.5); i1, j1 = cell(x + 2.5, z + 2.5)
    for j in range(j0, j1 + 1):
        for i in range(i0, i1 + 1): blocked[idx(i, j)] = 0
# couloir d'arrivée depuis le portail
for z in range(292, 299):
    for x in range(-214, -202):
        blocked[idx(*cell(x, z))] = 0

# ------------------------------------------------------------------ cases atteignables (depuis le seuil)
reach = bytearray(NX * NZ)
start = cell(*LIEUX["seuil"]["at"])
q = deque([start]); reach[idx(*start)] = 1
while q:
    i, j = q.popleft()
    for di, dj in ((1, 0), (-1, 0), (0, 1), (0, -1), (1, 1), (1, -1), (-1, 1), (-1, -1)):
        a, b = i + di, j + dj
        if 0 <= a < NX and 0 <= b < NZ and not reach[idx(a, b)] and not blocked[idx(a, b)] and not water[idx(a, b)]:
            x = X0 + a * STEP; z = Z0 + b * STEP
            if RECT[0] <= x <= RECT[2] and RECT[1] <= z <= RECT[3]:
                reach[idx(a, b)] = 1; q.append((a, b))
nreach = sum(reach)
for k, L in LIEUX.items():
    if k == "lac": continue
    assert reach[idx(*cell(*L["at"]))], "lieu inatteignable : " + k

heights = [[height(X0 + i * STEP, Z0 + j * STEP) for i in range(NX)] for j in range(NZ)]
region = {
    "source": "Godot — généré par tools/monde/generer_region_dragons.py (région absente de jeu3d ; Bible arc 16 ; disposition PROPOSITION)",
    "id": "dragons", "name": "Monde des Dragons", "rect": list(RECT), "dark": 0.1, "music": "dragons", "water_kind": "def",
    "procedural": True, "x0": X0, "z0": Z0, "step": STEP, "nx": NX, "nz": NZ, "heights": heights,
    "blocked_b64": base64.b64encode(bytes(blocked)).decode(), "water_b64": base64.b64encode(bytes(water)).decode(),
    "reach_b64": base64.b64encode(bytes(reach)).decode(), "reach_from": list(LIEUX["seuil"]["at"]), "reach_count": nreach,
    "instances": 0, "lieux": {k: {"x": v["at"][0], "y": v["at"][1], "n": v["n"], "bible": v["bible"]} for k, v in LIEUX.items()},
    "teintes": [{"x": -254, "z": 326, "r": 15, "col": [0.62, 0.6, 0.55]}, {"x": -286, "z": 267, "r": 13, "col": [0.55, 0.45, 0.3]},
                {"x": -298, "z": 329, "r": 10, "col": [0.42, 0.38, 0.45]}, {"x": -224, "z": 292, "r": 10, "col": [0.4, 0.5, 0.42]},
                {"x": -252, "z": 263, "r": 9, "col": [0.5, 0.48, 0.58]}],
    "sol_couleur": [0.33, 0.32, 0.36], "mousse_couleur": [0.26, 0.38, 0.33],
    "decor": decor,
    "spawns": [{"kind": "harpie_tempete", "x": -270, "y": 322, "n": 2, "r": 4, "boss": False},
               {"kind": "harpie_tempete", "x": -232, "y": 330, "n": 2, "r": 4, "boss": False}],
    "npcs": [
        {"name": "Ysgarath, l'Ancien des cimes", "look": "", "role": "dragon", "dragon": [0.42, 0.4, 0.52], "taille": 1.5, "saga": "dragons", "x": -219, "y": 302},
        {"name": "Gardien du territoire", "look": "", "role": "dragon", "dragon": [0.3, 0.42, 0.36], "taille": 1.1, "saga": "dragons", "x": -226, "y": 288},
        {"name": "Un dragon du silence", "look": "", "role": "dragon", "dragon": [0.22, 0.22, 0.3], "taille": 1.0, "saga": "dragons", "x": -280, "y": 272},
        {"name": "Un dragon archiviste", "look": "", "role": "dragon", "dragon": [0.6, 0.55, 0.42], "taille": 1.2, "saga": "dragons", "x": -252, "y": 266},
        {"name": "Un dragon de la révélation", "look": "", "role": "dragon", "dragon": [0.62, 0.3, 0.22], "taille": 1.0, "saga": "dragons", "x": -250, "y": 322},
    ],
    "chests": [{"x": -296.5, "y": 258.5, "items": ["potion", "gold:2400"]}, {"x": -312.0, "y": 318.0, "items": ["eclat_exception", "gold:2600"]}],
    "travel": {"id": "seuil_dragons", "n": "Seuil du Monde des Dragons", "x": -212, "y": 295},
}
os.makedirs(os.path.dirname(OUT), exist_ok=True)
json.dump(region, open(OUT, "w", encoding="utf-8"), ensure_ascii=False, separators=(",", ":"))
print("région dragons :", NX, "x", NZ, "cases ; atteignables", nreach, "; décors", len(decor), "; taille", os.path.getsize(OUT) // 1024, "Ko")
