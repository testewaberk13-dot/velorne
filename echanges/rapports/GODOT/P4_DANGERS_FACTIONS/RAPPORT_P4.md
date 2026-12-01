# P4 — Dangers de la route et factions : rapport

Branche : `godot/p4-dangers-factions`, créée depuis `godot/p3-routes` (`fa7d114`). Rien n'a été fusionné dans `main`. jeu3d a seulement été lu.

## État

| Élément | Statut | Preuve |
|---|---|---|
| TravelHazardManager : événements dynamiques de jeu3d (voyageur, caravanier attaqué) | programmé, testé, vu en rendu réel | `godot/scripts/monde/travel_hazard_manager.gd` ; `captures/p4_*` |
| Rythme 120 s, puis 150 à 270 s, 70 %, calme requis, jamais en zone sûre | programmé, testé | `test_p4_dangers.gd` |
| Rumeurs (direction seulement) inscrites au journal | programmé, testé | idem |
| Caravane défendue : or, réputation « Garde des Routes », journal | programmé, testé | idem |
| Factions et réputation (9 factions, 7 rangs), sauvegarde `flags.rep` | programmé, testé | `godot/scripts/monde/factions.gd` |
| Option d'assistance « sans embuscade » | programmé, testé | idem |
| Validé par le créateur | non | — |

## Tests

Suite GUT complète réellement exécutée : **291/291** (29 381 assertions, 396 s). Sortie : `sortie_gut_complete.txt`. Neuf nouveaux tests ; aucun test existant n'a été modifié.

Captures en rendu réel : OpenGL sous Xvfb, machine sans GPU (llvmpipe). Les monstres gardent leur apparence provisoire de la Phase 1.

## Exigences de qualité

- Zones sûres : aucun événement ni monstre d'embuscade en zone sûre (testé).
- Pas de mort sans signal : message « Des cris ! » et créatures placées à quelques mètres (testé).
- Pas de barrière invisible ajoutée.
- L'IA des monstres est celle de la Phase 1 : pas plus de deux fois la même attaque d'affilée.

## Pas encore porté

Les effets des rangs de réputation (réductions, contrats de faction au panneau de Brumeval) et l'affichage de la réputation dans un menu.

## Choix à valider

CHOIX 42 à 47.
