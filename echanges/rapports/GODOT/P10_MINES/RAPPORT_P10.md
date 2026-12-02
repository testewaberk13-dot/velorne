# P10 — Mines explorables : rapport

Branche : `godot/p10-mines`, créée depuis `godot/p9-armes-cachees`. Rien n'a été fusionné dans `main`.

| Élément | Statut |
|---|---|
| 3 mines (Mithral, Monts de Fer, Cavernes de Lave) : 3 niveaux de 12 salles, échelles, ascenseur, puits, au moins 2 chemins, refuge sûr, raccourci, salle d'alpha ou de boss, 9 gabarits, jamais deux salles identiques à la suite | programmé, testé |
| Entrées en surface près des refuges de jeu3d, sortie dans le refuge | programmé, testé |
| Éclairage (torche, lanterne à huile, lampes, obscurité 0 à 3, vision de mine), parois fissurées, filons (`MiningNode`), étais, ascenseur, éboulement signalé, leviers, rails | programmé, testé |
| Géométrie | boîtes provisoires (roche, sol, plafond) ; pas de modèles d'artiste |

Tests : ascenseur entraîné à vitesse ×1 et ×10 (le jeu remet `Engine.time_scale` à 1 hors visée : le test multiplie la vitesse de la plateforme). Suite GUT complète réellement exécutée : **341/341**.

CHOIX 77 à 79.
