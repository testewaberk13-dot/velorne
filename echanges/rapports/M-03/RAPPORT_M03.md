# VÉLORNE — RAPPORT D'EXÉCUTION CLAUDE — M-03 (+ réenregistrement de la scène M-02)

Date : 30/11/2026. Rédigé par Claude. Aucune validation finale du créateur n'est présumée.

## 1. Environnement
- Version exacte de Godot : 4.3.stable.official.77dcf97d8.
- Version exacte de GUT : 9.4.0.
- Système d'exploitation : Linux 6.18 x86_64 (environnement cloud de Claude, Ubuntu 24.04), sans GPU. Scènes rendues sous Xvfb avec OpenGL logiciel (Mesa llvmpipe).
- Commit de départ : 4b1bed3 (branche `godot/m01-m02`).
- Commit du réenregistrement M-02 : 2901240 (commit séparé).
- Commit final M-03 : le commit qui ajoute ce rapport (identifiant donné dans le message de livraison).

## 2. Intégration
- **Fichiers ajoutés** :
  - `godot/scripts/m03/m03_arena.gd` : arène, boucle de jeu, interface, commandes.
  - `godot/scripts/m03/m03_creature.gd` : créature invoquée (PV, attaque, mort).
  - `godot/scripts/m03/m03_enemy.gd` : ennemi simple (déplacement, attaque, dégâts, disparition).
  - `godot/scripts/m03/m03_player.gd` : joueur (déplacement, attaque).
  - `godot/scenes/m03/m03_arena.tscn` : scène M-03, enregistrée par l'éditeur Godot.
  - `godot/tests/test_m03_arena.gd` : 13 tests GUT.
  - `echanges/rapports/M-03/` : ce rapport, la checklist et les preuves.
- **Fichiers modifiés** : `godot/scenes/m02/summon_demo.tscn` (réenregistrement, commit séparé 2901240). Aucun autre fichier existant n'a été modifié : `SummonSlotManager`, `SlotPresenter`, la scène et les tests de M-01/M-02 restent intacts. `project.godot` n'est pas modifié (scène principale toujours M-02 ; M-03 se lance avec F6 quand la scène est ouverte).
- **Conflits de fichiers** : aucun.
- **Jeu web et `main`** : non touchés. Aucune fusion.

## 3. Réenregistrement de `summon_demo.tscn` (mission 1)
- Méthode : la scène est ouverte puis enregistrée par l'**éditeur Godot 4.3** lui-même (`EditorInterface.save_scene()`). Pour cela, un greffon temporaire a été ajouté sur une copie de travail hors dépôt ; il n'existe pas dans le dépôt. Seul le fichier `.tscn` obtenu a été reporté.
- Différence obtenue : une seule ligne. L'éditeur ajoute l'identifiant `uid="uid://b15rl2mbi56so"` dans l'en-tête. Logique, nœuds et propriétés inchangés.
- Remarque : un réenregistrement par simple appel au sérialiseur (`ResourceSaver.save`) donnait un fichier identique octet par octet ; le fichier écrit à la main était donc déjà au format canonique, à l'identifiant près.
- 16/16 tests GUT réussis après réenregistrement (`../M-01_M-02/preuves/sortie_tests_gut_apres_reenregistrement.txt`).

## 4. M-03 — Arène jouable
### Ce qui est jouable
- **Joueur** : déplacement avec ZQSD (AZERTY) / WASD (QWERTY) ou les flèches ; attaque au corps à corps avec Espace ou J.
- **Choix de l'invocation** : 3 types (Chasseur, Bouclier, Lame), avec Tab, les touches 1 à 3 ou les boutons « < Invocation » / « Invocation > ».
- **Invocation** : F ou bouton « Invoquer ». Jusqu'à 2 créatures. Elles suivent le joueur, foncent sur l'ennemi le plus proche et l'attaquent au contact.
- **Ennemi** : il se dirige vers la créature vivante la plus proche, l'attaque, reçoit des dégâts et disparaît à 0 PV. Un nouvel ennemi apparaît 4 s (temps de jeu) après la mort du précédent ; la touche N ou un bouton en fait aussi apparaître un.
- **Mort d'une créature** : son slot passe « indisponible (60 s) », avec une barre qui se vide ; l'autre créature reste active.
- **Vitesse x10** : touche T ou bouton. Elle accélère tout le temps de jeu (combat et délais).
- Tous les boutons sont utilisables à la souris ; un journal des 3 derniers événements s'affiche en bas et dans la console (`[M03] …`).

### Règles implémentées et où elles sont garanties
| Règle | Implémentation | Test |
|---|---|---|
| Jusqu'à 2 créatures | `SummonSlotManager` de M-01 (`MAX_SLOTS = 2`), non modifié | test_two_summons_then_third_refused |
| PV, attaque basique, mort | `M03Creature.take_damage` / `step` / signal `died` | test_creature_attacks_enemy_in_range, test_enemy_can_kill_creature |
| Slot indisponible 60 s de temps de jeu après la mort | `died` → `manager.kill(slot)` ; `manager.tick(dt × vitesse)` | test_creature_death_makes_slot_unavailable, test_slot_available_again_after_60s_game_time |
| L'autre créature reste active | Le slot de l'autre créature n'est pas touché | test_creature_death_makes_slot_unavailable |
| Slot libre réutilisable pendant le délai de l'autre | Règle de M-01 | test_free_slot_reused_during_other_cooldown |
| Délais indépendants | Règle de M-01 | test_slot_cooldowns_are_independent |
| Vitesse x10 | `SPEEDS = [1, 10]`, appliquée au temps de jeu | test_speed_x10_counts_game_time |
| Ennemi : dégâts, mort, disparition | `M03Enemy.take_damage`, retrait de l'arène, `queue_free` | test_enemy_takes_damage_dies_and_disappears |

