# N4 — Région « Monde des Dragons » (02/12/2026)

Demande du créateur : construire la région de l'arc 16. Branche : `godot/n01-socle-narratif`.

## Fichiers
**Créés**
- `tools/monde/generer_region_dragons.py` → `godot/data/regions/dragons/region.json`.
- `godot/data/monde/regions_godot.json` (régions propres à Godot).
- `godot/scripts/monde/dragon_model.gd` (`DragonModel`), `godot/scripts/monde/dragon_decor.gd` (`DragonDecor`).
- `godot/tests/test_n04_monde_dragons.gd` — 4 tests.
- `narratif/MONDE_DES_DRAGONS.md`, captures `echanges/rapports/NARRATIF/captures_n4/` (8 images, rendu réel sous Xvfb).

**Modifiés**
- `region_node.gd` (régions procédurales, PNJ dragons), `region_manager.gd` (zones Godot, refuge), `world_map_ui.gd` (hors carte).
- `p2_npc.gd` (rôle « dragon »), `brumeval_world.gd` (refuges ajoutés au lieu d'être remplacés).
- `narr_saga.gd` (portails ; silhouette de dragon pour les trois frères).
- `saga.json` (portails, régions de l'arc 16), `tools/narratif/arcs_12_17.py` (arc 16 sur place).
- `tools/capture_p2.gd` (mode « dragons »).
- Tests existants : `test_p2a_regions` et `test_p6_regions` comptent maintenant les 21 régions de jeu3d à part de la région propre à Godot.

## Ce qui est réellement fait
Région chargeable (sol, relief, collisions, cases atteignables, 292 décors, 5 dragons qui parlent, 9 dragons de décor), portail aller-retour depuis le seuil de Hurlevents après l'arc 15, arc 16 joué sur place, Ysgarath présent et donneur de quêtes.

## Partiel
Formes simples, rendu assez gris, pas de musique. Rien n'a été joué en main.

## Tests
- `test_n04_monde_dragons`, 4/4 : déclaration hors carte sans chevauchement, chargement (lieux atteignables, PNJ dragons, dragons en vol, refuge), portail aller-retour (fermé avant l'arc 15, héros debout sur le sol), arc 16 sur place (Ysgarath, Gardien, Tharz'ul confié par Ysgarath).
- Suite complète : 387/388. Le seul échec venait de `test_p6_regions`, qui attendait des décors jeu3d et un boss dans chaque région, la nouvelle comprise. Le test a été corrigé et relancé seul : 5/5. La suite complète n'a pas été relancée après cette correction.
