# VÉLORNE — RAPPORT D'EXÉCUTION CLAUDE — M-01 / M-02

Date : 30/11/2026. Rédigé par Claude. Aucune validation finale du créateur n'est présumée.

## 1. Environnement
- Version exacte de Godot : 4.3.stable.official.77dcf97d8 (binaire officiel Linux x86_64, archive SHA-256 7de56444b130b10af84d19c7e0cf63cf9e9937ee4ba94364c3b7dd114253ca21).
- Version exacte de GUT : 9.4.0 (tag v9.4.0 du dépôt bitwes/Gut ; version indiquée par GUT pour Godot 4.3).
- Système d'exploitation : Linux 6.18 x86_64 (environnement cloud de Claude, Ubuntu 24.04), 2 cœurs, pas de GPU. Scène rendue sous Xvfb avec OpenGL logiciel (Mesa llvmpipe, pilote « Compatibility »).
- Commit de départ : 26f9fe9ede179906d4214f28730ad2078e02f64c (branche `main`).
- Commit final : le commit qui ajoute ce rapport sur la branche `godot/m01-m02` (identifiant donné dans le message de livraison au créateur).

## 2. Intégration
- **Emplacement** : le dépôt ne contenait aucun projet Godot. Le paquet est intégré dans un sous-dossier `godot/` (racine du projet Godot = `godot/project.godot`), sur une branche dédiée `godot/m01-m02`. Les chemins `res://` du paquet restent donc identiques ; aucune adaptation de chemin n'a été nécessaire. Ce choix d'emplacement est une **proposition** soumise au créateur.
- **Fichiers ajoutés** :
  - `godot/` : les 18 fichiers du paquet `velorne_M01_M02_complement.zip`, copiés à l'identique (empreintes SHA-256 vérifiées identiques à l'archive).
  - `godot/addons/gut/` : GUT 9.4.0 (copie du dossier `addons/gut` du tag v9.4.0), plus les fichiers `.import` générés par l'import Godot.
  - `godot/.gitignore` : une ligne `.godot/` (cache d'import de Godot, régénéré automatiquement ; non versionné).
  - `echanges/rapports/M-01_M-02/` : ce rapport, l'inventaire de réception et les preuves.
- **Fichiers modifiés** : aucun fichier existant du dépôt. Aucun fichier du paquet modifié (empreintes vérifiées après import et tests).
- **Conflits de fichiers** : aucun. Contrôle avant copie : aucun des chemins cibles n'existait ; copie en mode « ne jamais écraser ».
- **Sauvegarde effectuée** : tag Git annoté `sauvegarde-avant-m01-m02` sur le commit de départ ; travail isolé sur la branche `godot/m01-m02` (la branche `main` n'est pas touchée).
- **Configuration du projet préservée** : il n'existait pas de `project.godot` dans le dépôt ; celui du paquet est utilisé tel quel (`config/features = 4.3`, cohérent avec la version réellement utilisée — R-05).

## 3. M-01 — Gestionnaire des invocations
- 11 tests exécutés : oui, 11 (`res://tests/test_summon_slot_manager.gd`).
- Tests réussis : 11/11.
- Tests échoués : 0.
- Erreurs d'analyse : aucune (sortie d'import et de tests sans erreur ni avertissement).
- Corrections techniques : aucune.
- Décisions de gameplay préservées : oui. `MAX_SLOTS = 2`, `RESPAWN_DELAY_SEC = 60.0`, l'autre invocation reste active, aucun effet de progression sur le délai. Code non modifié.

## 4. M-02 — Scène de démonstration
- 5 tests exécutés : oui, 5 (`res://tests/test_slot_presenter.gd`).
- Tests réussis : 5/5.
- Tests échoués : 0.
- Scène lancée : oui, `res://scenes/m02/summon_demo.tscn`, en rendu réel (Xvfb + OpenGL logiciel), à partir d'une copie de travail du projet hors dépôt, pilotée par un script (`preuves/pilote_checklist.gd.txt`). Les clics sont simulés en émettant le signal `pressed` d'un bouton seulement s'il est actif ; le temps s'écoule en temps réel. Ce n'est pas un lancement F6 manuel dans l'éditeur.
- Checklist :

| Étape | Résultat | Observations | Preuve |
|---|---|---|---|
| 1. Lancement | PASS | Deux slots « libre », boutons « Perdre » désactivés, « Invoquer » actif. | captures/etape1_lancement.png |
| 2. Deux invocations | PASS | Slot 1 : Chasseur, slot 2 : Bouclier ; « Invoquer » désactivé. | captures/etape2_deux_invocations.png |
| 3. Perte du slot 1 | PASS | « Slot 1 : indisponible (60 s) », barre à 60/60 (pleine), slot 2 toujours « Bouclier », « Invoquer » désactivé. | captures/etape3_perte_slot1.png |
| 4. Vitesse x10 | PASS | Slot 1 libre après 5,96 s réelles ; « Invoquer » redevient actif. | captures/etape4_x10_slot1_libre.png |
| 5. Pertes à des instants différents | PASS (constat, sans arbitrage) | En x10 : slot 1 perdu à t = 0, slot 2 perdu à t = +2,01 s. Slot 1 libre 5,99 s après sa perte, slot 2 libre 5,98 s après la sienne. À la perte du slot 2, le slot 1 affichait « indisponible (40 s) » : son délai n'a pas été remis à zéro. Pendant 2 s, slot 1 libre et « Invoquer » actif alors que le slot 2 était encore indisponible (21 s). Chaque slot a donc son propre délai de 60 s. | captures/etape5_deux_delais.png, captures/etape5_fin.png, sortie_scene_m02.txt |
| 6. Aucune erreur en console | PASS pour le projet ; voir remarque | Aucune erreur provenant des scripts ou de la scène. Messages présents, dus à l'environnement : pas de carte son (erreurs ALSA, bascule sur le pilote audio factice) et V-Sync non pris en charge par le pilote logiciel. | sortie_scene_m02.txt |

- Captures fournies : 6 (étapes 1 à 5), dont les étapes 2 et 3 obligatoires.

## 5. Corrections effectuées
Aucune. Aucun fichier du paquet n'a été modifié.

## 6. Décisions et risques
- **C-09** : non arbitré, comportement non modifié. Constat factuel : le délai est attaché au slot libéré ; chaque slot a son propre compteur de 60 s ; perdre un second slot ne remet pas à zéro le délai du premier ; un slot libre peut être réutilisé pendant que l'autre est encore en délai (test `test_free_slot_usable_during_other_cooldown` et étape 5).
- **Risques R-01 à R-08** :
  - R-01 (tableaux typés) : aucun problème d'analyse.
  - R-02 (cache `class_name`) : `SummonSlotManager` et `SlotPresenter` résolus après un seul import.
  - R-03 (version GUT) : 9.4.0 installée et confirmée par la sortie (« GUT version: 9.4.0 »).
  - R-04 (`.tscn` écrit à la main) : chargé et instancié sans erreur. Il n'a pas été réenregistré par l'éditeur (pour ne rien modifier).
  - R-05 (`config/features` 4.3) : cohérent avec Godot 4.3 utilisé.
  - R-06 (API GUT `watch_signals`, `assert_signal_emit_count`) : fonctionne (test du signal `slot_ready` réussi).
  - R-07 (`ceil` et `%d`) : affichages « 60 s », « 40 s », « 21 s », « 1 s » conformes aux tests.
  - R-08 (conflit avec la configuration du dépôt) : aucun ; pas de `project.godot` préexistant.
- **Autres problèmes** :
  - Plugin GUT : non activé dans le paquet d'origine ; activé le 30/11 sur décision du créateur.
  - Anomalie A-05 (inventaire du paquet : 13 annoncés, 17 listés, 18 présents) : constatée, paquet non modifié. Explication :
    - **18 présents** : 17 fichiers listés dans le tableau d'`INVENTAIRE.md` + `INVENTAIRE.md` lui-même, qui ne se liste pas. Écart 17 → 18 entièrement expliqué.
    - **17 listés** : le tableau d'`INVENTAIRE.md` compte 17 lignes, toutes présentes dans l'archive (vérifié fichier par fichier).
    - **13 annoncés** : la phrase « 13 fichiers » ne correspond à aucun sous-ensemble confirmé. Hypothèse, non vérifiée : 17 − 4 = 13, si l'on retire les 4 fichiers de M-01 (`summon_slot_manager.gd`, `test_summon_slot_manager.gd`, `summon_slots_reference.py`, `test_reference.py`), qui pourraient faire partie des « 10 fichiers déjà reçus par ChatGPT » cités dans `INVENTAIRE.md` et `README.md`. Seul ChatGPT ou le créateur peut confirmer, à partir de la liste de ces 10 fichiers.
  - Décisions du créateur du 30/11 (après rapport) : voir DECISIONS.md, D-011 à D-017. Plugin GUT activé (commit séparé) ; 16/16 tests toujours réussis (`preuves/sortie_tests_gut_apres_plugin.txt`).
- **Propositions soumises au créateur** :
  - P-1 : garder le projet Godot dans `godot/` à l'intérieur du dépôt existant, ou créer un dépôt séparé.
  - P-2 : réenregistrer `summon_demo.tscn` depuis l'éditeur pour lui donner son format canonique (non fait).
  - P-3 : activer le plugin GUT dans `project.godot` — **approuvé et fait** le 30/11 (commit séparé, tests et code inchangés).
- **Modifications en attente** : réenregistrement de `summon_demo.tscn` (après validation F6 du créateur, commit séparé) ; fusion dans `main` (après validation locale du créateur).

## 7. Conclusion
- M-01 : **testé** (11/11 tests GUT réussis dans Godot 4.3 avec GUT 9.4.0).
- M-02 : **testé** (5/5 tests GUT réussis ; scène lancée en rendu réel ; checklist 6/6 exécutée avec preuves).
- Validation technique proposée : critères techniques de M-01 et M-02 remplis dans l'environnement de Claude.
- Points restant à vérifier : ouverture du projet dans l'éditeur Godot sur une machine du créateur et lancement F6 avec de vrais clics de souris ; comportement sur la machine cible.

Aucune validation finale du créateur n'est présumée.

## Annexes
- `preuves/sortie_import.txt` — sortie complète de l'import (`godot --headless --path . --import`).
- `preuves/sortie_tests_gut.txt` — sortie complète des 16 tests GUT (`godot --headless --path . -s addons/gut/gut_cmdln.gd -gdir=res://tests -gexit`).
- `preuves/sortie_scene_m02.txt` — sortie console du lancement de la scène et journal pas à pas de la checklist.
- `preuves/captures/` — 6 captures (étapes 1 à 5).
- `preuves/pilote_checklist.gd.txt` — script de pilotage utilisé (hors projet, conservé comme preuve).
- `preuves/env.txt` — système et version de Godot.
- `INVENTAIRE_RECEPTION_LOT1.md` — inventaire de réception avec empreintes SHA-256.
- Journal des corrections : aucune correction.
