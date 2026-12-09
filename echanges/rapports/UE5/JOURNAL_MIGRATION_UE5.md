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

| 08/12/2026 | Étape 2 | Moteur narratif en C++ (état, conditions, effets, quêtes, dialogues, sauvegarde) | **porté, testé ici** | `test_narratif` : saga jouée de bout en bout (242 boucles, 353 actions) identique à Godot, 110 scènes de dialogue identiques, 894 vérifications |
| 08/12/2026 | Étape 2 | Magies : 10 sorts de Feu (traduction exacte), archétypes des 38 autres familles, lancement (mana, recharge, ultime, économie), effets au coup (Fourreau solaire, Cœur du volcan), flammes d'esquive | **porté, testé ici** | `test_magies` : 2 911 vérifications, 392 compétences de familles et 22 scénarios de Feu ; reculs comparés à 1e-5 près (Godot calcule en précision simple) |
| 08/12/2026 | Étape 2 | 7 styles d'armes : rythme, allonge, angle, recul, étourdissement, combos, lourde, ruée du katana, synergie Épée + Feu, garde, parade, esquive | **porté, testé ici** | `test_armes` : 701 vérifications sur la scène Phase 1 réelle de Godot ; 7 points exactement sur la limite d'angle écartés (arrondi de précision simple) ; flèches de l'arc pas encore portées |
| 08/12/2026 | Étape 2 | Réglages du corps (formes MakeHuman) | **porté, testé ici** | `test_apparence` : 3 400 vérifications |
| 08/12/2026 | Étape 2 | Personnage en FBX (corps, 8 coiffures, 6 mouvements) + script d'import Unreal (maillages, squelette, animations, matériaux) ; correction d'un défaut du générateur glTF (bornes min/max) | **prêt, non importé** | Blender relit les FBX : 31 os, 142 formes du corps, 6 animations ; import Unreal à faire sur le PC |
| 08/12/2026 | Étape 2 | Ponts Unreal : sous-système narratif, magies et armes dans le sous-système de combat, héros (coups légers et lourds, 7 armes, 10 sorts de Feu, vrai personnage animé s'il est importé) | **écrit, non compilé** | à compiler sur le PC du créateur |

## État des systèmes

| Système | Statut UE5 |
|---|---|
| Règles de dégâts, réactions élémentaires, brûlure, états | porté, testé (hors Unreal) |
| Coups reçus (garde, parade, esquive, garde brisée) | porté, testé (hors Unreal) |
| Magic Spin (5/25/35/25/10, garantie, double magie) | porté, testé (hors Unreal) |
| Données (978 fiches, narration, monde) | porté, testé (hors Unreal) |
| Moteur narratif (17 arcs, 134 quêtes, 129 dialogues) | porté, testé (hors Unreal) |
| Magies (39 familles, 402 compétences, lancement) | porté, testé (hors Unreal) |
| 7 styles d'armes (sauf flèches de l'arc) | porté, testé (hors Unreal) |
| Réglages du corps (formes MakeHuman) | porté, testé (hors Unreal) |
| Personnage animé (FBX + import automatique) | prêt, non importé |
| Héros, caméra épaule, commandes manette (D-004), ponts Unreal | écrit, non compilé |
| Cadre des boss (patterns JSON, directeur, ombre à retard, dangers auxiliaires, garde frontale, charges, feintes) | programmé, testé hors Unreal |
| Vaelor (12/12 : 10 patterns + ombre + Œil du Vide) | programmé, testé hors Unreal (155 vérifications) ; non compilé |
| Grakhul (9/9 patterns validés) | programmé, testé hors Unreal (117 vérifications) ; non compilé |
| Tous les autres systèmes du §3 du rapport de Phase 1 | à porter |

## 08/12/2026 — Boss : cadre commun et Vaelor (prototype vertical, décision D-027)

