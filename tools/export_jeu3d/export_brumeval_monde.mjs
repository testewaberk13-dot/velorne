// Export du monde de jeu3d AUTOUR du village pilote (LECTURE SEULE) : dans jeu3d, hors du rectangle du village pilote
// (camp gobelin, cimetière, forêt), c'est le monde du jeu qui est affiché. On exécute jeu3d.html dans Chrome sans
// écran, on construit les blocs de 32 m autour de Brumeval (world3d.js), puis on exporte :
//  - le sol du monde (couleurs de sommets), sans les parties masquées par Brumeval ;
//  - les décors du monde (arbres, rochers, buissons… modèles kit3d) : géométries partagées + transformations ;
//  - les hauteurs groundH (Brumeval compris) et le masque de blocage rectBlocked (hors Brumeval), grille de 0,5 m.
// Coordonnées : MONDE (mètres du jeu, 1 case = 32 px = 1 m). Usage : node export_brumeval_monde.mjs <url> <dossier>
import puppeteer from 'puppeteer-core';
import fs from 'fs';
const [base, outDir] = process.argv.slice(2);
fs.mkdirSync(outDir, { recursive: true });
const b = await puppeteer.launch({ executablePath: '/usr/bin/google-chrome', headless: 'new', protocolTimeout: 900000, args: ['--no-sandbox', '--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader'] });
const p = await b.newPage();
p.on('pageerror', e => console.log('[erreur page]', e.message.slice(0, 200)));
await p.goto(base + '/jeu3d.html', { waitUntil: 'load', timeout: 180000 }); await new Promise(r => setTimeout(r, 15000));
const res = await p.evaluate(async () => {
  const W = await import('/js3d/world3d.js'); const BR = await import('/js3d/brumeval3d.js');
  const C = await import('/assets/demo/v4/core.js'); const T = C.THREE;
  const { GLTFExporter } = await import('/tools/GLTFExporter.js'); const BGU = await import('/tools/BufferGeometryUtils.js');
  const X0 = -22, Z0 = -12, X1 = 118, Z1 = 128, R = 70, OX = BR.OX, OZ = BR.OZ;
  for (let j = 0; j < 4; j++) for (let i = 0; i < 4; i++) W.forceBuildAround(i * 32 + 16, j * 32 + 16);
  const chunks = [...W.CHUNKS.values()].filter(ch => ch.i <= 3 && ch.j <= 3);
  // P2 : la scène couvre toute la région « Forêt de Sylvemousse » (0-96 × 0-72), plus une marge visible au-delà
  const near = (x, z) => x > -20 && x < 118 && z > -10 && z < 94;
  const gGeos = [], instGroups = new Map(), statGroups = new Map(); let nInst = 0;
  const strip = g => { const gg = g.index ? g.toNonIndexed() : g.clone(); for (const a of Object.keys(gg.attributes)) if (!['position', 'normal', 'color', 'uv'].includes(a)) gg.deleteAttribute(a); if (!gg.attributes.normal) gg.computeVertexNormals(); return gg; };
  const keyOf = m => [m.type, m.color ? m.color.getHexString() : '', m.map ? m.map.uuid : '', m.transparent, m.opacity, m.vertexColors, m.side, m.alphaTest].join('|');
  for (const ch of chunks) { ch.group.updateMatrixWorld(true);
    ch.group.traverse(o => {
      if (!o.isMesh || !o.visible && !o.isInstancedMesh) return; const m = o.material; if (!m || Array.isArray(m)) return;
      if (o.geometry.type === 'PlaneGeometry' && o.geometry.parameters && o.geometry.parameters.width === 32) {   // sol du bloc
        const g = strip(o.geometry); g.applyMatrix4(o.matrixWorld); const P = g.attributes.position; const keep = [];
        for (let t = 0; t < P.count; t += 3) { let hid = false, inz = 0; for (let k = 0; k < 3; k++) { if (P.getY(t + k) < -3.5) hid = true; if (BR.inWorld(P.getX(t + k), P.getZ(t + k))) inz++; } const cx = (P.getX(t) + P.getX(t + 1) + P.getX(t + 2)) / 3, cz = (P.getZ(t) + P.getZ(t + 1) + P.getZ(t + 2)) / 3; if (!hid && inz < 3 && near(cx, cz)) keep.push(t); }
        if (!keep.length) return; const out = new T.BufferGeometry(); for (const a of ['position', 'normal', 'color']) { const src = g.attributes[a]; if (!src) continue; const arr = new Float32Array(keep.length * 3 * src.itemSize); keep.forEach((t, n) => { for (let k = 0; k < 3; k++) for (let c = 0; c < src.itemSize; c++) arr[(n * 3 + k) * src.itemSize + c] = src.array[(t + k) * src.itemSize + c]; }); out.setAttribute(a, new T.BufferAttribute(arr, src.itemSize)); }
        gGeos.push(out); return; }
      if (m.isShaderMaterial) return;
      if (o.isInstancedMesh) {
        const im = new T.Matrix4(), w = new T.Matrix4(), c = new T.Color(), xf = [], cols = [];
        for (let i = 0; i < o.count; i++) { o.getMatrixAt(i, im); w.multiplyMatrices(o.matrixWorld, im); const e = w.elements; if (BR.inWorld(e[12], e[14]) || !near(e[12], e[14])) continue;
          xf.push([e[0], e[1], e[2], e[4], e[5], e[6], e[8], e[9], e[10], e[12], e[13], e[14]].map(v => Math.round(v * 1000) / 1000)); if (o.instanceColor) { o.getColorAt(i, c); cols.push([c.r, c.g, c.b].map(v => Math.round(v * 1000) / 1000)); } nInst++; }
        if (!xf.length) return; const k = o.geometry.uuid + '|' + keyOf(m); if (!instGroups.has(k)) instGroups.set(k, { geo: o.geometry, mat: m, items: [] }); instGroups.get(k).items.push({ xf, cols: cols.length ? cols : null }); return; }
      // décors non instanciés (coffres, flammes, lampes…) hors de Brumeval
      const wp = new T.Vector3(); o.getWorldPosition(wp); if (BR.inWorld(wp.x, wp.z) || !near(wp.x, wp.z)) return;
      const k = keyOf(m); if (!statGroups.has(k)) statGroups.set(k, { mat: m, geos: [] }); const g = strip(o.geometry); g.applyMatrix4(o.matrixWorld); statGroups.get(k).geos.push(g);
    }); }
  const mkMat = (src, vc) => new T.MeshStandardMaterial({ color: src.color ? src.color.clone() : 0xffffff, map: src.map || null, vertexColors: vc, transparent: src.transparent, opacity: src.opacity, side: src.side, alphaTest: src.alphaTest || 0, roughness: 0.95, metalness: 0 });
  const uni = geos => { const hasC = geos.some(x => x.attributes.color), hasU = geos.some(x => x.attributes.uv); for (const x of geos) { const n = x.attributes.position.count; if (hasC && !x.attributes.color) x.setAttribute('color', new T.BufferAttribute(new Float32Array(n * 3).fill(1), 3)); if (!hasC && x.attributes.color) x.deleteAttribute('color'); if (hasU && !x.attributes.uv) x.setAttribute('uv', new T.BufferAttribute(new Float32Array(n * 2), 2)); if (!hasU && x.attributes.uv) x.deleteAttribute('uv'); } };
  const exp = new GLTFExporter();
  const toB64 = async obj => { const ab = await exp.parseAsync(obj, { binary: true, maxTextureSize: 512 }); let s = ''; const u = new Uint8Array(ab); for (let i = 0; i < u.length; i += 0x8000) s += String.fromCharCode.apply(null, u.subarray(i, i + 0x8000)); return btoa(s); };
  // sol
  const gs = new T.Scene(); uni(gGeos); const gm = BGU.mergeVertices(BGU.mergeGeometries(gGeos, false), 1e-3); const gmesh = new T.Mesh(gm, new T.MeshStandardMaterial({ vertexColors: true, roughness: 1 })); gmesh.name = 'sol_monde'; gs.add(gmesh);
  // décors instanciés
  const is = new T.Scene(); const instances = []; let n = 0;
  for (const [, g] of instGroups) { const geo = BGU.mergeVertices(strip(g.geo), 1e-4); const mesh = new T.Mesh(geo, mkMat(g.mat, !!geo.attributes.color)); mesh.name = 'kit_' + n; is.add(mesh); for (const it of g.items) instances.push({ mesh: 'kit_' + n, xf: it.xf, colors: it.cols }); n++; }
  // décors non instanciés
  const ss = new T.Scene(); let sn = 0; for (const [, g] of statGroups) { uni(g.geos); const mg = BGU.mergeGeometries(g.geos, false); if (!mg) continue; const mesh = new T.Mesh(BGU.mergeVertices(mg, 1e-4), mkMat(g.mat, !!mg.attributes.color)); mesh.name = 'deco_' + (sn++); ss.add(mesh); }
  // hauteurs et blocage
  const STEP = 0.5, NX = Math.round((X1 - X0) / STEP) + 1, NZ = Math.round((Z1 - Z0) / STEP) + 1, H = [], blk = new Uint8Array(NX * NZ);
  for (let jj = 0; jj < NZ; jj++) { const row = []; for (let ii = 0; ii < NX; ii++) { const x = X0 + ii * STEP, z = Z0 + jj * STEP; row.push(Math.round(W.groundH(x, z) * 1000) / 1000);
    if (!BR.inWorld(x, z)) blk[jj * NX + ii] = (x < 0 || z < 0 || window.rectBlocked(x * 32 - 7, z * 32 - 4, 14, 8)) ? 1 : 0; } H.push(row); }
  // cases atteignables à pied depuis le départ du héros (48,5 ; 66) : libres (rectBlocked, ou blocked du village pilote
  // dedans ; murs entre régions compris), pente ≤ 0,45 m par pas de 0,5 m (≈ 42°, limite de Godot), dans la région forêt. Sert à placer lieux et monstres.
  const free = new Uint8Array(NX * NZ);
  for (let jj = 0; jj < NZ; jj++) for (let ii = 0; ii < NX; ii++) { const x = X0 + ii * STEP, z = Z0 + jj * STEP; if (x < 0 || z < 0 || x > 97.5 || z > 73.5) continue;   // région forêt (+ seuils des passages)
    free[jj * NX + ii] = (x >= 0 && z >= 0 && !window.rectBlocked(x * 32 - 7, z * 32 - 4, 14, 8)) ? 1 : 0; }
  const reach = new Uint8Array(NX * NZ); const si = Math.round((48.5 - X0) / STEP), sj = Math.round((66 - Z0) / STEP); const q = [sj * NX + si]; reach[q[0]] = 1;
  while (q.length) { const k = q.pop(), ii = k % NX, jj = (k / NX) | 0; for (const [di, dj] of [[1, 0], [-1, 0], [0, 1], [0, -1]]) { const a = ii + di, c = jj + dj; if (a < 0 || c < 0 || a >= NX || c >= NZ) continue; const k2 = c * NX + a; if (reach[k2] || !free[k2]) continue; if (Math.abs(H[c][a] - H[jj][ii]) > 0.45) continue; reach[k2] = 1; q.push(k2); } }
  let rbin = ''; for (let i = 0; i < reach.length; i += 0x8000) rbin += String.fromCharCode.apply(null, reach.subarray(i, i + 0x8000));
  let bin = ''; for (let i = 0; i < blk.length; i += 0x8000) bin += String.fromCharCode.apply(null, blk.subarray(i, i + 0x8000));
  return { ground: await toB64(gs), kits: await toB64(is), deco: await toB64(ss), inst: JSON.stringify({ instances }),
    data: JSON.stringify({ source: 'jeu3d.html (sprint1/v2.1) — js3d/world3d.js, kit3d.js', repere: 'monde (m)', x0: X0, z0: Z0, step: STEP, nx: NX, nz: NZ, heights: H, blocked_b64: btoa(bin), reach_b64: btoa(rbin), reach_from: [48.5, 66], reach_count: reach.reduce((a, b) => a + b, 0), chunks: chunks.length, instances: nInst, kit_meshes: n, deco_groups: sn }) };
});
for (const [k, f] of [['ground', 'monde_sol.glb'], ['kits', 'monde_decors.glb'], ['deco', 'monde_objets.glb']]) fs.writeFileSync(`${outDir}/${f}`, Buffer.from(res[k], 'base64'));
fs.writeFileSync(`${outDir}/monde_instances.json`, res.inst); fs.writeFileSync(`${outDir}/monde.json`, res.data);
const d = JSON.parse(res.data); console.log('atteignables', d.reach_count, 'blocs', d.chunks, 'instances', d.instances, 'maillages', d.kit_meshes, 'objets', d.deco_groups, 'grille', d.nx + '×' + d.nz);
await b.close();
