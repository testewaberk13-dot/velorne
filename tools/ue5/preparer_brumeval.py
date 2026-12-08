"""Prépare Brumeval (village pilote v4 + monde du jeu autour) comme une région « brumeval » pour Unreal.
Entrées : godot/data/brumeval_v4 (brumeval_v4.json, brumeval_v4_instances.json, monde/monde.json, monde/monde_instances.json).
Sorties : ue5/Velorne/Content/Data/monde/regions/brumeval/region.json et instances.json (non versionnés),
et l'entrée « brumeval » de regions_index.json. Règles reprises de brumeval_v4.gd : sol = grille du monde ; cases
bloquées du monde ignorées dans le village (ses murs viennent des segments et cercles de collision) ; rive de la rivière
bloquée sauf sur le pont ; étang bloqué. Repère : monde = (48 + x local, 58 + z local)."""
import base64, json, math, os
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
S = os.path.join(R, "godot", "data", "brumeval_v4")
DEST = os.path.join(R, "ue5", "Velorne", "Content", "Data", "monde")
V = json.load(open(os.path.join(S, "brumeval_v4.json"), encoding="utf-8"))
M = json.load(open(os.path.join(S, "monde", "monde.json"), encoding="utf-8"))
OX, OZ = float(V["OX"]), float(V["OZ"])
bld = V["buildings"]

def in_local(lx, lz):
    return -44 < lx < 37 and -44 < lz < 14 and not (lx > 16 and lz < -12) and not (lx < -17 and lz < -33)
def in_v4(lx, lz):
    if in_local(lx, lz): return True
    for b in bld:
        c, s = math.cos(b["rot"]), math.sin(b["rot"]); dx, dz = lx - b["x"], lz - b["z"]
        if abs(dx * c - dz * s) < b["w"] / 2 + 1.0 and abs(dx * s + dz * c) < b["d"] / 2 + 1.6: return True
    return False
def river_x(z): return 31.0 + math.sin(z * 0.055) * 5.0 + math.sin(z * 0.13) * 1.2

W = V["water"]; BR = W["BRIDGE"]; PD = W["POND"]; rb = float(W["river_block"])
x0, z0, st, nx, nz = float(M["x0"]), float(M["z0"]), float(M["step"]), int(M["nx"]), int(M["nz"])
blk = bytearray(base64.b64decode(M["blocked_b64"]))
wat = bytearray(nx * nz)
for j in range(nz):
    for i in range(nx):
        x, z = x0 + i * st, z0 + j * st; lx, lz = x - OX, z - OZ; k = j * nx + i
        if in_v4(lx, lz):
            blk[k] = 0
            on_bridge = abs(lz - BR["z"]) <= BR["w"] / 2 + 0.6 and BR["x0"] <= lx <= BR["x1"]
            if abs(lx - river_x(lz)) < rb and not on_bridge: blk[k] = 1; wat[k] = 1
            if math.hypot(lx - PD["x"], lz - PD["z"]) < PD["r"]: blk[k] = 1; wat[k] = 1
# murs du village (segments épais et cercles : bâtiments, clôtures, arbres, meubles), en coordonnées du monde
murs = []
for sg in V["col"]["segs"]:
    murs.append({"seg": [sg["ax"] + OX, sg["az"] + OZ, sg["bx"] + OX, sg["bz"] + OZ], "ep": sg.get("th", 0.2), "h": 3.0})
for c in V["col"]["circles"]:
    if not c.get("off", False): murs.append({"cercle": [c["x"] + OX, c["z"] + OZ], "r": c["r"], "h": 2.0})
# (défini plus bas : habitants)
# habitants (vie.json : routines) et PNJ de l'introduction (postes V4_POSTS de brumeval_world.gd)
VIE = json.load(open(os.path.join(S, "vie", "vie.json"), encoding="utf-8"))
noms_jeu = {v: k for k, v in VIE["merge"].items()}
habitants = [{"id": n["id"], "nom": noms_jeu.get(n["id"], "%s, %s" % (n["name"], n.get("title", ""))), "depart": n["start"],
              "vitesse": n.get("speed", 1), "routine": n["sched"]} for n in VIE["npcs"]]
intro = [{"cle": "theobald", "nom": "Ancien Théobald", "xy": [-2.5, 2.2], "role": "quest", "look": "npc_elder"},
         {"cle": "orvael", "nom": "Orvael, Maître Mage", "xy": [18.5, 0.5], "role": "archmage", "look": "npc_archmage"},
         {"cle": "kaelen", "nom": "Kaelen, maîtresse d'armes", "xy": [-14.5, -3.5], "role": "master", "look": "npc_m_epee"},
         {"cle": "isolde", "nom": "Isolde la mage", "xy": [3.2, -12.5], "role": "mage", "look": "npc_mage"},
         {"cle": "aldric", "nom": "Garde Aldric", "xy": [0, -25], "role": "guard", "look": "npc_guard"}]
# Borin et Maëlle sont des habitants à routine (INTRO_MERGE) : ils viennent de vie.json
reg = {"source": "godot/data/brumeval_v4 (village pilote v4 + monde du jeu)", "id": "brumeval", "name": "Village de Brumeval",
       "rect": [0, 0, 97.5, 73.5], "dark": 0, "music": "village", "water_kind": "def",
       "x0": x0, "z0": z0, "step": st, "nx": nx, "nz": nz, "heights": M["heights"],
       "blocked_b64": base64.b64encode(bytes(blk)).decode(), "water_b64": "", "reach_b64": M.get("reach_b64", ""),
       "reach_from": M.get("reach_from"), "spawns": [], "npcs": [], "chests": [],
       "travel": {"id": "brumeval", "n": "Brumeval", "x": 48.5, "y": 66}, "murs": murs,
       "village": {"OX": OX, "OZ": OZ, "pois": V["pois"], "buildings": bld, "day": V["day"], "habitants": habitants, "intro": intro}}
inst = []
for it in json.load(open(os.path.join(S, "monde", "monde_instances.json"), encoding="utf-8"))["instances"]:
    it = dict(it); it["mesh"] = "bru_" + it["mesh"]; inst.append(it)
for it in json.load(open(os.path.join(S, "brumeval_v4_instances.json"), encoding="utf-8"))["instances"]:
    if not it["xf"]: continue
    it = dict(it); it["mesh"] = "v4_" + it["mesh"]
    it["xf"] = [e[:9] + [e[9] + OX, e[10], e[11] + OZ] for e in it["xf"]]
    inst.append(it)
d = os.path.join(DEST, "regions", "brumeval"); os.makedirs(d, exist_ok=True)
json.dump(reg, open(os.path.join(d, "region.json"), "w", encoding="utf-8"), ensure_ascii=False)
json.dump({"instances": inst}, open(os.path.join(d, "instances.json"), "w", encoding="utf-8"), ensure_ascii=False)
idx_p = os.path.join(DEST, "regions_index.json"); idx = [r for r in json.load(open(idx_p, encoding="utf-8")) if r["id"] != "brumeval"]
idx.insert(0, {"id": "brumeval", "nom": "Village de Brumeval", "rect": reg["rect"], "voyage": "brumeval", "voyage_nom": "Brumeval",
               "voyage_xy": [48.5, 66], "procedural": False, "music": "village"})
json.dump(idx, open(idx_p, "w", encoding="utf-8"), ensure_ascii=False, indent=1)
print("brumeval :", sum(len(i["xf"]) for i in inst), "instances,", len(murs), "murs,", sum(wat), "cases d'eau")
