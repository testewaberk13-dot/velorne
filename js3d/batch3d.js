// =====================================================================
//  VÉLORNE 3D — REGROUPEMENT DES PIÈCES DES FORMES 3D (P7, Sprint 1 · T2, 01/12/2026)
//  Les formes des compétences les plus lourdes (huit cous d'Orochi, queues du Kitsune, ultimes, chaînes…) sont faites de
//  centaines de petites pièces : une pièce = un appel de dessin. Ce module réunit, dans une forme, les pièces qui ont la
//  même géométrie et le même matériau en un seul objet « instancié » : même géométrie, même matériau, même position,
//  recalculée à chaque image à partir de la pièce d'origine. Le dessin est donc le même, en un seul appel par paire.
//  Les pièces d'origine restent dans la scène (le code de la forme continue de les animer, de les cacher ou de les
//  changer) mais ne sont plus dessinées elles-mêmes. Garde-fous, contrôlés à chaque image :
//   - une pièce cachée (ou dont un parent est caché) n'est pas dessinée ;
//   - une pièce dont le code change la géométrie ou le matériau, ou qui se retourne en miroir, est rendue à son dessin
//     normal ; elle n'est plus regroupée ;
//   - seuls les matériaux opaques, additifs, ou transparents qui écrivent la profondeur sont regroupés (aucun changement
//     d'ordre de dessin visible) ; les autres pièces sont dessinées comme avant.
// =====================================================================
import { THREE, scene } from '../assets/demo/v4/core.js';

export const BATCH = { on: true, min: 3, groups: 0, pieces: 0, released: 0 };
const _inv = new THREE.Matrix4(), _m = new THREE.Matrix4(), ZERO = new THREE.Matrix4().makeScale(0, 0, 0);
const okMat = M => !Array.isArray(M) && M && (!M.transparent || M.blending === THREE.AdditiveBlending || M.depthWrite !== false);

// réunit les pièces d'un groupe (à appeler une fois, juste après la construction de la forme)
export function batchify(root) {
  if (!BATCH.on || !root || root.userData.batched) return; root.userData.batched = true;
  root.updateMatrixWorld(true);
  const buckets = new Map();
  root.traverse(o => {
    if (!o.isMesh || o.isInstancedMesh || o.isSkinnedMesh || !okMat(o.material) || o.onBeforeRender !== THREE.Object3D.prototype.onBeforeRender) return;
    if (o.geometry.morphAttributes && Object.keys(o.geometry.morphAttributes).length) return;
    const neg = o.matrixWorld.determinant() < 0;
    const k = o.geometry.uuid + '|' + o.material.uuid + '|' + o.castShadow + '|' + o.receiveShadow + '|' + o.renderOrder + '|' + o.layers.mask + '|' + neg;
    let b = buckets.get(k); if (!b) { b = { geo: o.geometry, mat: o.material, neg, src: [], o }; buckets.set(k, b); } b.src.push(o);
  });
  const list = [];
  for (const b of buckets.values()) {
    if (b.src.length < BATCH.min) continue;
    const im = new THREE.InstancedMesh(b.geo, b.mat, b.src.length);
    im.castShadow = b.o.castShadow; im.receiveShadow = b.o.receiveShadow; im.renderOrder = b.o.renderOrder; im.layers.mask = b.o.layers.mask; im.frustumCulled = false;
    im.userData.batch = b; b.im = im; b.frame = -1; b.mask = b.src.map(s => s.layers.mask); b.live = b.src.map(() => true);
    for (const s of b.src) s.layers.mask = 0; // la pièce d'origine n'est plus dessinée : l'objet instancié la dessine
    root.add(im); list.push(im); BATCH.groups++; BATCH.pieces += b.src.length;
  }
  root.userData.batches = list; if (list.length) { ROOTS.add(root); for (const im of list) refresh(root, im.userData.batch); }
}
// mise à jour juste avant chaque rendu de la scène (après le calcul des positions, avant la préparation des objets)
const ROOTS = new Set(); const _sob = scene.onBeforeRender;
scene.onBeforeRender = function (...a) { for (const r of ROOTS) { if (!r.parent) continue; for (const im of r.userData.batches || []) refresh(r, im.userData.batch); } return _sob.apply(this, a); };
function visibleUpTo(o, root) { for (let p = o; p; p = p.parent) { if (!p.visible) return false; if (p === root) return true; } return false; }
function refresh(root, b) {
  _inv.copy(root.matrixWorld).invert(); const im = b.im;
  for (let i = 0; i < b.src.length; i++) {
    const s = b.src[i];
    if (!b.live[i]) { im.setMatrixAt(i, ZERO); continue; }
    if (s.geometry !== b.geo || s.material !== b.mat || (s.matrixWorld.determinant() < 0) !== b.neg) { // la pièce a changé : retour au dessin normal
      b.live[i] = false; s.layers.mask = b.mask[i]; BATCH.released++; im.setMatrixAt(i, ZERO); continue; }
    if (!visibleUpTo(s, root)) { im.setMatrixAt(i, ZERO); continue; }
    _m.multiplyMatrices(_inv, s.matrixWorld); im.setMatrixAt(i, _m);
  }
  im.instanceMatrix.needsUpdate = true;
}
// à la disparition de la forme : libère les objets instanciés (les géométries et matériaux partagés ne sont pas touchés)
export function unbatch(root) { const L = root && root.userData.batches; ROOTS.delete(root); if (!L) return; for (const im of L) { root.remove(im); im.dispose(); } root.userData.batches = null; }
