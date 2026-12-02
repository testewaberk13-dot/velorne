"""Vêtements, coiffures, sourcils et cils CC0 ajustés au corps MakeHuman du jeu.

Source : les fichiers générés du dépôt kblood/CharacterCreator (dossier output/, CC0-1.0 : assets du pack système
MakeHuman CC0). On n'utilise PAS le code de ce dépôt (GPL) : seulement ses fichiers .glb générés, sous CC0.

Méthode (celle des « proxies » MakeHuman) : chaque sommet d'un vêtement est rattaché au triangle le plus proche du
corps (coordonnées barycentriques + décalage). Le vêtement suit donc toutes les formes de réglage (genre, âge,
muscles, taille…) et les poids du squelette du corps.
"""
import json, os, shutil, struct
import numpy as np
from scipy.spatial import cKDTree

CC_OUT = os.environ.get("CC_OUT", "/tmp/ext/CharacterCreator/output")

# id → (fichier, type, os autorisés pour l'accroche : None = tout le corps)
TETE = {"Head", "Neck", "Neck1"}
ELEMENTS = [
    ("sourcils", "base_body.glb#Eyebrows", "visage", TETE), ("cils", "base_body.glb#Eyelashes", "visage", TETE),
] + [("cheveux_" + h, "hair_%s.glb" % h, "cheveux", TETE) for h in ("short02", "short04", "bob01", "bob02", "long01", "ponytail01", "braid01", "afro01")] \
  + [("habit_" + c, "clothing_%s.glb" % c, "habit", None) for c in ("shirt", "tshirt", "hoodie", "jacket", "trenchcoat", "dress", "jeans", "skirt", "shorts", "boots", "shoes", "briefs", "panties", "bra")]


def _charger(p):
    b = open(p, "rb").read(); l = struct.unpack("<I", b[12:16])[0]
    return json.loads(b[20:20 + l]), b[20 + l + 8:]


def _acc(d, bn, i):
    a = d["accessors"][i]; bv = d["bufferViews"][a["bufferView"]]
    n = {"SCALAR": 1, "VEC2": 2, "VEC3": 3, "VEC4": 4}[a["type"]]
    dt = {5126: np.float32, 5123: np.uint16, 5125: np.uint32, 5121: np.uint8}[a["componentType"]]
    off = bv.get("byteOffset", 0) + a.get("byteOffset", 0)
    st = bv.get("byteStride")
    if st and st != n * np.dtype(dt).itemsize:
        raw = np.frombuffer(bn, dtype=np.uint8, count=st * a["count"], offset=off).reshape(a["count"], st)
        return np.ascontiguousarray(raw[:, :n * np.dtype(dt).itemsize]).view(dt).reshape(a["count"], n).copy()
    return np.frombuffer(bn, dtype=dt, count=a["count"] * n, offset=off).reshape(a["count"], n).copy()


def _image(d, bn, idx_tex, dest_base):
    t = d["textures"][idx_tex]; im = d["images"][t["source"]]; bv = d["bufferViews"][im["bufferView"]]
    ext = ".png" if im.get("mimeType") == "image/png" else ".jpg"
    data = bn[bv.get("byteOffset", 0): bv.get("byteOffset", 0) + bv["byteLength"]]
    open(dest_base + ext, "wb").write(data)
    return os.path.basename(dest_base + ext)


def _point_triangle(p, a, b, c):
    """Point le plus proche de p sur le triangle abc (Ericson) → (point, barycentriques)."""
    ab, ac, ap = b - a, c - a, p - a
    d1, d2 = ab @ ap, ac @ ap
    if d1 <= 0 and d2 <= 0: return a, (1, 0, 0)
    bp = p - b; d3, d4 = ab @ bp, ac @ bp
    if d3 >= 0 and d4 <= d3: return b, (0, 1, 0)
    vc = d1 * d4 - d3 * d2
    if vc <= 0 and d1 >= 0 and d3 <= 0:
        v = d1 / (d1 - d3); return a + v * ab, (1 - v, v, 0)
    cp = p - c; d5, d6 = ab @ cp, ac @ cp
    if d6 >= 0 and d5 <= d6: return c, (0, 0, 1)
    vb = d5 * d2 - d1 * d6
    if vb <= 0 and d2 >= 0 and d6 <= 0:
        w = d2 / (d2 - d6); return a + w * ac, (1 - w, 0, w)
    va = d3 * d6 - d5 * d4
    if va <= 0 and (d4 - d3) >= 0 and (d5 - d6) >= 0:
        w = (d4 - d3) / ((d4 - d3) + (d5 - d6)); return b + w * (c - b), (0, 1 - w, w)
    den = 1.0 / (va + vb + vc); v = vb * den; w = vc * den
    return a + ab * v + ac * w, (1 - v - w, v, w)


