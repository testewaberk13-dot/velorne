# Godot 4 — état des lieux du dossier `godot/` et plan de transfert des données de `jeu3d` en Resources (.tres)

Date : 01/12/2026. Auteur : Claude. Décisions de référence : D-018 (`jeu3d` gelé, source de vérité des données), D-019 (Godot 4 en 3D native), D-020 (stylisé 3D HD).
Statut : **PROPOSITION de plan**, rien n'est encore transféré.

## 1. État des lieux de `godot/` (branche `godot/m01-m02`, commit `a72a65c`)

| Élément | Contenu | Utilité pour la suite |
|---|---|---|
| Projet | `project.godot` (Godot 4.3, `config/features` 4.3), préréglage d'export Web, plugin de tests GUT 9.4 activé (`addons/gut`) | À garder ; passer le rendu en **Forward+** (PC) / **Mobile** (téléphone) pour la 3D |
| M-01 | `scripts/summon/summon_slot_manager.gd` : 2 emplacements d'invocation, délai de 60 s par emplacement libéré (C-09) | **Réutilisable tel quel** (logique pure, sans affichage) |
| M-02 | démo d'emplacements (`scenes/m02`, `slot_presenter.gd`) | Interface 2D de test |
| M-03 à M-05 | arènes de prototype **en 2D** (`Node2D`) : joueur, ennemis, invocations Chasseur / Bouclier / Mage, capacités, énergie, effets simples | **Logique réutilisable** (règles, minuteries, énergie) ; **affichage à refaire en 3D** |
| Web | `scripts/web/touch_controls.gd`, `web_menu.gd` : commandes tactiles (joystick, boutons) | Réutilisable pour le tactile ; à adapter à une caméra 3D |
| Tests | 6 fichiers GUT, 82 tests (16 M-01/M-02, 13 M-03, 17 M-04, 27 M-05, 9 tactile), tous passés le 30/11 | À conserver ; servent de base aux tests des données |
| Docs | `ARCHITECTURE_ET_FONCTIONNEMENT.md`, `INVENTAIRE.md`, `RISQUES_ET_DECISIONS.md`, `HANDOFF_CLAUDE.md`… | Historique du paquet ChatGPT |

**Ce qui n'existe pas encore** : aucune scène 3D, aucun modèle, aucun matériau cell-shading, aucune donnée de jeu (compétences, objets, PNJ, quêtes), aucun système de combat 3D, aucune caméra 3D. M-05 n'est pas encore validé par le créateur, et rien n'est fusionné dans `main`.

## 2. Ce que contient `jeu3d` (mesuré dans le jeu le 01/12, page chargée)

| Donnée | Quantité | Où dans le code | Nature |
|---|---|---|---|
| Compétences | **402** en 39 familles (`GRIMOIRE`) | `js/magic3.js` + `js/mf_*.js` (27 familles historiques), `js3d/nm_core.js`, `nm_fams1/2.js`, `nm_ranged.js` (12 nouvelles) | **Données** (toutes) : id, nom, rôle, description, mana, recharge, couleur ; nouvelles : type, n°, gain, coût. **Comportement** : fonction `cast` propre à chaque compétence (code JS : dégâts, zones, durées) |
| Ennemis | 122 (`ENEMIES`) | `js/data.js`, `saga_data.js`, `bosses.js`, `row*.js` | Données (PV, dégâts, vitesse, résistances, boss) + IA par type dans `entities.js` |
| Objets | 156 (`REG`) : armes, armures, accessoires, matériaux | `js/registry.js` | Données |
| Styles d'armes | 7 (`STYLES`), 14 synergies arme × magie | `js/registry.js` | Données + effets en code |
| Races | 5 | `js/races.js` | Données |
| PNJ | 96 placés (dont les 60 PNJ nommés du cahier 2 en partie) | `js/world*.js`, `aventure_data*.js` | Données (nom, rôle, position, dialogues) |
| Missions et quêtes | 44 missions narratives (`MISSIONS`) + 42 quêtes secondaires (`SIDEQ`) | `aventure_data*.js`, `living.js`, `row*.js` | Données (étapes, récompenses, conditions) — conditions parfois en code |
| Monde | 26 zones (21 régions + sous-zones), carte 288 × 504 | `js/world.js`, `world2.js` | Données + génération procédurale |
| Règles | Magic Spin 5/25/35/25/10, garantie au 5ᵉ tirage, double magie 0,5 % ; formules de dégâts, statistiques, maîtrises | `magic*.js`, `stats.js`, `player.js` | Constantes + formules en code |

