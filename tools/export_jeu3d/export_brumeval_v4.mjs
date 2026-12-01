// Export du Brumeval v4 de jeu3d (sprint1/v2.1, assets/demo/v4/*.js, LECTURE SEULE) vers Godot.
// Le village pilote est exécuté tel quel dans Chrome sans écran (WebGL logiciel), puis :
//  - la géométrie du village (bâtiments, décors, végétation) est fusionnée par matériau et exportée en glTF binaire ;
//  - le terrain sculpté (150 × 150 m, couleurs de sommets) et l'eau sont exportés à part ;
//  - les données (collisions, bâtiments, points d'intérêt, portes, eau, hauteurs walkH) vont dans un JSON.
// Repère : coordonnées LOCALES du village pilote (mètres). Dans le jeu : monde = (OX + x, OZ + z), OX = 48, OZ = 58.
// Usage : node export_brumeval_v4.mjs <url_racine_servie> <dossier_sortie>
import puppeteer from 'puppeteer-core';
import fs from 'fs';
const [base, outDir] = [process.argv[2] || 'http://localhost:8765', process.argv[3] || 'out'];
fs.mkdirSync(outDir, { recursive: true });
const b = await puppeteer.launch({ executablePath: '/usr/bin/google-chrome', headless: 'new', protocolTimeout: 600000,
  args: ['--no-sandbox', '--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader'] });
