# N3 — Les trois dragons légendaires (02/12/2026)

Décision du créateur : boss 022 à 024, difficulté ultime, intégrés à l'histoire. Branche : `godot/n01-socle-narratif`.

## Fichiers
**Créés**
- `godot/scripts/monde/dragon_ai.gd` (`DragonAI`) — IA des trois dragons.
- `godot/data/res/ennemis/boss_varkharys.tres`, `boss_neragor.tres`, `boss_tharzul.tres`.
- `godot/tests/test_n03_dragons.gd` — 7 tests.
- `narratif/DRAGONS_LEGENDAIRES.md` — fiches PvE, chronologie, vérification avec la Bible.

**Modifiés**
- `tools/narratif/arcs_12_17.py` (puis données arc15/arc16 régénérées) : quêtes `dr_varkharys`, `dr_neragor`, `dr_tharzul` et leurs dialogues ; verrous sur `q070`, `q072`, `a16_clans`.
- `godot/scripts/narratif/narr_saga.gd` : apparition des dragons avec leur IA (seulement une fois leur région chargée) ; conséquences sur le monde (`consequences_monde`), réappliquées au chargement d'une sauvegarde.
- `godot/scripts/phase1/player_controller_3d.gd` : `env_push`, poussée de courant ou de vent subie par le héros.
- `godot/data/narratif/saga.json` : liste des dragons, conséquences sur le monde.
- `godot/tests/test_n02_arcs_2_a_17.gd` : le déroulé complet passe par les quêtes des dragons.
- `CHOIX_A_VALIDER.md` (n° 107-112), `echanges/structure_monde/07_VALIDE.md`, `narratif/STRUCTURE_SAGA.md`, fiches `narratif/arcs/arc15_*`, `arc16_*`.

## Ce qui est réellement fait (programmé et testé en automatique)
- Trois comportements différents, sans aucune attaque commune, en trois phases chacun (détail dans `narratif/DRAGONS_LEGENDAIRES.md`).
- Chaque quête est obligatoire : elle verrouille une étape de l'histoire.
- Chaque défaite a une conséquence : la météo de la région change et l'étape de l'histoire se débloque.

## Partiel / non fait
- Pas de modèle 3D de dragon (corps provisoire) ni d'arène dédiée.
- Textes, chronologie, chiffres : PROPOSITION.
- Rien n'a été joué en main.

## Tests
- `test_n03_dragons`, 7/7 :
  - les trois boss sont enregistrés comme ultimes ;
  - toutes les attaques de chaque phase sont utilisées, aucune n'est partagée, chacune est annoncée au moins 0,9 s à l'avance ;
  - un abri atteignable existe et protège réellement ;
  - plongée sans invincibilité, tourbillon plus faible que la marche ;
  - charge statique ;
  - signal de défaite ;
  - intégration dans le monde : verrou de l'épreuve, Varkharys apparaît dans Cendrefeu avec son IA, sa défaite compte, la météo change et la conséquence survit à la sauvegarde.
- `test_n02` 5/5, `test_n01` 11/11.
- Suite complète : 381/383. Les 2 échecs venaient du test qui compte les ressources (+3 ennemis) ; il a été mis à jour, puis relancé seul : 11/11. La suite complète n'a pas été relancée après cette correction.

## À trancher par le créateur
- Bible 16.05 (première rencontre draconique = négociation) : contradiction avec un combat obligatoire dès l'arc 15.
- Défaite = retrait du dragon, et non sa mort ?
- Chronologie et verrous proposés (n° 108).
- Orthographe « Tharz ul » ou « Tharz'ul ».

## Complément N3b — Négociation avec le Grand Dragon (02/12, après-midi)
- Décision du créateur : la première rencontre avec un dragon est une négociation. Le Grand Dragon confie ses trois frères devenus fous. Vaincus, ils se retirent et remercient. Le seuil exige Néragor vaincu (validé). Le nom devient « Tharz'ul ».
- Nouvelle quête `a15_grand_dragon` (arc 15, après l'arrivée d'Odran, hauteurs de Hurlevents). Les quêtes des frères demandent la mission (`freres_mission`). Les textes de fin ont été réécrits (retrait et remerciement).
- Nouveau test `test_premiere_rencontre_negociation` : aucun dragon n'est combattu avant la négociation, la mission est confiée, les frères remercient et se retirent.
- Suite complète : **384/384, 33 607 assertions, 1 171 s**.
