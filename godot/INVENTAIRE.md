# Inventaire du dossier M-01 + M-02 (complément)

Préparé le 30 novembre 2026, 13h29 (CET). 13 fichiers. Ce dossier complète les 10 fichiers déjà reçus par ChatGPT ; il ne remplace rien.

| Fichier | Rôle | Statut | Action attendue |
|---|---|---|---|
| `README.md` | Présentation du dossier | Rédigé | Lire |
| `ARCHITECTURE_ET_FONCTIONNEMENT.md` | Architecture et fonctionnement des scripts et scènes | Rédigé | Lire |
| `RISQUES_ET_DECISIONS.md` | Décisions, propositions, questions ouvertes, risques | Rédigé | Lire |
| `RAPPORT_TESTS.md` | Résultats exacts des 16 tests Python ; tests GUT non exécutés | Rédigé | Lire |
| `MISSION_CLAUDE.md` | Mission prête à exécuter pour Claude (principal) | Rédigé | Claude : suivre ; ChatGPT : valider |
| `INTEGRATION_DEPOT.md` | Ordre et règles d'intégration | Rédigé | Claude : appliquer |
| `CHECKLIST_GODOT.md` | Checklist de validation dans Godot | Rédigée, aucune case cochée | Claude : remplir |
| `HANDOFF_CLAUDE.md` | Ordre de lecture et statut pour Claude | Rédigé | Claude : lire |
| `project.godot` | Configuration du projet Godot | Écrit, jamais ouvert dans Godot | Claude : ne pas écraser un existant |
| `scripts/summon/summon_slot_manager.gd` | M-01 : règles des deux slots et du délai de 60 s | Écrit, non exécuté | Claude : intégrer, vérifier, tester |
| `scripts/m02/slot_presenter.gd` | M-02 : texte d'un slot | Écrit, non exécuté | Claude : intégrer, vérifier, tester |
| `scripts/m02/summon_demo.gd` | M-02 : script de la scène | Écrit, non exécuté | Claude : intégrer, lancer |
| `scenes/m02/summon_demo.tscn` | M-02 : scène de démonstration | Écrit à la main, jamais ouvert | Claude : ouvrir, lancer, réenregistrer |
| `tests/test_summon_slot_manager.gd` | 11 tests GUT de M-01 | Non exécutés | Claude : exécuter |
| `tests/test_slot_presenter.gd` | 5 tests GUT de M-02 | Non exécutés | Claude : exécuter |
| `reference/summon_slots_reference.py` | Modèle de référence Python | Exécuté via les tests | Conserver |
| `reference/test_reference.py` | 16 tests Python | Exécutés : 16 OK | Conserver |
