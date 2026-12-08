# Migration de Vélorne vers Unreal Engine 5 — Phase 1 : sauvegarde, audit et plan

Date : 08/12/2026 · Auteur : Claude · Décision source : créateur, 08/12/2026 (D-026)
Statut de ce document : **audit fait, plan proposé**. Aucun système n'est encore porté. Rien n'a été supprimé.

---

## 1. Sauvegarde (faite)

| Élément | Où | Statut |
|---|---|---|
| Branche de sauvegarde `sauvegarde/avant-ue5` (commit `c92fcec`, tout le travail Godot) | GitHub | poussée, vérifiée |
| Toutes les branches existantes (23) | GitHub | intactes, aucune modifiée |
| Archive complète du dépôt (`git bundle --all`, 53 références, 736 Mo) | espace de travail de Claude | créée, vérifiée |
| Étiquette `sauvegarde-avant-ue5` | locale | créée ; **l'envoi des étiquettes vers GitHub est refusé par le proxy de mon espace** : la branche de sauvegarde la remplace |

Attention : deux branches ne sont pas dans la branche Godot principale : `sprint1/v2.1` (12 commits, dernier état du jeu web `jeu3d`, D-021) et `g0-wip-jour1` (1 commit de travail). Elles sont conservées telles quelles. `sprint1/v2.1` contient la version de référence des données du jeu web.

## 2. État réel du projet

Le jeu existe aujourd'hui sous trois formes, toutes conservées :

1. **Jeu web gelé** (`jeu3d.html`, `js/`, `js3d/` : 92 fichiers, 15 860 lignes). Source de vérité des données (D-018) : 402 compétences, statistiques, PNJ, quêtes, formules de combat.
2. **Projet Godot 4.3** (`godot/`) : tout le développement du 30/11 au 07/12. 122 scripts (14 593 lignes), 394 tests automatiques, 978 fiches de données, 119 fichiers JSON (130 Mo), 9 scènes, 9 shaders.
3. **Documents de conception** : bibles, cahiers des charges, 17 arcs narratifs (`narratif/`), rapports (`echanges/`), 39 documents dans le Projet claude.ai.

Inventaire détaillé fichier par fichier : `INVENTAIRE_GODOT.md`.

Rappel honnête : tout ce qui suit a été **testé automatiquement dans mon espace de travail**. Seule la Phase 1 Godot a été validée en main par le créateur ; le reste n'a jamais été joué en main ni testé sur une vraie carte graphique.

## 3. Systèmes déjà programmés (sous Godot) — à porter

| Système | Contenu réel | Tests | Validé créateur |
|---|---|---|---|
| Données de jeu | 39 familles de magie, 402 compétences, 125 ennemis, 96 PNJ, 156 objets, 5 races, 7 styles d'armes, 14 synergies, 26 zones | oui | non |
| Personnage et caméra | déplacement, caméra épaule, visée, verrouillage, course, lévitation (combat aérien), manette | oui | **oui (Phase 1)** |
| Combat | dégâts (formules du jeu web), 9 types d'effets (projectile, zone, chaîne, ligne, ruée, renfort, état, invocation, transformation), jauges, 7 styles d'armes | oui | Phase 1 oui |
| Magies | 39 familles jouables, effets visuels par famille | oui | non |
| Invocations | gestionnaire d'emplacements, délai 60 s (M-01 à M-05) | oui | M-01/M-02 techniquement |
| Ennemis et boss | IA ennemie, IA de boss, 24 boss dont les 3 dragons légendaires (IA dédiée) | oui | non |
| Brumeval | village v4 fidèle, 12 bâtiments, 6 intérieurs, jour/nuit, 8 habitants à routines, 25 animaux, 7 secrets, quête d'introduction, Magic Spin (taux 5/25/35/25/10) | oui | Phase 2 oui |
| Monde ouvert | 20 régions + Monde des Dragons, chargement par région, routes nommées, dangers de voyage, factions, traques, mines, océan, marais, alphas, armes cachées, reliques, carte du monde | oui | non |
| Narration | moteur piloté par données, 17 arcs, 123 quêtes, 89 dialogues, saga jouable de bout en bout | oui | non |
| Sauvegarde | état du joueur, village, drapeaux narratifs | oui | non |
| Interface | HUD, dialogues, suivi de quête, carte, commandes tactiles | oui | non |
| Vitrine graphique | zone de forêt, personnage humain réglable (MakeHuman + capture de mouvement), écran de création | oui | non (jugé trop faible visuellement) |

