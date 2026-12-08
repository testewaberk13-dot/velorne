#!/usr/bin/env python3
"""Construit le personnage humain réglable de Vélorne à partir des ressources CC0 de MakeHuman (MPFB2)
et l'anime avec la base de motion capture de Carnegie Mellon (conversion BVH de B. Hahne, libre d'usage).

Sortie : godot/assets/humain/humain.glb (maillage, squelette « cmu_mb », formes de réglage, animations)
         godot/assets/humain/humain_meta.json (articulations à recaler quand on change la morphologie)

Sources (téléchargées par le script si absentes) :
  https://github.com/makehumancommunity/mpfb2 (src/mpfb/data : base.obj, cibles, squelette ; LICENSE.ASSETS.md = CC0)
  https://github.com/una-dinosauria/cmu-mocap (fichiers BVH ; READMEFIRST.txt : usage libre)
"""
import gzip, json, math, os, struct, subprocess, sys
import numpy as np

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
OUT = os.path.join(ROOT, "godot", "assets", "humain")
MPFB = os.environ.get("MPFB", "/tmp/mpfb/src/mpfb/data")
BVH = os.environ.get("CMU_BVH", "/tmp/bvh_cmu-mocap/data")
ECHELLE = 0.1   # l'OBJ de MakeHuman est en décimètres

# ------------------------------------------------------------------ OBJ
def lire_obj(path):
    V, VT, faces, groupe = [], [], [], None
    for ln in open(path):
        if ln.startswith("v "): V.append([float(x) for x in ln.split()[1:4]])
        elif ln.startswith("vt "): VT.append([float(x) for x in ln.split()[1:3]])
        elif ln.startswith("g "): groupe = ln.split()[1]
        elif ln.startswith("f "):
            idx = [p.split("/") for p in ln.split()[1:]]
            faces.append((groupe, [int(a[0]) - 1 for a in idx], [int(a[1]) - 1 if len(a) > 1 and a[1] else -1 for a in idx]))
    return np.array(V, dtype=np.float64), np.array(VT, dtype=np.float64), faces

def lire_cible(path):
    d = {}
    op = gzip.open if path.endswith(".gz") else open
    for ln in op(path, "rt"):
        p = ln.split()
        if len(p) == 4 and not ln.startswith("#"): d[int(p[0])] = (float(p[1]), float(p[2]), float(p[3]))
    return d

# ------------------------------------------------------------------ BVH
def lire_bvh(path):
    lines = open(path).read().split("\n"); i = 0
    joints, ordre, pile, dernier, fin = {}, [], [], None, False
    while not lines[i].strip().startswith("MOTION"):
        t = lines[i].split()
        if t:
            if t[0] in ("ROOT", "JOINT"):
                nom = t[1]; parent = pile[-1] if pile else None
                joints[nom] = {"parent": parent, "offset": np.zeros(3), "channels": [], "enfants": []}
                if parent: joints[parent]["enfants"].append(nom)
                ordre.append(nom); dernier = nom; fin = False
            elif t[0] == "End": fin = True
            elif t[0] == "{": pile.append("__fin__" if fin else dernier)
            elif t[0] == "}": pile.pop(); fin = False
            elif t[0] == "OFFSET":
                o = np.array([float(x) for x in t[1:4]])
                if pile and pile[-1] == "__fin__": joints[pile[-2]]["fin"] = o
                else: joints[pile[-1]]["offset"] = o
            elif t[0] == "CHANNELS": joints[pile[-1]]["channels"] = t[2:]
        i += 1
    n = int(lines[i + 1].split()[1]); dt = float(lines[i + 2].split()[2])
    data = np.array([[float(x) for x in l.split()] for l in lines[i + 3:i + 3 + n] if l.strip()])
    return joints, ordre, data, dt

def rot_axe(axe, deg):
    a = math.radians(deg); c, s = math.cos(a), math.sin(a)
    if axe == "X": return np.array([[1, 0, 0], [0, c, -s], [0, s, c]])
    if axe == "Y": return np.array([[c, 0, s], [0, 1, 0], [-s, 0, c]])
    return np.array([[c, -s, 0], [s, c, 0], [0, 0, 1]])

