# P5 — Quêtes de traque et reliques (avec compléments P3-b et P4-b) : rapport

Branche : `godot/p5-traques`, créée depuis `godot/p4-dangers-factions` (`3454a7e`). Rien n'a été fusionné dans `main`. jeu3d a seulement été lu.

En relisant le prompt V2 en entier avant P5, j'ai vu que deux points de P3 et P4 manquaient : les routes nommées et les factions criminelles. Je les ai ajoutés ici (P3-b, P4-b).

## État

| Élément | Statut | Preuve |
|---|---|---|
| P3-b : 5 routes nommées posées sur les chemins de jeu3d, raccords aux passages, borne, message, carte | programmé, testé | `named_routes.gd`, `test_p3_routes.gd` |
| P4-b : 5 factions criminelles, embuscades à leurre (tronc, campement, éboulement, fanal, blizzard) | programmé, testé | `criminal_factions.gd`, `test_p4_dangers.gd` |
| P5 : BountyHuntSystem, Q-CRIM-01 à 05, Écus Noirs, 7 reliques, tableau des primes | programmé, testé, vu en rendu réel | `bounty_hunt_system.gd`, `data/monde/reliques/`, `test_p5_traques.gd`, `captures/` |
| Corrections : maison abandonnée coupée par la limite sud (régression P2), panneau et souche inaccessibles | programmé, testé | `test_p5_corrections.gd` |
| Validé par le créateur | non | — |

## Tests

Suite GUT complète réellement exécutée : **306/306** (29 576 assertions, 429 s). Sortie : `sortie_gut_complete.txt`. Quinze nouveaux tests ; aucun test existant n'a été modifié.

Captures : OpenGL sous Xvfb, machine sans GPU (llvmpipe).

## Limites honnêtes

- Les repaires des chefs et les terrains des bandes sont dans des régions pas encore construites (Marais, Désert, Monts de Fer, Côte, Fjord). Dans le jeu actuel, on peut accepter une prime mais pas encore la terminer. Les tests passent par des appels directs, en forêt.
- Les effets passifs des reliques sont nommés mais pas programmés. Ils viendront avec P7 (combat), P10 (mines) et P11-O (plongée).
- Un seul commit pour P3-b, P4-b et P5, car les modifications touchent les mêmes fichiers.

## À confirmer par le créateur

CHOIX 58 : « Dorgan Bras-d'Enclume » (prompt V2) et l'homonymie « Dorgan » résolue en « Ulrik Braisefer » le 23/11. S'agit-il de deux personnages différents ?

## Choix à valider

CHOIX 48 à 58.