- **Programmé :** `Core/VelorneBoss.h/.cpp` (cadre des boss du dossier PvE v1.2, partie IV.1), `Content/Data/boss/vaelor.json`, acteur Unreal `AVelorneBoss` (`VelorneBossActor.h/.cpp`), apparition automatique de Vaelor à 18 m devant le héros, test d'automatisation `Velorne.Boss.Vaelor`.
- **Testé hors Unreal :** `tests_core/test_boss` — 149 vérifications, 0 échec : formes, règles d'équité au chargement, déterminisme, même combat à 30/60/120 images par seconde, jamais deux fois le même pattern, aucun pattern hors phase, pas d'écho avant la phase 2, budget de pression et respirations, pas d'attaque pendant la grâce, aucune rotation pendant l'actif, original et écho jamais simultanés, retard constant, VAE-10 (l'écho frappe Vaelor quand le joueur passe derrière), garde et riposte de VAE-03.
- **Pas encore :** compilation Unreal (PC non relié), VAE-11, points de vie du héros, animations et modèle de Vaelor, arène dédiée (bornes et point de l'ombre provisoires).
- **Non-régression :** les 5 autres suites (14 121 vérifications) passent toujours.

## 08/12/2026 (soir) — Vaelor complet, Grakhul, installation sur le PC du créateur

- **Installé sur le PC :** projet complet copié dans `Documents\Unreal Projects\vélrone\Velorne` (146 fichiers, dont le personnage). Unreal 5.0.3 trouvé dans `C:\Users\moham\Epic Games\UE_5.0`.
- **Première tentative de compilation :** échec « Platform Win64 is not a valid platform » (Visual Studio absent). Le créateur installe Visual Studio 2022 (Développement de jeux en C++, MSVC v143, SDK Windows 11 22621). Scripts `.bat` corrigés (fins de ligne Windows, chemin d'Unreal dans le dossier personnel).
- **Programmé et testé hors Unreal :** VAE-11 (Œil du Vide) et Grakhul (9 patterns). Toutes les suites passent : 6 215 + 894 + 2 911 + 701 + 3 400 + 155 + 117.

## 08/12/2026 (nuit) — Tous les boss écrits en données

- Programmé et testé (noyau C++, hors Unreal) : les 24 boss du dossier PvE v1.2 ont leur fichier de patterns (`Content/Data/boss/`). Vaelor et Grakhul à la main ; les 22 autres via `ue5/outils_dev/boss_dsl.py` (lots A à E).
- Nouvelles fonctions du cadre : ancres de volume (boss, joueur, prédiction, point fixe), leurres, visée prédictive, téléportation vers des points d'arène.
- `test_tous_boss` ajouté à `lancer.sh` : 2 693 vérifications, 0 échec. Toute la suite passe.
- Pas encore compilé dans Unreal (Visual Studio en cours d'installation chez le créateur). Pas testé en jeu. Seuls Vaelor et Grakhul apparaissent dans la carte d'essai.
- Reste propre à chaque boss : mécaniques d'arène, adds et jauges, listés dans le champ `_non_programme` de chaque fichier. Choix n° 140 à 143.

## 09/12/2026 — Migration complète : blocs 1 à 6 programmés (non compilés)

Programmé (code écrit, **pas encore compilé ni testé dans Unreal**, à la demande du créateur : tout tester à la fin) :
- Bloc 1, héros : vie, endurance, états, esquive, garde et parade, mort et reprise, lévitation, verrouillage, flèches, interface, sauvegarde (n° 149 à 151).
- Bloc 2, ennemis : IA de combat, télégraphes, projectiles et zones, réapparition ; les 24 boss lisent leur ennemi dans leur fiche (n° 152).
- Bloc 3, monde : 21 régions chargées autour du héros, objets en instances, collisions, eau, créatures, boss, PNJ, coffres ; conversations ; voyage rapide (n° 153 à 156).
- Bloc 4, Brumeval : village v4 et monde autour, murs, rivière, PNJ de l'introduction, habitants à routine, jour et nuit (n° 157, 158).
- Bloc 5, route : factions, dangers de voyage, embuscades, traques et tableau des primes (n° 159) ; armes cachées (n° 161).
- Bloc 6, invocations (n° 160).
- Copié sur le PC : `Downloads\VelorneUE` (code, données, archives du monde). Un seul script : `Outils\installer_tout.bat` (décompression, compilation, tests, import du monde).

Pas encore porté : océan, marais, mines, alphas de meute, routes nommées et carte du monde, Monde des Dragons (région procédurale), reliques et leurs effets, intérieurs et secrets de Brumeval, quête d'introduction propre à Brumeval, création de personnage et personnage animé importé, effets visuels des magies, sons et musique, systèmes jamais programmés même sous Godot (inventaire complet, équipement, fabrication, économie, compagnons).

## 09/12 (nuit) — premier passage réussi
- Compilation UE 5.0.3 réussie après 3 corrections (champ `Role` en conflit avec Actor, nom `UE` ambigu, `DeadTime` privé, variable `Hero` en double). 7 tests Unreal : 7 réussis. Import du monde : terminé sans erreur (814 maillages). **Le jeu n'a pas encore été lancé avec le monde.**
- Ajouté : alphas de meute (Gorrak, Mère Grisebrume, Grand Cerf Cendré) — programmé, noyau testé hors Unreal, non compilé.

## 09/12/2026 (nuit, suite) — crash carte graphique, mines, océan, dragons, marais, Brumeval
- Crash du jeu : la carte Intel HD 520 décrochait (DXGI_ERROR_DEVICE_HUNG) quand ~65 000 objets apparaissaient avec leurs ombres. Régions chargées une à une (2 s d'écart), décor sans ombres et dessiné à 60 m, réglages minimum forcés (commit 13cdc06). **Programmé, non testé sur le PC.**
- Mines complètes, grappin (touche J) — choix 167 (a26953f).
- Océan, arène des dragons, décor du Monde des Dragons, fin du marais, quêtes de région — choix 168 (fdbc65e).
- Brumeval : quête d'introduction, rituel du Magic Spin, vie du village et secrets — choix 169 (d0175b3).
- Tests hors Unreal : tous verts (dont mines 42, océan 19, dragons 12, marais 17, quêtes de région 9, intro 12, vie de Brumeval 17). **Rien de tout cela n'est encore compilé dans Unreal** : prochaine étape, `installer_tout.bat` sur le PC, puis lecture des journaux et correction en une passe.
- Bloc 7 (inventaire, équipement, fabrication, économie, compagnons) : non commencé, en attente des décisions du créateur (plan de migration §5).
