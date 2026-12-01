# P2-01 — Fusion de la Phase 1 dans `main`

Statut : **fait et vérifié**. Fusion autorisée explicitement (Phase 1 validée par le créateur, D-025).

## Fusion
- `main` (`26f9fe9`) était un ancêtre direct de `godot/v2-donnees` (`8bf78fc`) : 29 commits d'avance, **aucun conflit**.
- Fusion en `--no-ff` pour garder un commit de fusion lisible : **`129fb76`** « Fusion de la Phase 1 (noyau jouable Godot 4.3) dans main ».
- Contenu entré dans `main` :
  - G-01 à G-04 (données, 954 `.tres`, famille Feu) ;
  - P1-01 à P1-14 (scène `godot/scenes/phase1/phase1_core.tscn`) ;
  - **l'historique de `godot/m01-m02`** (prototypes M-01 à M-05, inchangés), dont la Phase 1 dépend : projet Godot, GUT.

## Point signalé
- Les prototypes M-01 à M-05 entrent dans `main` **en même temps que la Phase 1**, parce qu'ils sont dans son historique. D-014 bloquait leur fusion jusqu'au test F6 du créateur. Les fichiers ne sont pas modifiés (`git diff` vide depuis `9d0a389`) et la scène principale du projet reste `m02/summon_demo` ; mais ils sont désormais dans `main`. Si le créateur voulait les en exclure, il faudrait une décision (pas de réécriture d'historique sans accord, pas de force push).

## Vérification après fusion (sur `main`)
- **195 tests GUT sur 195** (`captures/sortie_gut_apres_fusion.txt`).
- **Pilote de la scène Phase 1 en rendu OpenGL réel** : déplacement au clavier (3,05 m), verrouillage, **les 10 sorts touchent**, 0 erreur Godot hors audio (`captures/journal_pilote_p1_01.txt` et 13 captures).
- `jeu3d.html`, `jeu-2d.html`, `js/`, fichiers bruts de G-02 : inchangés.

## Suite
La Phase 2 se fait sur une nouvelle branche, `godot/phase2-brumeval`, créée depuis ce `main`.
