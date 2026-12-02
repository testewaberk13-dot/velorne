# Rapport N1 — Socle narratif et technique, arc 1

**Mission :** ordre du 02/12/2026, « Démarrage immédiat de la construction narrative et du jeu ».
**Branche :** `godot/n01-socle-narratif`. Elle part de `docs/structure-monde`, qui contient le dossier de structure et tout le code jusqu'à P12. Rien n'est fusionné dans `main`.

## Fichiers créés

**Narratif (`narratif/`)**
- `README.md` : hiérarchie des références et marquage `bible` / `jeu3d` / `claude`.
- `STRUCTURE_SAGA.md` : les 17 arcs (fonction, régions, entrée et sortie, boss du jeu intégrés, révélations autorisées), les échos entre régions et le registre des mystères protégés.
- `arcs/arc01_les_jours_de_brumeval.md` : chronologie, distribution, 8 chapitres, 15 quêtes, états, conséquences, transition, reste à faire.
- `personnages/` : fiches de Théobald, Édran, Liora et Torven, Néria, Selyne, Bérick, Orlan, ainsi que des services de Brumeval (Aldric, Borin, Maëlle et Maëlys, Isolde, Thalor, Orvael, Kaelen, Ren, Sylwen, Kaël, Odran).
- `ARCHITECTURE_GODOT.md` : le moteur narratif.

**Godot**
- `scripts/narratif/` :
  - `narr_state.gd` (état d'un joueur, sérialisable) ;
  - `narr_logic.gd` (conditions et effets en JSON) ;
  - `narr_quests.gd` (quêtes à étapes) ;
  - `narr_dialogues.gd` (scènes à choix, répliques d'état) ;
  - `narr_director.gd` (événements et cinématiques) ;
  - `narr_saga.gd` (pont avec le monde).
- `data/narratif/` :
  - `saga.json` (17 arcs, entrées et sorties, PNJ placés par la saga) ;
  - `quetes/arc01.json` (15 quêtes) ;
  - `dialogues/arc01.json` (10 scènes, 17 jeux de répliques) ;
  - `evenements/arc01.json` (2 cinématiques).
- `tests/test_n01_socle_narratif.gd` : 11 tests.
- `tools/narratif/generer_quetes_arc01.py` : génère `arc01.json` et recopie mot pour mot les textes de jeu3d.

**Coordination :** `CHOIX_A_VALIDER.md` (n° 93 à 99), `echanges/structure_monde/07_VALIDE.md`, ce rapport.

## Fichiers modifiés (ajouts uniquement, rien de supprimé)

| Fichier | Modification |
|---|---|
| `brumeval_world.gd` | Création de la saga, sauvegarde et chargement dans `flags.saga` |
| `p2_dialogues.gd` | La saga parle en premier (étape ou scène), puis ses offres et répliques si l'ancien moteur n'a rien |
| `p2_narr.gd` | `narrDone` voit les quêtes de la saga ; un lieu examiné fait avancer les étapes « inspect » |
| `p1_combat_bridge.gd` | Nouveau signal `enemy_killed` |
| `p2_quest_hud.gd` | Le journal affiche l'arc en cours et les quêtes de la saga |

## Ce qui est réellement terminé (programmé, compilé, testé)

- **Le moteur narratif.** Des tests sans scène couvrent l'état, les conditions, les quêtes, les dialogues et le directeur.
- **Arc 1, scènes de la Bible jouables dans Brumeval :**
  - A (Aldric et Théobald), B (Théobald), C (Borin), D (Liora, qui lance Q004) ;
  - E (cinématique du matin après Q008), F (cinématique du mariage) ;
  - G (médaillon), H (Néria) ;
  - clôture (borne de l'est).
- **Nouvelles quêtes jouées par la saga :**
  - Q057, le mariage, avec sa cinématique ;
  - Q058, le médaillon, avec son choix ;
  - Q061, la dernière garde ;
  - Q064, Kaël, placé par la saga après Q008 ;
  - Q059 et Q060, quêtes longues ;
  - A1-FIN, qui fait passer l'arc courant à 2.
- **Sauvegarde :** un aller-retour par `save_extra` / `load_extra` restaure l'état de la saga.

Les tests de bout en bout vérifient Q057 complète (cinématique et récompense), Q058 avec son choix, Kaël présent après Q008, la clôture (`arc01_termine`, arc courant 2) et la sauvegarde.

## Ce qui est partiel

- **Q001 à Q008** restent jouées par l'ancien moteur P2Narr. Elles sont décrites dans le nouveau format, mais pas encore migrées.
- **Q002 :** l'étape Thalor de la Bible n'est pas ajoutée.
- **Grakhul :** le combat n'est pas une étape de quête dans Godot.
- **Mise en scène physique :** les cinématiques sont des dialogues avec fondu et message. Les PNJ ne se déplacent pas encore (Orlan à la borne, habitants au Chêne).
- **Arcs 2 à 17 :** la structure est écrite dans `STRUCTURE_SAGA.md` et les conditions d'arc existent dans `saga.json`. Leurs quêtes, dialogues et événements ne sont pas encore construits.
- **Relecture :** 14 jeux de répliques marqués `claude` attendent la relecture du créateur.

## Tests exécutés

- `test_n01_socle_narratif` : **11/11**, 116 vérifications.
- La première suite complète a révélé **2 régressions**, corrigées :
  1. Kaël posé sur une case de mur : il est désormais placé avec `nearest_free`.
  2. La scène B interceptait l'offre de la quête principale (Grakhul) pendant le tutoriel : elle exige maintenant que la quête principale soit acceptée.
- Les deux fichiers concernés repassent : `test_b01` 8/8, `test_p2_05` 4/4.
- **Seconde suite complète, sur le code final : 371/371 tests, 32 199 vérifications, 902 s**, avant les 359 tests de P12. Sortie : `N1_sortie_suite_complete.txt`.

## Blocages réels

- Aucun blocage technique.
- **Décisions du créateur nécessaires pour construire certains arcs :**
  - n° 95 : niveaux des régions selon l'ordre de la Bible ;
  - n° 97 : rattachement des Veilleurs et du Sans-Nom aux arcs 14 à 16.
- Les questions Q5 et Q8 à Q18 du dossier de structure restent ouvertes. Elles ne bloquent pas l'arc 2.

## Prochaine tâche concrète

**Arc 2 « Les sables qui se souviennent »** :
- `quetes/arc02.json`, avec les missions A2-01 à A2-08 de la Bible, la quête de Zahrak et Q063 ;
- `dialogues/arc02.json` (Nadir, Zaïra, Hakim, Oraz, Tarek, Bérick) ;
- `evenements/arc02.json` (tempête, poursuite) ;
- les nouvelles étapes de jeu nécessaires (escorte, ressources partagées) ;
- les tests.

En parallèle : migrer Q001 à Q008 vers la saga.
