# RAPPORT B-02 — Intérieurs en coupe, cycle jour/nuit, portes fermées la nuit

Branche `godot/p1b-brumeval-v4`. Non validé par le créateur.

## Conçu
Reprendre tels quels les comportements de jeu3d :
- `assets/demo/v4/core.js` : `KEYS`, `DAY`, `dayState`, `applyDay` ;
- `js3d/brumeval3d.js` : intérieurs en coupe, portes fermées la nuit, lumières ;
- `story.js` : textes des portes.

## Intégré
- `scripts/phase2/p2_day_night.gd` (`P2DayNight`) :
  - un jour complet en 8 minutes, départ à 9 h 30 ;
  - 7 heures clés de jeu3d (couleurs du soleil, de la lumière ambiante, du brouillard et du ciel), avec interpolation adoucie ;
  - soleil levé à l'est à 6 h et couché à l'ouest à 18 h, lune la nuit ;
  - heure affichée dans le suivi de quête.
- **Portes** : verrous de jeu3d (segment de ±0,7 m sur la façade) fermés de 22 h 30 à 6 h, sauf l'auberge et la chapelle, et sauf la porte du bâtiment où se trouve le héros. Touche G devant une porte : « La porte est verrouillée : on dort, à l'intérieur. » ou, pour les fausses portes (Aubert, Fenwick, ferme), « La porte est fermée à clé. » (textes de story.js). Invite « [G] Porte ».
- **Intérieurs en coupe** : le toit et l'étage du bâtiment où l'on se trouve sont masqués, dans les 6 bâtiments où l'on entre. La voûte de la grotte est maintenant séparée (export mis à jour) et se masque quand on y entre.
- **Lumières** : les 7 sources de jeu3d (lanternes, feu de forge) s'allument selon l'heure, comme `brumevalLights`.
- **Perron invisible** devant la chapelle, pour franchir la marche de 0,6 m du seuil (voir `CHOIX_A_VALIDER.md` n° 13).
- Heure sauvegardée.

## Testé
- `tests/test_b02_interieurs_jour_nuit.gd`, 8 tests :
  - cycle (vitesse, départ, 1 s = 0,05 h, jour, nuit, crépuscule) ;
  - portes verrouillées la nuit et ouvertes le jour, auberge et chapelle toujours ouvertes ;
  - entrée réelle de jour, à pied, dans l'échoppe ; porte d'Édran verrouillée la nuit ; la porte du bâtiment où l'on est ne se ferme pas ;
  - **les 6 intérieurs accessibles à pied**, toits masqués dedans et visibles dehors ;
  - textes des portes ;
  - lanternes et feu ;
  - voûte de la grotte ;
  - heure sauvegardée.
- **241 tests sur 241** : `sortie_gut_complete.txt`.
- Test adapté : `test_b01` compte maintenant 13 toits (12 bâtiments et la voûte de la grotte).
- Captures en rendu réel : place à 9 h 30, 13 h, 18 h 30 et 23 h ; intérieurs de l'auberge, de la chapelle et de la maison d'Édran ; porte d'Édran la nuit. Journal du pilote : « auberge : dedans = auberge ; toit visible = false » ; « porte d'Édran la nuit : La porte est verrouillée : on dort, à l'intérieur. »

## Reste à valider
L'ambiance des heures du jour (réglage des lumières, choix n° 12) et le perron invisible de la chapelle (n° 13).
