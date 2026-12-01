# Vélorne — dossier technique M-01 + M-02 (complément)

Régénéré le 30 novembre 2026, 13h29 (CET) à la demande du créateur, pour compléter les 10 fichiers déjà reçus par ChatGPT. Ce dossier est une réécriture, non comparée aux paquets précédents (non accessibles).

## Contenu
- `project.godot` : configuration du projet (scène principale = démo M-02).
- `scripts/summon/summon_slot_manager.gd` : M-01, les deux slots d'invocation et le délai de 60 s.
- `scripts/m02/slot_presenter.gd` : M-02, texte d'affichage d'un slot.
- `scripts/m02/summon_demo.gd` : M-02, script de la scène de démonstration.
- `scenes/m02/summon_demo.tscn` : M-02, scène.
- `tests/test_summon_slot_manager.gd` : 11 tests GUT de M-01 (non exécutés).
- `tests/test_slot_presenter.gd` : 5 tests GUT de M-02 (non exécutés).
- `reference/summon_slots_reference.py` et `reference/test_reference.py` : modèle de référence et ses 16 tests (exécutés, OK).

## Statut
Seul le modèle Python a été exécuté (16 tests OK). Le GDScript, la scène et les 16 tests GUT n'ont jamais été exécutés dans Godot. Rien n'a été intégré au dépôt.

## Pour Claude
Lire `MISSION_CLAUDE.md`, puis `CHECKLIST_GODOT.md` et `ARCHITECTURE_ET_FONCTIONNEMENT.md`.
