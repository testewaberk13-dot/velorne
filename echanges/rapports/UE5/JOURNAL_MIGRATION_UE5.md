# Journal de migration vers Unreal Engine 5 (cumulatif)

Légende des statuts : **porté** (réécrit sous UE5) · **testé** (preuve fournie) · **incomplet** · **bloqué** · **à porter**.

| Date | Étape | Action | Statut | Preuve |
|---|---|---|---|---|
| 08/12/2026 | Phase 1 | Sauvegarde : branche `sauvegarde/avant-ue5` (`c92fcec`) poussée ; archive `git bundle --all` (53 références) ; étiquette locale (envoi refusé par le proxy) | fait | `git ls-remote` : branche présente |
| 08/12/2026 | Phase 1 | Inventaire du projet Godot | fait | `INVENTAIRE_GODOT.md` |
| 08/12/2026 | Phase 1 | Audit et plan de migration | proposé ; le créateur choisit de continuer sur son ThinkPad X270 avec UE 5.0.3 | `PHASE1_AUDIT_ET_PLAN_MIGRATION.md` |
| 08/12/2026 | Étape 1 | Règles en C++ indépendant d'Unreal (`ue5/Velorne/Source/Velorne/Core`) : dégâts, réactions élémentaires, brûlure et états, coups reçus, Magic Spin | **porté, testé ici** | `ue5/tests_core` : 6 215 vérifications, 0 échec (6 000 tirages et 6 scénarios de combat produits par le vrai code Godot) ; une erreur volontaire est bien détectée |
| 08/12/2026 | Étape 1 | Export de toutes les fiches de données en JSON pour Unreal (`ue5/Velorne/Content/Data`) + narration et monde | **porté, testé ici** | `tools/ue5/verifier_donnees.py` : 978/978 fiches, 20 472 champs comparés au texte des .tres, 0 écart |
| 08/12/2026 | Étape 1 | Projet Unreal 5.0 : module C++, chargement des données, pont vers le noyau de combat, héros provisoire (déplacement, course, saut, caméra épaule, visée, frappe, sort de Feu, Magic Spin), mannequins, tests d'automatisation, réglages légers | **écrit, non compilé** (Unreal absent de l'espace de Claude) | à compiler sur le PC du créateur : `Outils/compiler_et_tester.bat` |

## État des systèmes

| Système | Statut UE5 |
|---|---|
| Règles de dégâts, réactions élémentaires, brûlure, états | porté, testé (hors Unreal) |
| Coups reçus (garde, parade, esquive, garde brisée) | porté, testé (hors Unreal) |
| Magic Spin (5/25/35/25/10, garantie, double magie) | porté, testé (hors Unreal) |
| Données (978 fiches, narration, monde) | porté, testé (hors Unreal) |
| Héros, caméra épaule, commandes manette (D-004) | écrit, non compilé |
| Tous les autres systèmes du §3 du rapport de Phase 1 | à porter |
