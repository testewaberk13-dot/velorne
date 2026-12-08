# PROJECT_STATUS.md — État du projet (27/11/2026)

Légende : **Testé (simulation)** = vérifié par script dans un navigateur automatisé, sans appareil réel. **Non vérifié sur appareil réel** = jamais essayé sur l'iPhone ou la manette PS5 du créateur.

## Version de référence
Jeu web 3D `jeu3d.html` (Three.js + logique JS de `js/`). Dernier commit de code : voir `git log`. Branche : `main`.

## Terminé et testé (simulation uniquement)
- 12 nouvelles familles de magie (132 compétences) : 132/132 lancées sans erreur dans le test automatisé ; mécaniques de jauges et formes testées.
- Transformations 3D (13 formes, 2 ultimes) : rendu vérifié par captures dans le navigateur automatisé.
- Écran des sorts (équipés / disponibles) et mode essai `?essai-magies` : testés ; la sauvegarde reste intacte en mode essai.
- Caméra épaule, visée L2, verrouillage R3, course : testés avec une manette simulée.
- Diagnostic manette sur l'écran titre : testé avec une manette simulée.

## Fait mais non vérifié sur appareil réel
- Sensibilité de la caméra à la manette PS5 (à juger en main).
- Combinaisons L1 + ← / → sur une vraie manette.
- Détection de la manette sur iPhone depuis l'icône d'écran d'accueil (correctif D-006).
- Performances sur iPhone.