**Point clé** : les champs descriptifs s'exportent automatiquement. En revanche, **l'effet de chaque compétence est du code**. Les chiffres qui comptent (multiplicateur de dégâts, rayon, durée, nombre de projectiles…) sont écrits dans les fonctions `cast`, pas dans des tables. Le transfert demande donc d'extraire ces paramètres, pas seulement de copier des fiches.

## 3. Plan de transfert (PROPOSITION)

### Étape 1 — Modèle de données Godot (classes `Resource`)

Une classe GDScript par type de donnée, avec `class_name` et des propriétés `@export` typées :

- `SkillData` : `id`, `famille`, `emplacement` (C1…C11, ULT), `nom`, `role`, `description`, `cout_mana`, `recharge_s`, `couleur`, `type`, `gain`, `est_ultime`, `est_nouvelle` ; `effets: Array[EffectData]` ; `catalogue_concept`, `catalogue_visuel`, `catalogue_son` (textes du catalogue des 270, pour les effets visuels et sonores à venir).
- `EffectData` (et une sous-classe par archétype) : `ProjectileEffect` (vitesse, perforation, nombre, dispersion), `ZoneEffect` (rayon, durée, ticks), `LineEffect` (longueur, largeur), `DashEffect`, `BuffEffect`, `StatusEffect` (brûlure, gel, poison, ralentissement, étourdissement…), `SummonEffect` (lié à `SummonSlotManager`), `TransformEffect` (Orochi, Titan, Dragon… ; durée 4 min selon C-08), `ChainEffect`. Paramètres communs : `multiplicateur_degats`, `element`, `delai_s`, `cibles_max`.
- `FamilyData` (39) : nom, couleur, rareté du Magic Spin, liste de `SkillData`.
- `EnemyData`, `ItemData`, `WeaponStyleData`, `SynergyData`, `RaceData`, `NpcData`, `QuestData` / `MissionData` (étapes typées : parler, examiner, atteindre, vaincre, réunir, choisir, attendre), `ZoneData`, `SpinRules` (taux 5/25/35/25/10 en lecture seule, garantie, double magie).

### Étape 2 — Export automatique depuis `jeu3d` (source de vérité)

