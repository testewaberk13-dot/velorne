#!/usr/bin/env python3
"""G-02 — Export des données brutes de jeu3d.html gelé vers godot/data/brut/*.json.

Usage : python3 tools/export_jeu3d/export.py [--chrome /usr/bin/google-chrome]
Le script extrait jeu3d au commit gelé (git archive), l'ouvre dans Chrome sans écran, attend l'écran titre
(aucune partie lancée, donc aucune donnée modifiée par le jeu) et sérialise les tables listées dans tables.py.
"""
import argparse, asyncio, functools, hashlib, http.server, json, os, re, subprocess, sys, tempfile, threading, datetime
from playwright.async_api import async_playwright
ICI = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, ICI)
import tables
DEPOT = os.path.abspath(os.path.join(ICI, "..", ".."))
SORTIE = os.path.join(DEPOT, "godot", "data", "brut")
ARGS = ["--no-sandbox", "--use-gl=angle", "--use-angle=swiftshader", "--enable-unsafe-swiftshader"]

class Q(http.server.SimpleHTTPRequestHandler):
    def log_message(self, *a): pass

def extraire(dest):
    arch = subprocess.run(["git", "-C", DEPOT, "archive", tables.SOURCE_COMMIT], check=True, capture_output=True).stdout
    subprocess.run(["tar", "-x", "-C", dest], input=arch, check=True)

def servir(racine):
    srv = http.server.ThreadingHTTPServer(("127.0.0.1", 0), functools.partial(Q, directory=racine))
    threading.Thread(target=srv.serve_forever, daemon=True).start()
    return srv.server_address[1]

async def ouvrir(p, chrome, port):
    b = await p.chromium.launch(executable_path=chrome, args=ARGS)
    pg = await (await b.new_context(viewport={"width": 640, "height": 360})).new_page()
    errs = []
    pg.on("pageerror", lambda e: errs.append(str(e)[:300]))
    await pg.goto(f"http://127.0.0.1:{port}/jeu3d.html")
    for _ in range(180):
        await pg.wait_for_timeout(1000)
        if await pg.evaluate("typeof G!=='undefined' && G.mode==='title' && typeof WORLD!=='undefined' && WORLD.npcs && WORLD.npcs.length>0"):
            break
    else:
        raise SystemExit("jeu3d n'a pas atteint l'écran titre")
    await pg.add_script_tag(path=os.path.join(ICI, "serial.js"))
    return b, pg, errs

def noms_globaux(racine):
    noms = set()
    html = open(os.path.join(racine, "jeu3d.html"), encoding="utf-8").read()
    for src in re.findall(r'<script[^>]*src="([^"]+)"', html):
        f = os.path.join(racine, src.split("?")[0])
        if os.path.exists(f):
            noms |= set(re.findall(r"^(?:const|let|var) ([A-Z][A-Z0-9_]{2,})\s*=", open(f, encoding="utf-8").read(), re.M))
    return sorted(noms)

async def main():
    ap = argparse.ArgumentParser(); ap.add_argument("--chrome", default="/usr/bin/google-chrome"); a = ap.parse_args()
    os.makedirs(SORTIE, exist_ok=True)
    with tempfile.TemporaryDirectory() as tmp:
        extraire(tmp)
        port = servir(tmp)
        globaux = noms_globaux(tmp)
        async with async_playwright() as p:
            b, pg, errs = await ouvrir(p, a.chrome, port)
            # 1. Couverture : toute table globale du jeu est exportée ou classée « non exportée » avec une raison.
            exportes = {n for l in tables.FICHIERS.values() for n in l}
            non_exp = {n for l in tables.NON_EXPORTEES.values() for n in l}
            types = await pg.evaluate("""(ns)=>{const o={};for(const n of ns){try{const v=eval(n);o[n]=Array.isArray(v)?'array':typeof v}catch(e){o[n]='absent'}}
                o['WORLD.*']=Object.keys(WORLD);return o}""", globaux)
            cles_world = ["WORLD." + k for k in types.pop("WORLD.*")]
            oublis = [n for n in globaux + cles_world if n != "WORLD" and types.get(n, "object") in ("object", "array", "function")
                      and n not in exportes and n not in non_exp]
            if oublis:
                raise SystemExit("Tables ni exportées ni classées : " + ", ".join(oublis))
            # 2. Export, fichier par fichier.
            manifeste = {"source": "jeu3d.html", "source_commit": tables.SOURCE_COMMIT,
                         "date_export": datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ"),
                         "navigateur": b.version, "format": "JSON UTF-8 ; balises : __fn__ (code source d'une fonction), "
                         "__typed__ + b64 (tableau typé), __num__ (Infinity/NaN), __undef__, __hole__, __cycle__",
                         "fichiers": {}, "non_exportees": tables.NON_EXPORTEES, "erreurs_page": []}
            for fichier, noms in tables.FICHIERS.items():
                contenu, info = {}, {}
                for n in noms:
                    r = await pg.evaluate("(n)=>{let v;try{v=eval(n)}catch(e){return null} return window.__velSer(v)}", n)
                    if r is None:
                        raise SystemExit(f"Table absente : {n}")
                    v = r["value"]
                    contenu[n] = v
                    info[n] = {"nombre": len(v) if isinstance(v, (list, dict)) and "__typed__" not in v else None, **r["stats"]}
                chemin = os.path.join(SORTIE, fichier + ".json")
                with open(chemin, "w", encoding="utf-8") as f:
                    if fichier == "monde":
                        json.dump(contenu, f, ensure_ascii=False, separators=(",", ":"))
                    else:
                        json.dump(contenu, f, ensure_ascii=False, indent=1)
                    f.write("\n")
                octets = open(chemin, "rb").read()
                manifeste["fichiers"][fichier + ".json"] = {"sha256": hashlib.sha256(octets).hexdigest(), "octets": len(octets), "tables": info}
            manifeste["erreurs_page"] = errs
            await b.close()
    with open(os.path.join(SORTIE, "manifeste.json"), "w", encoding="utf-8") as f:
        json.dump(manifeste, f, ensure_ascii=False, indent=1); f.write("\n")
    for k, v in manifeste["fichiers"].items():
        print(f"{k:20s} {v['octets']:>10,d} octets  {len(v['tables'])} tables")
    print("erreurs de page :", len(errs))

if __name__ == "__main__":
    asyncio.run(main())