## 4. Documenté mais pas encore programmé

D'après les cahiers des charges (Partie 5 notamment) : Spins d'armes et Spin exceptionnel, inventaire complet, équipement et armures, fabrication, amélioration et éveil des armes, maîtrise des armes, économie et marchands, compagnons IA, transmogrification, sons et musique. Le multijoueur et le PvP sont reportés (D-024).

## 5. Correspondance Godot → Unreal Engine 5

| Godot (existant) | Unreal Engine 5 (cible) |
|---|---|
| Fiches `.tres` et JSON | **Data Assets** et **DataTables** importés automatiquement depuis les mêmes données |
| Scripts GDScript | **C++** pour les systèmes, **Blueprints** pour l'assemblage et les réglages |
| Joueur, caméra, manette | `ACharacter` + Character Movement, Spring Arm, **Enhanced Input** (manette PS5) |
| Lévitation, combat aérien | mode de déplacement « vol » personnalisé du Character Movement |
| Compétences, effets, jauges, attributs | **Gameplay Ability System (GAS)** : capacités, effets, attributs, Gameplay Cues |
| Effets visuels | **Niagara** |
| IA ennemis, boss, dragons | AIController + **State Tree** ou Behavior Tree, EQS, navigation |
| Régions et chargement | **World Partition** + Data Layers |
| Routes, océan, marais | splines et PCG, plugin **Water** |
| Moteur narratif, quêtes, dialogues | sous-système C++ qui lit **les mêmes fichiers JSON** de narration |
| Interface | **UMG / CommonUI** |
| Sauvegarde | `USaveGame`, même structure de données |
| Personnage réglable | morph targets du modèle MakeHuman **ou MetaHuman** (décision créateur, §9) |
| Shaders `.gdshader` | **Matériaux** UE5 (Lumen, Nanite) |
| Tests GUT | **tests d'automatisation** UE5 + tests C++ indépendants du moteur |

## 6. Ressources récupérables

