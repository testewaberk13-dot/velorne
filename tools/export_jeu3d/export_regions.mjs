// Export de l'architecture du monde de jeu3d (LECTURE SEULE), lue dans jeu3d.html en cours d'exécution :
// régions (WORLD.zones), murs entre régions et porte de la Citadelle (REGION_WALLS, GATE), destinations de voyage
// (TRAVEL), zones sûres (SAFE_ZONES), boss par région (WORLD.spawns de type boss), passages entre régions (déduits
// des murs : trous dans les frontières), graphe des connexions. Coordonnées : cases = mètres du monde.
// Usage : node export_regions.mjs <url> <fichier_sortie>
import puppeteer from 'puppeteer-core';
import fs from 'fs';
const [base, outFile] = process.argv.slice(2);
const b = await puppeteer.launch({ executablePath: '/usr/bin/google-chrome', headless: 'new', protocolTimeout: 600000, args: ['--no-sandbox', '--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader'] });
const p = await b.newPage();
await p.goto(base + '/jeu3d.html', { waitUntil: 'load', timeout: 180000 }); await new Promise(r => setTimeout(r, 15000));
const data = await p.evaluate(() => {
  const zones = WORLD.zones.map((z, i) => ({ idx: i, id: z.id, name: z.name, x0: z.x0, y0: z.y0, x1: z.x1, y1: z.y1, music: z.music || null, dark: z.dark || 0 }));
  const bosses = WORLD.spawns.filter(s => s.kind && ENEMIES[s.kind] && (ENEMIES[s.kind].boss || s.kind.startsWith('boss_'))).map(s => ({ kind: s.kind, name: ENEMIES[s.kind].name, x: s.x / 32, y: s.y / 32, lvl: ENEMIES[s.kind].lvl || null }));
  // grandes régions (grille 96 × 72) : les 21 régions du plan + sous-zones (village, clairière, cimetière, camp)
  const big = zones.filter(z => (z.x1 - z.x0) === 96 && (z.y1 - z.y0) === 72);
  // passages : sur chaque frontière entre deux grandes régions voisines, les intervalles non couverts par un mur
  const blocked = (x, y) => REGION_WALLS.some(r => x > r[0] && x < r[2] && y > r[1] && y < r[3]);
  const passages = [];
  for (const A of big) for (const B of big) {
    if (A === B) continue;
    if (A.x1 === B.x0 && A.y0 === B.y0) { let s = null; for (let y = A.y0; y <= A.y1; y++) { const free = y < A.y1 && !blocked(A.x1, y + 0.5); if (free && s === null) s = y; if (!free && s !== null) { passages.push({ a: A.id, b: B.id, axis: 'x', at: A.x1, from: s, to: y, gate: GATE[0] < A.x1 && GATE[2] > A.x1 && GATE[1] < y && GATE[3] > s }); s = null; } } }
    if (A.y1 === B.y0 && A.x0 === B.x0) { let s = null; for (let x = A.x0; x <= A.x1; x++) { const free = x < A.x1 && !blocked(x + 0.5, A.y1); if (free && s === null) s = x; if (!free && s !== null) { passages.push({ a: A.id, b: B.id, axis: 'y', at: A.y1, from: s, to: x, gate: false }); s = null; } } }
  }
  return { source: 'jeu3d.html (sprint1/v2.1) en cours d\'exécution', map: { w: MW, h: MH }, zones, regions: big.map(z => z.id), walls: REGION_WALLS, gate: GATE,
    travel: TRAVEL.map(t => ({ id: t.id, name: t.n, x: t.x, y: t.y })), safe_zones: SAFE_ZONES.map(s => Object.assign({}, s)), bosses, passages };
});
fs.writeFileSync(outFile, JSON.stringify(data, null, 1));
console.log('zones', data.zones.length, 'régions', data.regions.length, 'murs', data.walls.length, 'destinations', data.travel.length, 'zones sûres', data.safe_zones.length, 'boss', data.bosses.length, 'passages', data.passages.length);
await b.close();
