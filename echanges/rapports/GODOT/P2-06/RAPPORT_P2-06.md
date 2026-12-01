# RAPPORT P2-06 — Ennemis autour du village

Statut : **programmé et testé** (GUT sans écran + pilote en rendu réel). Non validé par le créateur.

## Contenu
- 13 points d'apparition de jeu3d (`brumeval.json`), soit **24 ennemis** : slimes, abeilles, serpents, gobelins, guerrier orc, lézards lanciers, mage noir, yeux. PV, dégâts, vitesses et portées viennent des fiches de jeu3d (`data/res/ennemis/*.tres`). Position tirée dans le rayon du point (graine fixe).
- IA de la Phase 1 (EnemyAI) : patrouille → alerte → poursuite → attaque télégraphiée (jaune, bleu ou rouge) → mort → réapparition. Profils par type (mêlée, charge, tir, coup de zone) : **paramètres de test**.
- Barres de vie, dégâts flottants, gains d'XP et d'or : systèmes de la Phase 1, réutilisés tels quels.
- Réapparition : 20 s (paramètre de test).
- **Zone sûre** de Brumeval reprise de jeu3d (`js/phaseA.js`, tuiles [26, 48, 72, 72]) : un monstre ne détecte pas le héros et abandonne la poursuite quand celui-ci y est.
- Modification de la Phase 1 : **ajout** facultatif `AggroComponent.safe_zone` dans `enemy_ai.gd` (vide par défaut, donc la Phase 1 ne change pas ; 195 tests de la Phase 1 toujours verts).

## Preuves
- `tests/test_p2_06_ennemis.gd`, 5 tests : apparitions et PV de jeu3d, patrouille, détection → poursuite → attaque avec dégâts réels au héros, mort à l'épée + barre de vie + événements de dégâts + réapparition, abandon en zone sûre. 5/5.
- Pilote en rendu réel : « gobelin : poursuite » ; « gobelin PV −13 / 42 » ; « gobelin vivant : false ». Captures `p2_06_*.png`.

## Points signalés
- jeu3d contient **deux limites** du village : `VILLAGE_BOUNDS` (valeur vivante [21, 31, 72, 72], utilisée par le garde) et la zone sûre [26, 48, 72, 72]. Plusieurs points d'apparition sont entre les deux : des monstres sont donc rencontrables avant la formation, comme dans jeu3d. À arbitrer si ce n'est pas voulu.
- Abeilles et yeux ont une portée 0 dans jeu3d : profils « charge » et « mêlée » choisis pour le test.
- 24 ennemis plus 7 PNJ : performances non mesurées sur un vrai téléphone (le rendu sous Xvfb, 3 à 5 IPS, n'est pas représentatif).