def quat(m):
    m = np.asarray(m, dtype=np.float64); t = m[0, 0] + m[1, 1] + m[2, 2]
    if t > 0:
        s = math.sqrt(t + 1.0) * 2; q = [(m[2, 1] - m[1, 2]) / s, (m[0, 2] - m[2, 0]) / s, (m[1, 0] - m[0, 1]) / s, 0.25 * s]
    elif m[0, 0] > m[1, 1] and m[0, 0] > m[2, 2]:
        s = math.sqrt(1.0 + m[0, 0] - m[1, 1] - m[2, 2]) * 2; q = [0.25 * s, (m[0, 1] + m[1, 0]) / s, (m[0, 2] + m[2, 0]) / s, (m[2, 1] - m[1, 2]) / s]
    elif m[1, 1] > m[2, 2]:
        s = math.sqrt(1.0 + m[1, 1] - m[0, 0] - m[2, 2]) * 2; q = [(m[0, 1] + m[1, 0]) / s, 0.25 * s, (m[1, 2] + m[2, 1]) / s, (m[0, 2] - m[2, 0]) / s]
    else:
        s = math.sqrt(1.0 + m[2, 2] - m[0, 0] - m[1, 1]) * 2; q = [(m[0, 2] + m[2, 0]) / s, (m[1, 2] + m[2, 1]) / s, 0.25 * s, (m[1, 0] - m[0, 1]) / s]
    q = np.array(q); return q / np.linalg.norm(q)   # x, y, z, w

def arc(a, b):
    """Rotation minimale qui amène la direction a sur la direction b (matrice 3×3)."""
    a = a / np.linalg.norm(a); b = b / np.linalg.norm(b); v = np.cross(a, b); c = float(np.dot(a, b))
    if c < -0.9999:
        ax = np.cross(a, [1, 0, 0]); ax = ax if np.linalg.norm(ax) > 1e-3 else np.cross(a, [0, 1, 0]); ax /= np.linalg.norm(ax)
        return 2 * np.outer(ax, ax) - np.eye(3)
    vx = np.array([[0, -v[2], v[1]], [v[2], 0, -v[0]], [-v[1], v[0], 0]])
    return np.eye(3) + vx + vx @ vx * (1.0 / (1.0 + c))

# ------------------------------------------------------------------ glTF binaire minimal
class GLB:
    def __init__(self):
        self.bin = bytearray(); self.j = {"asset": {"version": "2.0", "generator": "velorne construire_humain.py"}, "buffers": [], "bufferViews": [], "accessors": [],
                                           "meshes": [], "nodes": [], "skins": [], "materials": [], "animations": [], "scenes": [{"nodes": []}], "scene": 0}
    def acc(self, arr, ctype, typ, target=None, minmax=False):
        arr = np.ascontiguousarray(arr)
        while len(self.bin) % 4: self.bin += b"\0"
        off = len(self.bin); self.bin += arr.tobytes()
        bv = {"buffer": 0, "byteOffset": off, "byteLength": arr.nbytes}
        if target: bv["target"] = target
        self.j["bufferViews"].append(bv)
        a = {"bufferView": len(self.j["bufferViews"]) - 1, "componentType": ctype, "count": int(arr.shape[0]), "type": typ}
        if minmax:   # glTF : min et max sont toujours des listes (une valeur par composante), même pour un scalaire
            mn = np.atleast_1d(arr.min(axis=0)).tolist(); mx = np.atleast_1d(arr.max(axis=0)).tolist()
            a["min"] = mn; a["max"] = mx
        self.j["accessors"].append(a); return len(self.j["accessors"]) - 1
    def ecrire(self, path):
        while len(self.bin) % 4: self.bin += b"\0"
        self.j["buffers"] = [{"byteLength": len(self.bin)}]
        js = json.dumps(self.j, separators=(",", ":")).encode()
        while len(js) % 4: js += b" "
        tot = 12 + 8 + len(js) + 8 + len(self.bin)
        with open(path, "wb") as f:
            f.write(struct.pack("<III", 0x46546C67, 2, tot)); f.write(struct.pack("<II", len(js), 0x4E4F534A)); f.write(js)
            f.write(struct.pack("<II", len(self.bin), 0x004E4942)); f.write(self.bin)

FLOAT, U16, U32, U8 = 5126, 5123, 5125, 5121

