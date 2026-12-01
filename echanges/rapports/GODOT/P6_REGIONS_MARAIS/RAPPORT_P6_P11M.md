# P6 — Régions restantes, et P11-M — Marais de Grisebrume : rapport

Branche : `godot/p6-regions`, créée depuis `godot/p5-traques`. Rien n'a été fusionné dans `main`. jeu3d a seulement été lu.

## État

| Élément | Statut | Preuve |
|---|---|---|
| Export des 20 régions depuis jeu3d.html en cours d'exécution | programmé, exécuté | `tools/export_jeu3d/export_regions_monde.mjs` → `godot/data/regions/` (83 Mo) |
| Monde continu : chargement et déchargement des régions autour du héros, passages ouverts | programmé, testé | `region_streamer.gd`, `test_p6_regions.gd` |
| Contenu des régions : monstres (hors zones sûres, sur cases atteignables), boss, PNJ, coffres, eau | programmé, testé | `region_node.gd` |
| P11-M : marée de 8 min, terrains (peu profond, boue, tourbière), enlisement, sangsues, gaz, île engloutie, barque, planche pourrie réparable, feux-follets, retour au point sûr, boutique de Gobo, 4 quêtes | programmé, testé | `swamp_system.gd`, `region_quests.gd`, `test_p11m_marais.gd` |
| Validé par le créateur | non | — |

## Tests

Suite GUT complète réellement exécutée : 325 tests, dont 323 réussis. Les 2 échecs ont été corrigés juste après et revérifiés un par un :
- `test_g04` : l'eau est devenue lançable avec P7, le test attendait « famille non traduite » ;
- `test_b02` : attente d'images après une téléportation.

Sortie : `sortie_gut_complete.txt`. La suite complète est relancée en fin de P7.

Captures : OpenGL sous Xvfb, machine sans GPU (llvmpipe). Le chargement d'une région prend 70 à 200 ms en mode sans rendu ; ce n'est pas une mesure sur téléphone.

## Limites honnêtes

- Les PNJ des 20 régions ont une réplique générique ; leurs dialogues de jeu3d restent à porter.
- L'eau est un matériau simple : le shader de jeu3d n'est pas porté.
- La Mère Grisebrume (alpha) arrive en P12, la Faux du Marais Oublié en P9.

## Choix à valider

CHOIX 59 à 67.