- Un script de navigateur sans écran (le même outillage que les tests `t3d_270`) charge `jeu3d.html` au commit gelé `08c7b12`. Il parcourt `GRIMOIRE`, `ENEMIES`, `REG`, `STYLES`, `SYNERGIES`, les races, `WORLD.npcs`, `MISSIONS`, `SIDEQ`, `WORLD.zones` et les constantes du Magic Spin.
- Il écrit un JSON par catégorie dans `godot/data_source/` (fichiers versionnés, avec le commit d'origine et un comptage).
- Les fonctions sont exclues de l'export ; leur présence est notée (`a_un_effet_code: true`).

### Étape 3 — Paramètres des effets (la partie longue)

- Pour chaque compétence, le code de `cast` est relu et traduit en une liste d'`EffectData`. Méthode : par famille, à partir des primitives de `jeu3d` (`strikeEnemy`, `hitLine`, `spawnProj`, `rifts`, `burn` / `freeze` / `poison`…) ; chaque appel devient un effet typé avec ses chiffres.
- **Contrôle par la mesure** : pour chaque compétence, le banc des 402 de la Tâche 2 relève déjà les dégâts infligés à 4 cibles. Le même scénario rejoué dans Godot doit donner les **mêmes dégâts à ±5 %** et les mêmes statuts appliqués. Cela fait un test automatique par compétence.
- Les compétences au comportement unique (formes des 12 nouvelles magies, invocations des Dix Ombres, constructions de l'Architecte) reçoivent un `EffectData` spécifique ; il n'y a pas de forçage dans un archétype générique.
- **Volume estimé** : environ 25 archétypes couvrent la majorité ; les cas spécifiques restants sont estimés entre 40 et 60 compétences, à confirmer à la lecture.

### Étape 4 — Génération des `.tres`

- Un script Python (`godot/tools/json_vers_tres.py`) produit `godot/data/skills/<famille>/<id>.tres`, `godot/data/families/<famille>.tres`, `godot/data/enemies/*.tres`, etc., au format texte de Godot 4 (`[gd_resource type="Resource" script_class="SkillData" format=3]`).
- On évite ainsi d'ouvrir l'éditeur pour 400 fichiers, et les fichiers restent lisibles dans les différences Git.
- Un index par catégorie (`skill_index.tres`) donne le chargement par identifiant.

### Étape 5 — Tests GUT de conformité (sans éditeur)

- Comptages : 402 compétences, 39 familles, 270 historiques + 132 nouvelles, 122 ennemis, 156 objets, 7 styles, 5 races, 44 missions, 42 quêtes.
- Champs obligatoires remplis ; identifiants uniques ; noms identiques à la source.
- Magic Spin : taux exacts 5/25/35/25/10 (et test statistique sur 100 000 tirages), garantie au 5ᵉ tirage, double magie 0,5 %.
- Effets : chaque `SkillData` a au moins un `EffectData` valide ; scénario de dégâts identique à la mesure de `jeu3d` (étape 3).

### Étape 6 — Branchement progressif

1. Lecture seule : écran grimoire 3D listant les 402 compétences depuis les `.tres`.
2. Combat 3D minimal avec 1 famille complète (proposition : **Feu**, la plus documentée), puis extension famille par famille.
3. Les règles de M-01 à M-05 (emplacements, énergie, minuteries) sont réutilisées.

## 4. Ordre proposé et livrables

| Lot | Contenu | Livrable | Contrôle |
|---|---|---|---|
| G-01 | Classes `Resource` (étape 1) | `godot/scripts/data/*.gd` | Tests GUT de chargement |
| G-02 | Export JSON depuis `jeu3d` gelé (étape 2) | `godot/data_source/*.json` + comptages | Comptages identiques à la page |
| G-03 | Génération `.tres` des données descriptives (étape 4) : compétences (sans effets), ennemis, objets, styles, races, PNJ, quêtes, Spin | `godot/data/**.tres` | Tests de conformité (étape 5) |
| G-04 | Effets : famille Feu complète (étape 3) | `EffectData` Feu + tests de dégâts | Dégâts à ±5 % de `jeu3d` |
| G-05 | Effets des 38 autres familles, par lots de 4 à 5 familles | idem | idem |
| G-06 | Grimoire 3D en lecture seule + combat minimal Feu en 3D stylisée | scène 3D | Captures + tests |

Chaque lot a son commit séparé, son rapport, ses preuves et ses tests, et attend la validation du créateur avant le lot suivant.

## 5. Points à décider par le créateur

1. **Version de Godot** : rester en 4.3, version du paquet M-01/M-02 et des 82 tests, ou passer à une 4.x plus récente avant d'attaquer la 3D. Je recommande de décider avant G-01.
2. **Branche** : continuer sur `godot/m01-m02` (M-05 non validé, pas de fusion), ou ouvrir une branche `godot/v2-donnees` à partir d'elle.
3. **Ce qui n'est pas dans `jeu3d`** : les textes du catalogue des 270 et des 132, ainsi que la Bible technique v0.6. Faut-il les rattacher aux `SkillData` dès G-03, comme textes pour les effets visuels et sonores ?
4. **Ordre des familles** après Feu.
5. **D-008** (Unreal en parallèle) : l'arbitrage du 01/12 ne le mentionne pas ; je le laisse inchangé.