# ------------------------------------------------------------------ réglages exportés
def cibles_macro():
    """Formes « universelles » de MakeHuman pour un adulte : genre × âge (jeune, âgé) × muscle × poids, plus taille et origine."""
    L = []
    for g in ("female", "male"):
        for a in ("young", "old"):
            for m in ("minmuscle", "averagemuscle", "maxmuscle"):
                for w in ("minweight", "averageweight", "maxweight"):
                    L.append(("macro_%s_%s_%s_%s" % (g, a, m, w), "macrodetails/universal-%s-%s-%s-%s.target.gz" % (g, a, m, w)))
            for h in ("minheight", "maxheight"):
                L.append(("taille_%s_%s_%s" % (g, a, h), "macrodetails/height/%s-%s-averagemuscle-averageweight-%s.target.gz" % (g, a, h)))
            for e in ("african", "asian", "caucasian"):
                L.append(("origine_%s_%s_%s" % (e, g, a), "macrodetails/%s-%s-%s.target.gz" % (e, g, a)))
    return L

VISAGE = [("nez_largeur", "nose/nose-scale-horiz-decr", "nose/nose-scale-horiz-incr"), ("nez_longueur", "nose/nose-scale-vert-decr", "nose/nose-scale-vert-incr"),
          ("nez_bosse", "nose/nose-hump-decr", "nose/nose-hump-incr"), ("nez_pointe", "nose/nose-point-down", "nose/nose-point-up"),
          ("menton_largeur", "chin/chin-width-decr", "chin/chin-width-incr"), ("menton_avance", "chin/chin-prominent-decr", "chin/chin-prominent-incr"),
          ("machoire", "chin/chin-bones-decr", "chin/chin-bones-incr"), ("sourcils_hauteur", "eyebrows/eyebrows-trans-down", "eyebrows/eyebrows-trans-up"),
          ("sourcils_angle", "eyebrows/eyebrows-angle-down", "eyebrows/eyebrows-angle-up"), ("tete_ronde", "head/head-fat-decr", "head/head-fat-incr"),
          ("tete_age", "head/head-age-decr", "head/head-age-incr")]

def bouche_cibles():
    out = []
    for nom, a, b in [("bouche_largeur", "mouth/mouth-scale-horiz-decr", "mouth/mouth-scale-horiz-incr"), ("levres_volume", "mouth/mouth-lowerlip-volume-decr", "mouth/mouth-lowerlip-volume-incr"),
                      ("joues_os", "cheek/l-cheek-bones-decr", "cheek/l-cheek-bones-incr")]:
        if os.path.exists(os.path.join(MPFB, "targets", a + ".target.gz")): out.append((nom, a, b))
    return out

