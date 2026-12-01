# P2-02 — Terrain de Brumeval

Branche `godot/phase2-brumeval`. Statut : **programmé et testé** (GUT + captures en rendu réel). Pas encore joué par le créateur.

## Livré
- **Scène** `godot/scenes/phase2/brumeval.tscn` (`scripts/phase2/brumeval_world.gd`). Elle étend la scène validée de la Phase 1 : héros, caméra, sorts, armes, lévitation, HUD et sauvegarde sont repris tels quels.
- **Données réelles de jeu3d gelé** : nouvel extrait `godot/data/brumeval/brumeval.json`, produit par `tools/export_jeu3d/export_brumeval.py`. Zone : tuiles 14–82 × 22–75, soit **68 × 53 m** (1 tuile = 1 m comme en Phase 1).
  - Carte du sol (terre, herbe, eau), décors (465), PNJ (32), points d'apparition (13), lieux de quêtes (9), coffres (3), limites du village, Cercle des Arcanes.
  - **Correction signalée** : la carte du sol `WORLD.V` avait été classée à tort « état d'exécution » en G-02 et n'avait pas été exportée. C'est ici corrigé par un fichier séparé ; les fichiers bruts de G-02 ne sont pas modifiés.
- **Terrain** : maillage du sol coloré selon la carte de jeu3d.
  - Chemins et place en terre, herbe, eau.
  - **Collines** douces hors du village (jusqu'à 3 m), sol plat sur la place et les chemins.
  - Collision par champ de hauteurs.
- **Eau** : l'étang de jeu3d (ralentit à pied).
  - **Ruisseau et pont : PROPOSITION**. La directive les demande, jeu3d n'en a pas. Ruisseau tracé depuis « la source de la forêt » vers l'est, infranchissable à pied ; pont de bois sur le chemin du nord, survolable en lévitation.
- **Décors** : **261 objets posés** aux positions de jeu3d.
  - Arbres (chênes, pins, arbres sombres, arbres morts), buissons, rochers, minerai.
  - Palissade du village, lampadaires, tonneaux, caisses, enclume, fontaine, Cercle des Arcanes, sanctuaire, autel, tente, feux.
  - Collisions sur tout ce qui doit bloquer. Fleurs et herbes non reproduites.
- **Ambiance** : soleil avec ombres, ciel, brouillard léger (repris de la Phase 1).
- **Limites de zone** : murs invisibles sur les 4 bords.
  - **3 points de passage** marqués au sol : forêt de Sylvemousse au nord, camp gobelin à l'est, marais de Grisebrume au sud.
  - Message en y entrant : « disponible dans une prochaine phase ».

## Preuves
- `tests/test_p2_02_terrain.gd` (6 tests) :
  - données de jeu3d (l'étang est de l'eau, la place est en terre) ;
  - le héros marche sur le terrain ;
  - collines et place plate ;
  - **le ruisseau bloque, le pont permet de traverser** ;
  - **le héros ne sort pas de la zone** ;
  - les arbres bloquent.
- Toutes les suites : 201 sur 201. La scène Phase 1, réorganisée avec des points d'extension, passe toujours ses tests.
- Captures en rendu réel : place de départ, village vu d'en haut, pont et ruisseau, étang, collines du nord, héros arrêté à la limite est (x = 81,65 pour une limite à 82).

## Limites
- Herbes et fleurs non reproduites, arbres en formes simples (DA « stylisé 3D HD » provisoire).
- Les bâtiments arrivent en P2-03.