## En cours / en attente
- Équilibrage des sorts à distance (à régler en jouant).
- Grande refonte annoncée par le créateur (moteur Unreal Engine 5 en parallèle) : non spécifiée.
- Mission VEL-0001 (audit d'environnement) : faite côté environnement de Claude (`echanges/rapports/VEL-0001.md`) ; à refaire sur la machine du créateur.
- Liaison ChatGPT ↔ Claude : mise en place via `echanges/` (D-009).

## Bugs connus
- Test « R2 sort 1 : temps de recharge » faux dans le script de test ; défaut du test, ancien, non lié à une régression connue.

## Dépendances bloquantes
- Unreal Engine 5 absent de l'environnement de Claude ; une machine du créateur avec Unreal est nécessaire.

## Prochaine étape recommandée
1. Le créateur décide de la visibilité du dépôt (D-010).
2. ChatGPT émet la première fiche de mission dans `echanges/missions/`.
3. Mission VEL-0001 sur la machine du créateur.

## Mise à jour du 30/11/2026 — Godot 4 (cadrage ChatGPT/créateur)
- Direction annoncée par le cadrage : Godot 4. D-001 / D-008 non encore marquées « remplacées » (autorisation du créateur attendue).
- M-01 (gestionnaire des invocations) : **testé** — 11/11 tests GUT, Godot 4.3 + GUT 9.4.0, dans l'environnement de Claude.
- M-02 (scène de démonstration) : **testé** — 5/5 tests GUT, scène lancée, checklist 6/6 avec captures.
- Branche `godot/m01-m02`, projet dans `godot/`. Rapport : `echanges/rapports/M-01_M-02/RAPPORT_M01_M02.md`.
- Validation finale du créateur : en attente. Non vérifié dans l'éditeur Godot sur la machine du créateur.

## Mise à jour du 30/11/2026 (soir) — M-03
- M-01 / M-02 : validés techniquement (contrôle indépendant de ChatGPT). Scène M-02 réenregistrée par l'éditeur (commit séparé). Fusion dans `main` bloquée jusqu'à la validation F6 du créateur.
- M-03 (arène jouable : joueur, 2 invocations, ennemi, délai 60 s, x10) : **testé** — 29/29 tests GUT (dont 13 nouveaux), checklist 7/7 avec captures, dans l'environnement de Claude. Rapport : `echanges/rapports/M-03/RAPPORT_M03.md`.
- Non vérifié par le créateur en F6 sur sa machine.

## Mise à jour du 30/11/2026 (nuit) — M-04 et build Web
- M-03 : validé techniquement (sous réserve du test F6 du créateur sur Chromebook). Vitesse x10 sur tout le jeu : acceptée provisoirement.
- M-04 (combat lisible) : **testé** — 46/46 tests GUT, checklist 10/10 avec captures (`echanges/rapports/M-04/RAPPORT_M04.md`).
- Build Web M-03 + M-04 avec commandes tactiles : **testée dans Chrome automatisé** (touchers simulés), 54/54 tests GUT ; non essayée sur appareil réel (`echanges/rapports/M-04/RAPPORT_BUILD_WEB.md`).
- `main`, jeu web, C-09, D-001, D-008 : inchangés.

## Mise à jour du 30/11/2026 — M-05
- M-05 (Chasseur / Bouclier / Mage, capacités C/V avec recharge, énergie, fiches, messages, commandes tactiles hors arène, dégâts regroupés) : **testé** — 82/82 tests GUT, checklist 14/14 ; build Web régénérée et essayée en tactile simulé. Rapport : `echanges/rapports/M-05/RAPPORT_M05.md`.
- En attente de la validation du créateur dans Chrome avant M-06.

## Mise à jour du 01/12/2026 — Godot : données (G-01 à G-04) et Phase 1 (noyau jouable)
- G-01 à G-04 : types de données, export de jeu3d gelé (176 tables), 954 Resources `.tres`, famille Feu traduite (0,00 % d'écart avec jeu3d). **Testés.**
- Phase 1 (P1-01 à P1-14) : scène `godot/scenes/phase1/phase1_core.tscn`, avec héros, caméra, 10 sorts de Feu, 7 armes, lévitation, dégâts, 5 ennemis avec IA, boss de test, HUD, sauvegarde et niveaux de qualité. **Testés** : 195/195 tests GUT, pilotes en rendu OpenGL réel avec captures. Rapport : `echanges/rapports/GODOT/P1-14/RAPPORT_PHASE1_FINAL.md`.
- **En attente** : test F6 et validation du créateur ; tests sur appareils réels. Branche `godot/v2-donnees`, non fusionnée.

## Mise à jour du 01/12/2026 (soir) — Godot : Phase 1 validée et fusionnée, Phase 2 « Brumeval jouable »
- Phase 1 validée par le créateur, fusionnée dans main (`129fb76`, D-025).
- Phase 2 (P2-01 à P2-08) : scène `godot/scenes/phase2/brumeval.tscn`, avec terrain et village de jeu3d, 7 PNJ, dialogues de jeu3d, quête d'introduction avec Magic Spin réel, 24 ennemis, sauvegarde et reprise. **Testés** : 225/225 tests GUT, pilote final en rendu réel 15/15. Rapport : `echanges/rapports/GODOT/P2-08/RAPPORT_PHASE2_FINAL.md`.
- **En attente** : validation du créateur (F6) ; arbitrages listés dans le rapport (Thobald / Théobald, limites du village, PROPOSITIONS). Branche `godot/phase2-brumeval`, non fusionnée.

## Mise à jour du 01/12/2026 (nuit) — Phase 1B : Brumeval fidèle au v4 (branche `godot/p1b-brumeval-v4`)
- Phase 2 (`1da1028`) validée par le créateur. Reconstruction fidèle de Brumeval v4 par-dessus, tâches B-01 à B-06 : terrain et 12 bâtiments du village pilote exportés de jeu3d, 6 intérieurs, jour/nuit, 8 habitants à routines, 25 animaux, 7 secrets, arc Q001-Q008, monde du jeu autour du village, sauvegarde `flags.bru` / `flags.narr`.
- **Testé** : 266/266 tests GUT, pilotes en rendu réel. Rapport : `echanges/rapports/GODOT/PHASE_1B/RAPPORT_PHASE_1B_FINAL.md`. Choix à valider : `CHOIX_A_VALIDER.md`.
- **En attente** : validation du créateur ; rien n'est fusionné dans main.

## Mise à jour du 02/12/2026 — Phases P2 à P12 (branches `godot/p2-architecture` … `godot/p12-alphas`)
- P2 à P5 (architecture, routes, dangers et factions, traques), puis P6 à P12 (20 régions, Marais, 39 familles de magie, finitions, armes cachées, mines, océan, alphas) : **programmés et testés**, 359/359 tests GUT sur le dernier commit.
- Rapport final : `echanges/rapports/GODOT/RAPPORT_FINAL_P6_A_P12.md`. Choix à valider : `CHOIX_A_VALIDER.md` (n° 30 à 89).
- **En attente** : validation du créateur, Magic Spin « style Youtopia » à spécifier, tests sur GPU et téléphone. Rien n'est fusionné dans main.


## N1 — Socle narratif (02/12/2026)
- Branche `godot/n01-socle-narratif` : moteur narratif piloté par données, arc 1 jouable (scènes de la Bible, Q057, Q058, Q061, Q064, Q059, Q060, A1-FIN), structure des 17 arcs dans `narratif/`. Suite complète : 371/371. Rapport : `echanges/rapports/NARRATIF/N1_SOCLE_NARRATIF_ARC01.md`.

## N2 — Arcs 2 à 17 (02/12/2026)
- Même branche : arcs 2-17 construits dans le moteur narratif (123 quêtes, 89 dialogues, 3 événements), saga jouable par le moteur jusqu'à la conclusion. Suite complète : 376/376. Rapport : `echanges/rapports/NARRATIF/N2_ARCS_02_17.md`. Testé en automatique seulement, pas en main.

## N3 — Dragons légendaires (02/12/2026)
- Boss 022 Varkharys, 023 Néragor, 024 Tharz'ul : IA dédiée (3 comportements distincts, difficulté ultime), quêtes obligatoires intégrées aux arcs 15-16, conséquences sur le monde. Textes et chronologie : PROPOSITION. Testé en automatique seulement. Rapport : `echanges/rapports/NARRATIF/N3_DRAGONS_LEGENDAIRES.md`.

## N4 — Monde des Dragons (02/12/2026)
- Région de l'arc 16 construite hors de la grille de jeu3d : portail depuis le seuil de Hurlevents, lieux de la Bible, dragons qui parlent (dont Ysgarath), arc 16 joué sur place. Formes simples. Testé en automatique et capturé en rendu réel, pas joué en main. Rapport : `echanges/rapports/NARRATIF/N4_MONDE_DES_DRAGONS.md`.

## Migration vers Unreal Engine 5 (08/12/2026)
- Décision du créateur : UE5 exclusivement (D-026). Godot devient une référence technique obsolète, conservée.
- Phase 1 faite : sauvegarde (branche `sauvegarde/avant-ue5`), inventaire, audit et plan (`echanges/rapports/UE5/`). Aucun système encore porté.
- Bloquant : PC du créateur capable de faire tourner UE5 (non confirmé) ; UE5 absent de l'espace de travail de Claude.