def ajouter(g, Vm, Vavg, Dm, formes, J, WW, ordre, corps_idx, sortie_tex, FLOAT, U16, U32):
    """Ajoute à la scène glTF `g` un maillage par élément (même peau/squelette que le corps).
    Vm : corps neutre (m, pieds au sol) ; Vavg : corps au mélange MakeHuman par défaut (même repère que les fichiers CC).
    Retourne (liste de métadonnées, zones du corps par sommet)."""
    os.makedirs(sortie_tex, exist_ok=True)
    dbase, bbase = _charger(os.path.join(CC_OUT, "base_body.glb"))
    pb = dbase["meshes"][0]["primitives"][0]
    P = _acc(dbase, bbase, pb["attributes"]["POSITION"])
    T = _acc(dbase, bbase, pb["indices"]).reshape(-1, 3).astype(np.int64)
    zones_cc = _acc(dbase, bbase, pb["attributes"]["_CCZONE"]).reshape(-1) if "_CCZONE" in pb["attributes"] else None
    # correspondance sommets du corps CC → sommets MakeHuman (même maillage, écart < 1 mm)
    dist, m = cKDTree(Vavg[corps_idx]).query(P); m = np.array(corps_idx)[m]
    print("  corps CC → MakeHuman : écart moyen %.2f mm, max %.2f mm" % (dist.mean() * 1000, dist.max() * 1000))
    # zones du corps (pour cacher la peau sous les vêtements) : chaque sommet MakeHuman prend la zone du sommet CC le plus proche
    nV = len(Vm); zones = np.zeros(nV, dtype=np.float32)
    if zones_cc is not None:
        dz, iz = cKDTree(P).query(Vavg[corps_idx]); zones[corps_idx] = zones_cc[iz]
    dominant = np.array([ordre[J[i, 0]] for i in range(nV)])
    catalogue = {it["id"]: it for it in json.load(open(os.path.join(CC_OUT, "clothing.json")))["items"]}
    sorties = []
    for nom, fichier, genre, os_ok in ELEMENTS:
        f, _, sous = fichier.partition("#")
        chemin = os.path.join(CC_OUT, f)
        if not os.path.exists(chemin): print("  absent :", f); continue
        d, bn = _charger(chemin)
        me = next(x for x in d["meshes"] if not sous or x["name"] == sous)
        pr = me["primitives"][0]
        Q = _acc(d, bn, pr["attributes"]["POSITION"]).astype(np.float64)
        UV = _acc(d, bn, pr["attributes"]["TEXCOORD_0"]).astype(np.float32)
        I = _acc(d, bn, pr["indices"]).reshape(-1).astype(np.uint32)
        # triangles candidats (zone autorisée)
        tris = T
        if os_ok:
            ok = np.isin(dominant[m[T]], list(os_ok)).all(axis=1); tris = T[ok]
        cent = P[tris].mean(axis=1); arbre = cKDTree(cent)
        _, cand = arbre.query(Q, k=min(24, len(tris)))
        bary = np.zeros((len(Q), 3)); sv = np.zeros((len(Q), 3), dtype=np.int64); off = np.zeros((len(Q), 3))
        for i, q in enumerate(Q):
            best = None
            for c in cand[i]:
                a, b_, c_ = P[tris[c]]
                pt, w = _point_triangle(q, a, b_, c_)
                dd = np.sum((q - pt) ** 2)
                if best is None or dd < best[0]: best = (dd, c, w, pt)
            _, c, w, pt = best
            bary[i] = w; sv[i] = m[tris[c]]
            off[i] = q - (w[0] * Vavg[sv[i, 0]] + w[1] * Vavg[sv[i, 1]] + w[2] * Vavg[sv[i, 2]])
        pos = (bary[:, :, None] * Vm[sv]).sum(axis=1) + off
        # formes : même mélange que le corps ; on ne garde que celles qui déplacent l'élément
        Dq = np.einsum("vk,fvkc->fvc", bary, Dm[:, sv, :])
        garde = [k for k in range(len(formes)) if np.abs(Dq[k]).max() > 2e-4]
        # poids du squelette interpolés
        acc_w = np.zeros((len(Q), len(ordre)))
        for k in range(3):
            for s in range(4): np.add.at(acc_w, (np.arange(len(Q)), J[sv[:, k], s]), bary[:, k] * WW[sv[:, k], s])
        top = np.argsort(-acc_w, axis=1)[:, :4]; tw = np.take_along_axis(acc_w, top, axis=1)
        tw /= np.maximum(1e-9, tw.sum(axis=1, keepdims=True))
        # normales
        tri = I.reshape(-1, 3); Pn = pos.astype(np.float32); N = np.zeros_like(Pn)
        fn = np.cross(Pn[tri[:, 1]] - Pn[tri[:, 0]], Pn[tri[:, 2]] - Pn[tri[:, 0]])
        for c in range(3): np.add.at(N, tri[:, c], fn)
        N /= np.maximum(1e-9, np.linalg.norm(N, axis=1, keepdims=True))
        attrs = {"POSITION": g.acc(Pn, FLOAT, "VEC3", 34962, True), "NORMAL": g.acc(N.astype(np.float32), FLOAT, "VEC3", 34962),
                 "TEXCOORD_0": g.acc(UV, FLOAT, "VEC2", 34962), "JOINTS_0": g.acc(top.astype(np.uint16), U16, "VEC4", 34962),
                 "WEIGHTS_0": g.acc(tw.astype(np.float32), FLOAT, "VEC4", 34962)}
        targets = [{"POSITION": g.acc(Dq[k].astype(np.float32), FLOAT, "VEC3", 34962, True)} for k in garde]
        # textures
        mat = d["materials"][pr["material"]]; pbr = mat.get("pbrMetallicRoughness", {})
        tex = {}
        if "baseColorTexture" in pbr: tex["couleur"] = _image(d, bn, pbr["baseColorTexture"]["index"], os.path.join(sortie_tex, nom + "_couleur"))
        if "normalTexture" in mat: tex["normale"] = _image(d, bn, mat["normalTexture"]["index"], os.path.join(sortie_tex, nom + "_normale"))
        teinte = mat.get("extras", {}).get("tint", {})
        g.j["materials"].append({"name": nom, "pbrMetallicRoughness": {"baseColorFactor": [1, 1, 1, 1], "metallicFactor": 0.0, "roughnessFactor": 0.8},
                                 "doubleSided": True})
        g.j["meshes"].append({"name": nom, "primitives": [{"attributes": attrs, "indices": g.acc(I, U32, "SCALAR", 34963),
                                                             "material": len(g.j["materials"]) - 1, "targets": targets}],
                              "weights": [0.0] * len(garde), "extras": {"targetNames": [formes[k][0] for k in garde]}})
        it = catalogue.get(nom.replace("habit_", ""), {})
        sorties.append({"id": nom, "genre": genre, "mesh": len(g.j["meshes"]) - 1, "textures": tex, "alpha": mat.get("alphaMode") == "MASK",
                        "teinte_defaut": teinte.get("default"), "gain": teinte.get("gain", 1.0), "cache_zones": it.get("hidesBodyZones", []),
                        "emplacement": it.get("slot"), "occupe": it.get("occupies", []), "conflits": it.get("conflicts", []), "sommets": len(Q), "formes": len(garde)})
        print("  %-20s %5d sommets, %3d formes, décalage moyen %.1f mm" % (nom, len(Q), len(garde), np.linalg.norm(off, axis=1).mean() * 1000))
    # textures du corps (peau CC0 normalisée en gris, à teinter) et licences
    pm = dbase["materials"][pb["material"]]
    if "baseColorTexture" in pm.get("pbrMetallicRoughness", {}): _image(dbase, bbase, pm["pbrMetallicRoughness"]["baseColorTexture"]["index"], os.path.join(sortie_tex, "peau_couleur"))
    if "normalTexture" in pm: _image(dbase, bbase, pm["normalTexture"]["index"], os.path.join(sortie_tex, "peau_normale"))
    for f in ("asset_licenses.json",):
        if os.path.exists(os.path.join(CC_OUT, f)): shutil.copy(os.path.join(CC_OUT, f), os.path.join(sortie_tex, "LICENCES_ASSETS_CC0.json"))
    zones_bits = json.load(open(os.path.join(CC_OUT, "clothing.json")))["bodyZones"]
    return sorties, zones, zones_bits
