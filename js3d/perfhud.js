// =====================================================================
//  VÉLORNE 3D — ÉCRAN DE MESURE (P8, Sprint 1 · T2, 01/12/2026)
//  Affiche, sur demande, les vrais chiffres de l'appareil : images par seconde, temps d'image (moyen et 95e centile),
//  appels de dessin et triangles (passage des ombres compris), temps par poste (logique, acteurs, effets, envoi WebGL),
//  qualité, personnages, particules, mémoire. Bouton « Copier » : les chiffres en texte, à recoller dans un rapport.
//  Ouverture : touche F3, ou adresse terminée par ?perf=1 (pratique sur téléphone). Rien n'est mesuré quand l'écran est fermé,
//  sauf le compteur d'appels de dessin, qui ne coûte qu'une addition par passage.
// =====================================================================
const HUD = { on: /[?&]perf=1/.test(location.search), el: null, dts: [], last: 0, calls: 0, tris: 0, acc: { calls: 0, tris: 0, n: 0 }, txt: '' };
function wrapRenderer() {
  const R = window.V3D && V3D.renderer; if (!R || R.__perf) return !!R; R.__perf = true;
  const orig = R.render.bind(R);
  R.render = function (s, c) { orig(s, c); HUD.calls += R.info.render.calls; HUD.tris += R.info.render.triangles; };
  return true;
}
function build() {
  const d = document.createElement('div'); d.id = 'perfhud';
  d.style.cssText = 'position:fixed;left:50%;top:6px;transform:translateX(-50%);z-index:99999;background:rgba(8,6,16,0.82);color:#e8f0ff;font:'+(matchMedia('(pointer: coarse)').matches?'9px':'11px')+'/1.3 monospace;padding:5px 8px;border:1px solid #6b5bd6;border-radius:6px;white-space:pre;pointer-events:auto;max-width:96vw';
  const t = document.createElement('div'); d.appendChild(t);
  const b = document.createElement('button'); b.textContent = 'Copier'; b.style.cssText = 'margin-top:4px;font:11px monospace;background:#3b2f7a;color:#fff;border:0;border-radius:4px;padding:3px 8px';
  b.onclick = e => { e.stopPropagation(); const s = HUD.txt + '\n' + navigator.userAgent; (navigator.clipboard ? navigator.clipboard.writeText(s) : Promise.reject()).then(() => { b.textContent = 'Copié'; setTimeout(() => b.textContent = 'Copier', 1200); }, () => { prompt('Chiffres :', s); }); };
  const x = document.createElement('button'); x.textContent = '×'; x.style.cssText = b.style.cssText + ';margin-left:6px'; x.onclick = e => { e.stopPropagation(); toggle(false); };
  d.appendChild(b); d.appendChild(x); document.body.appendChild(d); HUD.el = d; HUD.t = t;
}
function toggle(v) { HUD.on = v === undefined ? !HUD.on : v; if (HUD.el) HUD.el.style.display = HUD.on ? 'block' : 'none'; HUD.dts.length = 0; }
addEventListener('keydown', e => { if (e.code === 'F3') { e.preventDefault(); toggle(); } });
const r1 = v => (Math.round(v * 10) / 10).toFixed(1);
function loop(now) {
  requestAnimationFrame(loop);
  if (!wrapRenderer()) return;
  const dt = HUD.last ? now - HUD.last : 0; HUD.last = now;
  HUD.acc.calls += HUD.calls; HUD.acc.tris += HUD.tris; HUD.acc.n++; HUD.calls = 0; HUD.tris = 0;
  if (!HUD.on) { HUD.acc.calls = HUD.acc.tris = HUD.acc.n = 0; return; }
  if (!HUD.el) build();
  if (dt > 0) { HUD.dts.push(dt); if (HUD.dts.length > 240) HUD.dts.shift(); }
  if (HUD.acc.n < 15 && now - (HUD.tTxt || 0) < 500) return; // texte rafraîchi environ 4 fois par seconde (au moins toutes les 0,5 s)
  HUD.tTxt = now;
  const s = HUD.dts.slice().sort((a, b) => a - b), n = s.length || 1, avg = s.reduce((a, b) => a + b, 0) / n, p95 = s[Math.max(0, Math.floor(n * 0.95) - 1)] || 0;
  const P = V3D.PROF || {}, G2 = window.G || {}, R = V3D.renderer, mem = performance.memory ? Math.round(performance.memory.usedJSHeapSize / 1048576) + ' Mo' : 'n.d.';
  const q = ['basse', 'moyenne', 'haute'][V3D.STATE.qual] + (V3D.STATE.auto ? ' (auto)' : '');
  const z = G2.zone ? G2.zone.name : '';
  HUD.txt = `Vélorne · mesure (F3)   ${z}
FPS ${r1(1000 / avg)}   image ${r1(avg)} ms   p95 ${r1(p95)} ms   pire ${r1(s[n - 1] || 0)} ms
appels de dessin ${Math.round(HUD.acc.calls / HUD.acc.n)}   triangles ${Math.round(HUD.acc.tris / HUD.acc.n).toLocaleString('fr-FR')}
3D (ms) : monde ${r1(P.world || 0)}  acteurs ${r1(P.actors || 0)}  effets ${r1(P.fx || 0)}  envoi WebGL ${r1(P.render || 0)}
qualité ${q}   rendu ${R.domElement.width}×${R.domElement.height}   personnages redessinés ${P.nAct || 0}
ennemis ${(G2.enemies || []).length}   particules ${(G2.parts || []).length}   effets ${(G2.mfx || []).length}
mémoire ${mem}   géométries ${R.info.memory.geometries}   textures ${R.info.memory.textures}   shaders ${(R.info.programs || []).length}`;
  HUD.t.textContent = HUD.txt; HUD.acc.calls = HUD.acc.tris = HUD.acc.n = 0;
}
requestAnimationFrame(loop);
window.PERFHUD = { toggle, state: HUD };
