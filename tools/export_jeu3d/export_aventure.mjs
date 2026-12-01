// Export des missions narratives de jeu3d (LECTURE SEULE) : js/aventure_data.js (+ aventure_data2.js), js/aventure.js,
// et liste des 72 identifiants de missions du code (missions narratives à étapes, quêtes secondaires SIDEQ).
// Les conditions (req, when, after.when) sont gardées sous forme de texte et traduites en expressions Godot.
// Usage : node export_aventure.mjs <racine jeu3d> <dossier_sortie>
import fs from 'fs';
const [root, outDir] = process.argv.slice(2);
fs.mkdirSync(outDir, { recursive: true });
const read = f => fs.readFileSync(`${root}/js/${f}`, 'utf8').replace(/^'use strict';/m, '');
const stub = 'const G={player:{},quests:{},flags:{}};const hasStyleAny=()=>true;const narrDone=()=>true;const narrStep=()=>0;const narrClue=()=>true;const narrWs=()=>true;const sideDoneId=()=>true;const sagaDone=()=>true;const sagaSeals=()=>0;const zoneAt=()=>({});';
const d1 = new Function(stub + read('aventure_data.js') + ';return {MISSIONS, ARCS, NARR_NPCS, PLACES, CTX_LINES};')();
let MISSIONS2 = {};
try { const src2 = read('aventure_data2.js'); const m = new Function(stub + 'const MISSIONS={};const ARCS={};const NARR_NPCS=[];const PLACES=[];const CTX_LINES=[];' + src2 + ';return {MISSIONS};')(); MISSIONS2 = m.MISSIONS; } catch (e) { console.log('aventure_data2 :', e.message); }
const fn = f => (typeof f === 'function' ? f.toString().replace(/^\(\)\s*=>\s*/, '') : null);
const clean = o => JSON.parse(JSON.stringify(o, (k, v) => typeof v === 'function' ? { __expr: fn(v) } : v));
// arc a1 : missions, lieux, personnages
const a1 = Object.fromEntries(Object.entries(d1.MISSIONS).filter(([, m]) => m.arc === 'a1').map(([id, m]) => [id, clean(m)]));
const outroSrc = fs.readFileSync(`${root}/js/aventure.js`, 'utf8').match(/if \(arcId === 'a1'\) return '((?:[^'\\]|\\.)*)'/);
const outro = outroSrc ? outroSrc[1].replace(/\\'/g, "'") : '';
const scripted = fs.readFileSync(`${root}/js/aventure.js`, 'utf8');
const data = { source: 'jeu3d sprint1/v2.1 — js/aventure_data.js, js/aventure.js', arc: clean(d1.ARCS.a1), arc_outro: outro, missions: a1,
  places: d1.PLACES.map(clean), npcs: d1.NARR_NPCS.map(clean), ctx_lines: d1.CTX_LINES.map(clean),
  scripted: { edran_appel: /id: 'edran_appel'/.test(scripted), selyne_appel: /id: 'selyne_appel'/.test(scripted) } };
fs.writeFileSync(`${outDir}/arc_a1.json`, JSON.stringify(data));
// liste des 72 identifiants
const all = {};
const addM = (M, file) => { for (const [id, m] of Object.entries(M)) all[id] = { id, n: m.n, arc: m.arc, type: m.type, giver: m.giver, lvl: m.lvl, kind: 'mission narrative', steps: (m.steps || []).map(s => s.t), file }; };
addM(d1.MISSIONS, 'js/aventure_data.js'); addM(MISSIONS2, 'js/aventure_data2.js');
for (const f of fs.readdirSync(`${root}/js`)) { if (!f.endsWith('.js')) continue; const src = fs.readFileSync(`${root}/js/${f}`, 'utf8');
  for (const mm of src.matchAll(/\{ id: '(q\d{3})', npc: '([^']*)', n: '((?:[^'\\]|\\.)*)'[^\n]*?t: '([a-z]+)'/g)) if (!all[mm[1]]) all[mm[1]] = { id: mm[1], n: mm[3].replace(/\\'/g, "'").replace(/^Q\d+ — /, ''), arc: null, type: null, giver: mm[2], kind: 'quête secondaire (SIDEQ)', steps: [mm[4]], file: 'js/' + f }; }
const arcOf = k => { for (const [a, A] of Object.entries(d1.ARCS)) if (A.range && k >= A.range[0] && k <= A.range[1]) return a; return null; };
const list = Object.values(all).sort((a, b) => a.id.localeCompare(b.id)).map(x => ({ ...x, arc: x.arc || arcOf(+x.id.slice(1)), principale: /Principale/.test(x.type || '') }));
fs.writeFileSync(`${outDir}/missions_72.json`, JSON.stringify({ count: list.length, arcs: Object.fromEntries(Object.entries(d1.ARCS).map(([k, v]) => [k, v.n])), list }, null, 1));
console.log('arc a1 :', Object.keys(a1).length, 'missions ; lieux', d1.PLACES.length, '; personnages', d1.NARR_NPCS.length, '; identifiants', list.length, '(narratives', list.filter(x => x.kind === 'mission narrative').length + ', secondaires', list.filter(x => x.kind !== 'mission narrative').length + ')');
