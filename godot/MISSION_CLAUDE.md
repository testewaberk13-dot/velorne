# MISSION CLAUDE — Intégration et validation de M-01 et M-02

Préparée le 30 novembre 2026, 13h29 (CET). Moteur : Godot 4 ; jamais Unreal Engine 5.

## Récupérer
Ce dossier (`velorne_M01_M02_complement.zip`).

## Règles
Les décisions du créateur ne changent pas (`RISQUES_ET_DECISIONS.md`). Tu peux corriger seul : syntaxe GDScript, API GUT, chemins `res://`, format de scène, version de `project.godot`. Tu ne corriges pas seul : toute règle de jeu ; signale et propose. Ne supprime ni n'écrase rien sans autorisation. Ne déclare rien validé sans l'avoir exécuté.

## Placer les fichiers
`scripts/summon/`, `scripts/m02/`, `scenes/m02/`, `tests/`, `reference/`. Ne copie pas `project.godot` s'il existe déjà dans le dépôt.

## Dépendances
Godot 4.x (version à confirmer) ; GUT 9 dans `addons/gut` (non fourni).

## Commandes
```
godot --headless --path . --import
godot --headless --path . -s addons/gut/gut_cmdln.gd -gdir=res://tests -gexit
```
Attendu : 16 tests exécutés, 0 échec.

## Tests manuels
`CHECKLIST_GODOT.md`.

## Résultats à transmettre au créateur et à ChatGPT
Versions de Godot et GUT ; sortie complète des tests ; checklist remplie ; captures ; liste des corrections (fichier, ligne, cause) ; incompatibilités découvertes avec propositions ; chemins réels dans le dépôt.

## Critères de validation
M-01 : les 11 tests de `test_summon_slot_manager.gd` passent, aucune erreur d'analyse, aucune règle modifiée. M-02 : les 5 tests de `test_slot_presenter.gd` passent, la scène se lance, la checklist est OK, captures fournies. Validation finale : le créateur.
