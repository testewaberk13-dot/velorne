#!/usr/bin/env python3
"""P2-02 — Extrait de jeu3d gelé (08c7b12) les données de la zone de Brumeval pour la Phase 2.
Fichier séparé (godot/data/brumeval/brumeval.json) : les fichiers bruts de G-02 ne sont pas modifiés.
Contient la grille des sommets du terrain WORLD.V (terre / herbe / eau), absente de l'export G-02 où elle avait été
classée à tort en « état d'exécution » (c'est la carte du sol générée au démarrage, identique à chaque lancement).
Usage : python3 tools/export_jeu3d/export_brumeval.py
"""
import asyncio, json, os, sys, tempfile, hashlib
ICI = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, ICI)
from export import extraire, servir, ouvrir, async_playwright, DEPOT
import tables
ZONE = {"x0": 14, "y0": 22, "x1": 82, "y1": 75}   # tuiles : village (27–71 × 46–72) et ses abords

JS = r"""(Z) => {
  const W = MW + 1, out = {mw: MW, mh: MH, v: [], solid: []};
  for (let y = Z.y0; y <= Z.y1; y++) { const row = []; for (let x = Z.x0; x <= Z.x1; x++) row.push(WORLD.V[y * W + x]); out.v.push(row); }
  for (let y = Z.y0; y < Z.y1; y++) { const row = []; for (let x = Z.x0; x < Z.x1; x++) row.push(WORLD.solid[y * MW + x]); out.solid.push(row); }
  const inz = (px, py) => px >= Z.x0 * 32 && px < Z.x1 * 32 && py >= Z.y0 * 32 && py < Z.y1 * 32;
  out.props = WORLD.props.filter(p => inz(p.x, p.y)).map(p => ({type: p.type, x: p.x, y: p.y, box: p.box || null, r: p.def && p.def.r || null, col: p.def && p.def.col || null}));
  out.npcs = WORLD.npcs.filter(n => inz(n.x, n.y)).map(n => ({name: n.name, role: n.role, x: n.x, y: n.y, look: n.look, style: n.style || null}));
  out.spawns = WORLD.spawns.filter(s => inz(s.x, s.y));
  out.places = (typeof PLACES !== 'undefined' ? PLACES : []).map(p => Object.assign({}, p, PLACE[p.id] ? {px: PLACE[p.id].x, py: PLACE[p.id].y} : {})).filter(p => p.px !== undefined && inz(p.px, p.py));
  out.village_bounds = VILLAGE_BOUNDS; out.ritual_site = RITUAL_SITE;
  out.archmage = ARCHMAGE;
  out.masters = {epee: MASTERS.epee};
  out.chests = WORLD.chests.filter(c => inz(c.x, c.y));
  return out;
}"""

async def main():
    with tempfile.TemporaryDirectory() as tmp:
        extraire(tmp); port = servir(tmp)
        async with async_playwright() as p:
            b, pg, errs = await ouvrir(p, "/usr/bin/google-chrome", port)
            d = await pg.evaluate(JS, ZONE)
            d2 = await pg.evaluate(JS, ZONE)   # reproductibilité dans la même page
            await b.close()
    assert json.dumps(d) == json.dumps(d2)
    d = {"source": "jeu3d.html", "source_commit": tables.SOURCE_COMMIT, "unite": "tuiles (1 tuile = 32 px = 1 m) ; positions en pixels du jeu web",
         "zone_tuiles": ZONE, "terrain_codes": {"0": "terre (chemins, place)", "1": "herbe", "2": "eau"}, **d}
    dest = os.path.join(DEPOT, "godot/data/brumeval/brumeval.json")
    txt = json.dumps(d, ensure_ascii=False, indent=1)
    open(dest, "w", encoding="utf-8").write(txt + "\n")
    print("brumeval.json :", len(txt), "octets ; props", len(d["props"]), "; PNJ", len(d["npcs"]), "; apparitions", len(d["spawns"]), "; lieux", len(d["places"]), "; coffres", len(d["chests"]), "; sha256", hashlib.sha256(txt.encode()).hexdigest()[:12])

asyncio.run(main())
