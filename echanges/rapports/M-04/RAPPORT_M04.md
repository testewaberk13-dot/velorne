# VÉLORNE — RAPPORT D'EXÉCUTION CLAUDE — M-04 (combat lisible)

Date : 30/11/2026. Rédigé par Claude. Aucune validation finale du créateur n'est présumée.

## 1. Environnement
- Godot 4.3.stable.official.77dcf97d8 ; GUT 9.4.0 ; Linux 6.18 x86_64 (Ubuntu 24.04, sans GPU). Scènes rendues sous Xvfb avec OpenGL logiciel (Mesa llvmpipe).
- Commit de départ : 9be2e9f (branche `godot/m01-m02`).
- Commit final M-04 : le commit qui ajoute ce rapport (identifiant donné au créateur). La build Web fait l'objet d'un commit séparé.

## 2. Intégration
- **Architecture** : M-04 **hérite** de M-03 (`M04Arena extends M03Arena`, `M04Creature extends M03Creature`, etc.). Aucun fichier de M-01, M-02 ou M-03 n'a été modifié ; la scène M-03 reste jouable telle quelle.
- **Fichiers ajoutés** :
  - `godot/scripts/m04/m04_arena.gd` : séparation, indicateurs, bannière, compteurs, remise à zéro, interface.
  - `godot/scripts/m04/m04_creature.gd` : formes, icônes, barre de vie, élan d'attaque.
  - `godot/scripts/m04/m04_enemy.gd` : silhouette, barre de vie, élan d'attaque.
  - `godot/scripts/m04/m04_player.gd` : rayon de corps.
  - `godot/scripts/m04/m04_fx.gd` : effets d'impact, de dégâts flottants et de mort, purement visuels.
  - `godot/scenes/m04/m04_arena.tscn` : scène enregistrée par l'éditeur Godot.
  - `godot/tests/test_m04_arena.gd` : 17 tests GUT.
  - `echanges/rapports/M-04/` : rapport, checklist, preuves.
- **Fichiers modifiés** : aucun (ni `project.godot`, ni le jeu web, ni `main`).

## 3. Réalisation des 10 points
| # | Demande | Réalisation |
|---|---|---|
| 1 | Barres de vie | Barre bordée, 44 à 48 px, avec PV en chiffres, sur chaque créature et chaque ennemi. |
| 2 | Chasseur ≠ Bouclier | Forme, couleur et icône par type : triangle bleu « C », écu vert « B », losange violet « L ». |
| 3 | Effet d'attaque | Élan de 9 px vers la cible (0,15 s), flash, anneau d'impact, dégâts flottants. Déclenché par le nouveau signal `hit_landed`. |
| 4 | Effet de mort | Nœud `M04Fx` : fondu et rétrécissement, 12 particules, autodestruction après 0,7 s. Le slot est libéré immédiatement : l'effet est seulement visuel. |
| 5 | Séparation | `separate_units()` : deux corps qui se chevauchent sont écartés à parts égales, 2 passes par pas, sans moteur physique. Rayons : 14 px (créature), 15 px (ennemi), 13 px (joueur), plus un écart de 2 px. Les portées d'attaque restent supérieures à la distance de séparation, donc les attaques au contact restent possibles. |
| 6 | Indicateur de slot | `slot_state()` (« libre », « occupe », « indisponible ») et `slot_indicator_text()`, avec un code couleur. |
| 7 | « Slot N prêt » | Signal `slot_ready` du gestionnaire M-01 → bannière pendant 2 s et ligne de journal ; signal `slot_ready_shown` pour les tests. |
| 8 | Compteurs | « Ennemis tués » et « Invocations perdues », affichés en permanence. |
| 9 | Recommencer | Bouton et touche R. `reset()` libère les unités et les effets, recrée le gestionnaire (rebranché sur `slot_ready`), remet compteurs, choix et vitesse à zéro, replace le joueur et fait apparaître un ennemi. |
| 10 | Tests GUT | 17 nouveaux tests (voir §4). |

## 4. Tests GUT
- **46 tests au total, 46 réussis, 0 échec, 119 assertions** : 11 (M-01) + 5 (M-02) + 13 (M-03) + **17 (M-04)** (`preuves/sortie_tests_gut.txt`).
- Couverture M-04 :
  - dégâts : réduction des PV, attaque avec signal et effets ;
  - mort : effet de mort de la créature, mort et disparition de l'ennemi, autodestruction de l'effet ;
  - réapparition de l'ennemi (pas avant 4 s de temps de jeu, présent après) ;
  - séparation : unités superposées écartées, pas de chevauchement total en combat, attaque toujours possible ;
  - remise à zéro : état initial complet, un seul ennemi recréé, signal « prêt » fonctionnel après la remise à zéro ;
  - compteurs : ennemis tués et invocations perdues ;
  - indicateurs de slot : les 3 états et le compte à rebours ; message « Slot 1 prêt » ;
  - formes distinctes par type ;
  - règles M-01 inchangées dans M-04.

## 5. Checklist
10/10 PASS — détail et captures dans `CHECKLIST_M04.md` (8 captures).

## 6. Corrections pendant la mission (code M-04 uniquement)
- **Test** `test_attack_emits_hit_and_impact_effects` : il échouait au premier lancement (2 impacts au lieu de 1), parce que l'ennemi ripostait dans le même pas de simulation. Ce n'était pas un défaut du jeu. Correction du test : la riposte est neutralisée pendant ce pas pour isoler l'attaque de la créature.
- **Lisibilité** (vue sur les captures) : les libellés « Nom PV » se chevauchaient quand les unités étaient groupées. Ils sont remplacés par les seuls PV (forme et icône identifient le type). La bannière a été remontée en haut de l'arène pour ne plus masquer le joueur.
- **Accents** dans l'interface de M-04 (« prêt », « OCCUPÉ », « tués », « dégâts »).
- **Pilote** : les captures sont prises 2 à 3 images après l'événement, pour que le rendu le reflète.

## 7. Décisions et risques
- **C-09** : non tranché, rien de modifié (délai indépendant par slot, gestionnaire M-01 tel quel).
- **D-001 / D-008** : non touchées. **Vitesse x10** : accélère tout le jeu (accepté provisoirement).
- **Propositions (non validées)** : formes, couleurs, icônes ; durées des effets ; rayons et écart de séparation ; durée de la bannière (2 s) ; position de départ du joueur.
- **Limites connues** :
  - en mêlée serrée, les dégâts flottants et les barres restent proches les uns des autres (lisibles, mais denses) ;
  - la séparation peut pousser légèrement le joueur ;
  - toujours des formes simples, sans sprites ni son ;
  - l'apparition de l'ennemi est aléatoire, donc l'ordre des événements varie d'une partie à l'autre.
- **Limites du test** : entrées envoyées par un script (vrais événements Godot), Xvfb, OpenGL logiciel, pas de carte son, V-Sync non pris en charge. Pas de F6 manuel.

## 8. Conclusion
- M-04 : **testé** (46/46 tests GUT, checklist 10/10, 8 captures).
- À vérifier par le créateur : F6 sur `scenes/m04/m04_arena.tscn`, lisibilité et ressenti.

Aucune validation finale du créateur n'est présumée. Aucune fusion dans `main`.