### Tests GUT
- **29 tests au total, 29 réussis, 0 échec, 69 assertions** : 11 de M-01 + 5 de M-02 + **13 nouveaux** de M-03 (`preuves/sortie_tests_gut.txt`).
- Les 13 tests de M-03 couvrent les 6 points demandés : invocation et occupation d'un slot ; deux invocations et blocage de la troisième ; mort d'une créature et slot indisponible ; réutilisation du slot libre pendant le délai de l'autre ; dégâts, mort et disparition de l'ennemi ; délais indépendants. S'y ajoutent : choix du type d'invocation, retour à la disponibilité après 60 s, vitesse x10 en temps de jeu, attaque d'une créature, déplacement de l'ennemi vers la créature la plus proche, mort d'une créature tuée par l'ennemi, attaque du joueur (dans et hors de portée).

### Checklist
7/7 PASS — détail, horodatage et captures dans `CHECKLIST_M03.md`. 8 captures dans `preuves/captures/`.

## 5. Corrections effectuées pendant la mission
Ces corrections concernent uniquement le nouveau code M-03 ; aucun fichier de M-01/M-02 n'est concerné.
- **Touches** : première version avec Q pour aller à gauche et A/E pour choisir l'invocation. Les touches « physiques » de Godot suivent la position QWERTY, ce qui aurait donné des commandes incohérentes sur AZERTY. Corrigé : déplacement WASD physique (= ZQSD sur AZERTY) et choix par Tab ou 1 à 3.
- **Affichage** : noms des unités tronqués et journal débordant sur l'aide (vus sur les captures). Corrigé : zone de texte élargie, aide déplacée sous les boutons, journal limité à 3 lignes.
- **Équilibrage de l'ennemi** : 90 PV et 9 dégâts au départ, ce qui ne suffisait pas à tuer une créature en combat. Passé à 120 PV, 14 dégâts par seconde, pour que la mort d'une créature soit observable en jeu. Valeurs de prototype (PROPOSITION). Deux tests ajustés pour ne plus dépendre des PV en dur (ils utilisent `max_hp`).
- **Ordre du journal** : « Ennemi vaincu » s'affichait avant le message du coup fatal ; il est maintenant affiché juste après.

## 6. Décisions et risques
- **C-09** : non tranché, rien de modifié. M-03 réutilise `SummonSlotManager` sans changement : le délai reste attaché au slot libéré, avec un délai indépendant par slot (accepté provisoirement, D-016).
- **D-001 / D-008** : non touchées.
- **Propositions (non validées)** :
  - noms et valeurs des 3 types d'invocation (PV, dégâts, vitesse), valeurs de l'ennemi et du joueur, délai de réapparition de l'ennemi (4 s) ;
  - la vitesse x10 accélère tout le temps de jeu, pas seulement les délais ; c'est ma lecture de « 60 s de temps de jeu ».
- **Limites connues** :
  - pas de collisions entre unités : elles peuvent se superposer pendant le combat (visible sur `m03_3a_combat.png`) ;
  - formes simples (cercles, carré, losange), pas de sprites ni d'animations ; pas de son ;
  - créatures et ennemi pilotés par une IA minimale (aller vers la cible la plus proche) ;
  - la position verticale d'apparition de l'ennemi est aléatoire : l'ordre des événements varie d'une partie à l'autre (par exemple, la créature peut mourir avant ou après la mort de l'ennemi) ;
  - pas de manette, pas de sauvegarde (hors périmètre).
- **Limites du test** : clics et touches envoyés par un script de pilotage (vrais événements Godot, mais pas une main humaine), écran virtuel Xvfb, OpenGL logiciel, pas de carte son, V-Sync non pris en charge. Lancement F6 dans l'éditeur non effectué.

## 7. Conclusion
- Réenregistrement M-02 : **fait et testé** (16/16 tests après réenregistrement).
- M-03 : **testé** (29/29 tests GUT, scène lancée en rendu réel, checklist 7/7 avec 8 captures).
- Points restant à vérifier par le créateur : ouverture dans Godot 4.3, F6 sur `scenes/m03/m03_arena.tscn`, jeu au clavier et à la souris, ressenti (vitesse, difficulté), 29 tests depuis le panneau GUT.

Aucune validation finale du créateur n'est présumée. Aucune fusion dans `main`.

## Annexes
- `preuves/sortie_import.txt`, `preuves/sortie_tests_gut.txt` (29 tests), `preuves/sortie_scene_m03.txt` (journal complet de la partie pilotée).
- `preuves/captures/` : 8 captures.
- `preuves/pilote_m03.gd.txt` : script de pilotage (hors projet).
- `preuves/sortie_editeur_enregistrement_m03.txt` : enregistrement de la scène M-03 par l'éditeur.
- `CHECKLIST_M03.md`.
