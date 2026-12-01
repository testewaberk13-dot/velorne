'use strict';
// =====================================================================
//  VÉLORNE 3D — ALLÈGEMENT DE LA LOGIQUE (P6, Sprint 1 · T2, 01/12/2026)
//  Le jeu d'origine (js/) n'est pas modifié : ce fichier enveloppe deux de ses fonctions.
//  1. PNJ lointains : un PNJ à plus d'environ 31 m du héros (hors du champ de dessin des personnages, 26 m) n'est mis à jour
//     qu'un pas de logique sur 8, avec le temps cumulé de ces 8 pas : il continue sa promenade au même rythme, en pas
//     plus longs, sans que personne ne le voie. Compagnons et PNJ proches : inchangés, à chaque pas.
//  2. Rattrapage sur téléphone : quand une image est très lente, le jeu rattrape le temps perdu en enchaînant jusqu'à 6 pas
//     de logique, ce qui rend l'image suivante encore plus lente. Sur écran tactile, au-delà de 3 pas dans la même image,
//     les pas suivants sont abandonnés : sous 20 images par seconde, le jeu ralentit légèrement au lieu de s'enliser.
//     Sur ordinateur, rien ne change.
// =====================================================================
(function () {
  const FAR_X = 1000, FAR_Y = 1000, EVERY = 8;
  const MOBILE_CAP = window.matchMedia && matchMedia('(pointer: coarse)').matches ? 3 : 0;
  const S = window.PERFLOGIC = { on: true, skipped: 0, dropped: 0, step: 0 };
  const upd = window.updateNpc;
  window.updateNpc = function (n, dt) {
    if (S.on && !n.comp && G.player) {
      const P = G.player;
      if (Math.abs(n.x - P.x) > FAR_X || Math.abs(n.y - P.y) > FAR_Y) {
        n._pdt = (n._pdt || 0) + dt; n._pk = ((n._pk == null ? Math.floor(Math.random() * EVERY) : n._pk) + 1) % EVERY;
        if (n._pk !== 0) { S.skipped++; return; }
        const d = n._pdt; n._pdt = 0; return upd.call(this, n, d);
      }
      if (n._pdt) { const d = n._pdt + dt; n._pdt = 0; return upd.call(this, n, d); } // revient près du héros : rattrape le temps en attente
    }
    return upd.call(this, n, dt);
  };
  if (MOBILE_CAP) {
    const tk = window.tick; let frameMark = -1, n = 0;
    requestAnimationFrame(function mark(t) { frameMark = t; n = 0; requestAnimationFrame(mark); });
    window.tick = function (dt) { if (S.on && ++n > MOBILE_CAP) { S.dropped++; return; } return tk.call(this, dt); };
  }
})();
