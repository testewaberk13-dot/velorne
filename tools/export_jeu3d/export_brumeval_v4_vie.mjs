// Export de la « vie » de Brumeval (B-03 / B-04) depuis jeu3d (LECTURE SEULE) :
//  - planches de sprites 8 directions des habitants (build8 de assets/demo/v4/life.js, rendues dans Chrome) ;
//  - grille de déplacement des habitants (GRID de life.js : blocked + pentes) ;
//  - définitions des 8 habitants et routines horaires (NPC_DEFS et PATROL de js3d/brumevalLife.js, lues dans le code) ;
//  - fusion habitants du jeu ↔ habitants du village pilote (MERGE).
// Usage : node export_brumeval_v4_vie.mjs <url> <dossier_sortie> <chemin js3d/brumevalLife.js>
import puppeteer from 'puppeteer-core';
import fs from 'fs';
const [base, outDir, lifePath] = process.argv.slice(2);
fs.mkdirSync(outDir, { recursive: true });
// définitions lues dans le code du jeu (évaluées telles quelles)
const src = fs.readFileSync(lifePath, 'utf8');
const grab = (start, end) => { const i = src.indexOf(start); const j = src.indexOf(end, i); return src.slice(i, j + end.length); };
const patrolSrc = grab('const PATROL = [', '];'), defsSrc = grab('const NPC_DEFS = [', '\n];'), mergeSrc = grab('const MERGE = {', '};');
const life = new Function(`${patrolSrc}\n${defsSrc}\n${mergeSrc}\nreturn { PATROL, NPC_DEFS, MERGE };`)();
const sheetsList = JSON.parse(src.match(/loadSheets\((\[[^\]]+\])\)/)[1].replace(/'/g, '"'));
// apparences des PNJ du jeu présents dans l'introduction (champ look des PNJ de jeu3d : npc_elder, npc_archmage, npc_m_epee…)
for (const n of ['npc_archmage_walk', 'npc_mage_walk', 'npc_m_epee_walk', 'npc_m_epee_slash', 'npc_m_arc_walk']) if (!sheetsList.includes(n)) sheetsList.push(n);
const b = await puppeteer.launch({ executablePath: '/usr/bin/google-chrome', headless: 'new', protocolTimeout: 600000, args: ['--no-sandbox', '--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader'] });
const p = await b.newPage();
await p.goto(base + '/demo3d-v4.html', { waitUntil: 'load', timeout: 120000 }); await new Promise(r => setTimeout(r, 8000));
const res = await p.evaluate(async (sheetsList) => {
  const L = await import('/assets/demo/v4/life.js');
  await L.loadSheets(sheetsList);
  const sheets = {}; for (const n of sheetsList) { const s = L.SHEETS[n]; sheets[n] = { cols: s.cols, png: s.t.image.toDataURL('image/png') }; }
  // animaux : art dessiné en code (buildArt de life.js), récupéré en créant un Critter de chaque espèce
  const animals = {};
  for (const k of ['poule', 'mouton', 'cheval', 'canard', 'oiseau', 'chat', 'chien', 'renard']) { const c = new L.Critter(k); const A = c.A; animals[k] = { n: A.n, w: A.w, h: A.h, s: A.s, png: A.t.image.toDataURL('image/png') }; c.show(false); }
  const g = L.GRID; let bin = ''; const w = g.walk; for (let i = 0; i < w.length; i += 0x8000) bin += String.fromCharCode.apply(null, w.subarray(i, i + 0x8000));
  return { animals, sheets, grid: { x0: g.x0, z0: g.z0, cell: g.cell, n: g.n, walk_b64: btoa(bin), r: 0.34 } };
}, sheetsList);
for (const k in res.animals) fs.writeFileSync(`${outDir}/animal_${k}.png`, Buffer.from(res.animals[k].png.split(',')[1], 'base64'));
for (const n in res.sheets) fs.writeFileSync(`${outDir}/${n}.png`, Buffer.from(res.sheets[n].png.split(',')[1], 'base64'));
const data = { source: 'js3d/brumevalLife.js + assets/demo/v4/life.js (sprint1/v2.1)', frame: 64, rows: 8, sectors: 'S, SE, E, NE, N, NO, O, SO',
  sheets: Object.fromEntries(Object.entries(res.sheets).map(([k, v]) => [k, { cols: v.cols }])), grid: res.grid,
  animals: Object.fromEntries(Object.entries(res.animals).map(([k, v]) => [k, { n: v.n, w: v.w, h: v.h, s: v.s }])),
  patrol: life.PATROL, npcs: life.NPC_DEFS, merge: life.MERGE,
  extra_pois: { lisiere: { x: -24.5, z: -21.5, face: null }, cascade: { x: -11.2, z: -23.8, face: null }, place_c: { x: 0, z: 4.2, face: Math.PI } } };
fs.writeFileSync(`${outDir}/vie.json`, JSON.stringify(data));
console.log('habitants', life.NPC_DEFS.length, 'planches', Object.keys(res.sheets).length, 'grille', res.grid.n + '²');
await b.close();
