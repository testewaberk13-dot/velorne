# P3 — Routes : rapport

Branche : `godot/p3-routes`, créée depuis `godot/p2-architecture` (`80130f6`). Rien n'a été fusionné dans `main`. `jeu3d.html`, `js3d/*` et `assets/demo/v4/*` ont seulement été lus.

## État

| Élément | Statut | Preuve |
|---|---|---|
| Export des routes de jeu3d (monde + village pilote) | programmé, testé | `tools/export_jeu3d/export_roads.mjs` → `godot/data/monde/roads.json` (39 tracés) |
| Graphe des routes, itinéraires, « sur la route » | programmé, testé | `godot/scripts/monde/road_network.gd` |
| Poteaux indicateurs aux croisements | programmé, testé, vu en rendu réel | `captures/p3_poteau_0.png` |
| Routes sur la carte du monde | programmé, vu en rendu réel | `captures/p3_carte_routes.png` |
| Option d'assistance « guide de route » | programmé, testé | `test_p3_routes.gd` |
| Validé par le créateur | non | — |

## Tests

Suite GUT complète réellement exécutée : **282/282** (29 334 assertions, 378 s). Sortie : `sortie_gut_complete.txt`. Six nouveaux tests dans `test_p3_routes.gd` ; aucun test existant n'a été modifié.

Captures en rendu réel : OpenGL sous Xvfb, machine sans GPU (llvmpipe). Ce n'est pas un rendu de téléphone.

## Constats

- Brumeval → Vasebourg (marais) par la route : moins de 40 m. Brumeval → camp d'Arkhan : environ 205 m par la route.
- La clairière du chef orc n'est reliée par aucune route (CHOIX 38).
- Les routes servent ensuite aux dangers de la route (P4) : `on_road`, `distance_to_road`, `route`.

## Choix à valider

CHOIX 36 à 41. La règle de collaboration du 01/12 a été ajoutée à `CLAUDE.md`.
