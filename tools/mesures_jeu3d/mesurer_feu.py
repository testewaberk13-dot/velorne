#!/usr/bin/env python3
"""G-04 — Mesures réelles des 10 compétences Feu dans jeu3d gelé (commit 08c7b12).

Chaque scénario place le joueur et des mannequins immobiles (épinglés à leur place à chaque pas, recul enregistré
mais neutralisé), lance la compétence par le vrai chemin du jeu (castInnate / castGrimUlt, donc coût en mana et
recharge réels), puis fait avancer la simulation du jeu pas à pas (tick à 1/60 s) jusqu'à la fin des brûlures.
Le hasard du jeu (Math.random) est fixé par scénario pour que les mesures soient reproductibles.
Sortie : godot/data/mesures/feu_jeu3d.json (relu par les tests GUT de G-04).
"""
import asyncio, json, os, sys, tempfile
ICI = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(ICI, "..", "export_jeu3d"))
from export import extraire, servir, async_playwright, DEPOT
ARGS = ["--no-sandbox", "--use-gl=angle", "--use-angle=swiftshader", "--enable-unsafe-swiftshader"]
MAG, ATK = 40, 30
PX, PY = 238 * 32 + 16, 106 * 32  # grande clairière sans obstacle (tuiles 234–258 × 98–114)

SCENARIOS = [
  {"id": "F1_cible", "n": 1, "aim": 0, "dummies": [[120, 0], [140, 0], [165, 0], [120, 30], [120, -40]], "dur": 6},
  {"id": "F1_portee", "n": 1, "aim": 0, "dummies": [[330, 0], [450, 0]], "dur": 6},
  {"id": "F2", "n": 2, "aim": 0, "dummies": [[40, 0], [0, 50], [62, 0], [75, 0]], "dur": 6},
  {"id": "F3", "n": 3, "aim": 0, "dummies": [[60, 0], [150, 0], [250, 0], [300, 0], [335, 0], [150, 25]], "dur": 5.5},
  {"id": "F4", "n": 4, "aim": 0, "dummies": [[100, 0], [140, 0], [152, 0], [165, 0], [100, 30]], "dur": 10},
  {"id": "F5", "n": 5, "aim": 0, "dummies": [[120, 0], [180, 0], [195, 0], [120, 50], [220, 0], [120, -60]], "dur": 7},
  {"id": "F6", "n": 6, "aim": 0, "dummies": [[100, 0], [130, 0], [100, 40], [70, 0], [160, 30], [215, 0]], "dur": 7.5},
  {"id": "F7", "n": 7, "aim": 0, "dummies": [[80, 0], [160, 0], [230, 0], [260, 0], [160, 30], [230, 55]], "dur": 6},
  {"id": "F8", "n": 8, "aim": 0, "dummies": [[30, 0]], "dur": 13, "strikes": [[0.3, 0], [0.8, 0], [1.3, 0], [9.6, 0]]},
  {"id": "F9", "n": 9, "aim": 0, "rnd": 0.3, "dummies": [[30, 0], [50, 0], [5, 0]], "dur": 9,
   "strikes": [[0.3, 0], [0.8, 0], [7.5, 0]], "dodge": [2.0]},
  {"id": "F10", "n": 10, "aim": 0, "ult": True, "dummies": [[100, 0], [180, 0], [240, 0], [320, 0], [100, 100]], "dur": 8},
]

