# RAPPORT B-06 — Sauvegarde du village, collisions, points d'apparition, zone sûre

Branche `godot/p1b-brumeval-v4`. Non validé par le créateur.

## Intégré
- **Sauvegarde** au format `vel_td_save_v1`, champs de jeu3d :
  - `flags.bru` : état du village pilote (secrets, objets, drapeaux, indices de la maison, réparation, fête, jour) ;
  - `flags.narr` : missions, indices, lieux découverts, événements, rencontres, journal, relations, réputation ;
  - inventaire du héros (`inv`) et heure.
- **Au chargement**, tout est restauré : évolution du village (échafaudage, toit neuf, fête, bibliothèque ouverte, yeux de la statue), routines des habitants (Torven à la maison des Vey, soirs de fête), visibilité des lieux de mission, présence des personnages. Une sauvegarde web sans ces champs donne un village et des missions vierges.
- **Collisions du village pilote** (B-01), **monde autour** (B-05), **13 points d'apparition** de jeu3d placés sur des cases atteignables, hors de la zone sûre Godot (décision 4) et hors du village pilote (choix n° 26).
- **Zone sûre** : aucun monstre n'y apparaît ni n'y poursuit le héros (B-01, P2-06).

## Testé
- `tests/test_b06_sauvegarde_village.gd`, 3 tests :
  - village et missions qui survivent au rechargement (11 vérifications) ;
  - sauvegarde web sans état du village ;
  - 13 points d'apparition : hors zone sûre, hors du village pilote, atteignables.
- **266 tests sur 266** : `sortie_gut_complete.txt`.
- **Pilote de la phase 1B en rendu réel** (`tools/pilote_p1b.gd`), 10 vérifications sur 10, avec de vrais événements d'entrée : marche ; entrée à pied dans l'auberge (toit masqué) ; réplique de Gwenna ; secret des initiales avec la touche G ; portes fermées la nuit ; sauvegarde puis reprise (secret et heure restaurés). 0 erreur Godot hors audio et V-Sync de la machine de test : `sortie_pilote_p1b.txt`.

## Mesures
Chargement de Brumeval : environ 2,4 s sans rendu et 9 s avec rendu, sur la machine de test (sans GPU, Mesa llvmpipe). **Ce n'est pas une mesure sur téléphone.**