| Ressource | Réutilisable sous UE5 ? |
|---|---|
| Toutes les données (compétences, ennemis, PNJ, quêtes, narration, régions) | **oui, à 100 %**, par conversion automatique (vérifiable ici) |
| Documents de conception, lore, 17 arcs | oui, sans changement |
| Textures ambientCG et Poly Haven (CC0) | oui |
| Modèles GLB (créatures Grab3D, OpenGameArt, loup-garou, kits) | oui (import glTF d'UE5), à vérifier un par un |
| Personnage MakeHuman + animations de capture de mouvement | oui (morph targets, reciblage IK) |
| Kits Kenney, KayKit | importables, mais style cartoon : à écarter si la direction est réaliste |
| Scènes `.tscn`, shaders, scripts GDScript, tests GUT | **non** : à réécrire (le comportement et les tests servent de référence) |

Avec UE5, la direction graphique « vraie » que le créateur demande devient réaliste : bibliothèque **Quixel Megascans** (scans photo d'arbres, rochers, sols) et **MetaHuman** (humains réalistes). Leurs licences les réservent à des projets Unreal, ce qui convient ; conditions exactes à vérifier sur Fab avant usage.

## 7. Difficultés et risques

1. **Ordinateur du créateur — risque principal.** UE5 demande un PC Windows (ou Mac/Linux) avec une carte graphique dédiée, beaucoup de mémoire vive et environ 100 Go de disque libre. Un Chromebook ne peut pas faire tourner UE5. À confirmer avant tout.
2. **UE5 ne tourne pas dans mon espace de travail.** Je peux écrire le projet (C++, configuration, données, scripts d'import), mais je ne peux pas le compiler ni le lancer ici. Pour prouver que ça marche :
   - les règles de jeu (formules de dégâts, Spins, progression, saga) iront dans une bibliothèque C++ indépendante d'Unreal, **compilée et testée ici** contre les résultats de Godot et du jeu web ;
   - la partie Unreal sera compilée et testée **sur le PC du créateur**. Si son PC est relié à l'application Claude de bureau, je peux lancer moi-même la compilation et les tests ; sinon, le créateur lance une commande et me renvoie le résultat.
3. **Taille du dépôt.** Les fichiers Unreal (`.uasset`) sont lourds et binaires. Le stockage de gros fichiers sur GitHub (LFS) devient payant au-delà d'environ 1 Go. Pour ne pas dépenser d'argent, le plan garde dans Git les sources (C++, données, scripts d'import) et régénère les ressources lourdes sur le PC du créateur.
4. **Plateformes.** Le jeu web visait l'iPhone et la manette PS5. UE5 vise d'abord le PC et les consoles ; l'iPhone est possible mais sans les fonctions graphiques avancées (Lumen, Nanite). Décision créateur nécessaire.
5. **Ampleur.** C'est une réécriture technique complète. Le comportement de chaque système est conservé et vérifié par des tests, mais rien n'est automatique.
6. **Incohérence à arbitrer.** La mission parle de « huit familles d'armes ». Les documents officiels et les données en comptent **sept** (épée, sabre/katana, arc, faux, bouclier, dagues, lance) ; la Bible maîtresse précise de ne pas réintroduire le marteau sans validation. Je conserve sept tant que le créateur ne précise pas la huitième.
7. **Version.** Unreal Engine 5.8 est la dernière version d'UE5 annoncée (Epic prépare UE6). Je propose de cibler 5.8.

## 8. Ordre de migration recommandé

| Étape | Contenu | Preuve attendue |
|---|---|---|
| 0 | PC du créateur prêt, UE 5.8 installé | une capture de l'éditeur ouvert |
| 1 | Socle : projet UE5 C++ structuré, bibliothèque de règles testée ici, import automatique des données | tests C++ ici + compilation sur le PC |
| 2 | Personnage jouable : déplacement, caméra épaule, manette PS5, verrouillage, lévitation | test en main (équivalent Phase 1) |
| 3 | Combat (GAS) : attributs, formules, 7 styles d'armes, famille Feu en premier (référence G-04), puis les autres familles par lots (ordre D-022) | tests d'équivalence avec Godot |
| 4 | Ennemis, IA, boss, dragons | tests + combat en main |
| 5 | Brumeval : village, PNJ, dialogues, quête d'introduction, Magic Spin, sauvegarde | équivalent Phase 2 / 1B |
| 6 | Moteur narratif et 17 arcs (mêmes fichiers de données) | saga jouée de bout en bout par les tests |
| 7 | Monde : 20 régions en World Partition, routes, dangers, factions, traques, mines, océan, marais, alphas, armes cachées, Monde des Dragons | tests + exploration en main |
| 8 | Création de personnage et direction graphique réaliste (Megascans, Lumen, Nanite) | captures sur le PC du créateur |
| 9 | Interfaces, finitions, plateformes ; puis les systèmes du §4 | — |

Chaque étape : journal de migration, tests, statut « porté / testé / incomplet / bloqué ». L'ancien projet Godot reste en place jusqu'à la validation de son équivalent.

## 9. Décisions demandées au créateur

1. Quel PC pour Unreal (modèle, carte graphique, mémoire) ?
2. Huit familles d'armes : laquelle est la huitième, ou faut-il garder les sept officielles ?
3. Plateformes visées : PC seul, PC + consoles, ou aussi iPhone ?
4. Personnage : garder le modèle MakeHuman réglable, ou passer à MetaHuman (beaucoup plus réaliste) ?
5. Faut-il mettre à jour l'ancienne décision D-019 (Godot) en « remplacée » ? Je l'ai fait dans `DECISIONS.md` (D-026), puisque ta directive le demande ; dis-moi si tu préfères autrement.

## 10. Estimation réaliste

Estimation en temps de travail réel, en supposant que le créateur teste chaque étape sur son PC sous 1 à 2 jours :
- Étapes 1 et 2 (socle, personnage jouable) : environ **1 semaine**.
- Étapes 3 à 5 (combat, ennemis, Brumeval) : **2 à 3 semaines**.
- Étapes 6 et 7 (narration, monde complet) : **2 à 4 semaines**.
- Étape 8 (graphismes réalistes) : continue, en parallèle à partir de l'étape 2.

Retrouver sous UE5 tout ce qui existe sous Godot : **environ 5 à 8 semaines**. C'est une estimation : elle dépend surtout du rythme des tests sur le PC du créateur.
