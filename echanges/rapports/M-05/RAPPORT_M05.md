# VÉLORNE — RAPPORT D'EXÉCUTION CLAUDE — M-05 (trois invocations, capacités, énergie)

Date : 30/11/2026. Rédigé par Claude. Aucune validation finale du créateur n'est présumée.

## 1. Environnement
- Godot 4.3.stable.official.77dcf97d8 ; GUT 9.4.0 ; Linux x86_64 sans GPU (Xvfb, OpenGL logiciel) ; Chrome for Testing 153 pour la build Web.
- Commit de départ : 9135ea9 (branche `godot/m01-m02`). Commit M-05 : celui qui ajoute ce rapport (un seul commit pour la mission, build Web comprise).

## 2. Intégration
- **Architecture** : `M05Arena extends M04Arena`, `M05Creature extends M04Creature`, `M05Enemy extends M04Enemy`, `M05Fx extends M04Fx`. Les fichiers de M-01 à M-04 ne sont pas modifiés.
- **Fichiers ajoutés** : `godot/scripts/m05/` (arena, creature, enemy, fx), `godot/scenes/m05/m05_arena.tscn` (enregistrée par l'éditeur), `godot/tests/test_m05_arena.gd` (27 tests), `echanges/rapports/M-05/`.
- **Fichiers modifiés** :
  - `godot/scripts/web/touch_controls.gd` : disposition configurable (`apply_layout`), texte des petits boutons adapté. La disposition par défaut de M-03 et M-04 est inchangée.
  - `godot/scripts/web/web_menu.gd` : entrée M-05 ; passe l'arène en mode tactile et applique sa disposition.
  - `godot/tests/test_web_touch.gd` : +1 test (menu M-05).
  - `godot_web/` : build régénérée.
- Non modifiés : jeu web, `main`, `project.godot`, C-09, D-001, D-008.

## 3. Réalisation
| Demande | Réalisation |
|---|---|
| 1-2. Mage, choix entre 3, 2 actives maximum | Types : Chasseur, Bouclier, Mage ; plafond de 2 garanti par `SummonSlotManager` (M-01, non modifié). |
| 3. Statistiques | Chasseur : 35 PV, 8 dégâts / 0,7 s, vitesse 160 (rapide), portée 150 (distance). Bouclier : 80 PV, 5 dégâts / 1 s, vitesse 90 (lent), portée 36, ralentit l'ennemi frappé de 50 % pendant 1,5 s. Mage : 28 PV (fragile), 18 dégâts / 2 s (cadence lente), portée 120, zone de 60 px. |
| 4. Capacités avec recharge visible | Chasseur : **Tir perforant** (25 dégâts à tous les ennemis alignés sur 450 px ; 20 énergie ; 8 s). Bouclier : **Provocation** (les ennemis à 220 px le ciblent + bouclier de 30 PV pendant 5 s ; 25 énergie ; 12 s). Mage : **Explosion** (40 dégâts dans 110 px autour de l'ennemi le plus proche, jusqu'à 320 px ; 30 énergie ; 10 s). Touches C (slot 1) et V (slot 2), boutons souris, boutons tactiles « Cap. 1 » et « Cap. 2 ». État affiché sous chaque slot : « prête — n énergie » ou « recharge n s ». |
| 5. Énergie | Maximum 100, départ 60, +4 par seconde de temps de jeu, +15 par ennemi tué. Coûts d'invocation : 25 / 35 / 40. Jauge et valeur en haut de l'écran. Une capacité refusée (cible absente, recharge, énergie) ne coûte rien. |
| 6. Fiche rapide | Trois fiches permanentes : PV, dégâts, vitesse, portée (et zone), coût, capacité (coût, recharge, effet). |
| 7. Messages d'impossibilité | « aucun slot libre », « énergie insuffisante (x/y) », « aucun slot libre et énergie insuffisante (x/y) ». Pour les capacités : slot vide, recharge, énergie, aucune cible. Le bouton « Invoquer » reste cliquable pour que le message apparaisse ; il est grisé et marqué « × » quand l'invocation est impossible. |
| Défaut signalé : boutons tactiles sur l'arène | En mode tactile, l'arène est réduite (x 212 à 940) et les commandes sont placées sur les côtés. Un test vérifie qu'aucun bouton ni le joystick ne touche l'arène. |
| Défaut signalé : dégâts en mêlée | Un seul chiffre cumulé par cible (fenêtre de 0,45 s), un seul anneau d'impact ; couleur selon la cible (jaune : ennemi, rouge : créature). |
| Commandes | Clavier (ZQSD/flèches, Espace, Tab, 1-3, F, C, V, T, N, R), souris et pavé tactile (tous les boutons), tactile (joystick + 7 boutons). |

## 4. Tests GUT
- **82 tests au total, 82 réussis, 0 échec, 249 assertions** (`preuves/sortie_tests_gut.txt`). Avant M-05 : 54. Ajoutés : **28** (27 dans `test_m05_arena.gd` + 1 dans `test_web_touch.gd`).
- Couverture demandée :
  - statistiques distinctes ;
  - Mage invocable ;
  - 2 invocations actives maximum ;
  - consommation d'énergie (invocation et capacité), régénération, gain par ennemi tué ;
  - recharge des capacités ;
  - attaque à distance (frappe sans contact) ;
  - zone (attaque de base du Mage et Explosion limitée au rayon) ;
  - ralentissement (vitesse réellement divisée par 2) ;
  - attirance (la provocation change la cible) et bouclier qui absorbe ;
  - commandes tactiles (hors de l'arène, bouton qui déclenche la capacité, arène réduite en mode tactile, menu M-05).
- Couverture en plus : les 3 messages d'impossibilité, Tir perforant (alignés touchés, hors ligne intact), capacité sans cible refusée sans coût, recul des unités à distance, fusion des chiffres de dégâts, contenu des fiches, règles M-01 inchangées, remise à zéro de l'énergie.

## 5. Checklist
14/14 PASS — `CHECKLIST_M05.md` (10 captures bureau, 12 captures Web).

## 6. Corrections pendant la mission (code M-05 uniquement)
- **Équilibrage** : à la première partie pilotée, le Mage et le Chasseur mouraient en 9 s sans rien tuer, parce qu'ils restaient au contact de l'ennemi. Ajout d'un recul simple pour les unités à distance (s'écartent si l'ennemi est à moins de 70 px), plus un test.
- **Build Web** :
  - les symboles « ▶ » et « ✗ » s'affichaient comme des carrés (absents de la police intégrée), remplacés par « > » et « × » ;
  - libellés « Ennemi » et « Invoquer » coupés sur les petits boutons tactiles : taille de texte adaptée au bouton ;
  - message de droite tronqué : retour à la ligne automatique.
- Alignement de la fiche du Mage, qui était décalée vers le haut.

## 7. Décisions et risques
- **C-09** : non tranché, rien de modifié. **D-001 / D-008** : non touchées. Vitesse x10 sur tout le jeu : accepté provisoirement.
- **Propositions (non validées)** : toutes les valeurs numériques ; le choix des capacités parmi les options proposées (Tir perforant, Provocation avec bouclier, Explosion) ; le recul des unités à distance ; les touches C et V.
- **Limites connues** :
  - équilibrage provisoire : le duo Mage + Chasseur paraît maintenant très fort contre un ennemi seul (prévu en M-10, et M-06 ajoutera des vagues plus dures) ;
  - le Bouclier attire l'ennemi par provocation (capacité) et le ralentit par son attaque de base ; il n'a pas d'attraction « physique » ;
  - en format téléphone, le texte du haut de l'écran est petit (mise à l'échelle de toute l'interface 1152×648) ;
  - une seule cible prise en compte par la capacité Explosion (l'ennemi le plus proche) ;
  - formes simples, pas de sons (prévu en M-09).
- **Limites du test** : entrées envoyées par script (bureau) et touchers simulés par Chrome (Web), rendu logiciel, pas de carte son. Ni F6 manuel, ni appareil réel.

## 8. Conclusion
- M-05 : **testé** (82/82 tests GUT, checklist 14/14, build Web essayée en tactile simulé).
- À vérifier par le créateur dans Chrome : choisir les 3 classes, comprendre leurs différences, gérer l'énergie, utiliser une capacité.

Aucune validation finale du créateur n'est présumée. Aucune fusion dans `main`.