const p = await b.newPage();
p.on('pageerror', e => console.log('[erreur page]', e.message.slice(0, 300)));
await p.goto(base + '/demo3d-v4.html', { waitUntil: 'load', timeout: 120000 });
await new Promise(r => setTimeout(r, 8000));
const res = await p.evaluate(async () => {
  const C = await import('/assets/demo/v4/core.js'); const T = C.THREE;
  const VM = await import('/assets/demo/v4/village.js'); const V = VM.V;
  const N = (await import('/assets/demo/v4/nature.js')).NATURE;
  const ST = await import('/assets/demo/v4/story.js');
  const { GLTFExporter } = await import('/tools/GLTFExporter.js');
  const BGU = await import('/tools/BufferGeometryUtils.js');
  C.scene.updateMatrixWorld(true);
  // découpe de jeu3d (js3d/brumeval3d.js) : hors du rectangle du village pilote (moins le camp gobelin et le cimetière),
  // terrain, eau, végétation et décors du village pilote ne sont pas affichés — c'est le monde du jeu qui l'est.
  const inLocal = (lx, lz) => lx > -44 && lx < 37 && lz > -44 && lz < 14 && !(lx > 16 && lz < -12) && !(lx < -17 && lz < -33);
  const clipGeo = g => { const P = g.attributes.position, keep = []; for (let t = 0; t < P.count; t += 3) { const cx = (P.getX(t) + P.getX(t + 1) + P.getX(t + 2)) / 3, cz = (P.getZ(t) + P.getZ(t + 1) + P.getZ(t + 2)) / 3; if (inLocal(cx, cz)) keep.push(t); }
    const out = new T.BufferGeometry(); for (const a of Object.keys(g.attributes)) { const src = g.attributes[a]; const arr = new Float32Array(keep.length * 3 * src.itemSize); keep.forEach((t, n) => { for (let k = 0; k < 3; k++) for (let c = 0; c < src.itemSize; c++) arr[(n * 3 + k) * src.itemSize + c] = src.array[(t + k) * src.itemSize + c]; }); out.setAttribute(a, new T.BufferAttribute(arr, src.itemSize)); } return out; };
  const isTerrain = o => o.isMesh && o.geometry && o.geometry.parameters && o.geometry.parameters.width === 150;
  const water = [], groups = new Map(), ggroups = new Map(), instList = []; let terrain = null, nInst = 0, nMesh = 0, skipped = {};
  const grassSet = new Set(N.grassMeshes);
  // toits et étages des bâtiments (masqués quand le héros est dedans : intérieurs en coupe) → exportés à part, par bâtiment
  const roofOwner = new Map(), roofGroups = {};
  for (const bd of V.buildings) for (const g of [bd.roofG, bd.upG]) if (g) g.traverse(o => { if (o.isMesh) roofOwner.set(o, bd.id); });
  if (V.cave && V.cave.roof) V.cave.roof.traverse(o => { if (o.isMesh) roofOwner.set(o, 'grotte'); });   // voûte de la grotte (masquée dedans)
  // éléments qui changent avec l'histoire du village (B-04) : exportés à part, avec leur visibilité de départ
  const specialOwner = new Map(), specialGroups = {}, specialInfo = {};
  const AB = V.abandoned;
  const specials = { fete: V.festival, ab_toit_repare: AB && AB.repairedRoof, ab_echafaudage: AB && AB.scaffold, ab_planches: AB && AB.boardsM,
    ab_toit_ancien: AB && AB.rf && AB.rf.roof, ab_toit_ancien_bord: AB && AB.rf && AB.rf.trimMesh, bibliotheque: V.bookcase && V.bookcase.m, statue_yeux: V.statue && V.statue.eyes };
  for (const id in specials) { const o0 = specials[id]; if (!o0) continue; specialInfo[id] = { visible: !!o0.visible }; o0.traverse(o => { if (o.isMesh) specialOwner.set(o, id); }); }
  const skip = k => skipped[k] = (skipped[k] || 0) + 1;
  C.scene.traverse(o => {
    if (!o.isMesh || o.isPoints) return;
    if (isTerrain(o)) { terrain = o; return; }
    const m = o.material;
    if (m && m.isShaderMaterial) { water.push(o); return; }
    if (o.layers.mask !== 1) { skip('ombre seule'); return; }
    if (!m || Array.isArray(m) || !(m.isMeshLambertMaterial || m.isMeshStandardMaterial || m.isMeshBasicMaterial)) { skip('matériau ' + (m && m.type)); return; }
    // habitants, héros et animaux du village pilote (sprites 8 directions, Critter) et leurs ombres : pas de géométrie figée,
    // ils sont recréés dynamiquement dans Godot (B-03, B-04)
    if (o.geometry.type === 'PlaneGeometry' && m.map && m.alphaTest >= 0.5 && m.side === T.DoubleSide) { skip('sprite / animal'); return; }
    if (o.geometry.type === 'CircleGeometry' && m.isMeshBasicMaterial && m.transparent && Math.abs(m.opacity - 0.32) < 0.001 && m.color.getHex() === 0) { skip('ombre de sprite'); return; }
    // fusion par matériau (même couleur / texture / transparence)
    const key = [m.type, m.color ? m.color.getHexString() : '', m.map ? m.map.uuid : '', m.transparent, m.opacity, m.vertexColors, m.side, m.alphaTest].join('|');
    let G2 = grassSet.has(o) ? ggroups : groups;
    if (specialOwner.has(o)) { const sid = specialOwner.get(o); specialGroups[sid] = specialGroups[sid] || new Map(); G2 = specialGroups[sid]; }
    else if (roofOwner.has(o)) { const bid = roofOwner.get(o); roofGroups[bid] = roofGroups[bid] || new Map(); G2 = roofGroups[bid]; }
    if (!G2.has(key)) G2.set(key, { mat: m, geos: [] });
    const g = G2.get(key);
    const base = o.geometry.index ? o.geometry.toNonIndexed() : o.geometry.clone();
    for (const a of Object.keys(base.attributes)) if (!['position', 'normal', 'color', 'uv'].includes(a)) base.deleteAttribute(a);
    if (!base.attributes.normal) base.computeVertexNormals();
    if (!o.isInstancedMesh && o.parent === C.scene) { o.geometry.computeBoundingBox(); const bb = o.geometry.boundingBox; if (bb) { const c3 = new T.Vector3(); bb.getCenter(c3); c3.applyMatrix4(o.matrixWorld); if (!inLocal(c3.x, c3.z)) { skip('hors du village pilote'); return; } } }
    if (o.isInstancedMesh) {
      // instances : géométrie de base une seule fois (MultiMesh dans Godot), transformations et couleurs dans le JSON
      const im = new T.Matrix4(), w = new T.Matrix4(), c = new T.Color(), xf = [], cols = [];
      for (let i = 0; i < o.count; i++) {
        o.getMatrixAt(i, im); w.multiplyMatrices(o.matrixWorld, im); const e = w.elements;
        if (!inLocal(e[12], e[14])) continue;   // instances hors du village pilote retirées (comme jeu3d)
        xf.push([e[0], e[1], e[2], e[4], e[5], e[6], e[8], e[9], e[10], e[12], e[13], e[14]].map(v => Math.round(v * 1000) / 1000));
        if (o.instanceColor) { o.getColorAt(i, c); cols.push([c.r, c.g, c.b].map(v => Math.round(v * 1000) / 1000)); }
        nInst++;
      }
      instList.push({ o, base, xf, cols, lod: !o.visible, gkey: o.geometry.uuid + '|' + key, grass: grassSet.has(o) });
      G2.get(key).geos.length || G2.delete(key);
      return;
    } else { const gi = base.clone(); gi.applyMatrix4(o.matrixWorld); g.geos.push(gi); nMesh++; }
  });
  // uniformiser les attributs (color / uv) avant fusion
  let tris = 0;
  const mkMat = (src, vc) => { const mat = new T.MeshStandardMaterial({ color: src.color ? src.color.clone() : 0xffffff, map: src.map || null, vertexColors: vc,
      transparent: src.transparent, opacity: src.opacity, side: src.side, alphaTest: src.alphaTest || 0, roughness: 0.95, metalness: 0 });
    if (src.emissive) mat.emissive = src.emissive.clone(); return mat; };
  const buildMerged = (GR, prefix) => { const root = new T.Scene(); let gi = 0;
  for (const [, g] of GR) {
    if (!g.geos.length) continue;
    const hasC = g.geos.some(x => x.attributes.color), hasU = g.geos.some(x => x.attributes.uv);
    for (const x of g.geos) {
      const n = x.attributes.position.count;
      if (hasC && !x.attributes.color) x.setAttribute('color', new T.BufferAttribute(new Float32Array(n * 3).fill(1), 3));
      if (!hasC && x.attributes.color) x.deleteAttribute('color');
      if (hasU && !x.attributes.uv) x.setAttribute('uv', new T.BufferAttribute(new Float32Array(n * 2), 2));
      if (!hasU && x.attributes.uv) x.deleteAttribute('uv');
    }
    const merged0 = BGU.mergeGeometries(g.geos, false); if (!merged0) continue;
    const merged = BGU.mergeVertices(merged0, 1e-4);
    tris += merged.index ? merged.index.count / 3 : merged.attributes.position.count / 3;
    const mesh = new T.Mesh(merged, mkMat(g.mat, !!merged.attributes.color)); mesh.name = prefix + (gi++); root.add(mesh);
  } return root; };
  const root = buildMerged(groups, 'v4_'), grassRoot = buildMerged(ggroups, 'herbe_');
  const specRoot = new T.Scene();
  for (const sid in specialGroups) { const sc = buildMerged(specialGroups[sid], sid + '_'); const grp = new T.Group(); grp.name = sid; [...sc.children].forEach(c => grp.add(c)); specRoot.add(grp); }
  const roofRoot = new T.Scene();
  for (const bid in roofGroups) { const sc = buildMerged(roofGroups[bid], 'toit_' + bid + '_'); const grp = new T.Group(); grp.name = 'toit_' + bid; [...sc.children].forEach(c => grp.add(c)); roofRoot.add(grp); }
  // une scène pour les géométries de base des instances
  const instRoot = new T.Scene(); const instances = [];
  const shared = new Map();
  instList.forEach((it) => { let name = shared.get(it.gkey);
    if (!name) { name = 'inst_' + shared.size; shared.set(it.gkey, name); const g = BGU.mergeVertices(it.base, 1e-4); const m = new T.Mesh(g, mkMat(it.o.material, !!g.attributes.color)); m.name = name; instRoot.add(m); }
    instances.push({ mesh: name, lod: it.lod, grass: it.grass, count: it.xf.length, xf: it.xf, colors: it.cols.length ? it.cols : null }); });
  const exp = new GLTFExporter();
  const toB64 = async obj => { const ab = await exp.parseAsync(obj, { binary: true, maxTextureSize: 512 }); let s = ''; const u = new Uint8Array(ab); for (let i = 0; i < u.length; i += 0x8000) s += String.fromCharCode.apply(null, u.subarray(i, i + 0x8000)); return btoa(s); };
  const village = await toB64(root); const grassB64 = await toB64(grassRoot); const roofB64 = await toB64(roofRoot); const specB64 = await toB64(specRoot); const instB64 = await toB64(instRoot);
  // terrain : géométrie et couleurs de sommets telles quelles
  const tg0 = terrain.geometry.toNonIndexed(); for (const a of Object.keys(tg0.attributes)) if (!['position', 'normal', 'color', 'uv'].includes(a)) tg0.deleteAttribute(a);
  const tg = BGU.mergeVertices(clipGeo(tg0), 1e-4);
  const tScene = new T.Scene(); const tm = new T.Mesh(tg, new T.MeshStandardMaterial({ vertexColors: true, roughness: 1, map: terrain.material.map || null })); tm.name = 'terrain_v4'; tScene.add(tm);
  const terrainB64 = await toB64(tScene);
  // eau : géométrie seule (Godot applique son propre matériau)
  const wScene = new T.Scene(); water.forEach((o, i) => { const g1 = o.geometry.index ? o.geometry.toNonIndexed() : o.geometry.clone(); g1.applyMatrix4(o.matrixWorld); for (const a of Object.keys(g1.attributes)) if (!['position', 'normal', 'uv'].includes(a)) g1.deleteAttribute(a); const g2 = clipGeo(g1); if (!g2.attributes.position.count) return;
    const m2 = new T.Mesh(g2, new T.MeshStandardMaterial({ color: 0x3a7fa0, transparent: true, opacity: 0.8 })); m2.name = 'eau_' + i; wScene.add(m2); });
  const waterB64 = await toB64(wScene);
  // données
  const r3 = v => Math.round(v * 1000) / 1000;
  const H = []; const STEP = 0.5, X0 = -75, N0 = 301;
  for (let j = 0; j < N0; j++) { const row = []; for (let i = 0; i < N0; i++) row.push(r3(C.walkH(X0 + i * STEP, X0 + j * STEP))); H.push(row); }
  const lights = []; C.scene.traverse(o => { if (o.isPointLight) { const v = new T.Vector3(); o.getWorldPosition(v); lights.push({ x: r3(v.x), y: r3(v.y), z: r3(v.z), color: '#' + o.color.getHexString(), intensity: o.intensity, distance: o.distance }); } });
  const data = {
    source: 'jeu3d sprint1/v2.1 (08c7b12) — assets/demo/v4 + js3d/brumeval3d.js', repere: 'local village pilote, mètres ; monde = (48 + x, 58 + z)',
    OX: 48, OZ: 58, inLocal: { X0: -44, X1: 37, Z0: -44, Z1: 14, exclus: ['x > 16 et z < -12 (camp gobelin)', 'x < -17 et z < -33 (cimetière)'] },
    heights: { x0: X0, z0: X0, step: STEP, n: N0, rows: H },
    water: { WATER_Y: C.WATER_Y, river: Array.from({ length: 301 }, (_, k) => { const z = -75 + k * 0.5; return [r3(C.riverX(z)), z]; }), river_block: 3.1, POND: C.POND, BRIDGE: C.BRIDGE, CAVE: C.CAVE },
    roads: C.ROADS, fields: C.FIELDS, village_r: C.VILLAGE_R, bord: 70, slope_max: C.SLOPE_MAX,
    col: { circles: C.COL.circles.map(c => ({ x: r3(c.x), z: r3(c.z), r: r3(c.r), kind: c.kind, off: !!c.off })), segs: C.COL.segs.map(s => ({ ax: r3(s.ax), az: r3(s.az), bx: r3(s.bx), bz: r3(s.bz), th: r3(s.th), kind: s.kind, off: !!s.off })) },
    buildings: V.buildings.map(x => ({ id: x.id, name: x.name, x: x.x, z: x.z, rot: x.rot, w: x.w, d: x.d, h: x.h, roof: x.roof, style: x.style || 'wood', enter: !!x.enter, fakeDoor: !!x.fakeDoor, open: !!x.open })),
    doors: V.doors.map(d => ({ b: d.b && d.b.id, fake: !!d.fake, out: d.out ? { x: r3(d.out.x), z: r3(d.out.z) } : null, in: d.in ? { x: r3(d.in.x), z: r3(d.in.z) } : null })),
    text: ST.TEXT, levels: ST.LEVELS, chat: ST.CHAT,
    evolution: specialInfo, coop: V.coop, pen: V.pen,
    bookcase: V.bookcase ? { building: V.bookcase.b.id, slide: 1.25 } : null,
    day: { h0: C.DAY.h, speed: C.DAY.speed, lock_from: 22.5, lock_to: 6, open_at_night: ['auberge', 'chapelle'] },
    pois: V.pois, interact: V.interact.map(it => { const o = {}; for (const k in it) if (typeof it[k] !== 'function' && typeof it[k] !== 'object') o[k] = it[k]; return o; }),
    lights, secrets: ST.SECRETS,
    // points de contrôle : walkH et blocked de jeu3d en des points hors grille (vérifiés par les tests Godot)
    checks: Array.from({ length: 60 }, (_, k) => { const x = -40 + ((k * 37.13) % 76), z = -40 + ((k * 23.71) % 52); return { x: r3(x), z: r3(z), h: r3(C.walkH(x, z)), blocked: C.blocked(x, z, 0.32) || '' }; }), village_name: ST.VILLAGE_NAME,
    stats: { meshes: nMesh, instances: nInst, instanced_meshes: instList.length,  groups: groups.size, grass_groups: ggroups.size, triangles: tris, skipped, water_meshes: water.length, trees: N.trees.length }
  };
  return { village, specB64, roofB64, grassB64, instB64, terrainB64, waterB64, data: JSON.stringify(data), inst: JSON.stringify({ repere: 'local village pilote', instances }) };
});
fs.writeFileSync(`${outDir}/brumeval_v4_instances.json`, res.inst);
for (const [k, f] of [['village', 'brumeval_v4_village.glb'], ['roofB64', 'brumeval_v4_toits.glb'], ['specB64', 'brumeval_v4_evolution.glb'], ['instB64', 'brumeval_v4_instances.glb'], ['terrainB64', 'brumeval_v4_terrain.glb'], ['waterB64', 'brumeval_v4_eau.glb']]) fs.writeFileSync(`${outDir}/${f}`, Buffer.from(res[k], 'base64'));
fs.writeFileSync(`${outDir}/brumeval_v4.json`, res.data);
console.log(JSON.parse(res.data).stats);
await b.close();