JS = r"""
async ([sc, MAG, ATK, PX, PY]) => {
  const R = sc.rnd === undefined ? 0.5 : sc.rnd;
  const P = G.player; G.paused = true;
  Math.random = () => R;
  P.magic = 'feu'; P.magic2 = null;
  if (!window.__patched) {
    window.__patched = true;
    const rs = refreshStats;
    window.refreshStats = refreshStats = function (Q) { rs(Q); const v = Q.buffs.volcan > G.t; Q.st8.mag = MAG * (v ? 1.2 : 1); Q.st8.atk = ATK * (v ? 1.25 : 1); Q.st8.crit = 0; Q.st8.procs = []; };
    window.equippedSel = (Q, id) => id === 's1' ? 'C' + window.__n : null;
    window.skillOpen = () => true;
    const de = damageEnemy;
    window.damageEnemy = damageEnemy = function (e, dmg, crit, kx, ky, kb, stun, el) {
      const hp0 = e.hp; de(e, dmg, crit, kx, ky, kb, stun, el);
      if (e.__i !== undefined) window.__log.push({ t: +(G.t - window.__t0).toFixed(4), e: e.__i, dmg: hp0 - e.hp, el: el || 'physique', kb: kb || 0, stun: stun || 0, src: window.__inUE ? 'brulure' : 'sort' });
    };
    const ue = updateEnemies;
    window.updateEnemies = updateEnemies = function (dt) { window.__inUE = true; try { ue(dt); } finally { window.__inUE = false; } };
  }
  window.__n = sc.n; window.__log = [];
  P.x = PX; P.y = PY; P.vx = P.vy = 0; P.buffs = {}; P.cd = {}; P.trans = null; P.dirty = true; refreshStats(P); P.dirty = false;
  P.mp = P.st8.maxmp; P.ult = sc.ult ? 100 : 0; P.state = 'idle'; P.iframes = 0;
  G.enemies = []; G.mfx = []; G.later = []; G.projs = []; G.slowT = 0; G.hitstop = 0;
  const dum = sc.dummies.map((d, i) => { const e = spawnEnemy('dummy', PX + d[0], PY + d[1]); e.def = Object.assign({}, e.def, { hp: 1e9, res: {}, spd: 0, dmg: 0, ai: 'static' }); e.hp = 1e9; e.maxhp = 1e9; e.__i = i; e.__p = [e.x, e.y]; e.aggro = true; return e; });
  const g = GRIMOIRE.feu[sc.n - 1]; let E = null; const oc = g.cast;
  g.cast = function (Q, e) { E = { t: e.t ? (e.t.__i === undefined ? null : e.t.__i) : null, tx: e.tx - PX, ty: e.ty - PY, a: e.a }; return oc.call(this, Q, e); };
  const mp0 = P.mp; window.__t0 = G.t;
  const mx = Math.cos(sc.aim), my = Math.sin(sc.aim);
  if (sc.ult) castGrimUlt(P, mx, my, 1); else castInnate(P, 's1', mx, my, 1, 's1');
  const cost = mp0 - P.mp, cd = P.cd.s1 || 0, ultAfter = P.ult;
  if (P.castFn) { const f = P.castFn; P.castFn = null; f(); }
  g.cast = oc;
  const st = dum.map(() => ({ burn: 0, slow: 0, root: 0, stun: 0, kbSum: 0 }));
  const steps = Math.round(sc.dur * 60); const strikes = (sc.strikes || []).slice(), dodges = (sc.dodge || []).slice();
  let tsim = 0;
  for (let i = 0; i < steps; i++) {
    while (strikes.length && tsim >= strikes[0][0]) { const s = strikes.shift(); window.__log.push({ t: +(G.t - window.__t0).toFixed(4), e: s[1], marker: 'frappe' }); strikeEnemy(P, dum[s[1]], 1.0, {}); }
    while (dodges.length && tsim >= dodges[0]) { dodges.shift(); P.dvx = 0; P.dvy = 0; volcanDodge(P); }
    if (P.dirty) { refreshStats(P); P.dirty = false; }
    tick(1 / 60); tsim += 1 / 60;
    P.x = PX; P.y = PY; P.vx = P.vy = 0; if (P.castFn) { const f = P.castFn; P.castFn = null; f(); }
    dum.forEach((e, k) => { st[k].burn = Math.max(st[k].burn, e.burn || 0); st[k].slow = Math.max(st[k].slow, e.slowT || 0); st[k].root = Math.max(st[k].root, e.rootT || 0); st[k].stun = Math.max(st[k].stun, e.stun || 0); st[k].kbSum += Math.hypot(e.kbx || 0, e.kby || 0); e.x = e.__p[0]; e.y = e.__p[1]; e.kbx = 0; e.kby = 0; e.dead = false; e.hp = 1e9; });
  }
  return { E, cost, cd, ultAfter, mag: MAG, atk: ATK, log: window.__log, status: st, buffs: Object.keys(P.buffs) };
}
"""

async def main():
    with tempfile.TemporaryDirectory() as tmp:
        extraire(tmp); port = servir(tmp)
        async with async_playwright() as p:
            b = await p.chromium.launch(executable_path="/usr/bin/google-chrome", args=ARGS)
            pg = await (await b.new_context(viewport={"width": 640, "height": 360})).new_page()
            errs = []; pg.on("pageerror", lambda e: errs.append(str(e)[:300]))
            await pg.goto(f"http://127.0.0.1:{port}/jeu3d.html")
            for _ in range(180):
                await pg.wait_for_timeout(1000)
                if await pg.evaluate("typeof G!=='undefined' && G.mode==='title'"): break
            await pg.evaluate("()=>{localStorage.removeItem('vel_td_save_v1'); startGame(defaultLook('humain','m'), null); G.paused=true;}")
            await pg.wait_for_timeout(1500)
            await pg.evaluate("()=>{ if (G.dlg) G.dlg=null; document.querySelectorAll('.ov.show,.panel.show').forEach(e=>e.classList.remove('show')); for(const k in (window.TIPS||{})) G.flags['tip_'+k]=1; G.paused=true; }")
            out = {"source_commit": "08c7b12", "unite": "pixels du jeu web (32 px = 1 m)", "mag": MAG, "atk": ATK,
                   "joueur_px": [PX, PY], "mannequin": "dummy (r = 13 px), épinglé, résistances nulles", "scenarios": []}
            for sc in SCENARIOS:
                r = await pg.evaluate(JS, [sc, MAG, ATK, PX, PY])
                tot = {}
                for ev in r["log"]:
                    if "dmg" in ev: tot.setdefault(ev["e"], {"sort": 0, "brulure": 0, "coups_sort": 0, "coups_brulure": 0}); k = ev["src"]; tot[ev["e"]][k] += ev["dmg"]; tot[ev["e"]]["coups_" + k] += 1
                out["scenarios"].append({**sc, "resultat": r, "totaux": {str(k): v for k, v in sorted(tot.items())}})
                print(sc["id"], "mana", r["cost"], "recharge", r["cd"], "E", r["E"], {k: (v["coups_sort"], v["sort"], v["coups_brulure"], v["brulure"]) for k, v in sorted(tot.items())})
            out["erreurs_page"] = errs
            await b.close()
    dest = os.path.join(DEPOT, "godot", "data", "mesures", "feu_jeu3d.json")
    json.dump(out, open(dest, "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    print("erreurs de page :", len(errs), errs[:3])

asyncio.run(main())
