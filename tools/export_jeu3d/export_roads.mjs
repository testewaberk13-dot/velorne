// P3 : routes et chemins du jeu (appels path([[x, y], ...], largeur) de js/world.js, world2.js, south.js, row2-5.js).
// Lecture seule du code de jeu3d ; écrit godot/data/monde/roads.json (coordonnées en mètres du monde = cases).
import fs from 'fs';
const SRC = process.argv[2] || '/home/claude/perf_main', OUT = process.argv[3] || 'godot/data/monde/roads.json';
const files = ['world.js', 'world2.js', 'south.js', 'row2.js', 'row3.js', 'row4.js', 'row5.js'];
const roads = [];
for (const f of files) {
  const lines = fs.readFileSync(`${SRC}/js/${f}`, 'utf8').split('\n');
  lines.forEach((ln, i) => {
    const re = /\bpath\((\[\[[^;]*?\]\])\s*,\s*([0-9.]+)\)/g; let m;
    while ((m = re.exec(ln))) {
      const pts = JSON.parse(m[1]); const after = ln.slice(m.index); const c = after.match(/\/\/\s*(.*)$/);
      roads.push({ id: `${f.replace('.js', '')}_${i + 1}_${roads.length}`, src: `js/${f}:${i + 1}`, label: c ? c[1].trim() : '', w: +m[2], pts });
    }
  });
}
// Village pilote (v4) : dans son rectangle (inLocal), jeu3d affiche le terrain du village pilote et ses propres chemins
// (ROADS de assets/demo/v4/core.js, en coordonnées locales, monde = local + (48, 58)). Les chemins du monde y sont
// donc coupés, et ceux du village pilote coupés au bord du rectangle.
const OX = 48, OZ = 58;
const inLocal = (x, z) => x > -44 && x < 37 && z > -44 && z < 14 && !(x > 16 && z < -12) && !(x < -17 && z < -33);
const core = fs.readFileSync(`${SRC}/assets/demo/v4/core.js`, 'utf8');
const block = core.slice(core.indexOf('export const ROADS = ['), core.indexOf('];', core.indexOf('export const ROADS = [')));
const v4roads = [];
block.split('\n').forEach((ln, i) => { const m = ln.match(/^\s*(\[\[.*\]\])\s*,?\s*(?:\/\/\s*(.*))?$/); if (m) v4roads.push({ pts: JSON.parse(m[1]), label: (m[2] || '').trim(), i }); });
function clip(pts, keep) { // morceaux d'une polyligne (densifiée à 0,5 m) où keep(x, y) est vrai, simplifiés tous les ~2 m
  const runs = []; let cur = null;
  for (let k = 0; k < pts.length - 1; k++) {
    const [x0, y0] = pts[k], [x1, y1] = pts[k + 1]; const n = Math.max(1, Math.ceil(Math.hypot(x1 - x0, y1 - y0) / 0.5));
    for (let s = (k === 0 ? 0 : 1); s <= n; s++) {
      const x = x0 + (x1 - x0) * s / n, y = y0 + (y1 - y0) * s / n;
      if (keep(x, y)) { if (!cur) { cur = []; runs.push(cur); } if (!cur.length || Math.hypot(x - cur[cur.length - 1][0], y - cur[cur.length - 1][1]) >= 2 || s === n) cur.push([+x.toFixed(2), +y.toFixed(2)]); }
      else cur = null;
    }
  }
  return runs.filter(r => r.length >= 2);
}
const out = [];
for (const r of roads) clip(r.pts, (x, y) => !inLocal(x - OX, y - OZ)).forEach((pts, k) => out.push({ ...r, id: r.id + (k ? '_' + k : ''), pts, layer: 'monde' }));
for (const r of v4roads) clip(r.pts.map(([x, z]) => [x + OX, z + OZ]), (x, y) => inLocal(x - OX, y - OZ)).forEach((pts, k) => out.push({ id: `v4_${r.i}_${k}`, src: `assets/demo/v4/core.js ROADS[${v4roads.indexOf(r)}]`, label: r.label, w: 1.6, pts, layer: 'village_pilote' }));
roads.length = 0; roads.push(...out);
fs.writeFileSync(OUT, JSON.stringify({ source: 'path() de js/*.js et ROADS de assets/demo/v4/core.js (jeu3d, lecture seule)', count: roads.length, roads }, null, 1));
console.log(roads.length, 'routes ;', roads.reduce((a, r) => a + r.pts.length, 0), 'points');
