# RAPPORT B-01 — Terrain et bâtiments du Brumeval v4

Branche `godot/p1b-brumeval-v4`, issue de `1da1028` (Phase 2 validée). Rien n'est fusionné dans main.

## Conçu
Reconstruire le Brumeval de jeu3d **à partir du code du village pilote v4 lui-même**, et non plus de la couche 2D. Le village pilote (`assets/demo/v4/*.js`, lecture seule) est exécuté tel quel dans Chrome sans écran, puis sa géométrie et ses données sont exportées vers Godot. Ce sont donc les mêmes formes, couleurs et positions que dans jeu3d, sans recopie à la main.

## Généré
`tools/export_jeu3d/export_brumeval_v4.mjs` (Node + Chrome sans écran + GLTFExporter de three.js) produit `godot/data/brumeval_v4/` :
- `brumeval_v4_terrain.glb` : terrain sculpté de 150 × 150 m, avec les couleurs de sommets de jeu3d (chemins, berges, champs, roche, mousse) ;
- `brumeval_v4_village.glb` : 12 bâtiments, place, fontaine, étals, clôtures, ponts, puits… (50 344 triangles, fusionnés par matériau) ;
- `brumeval_v4_toits.glb` : toits et étages, séparés par bâtiment (pour les intérieurs en coupe) ;
- `brumeval_v4_instances.glb` + `.json` : 28 maillages partagés et **26 493 instances** (arbres, buissons, herbe, fleurs) avec leurs transformations et couleurs ;
- `brumeval_v4_eau.glb` : rivière, bassin et cascade ;
- `brumeval_v4.json` : 534 cercles et 81 segments de collision, bâtiments, 48 points d'intérêt, 15 interactions, portes, lanternes, 7 secrets, rivière, étang, pont, grotte, hauteurs `walkH` (grille de 0,5 m) et 60 points de contrôle (hauteur et blocage calculés par jeu3d).

Habitants, héros et animaux du village pilote **ne sont pas** figés dans la géométrie (34 sprites retirés : 8 habitants + 1 héros + 25 animaux). Ils seront recréés en B-03 et B-04. **Le chiffre de 25 animaux est donc vérifié.**

## Intégré
- `scripts/phase2/brumeval_v4.gd` (`P2BrumevalV4`) :
  - chargement des fichiers, MultiMesh pour les instances (herbe et détails retirés en qualité « performance ») ;
  - sol en HeightMapShape3D tiré de `walkH`, avec le pont en arc ;
  - collisions de jeu3d : cercles, segments, rives de la rivière sauf au pont, garde-corps, étang, bord à 70 m ;
  - fonctions `blocked()` et `nearestFree()` traduites de jeu3d.
- `BrumevalWorld` utilise le v4 par défaut. L'ancienne version (couche 2D) est **conservée** en mode `legacy_2d`, rien n'est supprimé.
  - **Remplacés** : terrain 2D, ruisseau, pont et « Auberge du Brouillard » inventés, limites de zone, taille du village (environ 80 × 58 m).
  - PNJ placés aux postes `POSTS` de jeu3d (Ancien Théobald, Borin, Maëlle, Isolde, Garde Aldric) ou décalés vers une case libre (Orvael, Kaelen), comme `placeEntity`.
  - Départ du héros comme dans jeu3d (48,5 ; 66).
  - Texte du garde repris de `storyGate` (js/story.js).
  - Toit masqué quand le héros est dans un bâtiment (amorce de B-02).
- **Gardés tels quels** : combat, quête d'introduction, Magic Spin, sauvegarde, dialogues, ennemis (repositionnés, voir `CHOIX_A_VALIDER.md`), garde.

## Testé
- `tests/test_b01_brumeval_v4.gd`, 8 tests :
  - village chargé : 12 bâtiments, 6 où l'on entre, 12 toits, 26 493 instances, 615 collisions, éléments inventés retirés ;
  - **hauteurs et blocages identiques à jeu3d** sur 60 points de contrôle (écart ≤ 0,3 m ; 0 case différente) ;
  - village de 81 × 58 m ;
  - départ au sol, marche qui suit le relief ;
  - rivière infranchissable, sauf par le pont ;
  - murs de la chapelle qui bloquent ;
  - bord du monde ;
  - PNJ à leurs postes, aucun monstre en zone sûre.
- **233 tests sur 233** (225 existants + 8), en 288 s : `sortie_gut_complete.txt`.
- **Tests adaptés** (signalés) :
  - `test_p2_02_terrain` et `test_p2_03_village` portent sur la version 2D : ils tournent désormais en mode `legacy_2d`, sans aucun autre changement ;
  - `test_p2_05` (garde) : sortie par la route du sud, puisque le nord est fermé par la falaise du v4 ;
  - `test_p2_06` (ennemis) : le héros est posé sur une case libre, du même côté de la rivière que l'ennemi.
- Captures en rendu réel (Xvfb, rendu logiciel, 1 à 3 IPS, non représentatif) : place, vue haute, pont et rivière, cascade, auberge, chapelle, route du sud, grotte, ferme et grange.

## Mesures
Chargement de la scène : environ 2,5 s sans rendu (machine de test, sans GPU). Pas de mesure sur téléphone.

## Reste à valider par le créateur
L'aspect et la fidélité visuelle (jouer la scène), ainsi que les choix 1 à 11 de `CHOIX_A_VALIDER.md`.