# ------------------------------------------------------------------ construction
def construire():
    V, VT, faces = lire_obj(os.path.join(MPFB, "3dobjs/base.obj"))
    nV = len(V); print("sommets", nV, "faces", len(faces))
    groupes = {}
    for g, vi, ti in faces: groupes.setdefault(g, set()).update(vi)
    # matériaux : quelles parties on affiche
    parties = {"peau": ["body"], "yeux": ["helper-l-eye", "helper-r-eye"], "cils": [g for g in groupes if "eyelashes" in g],
               "bouche": ["helper-upper-teeth", "helper-lower-teeth", "helper-tongue"], "collant": ["helper-tights"]}
    # ---- formes de réglage
    formes = []
    for nom, rel in cibles_macro():
        p = os.path.join(MPFB, "targets", rel)
        if os.path.exists(p): formes.append((nom, lire_cible(p)))
        else: print("  cible absente :", rel)
    for nom, a, b in VISAGE + bouche_cibles():
        for suff, rel in (("_moins", a), ("_plus", b)):
            p = os.path.join(MPFB, "targets", rel + ".target.gz")
            if os.path.exists(p): formes.append((nom + suff, lire_cible(p)))
    D = np.zeros((len(formes), nV, 3), dtype=np.float32)
    for k, (nom, d) in enumerate(formes):
        for i, v in d.items(): D[k, i] = v
    print("formes", len(formes))
    # Les cibles universelles MakeHuman s'ajoutent à un maillage neutre (genre 0,5, âge 0,5…). Pour un personnage
    # « par défaut » : on applique le mélange moyen dans le maillage de base, puis les formes comme écarts à ce mélange.
    # (le mélange exact est recalculé à l'exécution par le script Godot — voir humain_reglable.gd)
    Vm = V * ECHELLE; Dm = D * ECHELLE
    sol = Vm[sorted(groupes['body']), 1].min(); Vm[:, 1] -= sol   # pieds au sol (y = 0)
    # ---- squelette cmu_mb
    rig = json.load(open(os.path.join(MPFB, "rigs/standard/rig.cmu_mb.json")))
    cube = lambda nom: sorted(groupes[nom])
    def point(spec):
        idx = cube(spec["cube_name"]) if spec["strategy"] == "CUBE" else spec["vertex_indices"]
        return idx
    os_noms = list(rig.keys())
    # ordre parent avant enfant
    ordre = []; reste = set(os_noms)
    while reste:
        for b in sorted(reste):
            p = rig[b]["parent"]
            if not p or p in ordre: ordre.append(b); reste.remove(b); break
    tete_idx = {b: point(rig[b]["head"]) for b in ordre}; queue_idx = {b: point(rig[b]["tail"]) for b in ordre}
    def pos(idx, verts): return verts[idx].mean(axis=0)
    tete = {b: pos(tete_idx[b], Vm) for b in ordre}; queue = {b: pos(queue_idx[b], Vm) for b in ordre}
    # ---- poids
    W = json.load(open(os.path.join(MPFB, "rigs/standard/weights.cmu_mb.json")))["weights"]
    vw = [[] for _ in range(nV)]
    for b, lst in W.items():
        if b not in ordre: continue
        bi = ordre.index(b)
        for vi, w in lst: vw[vi].append((w, bi))
    J = np.zeros((nV, 4), dtype=np.uint16); WW = np.zeros((nV, 4), dtype=np.float32)
    for i in range(nV):
        l = sorted(vw[i], reverse=True)[:4]
        if not l: l = [(1.0, ordre.index("Hips"))]
        s = sum(w for w, _ in l)
        for k, (w, bi) in enumerate(l): J[i, k] = bi; WW[i, k] = w / s
    # ---- vêtements : faces du corps dont tous les sommets dépendent surtout de certains os, décalées vers l'extérieur
    dominant = np.array([ordre[J[i, 0]] for i in range(nV)])
    nb = np.zeros((nV, 3))
    for grp, vi, ti in faces:
        if grp != "body": continue
        pts = Vm[vi]; n = np.cross(pts[1] - pts[0], pts[2] - pts[0])
        for a in vi: nb[a] += n
    nb /= np.maximum(1e-9, np.linalg.norm(nb, axis=1, keepdims=True))
    VETEMENTS = {
        "tunique": ({"Hips", "LowerBack", "Spine", "Spine1", "LeftShoulder", "RightShoulder", "LeftArm", "RightArm", "LHipJoint", "RHipJoint", "LeftUpLeg", "RightUpLeg", "Neck"}, 0.010),
        "pantalon": ({"LeftUpLeg", "RightUpLeg", "LeftLeg", "RightLeg", "LHipJoint", "RHipJoint", "Hips"}, 0.005),
        "bottes": ({"LeftFoot", "RightFoot", "LeftToeBase", "RightToeBase"}, 0.02),
        "gants": ({"LeftHand", "RightHand", "LeftFingerBase", "RightFingerBase", "LeftHandFinger1", "RightHandFinger1", "LThumb", "RThumb"}, 0.003),
        "manches": ({"LeftForeArm", "RightForeArm"}, 0.008),
        "cheveux": (set(), 0.007),
    }
    # bottes : on remonte jusqu'au mollet (sommets du bas de la jambe)
    cheville = {"LeftLeg": tete["LeftFoot"][1] + 0.16, "RightLeg": tete["RightFoot"][1] + 0.16}
    offs = {}
    for vn, (osset, ep) in VETEMENTS.items():
        sel = np.isin(dominant, list(osset))
        if vn == "bottes":
            for b, ymax in cheville.items(): sel |= (dominant == b) & (Vm[:, 1] < ymax)
        if vn == "pantalon":
            for b, ymax in cheville.items(): sel &= ~((dominant == b) & (Vm[:, 1] < ymax - 0.03))
        if vn == "cheveux":
            # cheveux courts : calotte du crâne et arrière de la tête (sommets du corps dominés par l'os Head)
            hy = tete["Head"][1]; hz = tete["Head"][2]
            sel = (dominant == "Head") & ((Vm[:, 1] > hy + 0.085) | ((Vm[:, 2] < hz - 0.035) & (Vm[:, 1] > hy - 0.01)))
        offs[vn] = (sel, ep)
    # ---- primitives (sommets dupliqués aux coutures d'UV)
    g = GLB()
    # ---- vêtements, coiffures, sourcils et cils CC0 (ajustés par rattachement aux triangles du corps)
    import tenues_cc0
    Va = V.copy()
    for gg in ("female", "male"):
        for rel, w in [("macrodetails/universal-%s-young-averagemuscle-averageweight.target.gz" % gg, 0.5)] + \
                      [("macrodetails/%s-%s-young.target.gz" % (e, gg), 0.5 / 3) for e in ("african", "asian", "caucasian")]:
            for i, v in lire_cible(os.path.join(MPFB, "targets", rel)).items(): Va[i] += w * np.array(v)
    Vavg = Va * ECHELLE; Vavg[:, 1] -= Vavg[sorted(groupes["body"]), 1].min()
    tenues, zones, zones_bits = tenues_cc0.ajouter(g, Vm, Vavg, Dm, formes, J, WW, ordre, sorted(groupes["body"]),
                                                   os.path.join(OUT, "tenues"), FLOAT, U16, U32)
    prims_out = []
    for vn in VETEMENTS: parties[vn] = ["body"]
    for mat_nom, gs in parties.items():
        gs = [x for x in gs if x in groupes]
        if not gs: continue
        selv, ep = offs.get(mat_nom, (None, 0.0))
        cle = {}; vidx = []; uvs = []; tris = []
        for grp, vi, ti in faces:
            if grp not in gs: continue
            if selv is not None:
                # une face appartient au vêtement si elle touche la zone (recouvrement aux bords, pas de trou)
                if mat_nom == "cheveux":
                    if not all(selv[a] for a in vi): continue
                elif not any(selv[a] for a in vi): continue
            ids = []
            for a, t in zip(vi, ti):
                k = (a, t)
                if k not in cle: cle[k] = len(vidx); vidx.append(a); uvs.append(VT[t] if t >= 0 else [0, 0])
                ids.append(cle[k])
            for k in range(1, len(ids) - 1): tris += [ids[0], ids[k], ids[k + 1]]   # quads → triangles
        vidx = np.array(vidx); P = (Vm[vidx] + nb[vidx] * ep).astype(np.float32)
        if mat_nom in ("bottes",):
            # bottes : on lisse la forme (plus d'orteils visibles)
            tri0 = np.array(tris, dtype=np.int64).reshape(-1, 3); voisins = [set() for _ in range(len(P))]
            for a, b, c in tri0: voisins[a] |= {b, c}; voisins[b] |= {a, c}; voisins[c] |= {a, b}
            for _ in range(12):
                Q = P.copy()
                for i, vs in enumerate(voisins):
                    if vs: Q[i] = P[i] * 0.5 + P[list(vs)].mean(axis=0) * 0.5
                P = Q.astype(np.float32)
        UV = np.array(uvs, dtype=np.float32); UV[:, 1] = 1.0 - UV[:, 1]
        T = np.array(tris, dtype=np.uint32)
        # normales lissées
        Nn = np.zeros_like(P); tri = T.reshape(-1, 3)
        fn = np.cross(P[tri[:, 1]] - P[tri[:, 0]], P[tri[:, 2]] - P[tri[:, 0]])
        for c in range(3): np.add.at(Nn, tri[:, c], fn)
        # soudure des normales aux coutures (même sommet d'origine)
        acc = np.zeros((nV, 3)); np.add.at(acc, vidx, Nn); Nn = acc[vidx]
        Nn /= np.maximum(1e-9, np.linalg.norm(Nn, axis=1, keepdims=True)); Nn = Nn.astype(np.float32)
        attrs = {"POSITION": g.acc(P, FLOAT, "VEC3", 34962, True), "NORMAL": g.acc(Nn, FLOAT, "VEC3", 34962), "TEXCOORD_0": g.acc(UV, FLOAT, "VEC2", 34962),
                 "JOINTS_0": g.acc(J[vidx], U16, "VEC4", 34962), "WEIGHTS_0": g.acc(WW[vidx], FLOAT, "VEC4", 34962)}
        if mat_nom == "peau":   # zones du corps (bits) : la peau cachée sous un vêtement est rentrée par le shader
            attrs["TEXCOORD_1"] = g.acc(np.stack([zones[vidx], np.zeros(len(vidx))], axis=1).astype(np.float32), FLOAT, "VEC2", 34962)
        targets = [{"POSITION": g.acc(Dm[k][vidx].astype(np.float32), FLOAT, "VEC3", 34962, True)} for k in range(len(formes))]
        g.j["materials"].append({"name": mat_nom, "pbrMetallicRoughness": {"baseColorFactor": [0.8, 0.65, 0.55, 1.0], "metallicFactor": 0.0, "roughnessFactor": 0.6},
                                 "doubleSided": mat_nom in ("cils", "cheveux")})
        prims_out.append({"attributes": attrs, "indices": g.acc(T, U32, "SCALAR", 34963), "material": len(g.j["materials"]) - 1, "targets": targets})
    i_corps = len(g.j["meshes"])
    g.j["meshes"].append({"name": "Humain", "primitives": prims_out, "weights": [0.0] * len(formes), "extras": {"targetNames": [f[0] for f in formes]}})
    # ---- nœuds : squelette (rotations de repos identité) + maillage
    noeud = {}
    for b in ordre:
        p = rig[b]["parent"]; t = tete[b] - (tete[p] if p else 0)
        noeud[b] = len(g.j["nodes"]); g.j["nodes"].append({"name": b, "translation": [float(x) for x in t]})
    for b in ordre:
        p = rig[b]["parent"]
        if p: g.j["nodes"][noeud[p]].setdefault("children", []).append(noeud[b])
    ibm = np.zeros((len(ordre), 16), dtype=np.float32)
    for i, b in enumerate(ordre):
        m = np.eye(4); m[:3, 3] = -tete[b]; ibm[i] = m.T.reshape(-1)   # colonnes
    g.j["skins"].append({"joints": [noeud[b] for b in ordre], "inverseBindMatrices": g.acc(ibm, FLOAT, "MAT4"), "skeleton": noeud["Hips"]})
    racine = len(g.j["nodes"]); g.j["nodes"].append({"name": "Humain", "children": [noeud["Hips"]] + list(range(racine + 1, racine + 2 + len(tenues)))})
    g.j["nodes"].append({"name": "Corps", "mesh": i_corps, "skin": 0})
    for t in tenues: g.j["nodes"].append({"name": t["id"], "mesh": t["mesh"], "skin": 0})
    g.j["scenes"][0]["nodes"] = [racine]
    # ---- animations (motion capture CMU)
    anims = [("marche", "002/02_01.bvh", None), ("course", "009/09_01.bvh", None),
             ("repos", "082/82_08.bvh", (10, 300)), ("garde", "002/02_07.bvh", (150, 300)), ("attaque", "002/02_07.bvh", (285, 375)), ("attaque2", "002/02_07.bvh", (1000, 1090))]
    taille_rig = tete["Head"][1]
    for nom, f, plage in anims:
        p = os.path.join(BVH, f)
        if not os.path.exists(p): print("  BVH absent :", f); continue
        animer(g, nom, p, plage, ordre, rig, tete, queue, noeud, taille_rig)
    os.makedirs(OUT, exist_ok=True)
    g.ecrire(os.path.join(OUT, "humain.glb"))
    # ---- méta : articulations pour recaler le squelette après réglage, et liste des formes
    meta = {"formes": [f[0] for f in formes], "os": ordre, "parent": {b: rig[b]["parent"] for b in ordre},
            "tete": {b: [int(i) for i in tete_idx[b]] for b in ordre}, "echelle": ECHELLE,
            "tenues": [{k: v for k, v in t.items() if k != "mesh"} for t in tenues], "zones": zones_bits}
    ids = sorted({i for b in ordre for i in tete_idx[b]})
    meta["articulations"] = {"indices": ids, "base": Vm[ids].round(5).tolist(),
                             "ecarts": {formes[k][0]: Dm[k][ids].round(5).tolist() for k in range(len(formes)) if np.abs(Dm[k][ids]).max() > 1e-6}}
    json.dump(meta, open(os.path.join(OUT, "humain_meta.json"), "w"), separators=(",", ":"))
    print("écrit", os.path.join(OUT, "humain.glb"), os.path.getsize(os.path.join(OUT, "humain.glb")) // 1024, "Ko")

def animer(g, nom, path, plage, ordre, rig, tete, queue, noeud, taille_rig):
    joints, liste, data, dt = lire_bvh(path)
    data = data[plage[0]:plage[1]] if plage else data[5:]   # la 1re image des fichiers convertis est une pose de référence (T)
    data = data[::2]; dt *= 2   # 60 i/s
    # repos BVH : directions des segments (vers le premier enfant ou le bout)
    def dir_bvh(b):
        j = joints[b]
        if j["enfants"]:
            enf = [joints[c]["offset"] for c in j["enfants"] if np.linalg.norm(joints[c]["offset"]) > 1e-6]
            if enf: return np.mean(enf, axis=0)
        return j.get("fin", np.array([0, 1, 0]))
    corr = {}
    for b in ordre:
        if b not in joints: continue
        d_rig = queue[b] - tete[b]; d_b = dir_bvh(b)
        corr[b] = arc(d_rig, d_b) if np.linalg.norm(d_b) > 1e-6 and np.linalg.norm(d_rig) > 1e-6 else np.eye(3)
    # hauteur des hanches BVH (pour l'échelle des déplacements)
    hanche_bvh = -min(sum_offsets(joints, "LeftToeBase")[1], 0) or 17.0
    k_pos = (tete["Hips"][1]) / max(1e-3, hanche_bvh)
    rot = {b: [] for b in ordre}; tr = []
    Y0 = None   # cap du premier instant ramené vers l'avant (+Z), pour que chaque clip regarde devant lui
    for fr in data:
        G = {}; c = 0
        for b in liste:
            ch = joints[b]["channels"]; vals = fr[c:c + len(ch)]; c += len(ch)
            R = np.eye(3); tpos = None
            for name, v in zip(ch, vals):
                if name.endswith("rotation"): R = R @ rot_axe(name[0], v)
            if b == "Hips": tpos = np.array([vals[ch.index("Xposition")], vals[ch.index("Yposition")], vals[ch.index("Zposition")]])
            p = joints[b]["parent"]; G[b] = (G[p] if p else np.eye(3)) @ R
            if not p:
                if Y0 is None:
                    f = G[b] @ np.array([0.0, 0.0, 1.0]); yaw = math.atan2(f[0], f[2]); print("  cap initial", nom, round(math.degrees(yaw)))
                    Y0 = rot_axe("Y", -math.degrees(yaw))
                G[b] = Y0 @ G[b]
            if tpos is not None: tr.append(tpos)
        Dw = {}
        for b in ordre:
            if b in G: Dw[b] = G[b] @ corr[b]
            else: Dw[b] = Dw[rig[b]["parent"]] if rig[b]["parent"] else np.eye(3)
        for b in ordre:
            p = rig[b]["parent"]; L = (Dw[p].T @ Dw[b]) if p else Dw[b]
            rot[b].append(quat(L))
    n = len(data); t = np.arange(n, dtype=np.float32) * dt
    tr = np.array(tr); tr = (tr - tr[0]) * k_pos; tr[:, 1] += 0; base = tete["Hips"]
    # la marche et la course restent sur place (le jeu déplace le personnage) : on retire l'avance horizontale
    tr[:, 0] = 0; tr[:, 2] = 0
    ti = g.acc(t, FLOAT, "SCALAR", minmax=True)
    samplers, channels = [], []
    for b in ordre:
        q = np.array(rot[b], dtype=np.float32)
        for i in range(1, len(q)):
            if np.dot(q[i], q[i - 1]) < 0: q[i] = -q[i]
        samplers.append({"input": ti, "output": g.acc(q, FLOAT, "VEC4"), "interpolation": "LINEAR"})
        channels.append({"sampler": len(samplers) - 1, "target": {"node": noeud[b], "path": "rotation"}})
    pos = (tr + base).astype(np.float32)
    samplers.append({"input": ti, "output": g.acc(pos, FLOAT, "VEC3"), "interpolation": "LINEAR"})
    channels.append({"sampler": len(samplers) - 1, "target": {"node": noeud["Hips"], "path": "translation"}})
    g.j["animations"].append({"name": nom, "samplers": samplers, "channels": channels})
    print("  animation", nom, n, "images")

def sum_offsets(joints, b):
    s = np.zeros(3)
    while b: s += joints[b]["offset"]; b = joints[b]["parent"]
    return s

if __name__ == "__main__":
    construire()
