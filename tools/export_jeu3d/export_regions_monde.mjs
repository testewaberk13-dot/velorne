// P6 : export des régions de jeu3d (LECTURE SEULE), une par une, dans une seule session de Chrome sans écran.
// Pour chaque région (rectangle de WORLD.zones, plus 6 m de marge visible) : sol (couleurs de sommets), décors kit3d
// instanciés (bibliothèque de maillages COMMUNE à toutes les régions), décors non instanciés, hauteurs groundH,
// blocage rectBlocked, eau (cases T_WATER de WORLD.V, type d'eau de world3d.js), cases atteignables depuis la
// destination de voyage, et contenu de jeu de la région : monstres (WORLD.spawns), PNJ (WORLD.npcs), coffres,
// zones sûres, destination de voyage, boss. Coordonnées : mètres du monde (1 case = 32 px = 1 m).
// Usage : node export_regions_monde.mjs <url> <dossier> [id_region ...]
import puppeteer from 'puppeteer-core';
import fs from 'fs';
const [base, outDir, ...only] = process.argv.slice(2);
fs.mkdirSync(outDir, { recursive: true });
const b = await puppeteer.launch({ executablePath: '/usr/bin/google-chrome', headless: 'new', protocolTimeout: 3600000, args: ['--no-sandbox', '--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader', '--js-flags=--max-old-space-size=6000'] });
const p = await b.newPage();
p.on('pageerror', e => console.log('[erreur page]', e.message.slice(0, 200)));
p.on('console', m => { const t = m.text(); if (t.startsWith('[export]')) console.log(t); });
await p.goto(base + '/jeu3d.html', { waitUntil: 'load', timeout: 180000 }); await new Promise(r => setTimeout(r, 15000));
const ids = await p.evaluate(() => WORLD.zones.filter(z => /^(desert|neige|marais|volcan|citadelle|cote|plaines|cristal|jungle|oasis|monts|hurlevents|ombres|fjord|archipel|aether|corrompues|mines|lave|temple)$/.test(z.id)).map(z => z.id));
const todo = only.length ? only : ids;
await p.evaluate(async () => {
  window.__X = { W: await import('/js3d/world3d.js'), C: await import('/assets/demo/v4/core.js'), GE: (await import('/tools/GLTFExporter.js')).GLTFExporter, BGU: await import('/tools/BufferGeometryUtils.js'), kits: new Map(), nk: 0 };
});
for (const id of todo) {
  const res = await p.evaluate(async (rid) => {
    const { W, C, GE, BGU } = window.__X; const T = C.THREE; const X = window.__X;
    const z = WORLD.zones.find(zz => zz.id === rid); const M = 6;
    const X0 = z.x0 - M, Z0 = z.y0 - M, X1 = z.x1 + M, Z1 = z.y1 + M;
    const near = (x, y) => x > X0 && x < X1 && y > Z0 && y < Z1;
    for (let cj = Math.floor(Math.max(0, Z0) / 32); cj <= Math.floor(Z1 / 32); cj++) for (let ci = Math.floor(Math.max(0, X0) / 32); ci <= Math.floor(X1 / 32); ci++) W.forceBuildAround(ci * 32 + 16, cj * 32 + 16);
    const chunks = [...W.CHUNKS.values()].filter(ch => near(ch.i * 32 + 16, ch.j * 32 + 16) || near(ch.i * 32, ch.j * 32) || near(ch.i * 32 + 32, ch.j * 32 + 32));
    const gGeos = [], insts = [], statGroups = new Map(); let nInst = 0;
    const strip = g => { const gg = g.index ? g.toNonIndexed() : g.clone(); for (const a of Object.keys(gg.attributes)) if (!['position', 'normal', 'color', 'uv'].includes(a)) gg.deleteAttribute(a); if (!gg.attributes.normal) gg.computeVertexNormals(); return gg; };
    const keyOf = m => [m.type, m.color ? m.color.getHexString() : '', m.map ? m.map.uuid : '', m.transparent, m.opacity, m.vertexColors, m.side, m.alphaTest].join('|');
    for (const ch of chunks) { ch.group.updateMatrixWorld(true);
      ch.group.traverse(o => {
        if (!o.isMesh) return; const m = o.material; if (!m || Array.isArray(m)) return;
        if (o.geometry.type === 'PlaneGeometry' && o.geometry.parameters && o.geometry.parameters.width === 32) {
          const g = strip(o.geometry); g.applyMatrix4(o.matrixWorld); const P = g.attributes.position; const keep = [];
          for (let t = 0; t < P.count; t += 3) { const cx = (P.getX(t) + P.getX(t + 1) + P.getX(t + 2)) / 3, cz = (P.getZ(t) + P.getZ(t + 1) + P.getZ(t + 2)) / 3; if (near(cx, cz)) keep.push(t); }
          if (!keep.length) return; const out = new T.BufferGeometry(); for (const a of ['position', 'normal', 'color']) { const src = g.attributes[a]; if (!src) continue; const arr = new Float32Array(keep.length * 3 * src.itemSize); keep.forEach((t, n) => { for (let k = 0; k < 3; k++) for (let c = 0; c < src.itemSize; c++) arr[(n * 3 + k) * src.itemSize + c] = src.array[(t + k) * src.itemSize + c]; }); out.setAttribute(a, new T.BufferAttribute(arr, src.itemSize)); }
          gGeos.push(out); return; }
        if (m.isShaderMaterial) return;
        if (o.isInstancedMesh) {
          const im = new T.Matrix4(), w = new T.Matrix4(), c = new T.Color(), xf = [], cols = [];
          for (let i = 0; i < o.count; i++) { o.getMatrixAt(i, im); w.multiplyMatrices(o.matrixWorld, im); const e = w.elements; if (!near(e[12], e[14])) continue;
            xf.push([e[0], e[1], e[2], e[4], e[5], e[6], e[8], e[9], e[10], e[12], e[13], e[14]].map(v => Math.round(v * 1000) / 1000)); if (o.instanceColor) { o.getColorAt(i, c); cols.push([c.r, c.g, c.b].map(v => Math.round(v * 1000) / 1000)); } nInst++; }
          if (!xf.length) return; const k = o.geometry.uuid + '|' + keyOf(m);
          if (!X.kits.has(k)) X.kits.set(k, { geo: o.geometry, mat: m, name: 'kit_' + (X.nk++), exported: false });
          insts.push({ mesh: X.kits.get(k).name, xf, colors: cols.length ? cols : null }); return; }
        const wp = new T.Vector3(); o.getWorldPosition(wp); if (!near(wp.x, wp.z)) return;
        const k = keyOf(m); if (!statGroups.has(k)) statGroups.set(k, { mat: m, geos: [] }); const g = strip(o.geometry); g.applyMatrix4(o.matrixWorld); statGroups.get(k).geos.push(g);
      }); }
    const mkMat = (src, vc) => new T.MeshStandardMaterial({ color: src.color ? src.color.clone() : 0xffffff, map: src.map || null, vertexColors: vc, transparent: src.transparent, opacity: src.opacity, side: src.side, alphaTest: src.alphaTest || 0, roughness: 0.95, metalness: 0 });
    const uni = geos => { const hasC = geos.some(x => x.attributes.color), hasU = geos.some(x => x.attributes.uv); for (const x of geos) { const n = x.attributes.position.count; if (hasC && !x.attributes.color) x.setAttribute('color', new T.BufferAttribute(new Float32Array(n * 3).fill(1), 3)); if (!hasC && x.attributes.color) x.deleteAttribute('color'); if (hasU && !x.attributes.uv) x.setAttribute('uv', new T.BufferAttribute(new Float32Array(n * 2), 2)); if (!hasU && x.attributes.uv) x.deleteAttribute('uv'); } };
    const exp = new GE();
    const toB64 = async obj => { const ab = await exp.parseAsync(obj, { binary: true, maxTextureSize: 512 }); let s = ''; const u = new Uint8Array(ab); for (let i = 0; i < u.length; i += 0x8000) s += String.fromCharCode.apply(null, u.subarray(i, i + 0x8000)); return btoa(s); };
    const gs = new T.Scene(); uni(gGeos); const gm = BGU.mergeVertices(BGU.mergeGeometries(gGeos, false), 1e-3); const gmesh = new T.Mesh(gm, new T.MeshStandardMaterial({ vertexColors: true, roughness: 1 })); gmesh.name = 'sol_' + rid; gs.add(gmesh);
    const ss = new T.Scene(); let sn = 0; for (const [, g] of statGroups) { uni(g.geos); const mg = BGU.mergeGeometries(g.geos, false); if (!mg) continue; const mesh = new T.Mesh(BGU.mergeVertices(mg, 1e-4), mkMat(g.mat, !!mg.attributes.color)); mesh.name = 'deco_' + (sn++); ss.add(mesh); }
    // grille : hauteurs, blocage, eau
    const STEP = 0.5, NX = Math.round((X1 - X0) / STEP) + 1, NZ = Math.round((Z1 - Z0) / STEP) + 1, H = [], blk = new Uint8Array(NX * NZ), wat = new Uint8Array(NX * NZ);
    const MWv = Math.round(WORLD.w || 288), Vw = (typeof MW !== 'undefined' ? MW : 288) + 1;
    for (let jj = 0; jj < NZ; jj++) { const row = []; for (let ii = 0; ii < NX; ii++) { const x = X0 + ii * STEP, y = Z0 + jj * STEP; row.push(Math.round(W.groundH(x, y) * 1000) / 1000);
      blk[jj * NX + ii] = (x < 0 || y < 0 || window.rectBlocked(x * 32 - 7, y * 32 - 4, 14, 8)) ? 1 : 0;
      const vx = Math.round(x), vy = Math.round(y); wat[jj * NX + ii] = (vx >= 0 && vy >= 0 && WORLD.V[vy * Vw + vx] === 2) ? 1 : 0; } H.push(row); }
    // atteignables depuis la destination de voyage de la région (ou le centre), dans le rectangle de la région
    const tr = (typeof TRAVEL !== 'undefined' ? TRAVEL : []).find(t => t.x >= z.x0 && t.x < z.x1 && t.y >= z.y0 && t.y < z.y1);
    let sx = tr ? tr.x : (z.x0 + z.x1) / 2, sy = tr ? tr.y : (z.y0 + z.y1) / 2;
    const free = new Uint8Array(NX * NZ);
    for (let jj = 0; jj < NZ; jj++) for (let ii = 0; ii < NX; ii++) { const x = X0 + ii * STEP, y = Z0 + jj * STEP; if (x < z.x0 || y < z.y0 || x > z.x1 || y > z.y1) continue; free[jj * NX + ii] = blk[jj * NX + ii] ? 0 : 1; }
    let si = Math.round((sx - X0) / STEP), sj = Math.round((sy - Z0) / STEP);
    if (!free[sj * NX + si]) { let best = 1e9; for (let jj = 0; jj < NZ; jj++) for (let ii = 0; ii < NX; ii++) if (free[jj * NX + ii]) { const d = (ii - si) ** 2 + (jj - sj) ** 2; if (d < best) { best = d; var bi = ii, bj = jj; } } si = bi; sj = bj; }
    const reach = new Uint8Array(NX * NZ); const q = [sj * NX + si]; reach[q[0]] = 1;
    while (q.length) { const k = q.pop(), ii = k % NX, jj = (k / NX) | 0; for (const [di, dj] of [[1, 0], [-1, 0], [0, 1], [0, -1]]) { const a = ii + di, c = jj + dj; if (a < 0 || c < 0 || a >= NX || c >= NZ) continue; const k2 = c * NX + a; if (reach[k2] || !free[k2]) continue; if (Math.abs(H[c][a] - H[jj][ii]) > 0.45) continue; reach[k2] = 1; q.push(k2); } }
    const b64 = arr => { let s = ''; for (let i = 0; i < arr.length; i += 0x8000) s += String.fromCharCode.apply(null, arr.subarray(i, i + 0x8000)); return btoa(s); };
    // contenu de jeu
    const inR = (px, py) => px / 32 >= z.x0 && px / 32 < z.x1 && py / 32 >= z.y0 && py / 32 < z.y1;
    const spawns = WORLD.spawns.filter(s => inR(s.x, s.y)).map(s => ({ kind: s.kind, x: s.x / 32, y: s.y / 32, n: s.n || 1, r: (s.r || 0) / 32, boss: !!(s.kind && s.kind.startsWith('boss_')) }));
    const npcs = WORLD.npcs.filter(n => inR(n.x, n.y)).map(n => ({ name: n.name, look: n.look, role: n.role || '', saga: n.saga || '', x: n.x / 32, y: n.y / 32 }));
    const chests = (WORLD.chests || []).filter(c => inR(c.x, c.y)).map(c => ({ x: c.x / 32, y: c.y / 32, items: c.items || c.loot || [] }));
    const water_kind = { volcan: 'lava', lave: 'lava', marais: 'murky', jungle: 'murky', corrompues: 'dark', citadelle: 'dark', ombres: 'dark', neige: 'ice', fjord: 'ice' }[rid] || 'def';
    // désalloue les blocs construits (mémoire)
    for (const [k, ch] of [...W.CHUNKS.entries()]) { if (ch.group.parent) ch.group.parent.remove(ch.group); W.CHUNKS.delete(k); }
    console.log('[export] ' + rid + ' instances ' + nInst + ' sol ' + gGeos.length + ' atteignables ' + reach.reduce((a, b) => a + b, 0));
    return { ground: await toB64(gs), deco: await toB64(ss), inst: JSON.stringify({ instances: insts }),
      data: JSON.stringify({ source: 'jeu3d.html (sprint1/v2.1) — world3d.js, kit3d.js, WORLD', id: rid, name: z.name, rect: [z.x0, z.y0, z.x1, z.y1], dark: z.dark || 0, music: z.music || '', water_kind,
        x0: X0, z0: Z0, step: STEP, nx: NX, nz: NZ, heights: H, blocked_b64: b64(blk), water_b64: b64(wat), reach_b64: b64(reach), reach_from: [X0 + si * STEP, Z0 + sj * STEP],
        reach_count: reach.reduce((a, b) => a + b, 0), instances: nInst, spawns, npcs, chests, travel: tr || null }) };
  }, id);
  const d = `${outDir}/${id}`; fs.mkdirSync(d, { recursive: true });
  fs.writeFileSync(`${d}/sol.glb`, Buffer.from(res.ground, 'base64')); fs.writeFileSync(`${d}/objets.glb`, Buffer.from(res.deco, 'base64'));
  fs.writeFileSync(`${d}/instances.json`, res.inst); fs.writeFileSync(`${d}/region.json`, res.data);
}
// bibliothèque commune des maillages kit3d
const lib = await p.evaluate(async () => {
  const { C, GE, BGU } = window.__X; const T = C.THREE; const s = new T.Scene();
  const strip = g => { const gg = g.index ? g.toNonIndexed() : g.clone(); for (const a of Object.keys(gg.attributes)) if (!['position', 'normal', 'color', 'uv'].includes(a)) gg.deleteAttribute(a); if (!gg.attributes.normal) gg.computeVertexNormals(); return gg; };
  for (const [, k] of window.__X.kits) { const geo = BGU.mergeVertices(strip(k.geo), 1e-4); const m = k.mat; const mesh = new T.Mesh(geo, new T.MeshStandardMaterial({ color: m.color ? m.color.clone() : 0xffffff, map: m.map || null, vertexColors: !!geo.attributes.color, transparent: m.transparent, opacity: m.opacity, side: m.side, alphaTest: m.alphaTest || 0, roughness: 0.95, metalness: 0 })); mesh.name = k.name; s.add(mesh); }
  const ab = await new GE().parseAsync(s, { binary: true, maxTextureSize: 512 }); let str = ''; const u = new Uint8Array(ab); for (let i = 0; i < u.length; i += 0x8000) str += String.fromCharCode.apply(null, u.subarray(i, i + 0x8000)); return { b: btoa(str), n: window.__X.kits.size };
});
fs.writeFileSync(`${outDir}/kits.glb`, Buffer.from(lib.b, 'base64'));
console.log('bibliothèque', lib.n, 'maillages');
await b.close();
