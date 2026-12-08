# Vélorne sous Unreal Engine 5 : plan de migration complet

Date : 08/12/2026 · Auteur : Claude · Demande du créateur : « tout ce qu'on a fait sur Godot, mets-le sur UE5 ».
Statut de ce document : **plan proposé** (ordre technique décidé par Claude, noté dans `CHOIX_A_VALIDER.md` n° 148). Rien de Godot n'est supprimé.

## 1. Ce qui existe déjà sous Unreal (vérifié le 08/12/2026 sur le PC du créateur)

| Élément | Statut |
|---|---|
| Projet UE 5.0.3 qui compile (VS 2019 14.29) | **compilé, testé** |
| 7 tests automatiques Unreal (Vaelor, Grakhul, données, armes et magies, combat, Magic Spin, saga) | **testé dans Unreal**, code de sortie 0 |
| Jeu qui démarre : héros, Vaelor, Grakhul, ennemis de la carte d'essai, frapper | **testé en main par le créateur** (frapper) |
| Règles : dégâts, réactions, brûlure, coups reçus, Magic Spin, magies (402 compétences), 7 styles d'armes | porté, testé |
| Données (978 fiches, 17 arcs, 134 quêtes, 129 dialogues, régions) | porté, testé |
| Cadre des boss + 24 boss en données | programmé ; testé hors Unreal (24 boss), dans Unreal (2 boss) |
| Héros, caméra épaule, manette | compilé ; frapper testé en main ; le reste (esquive, garde, sorts, manette) non testé en main |

## 2. Ce qui manque (inventaire Godot : 122 scripts, 9 scènes, 3,4 Go)

| Bloc Godot | Contenu | Volume | Sous Unreal |
|---|---|---|---|
| `phase1` | vie, mana, endurance, HUD, verrouillage de cible, lévitation, flèches, IA ennemie, sauvegarde | 22 scripts, 2 488 lignes | **à faire** |
| `monde` | 20 régions + Monde des Dragons, routes, océan, marais, factions, traques, mines, alphas, armes cachées, reliques, dangers de voyage, carte | 25 scripts, 3 235 lignes ; 94 Mo de données de régions | **à faire** |
| `phase2` | Brumeval v4 (village, 12 bâtiments, PNJ à routines, jour/nuit, dialogues, quête d'introduction) | 14 scripts, 3 253 lignes ; 26 Mo | **à faire** |
| `m02` à `m05`, `summon` | invocations (deux emplacements, délai de 60 s), arènes d'essai | 16 scripts, 1 100 lignes | **à faire** |
| `combat` (effets visuels par famille) | effets des 39 familles de magie | 8 scripts | règles portées ; **effets visuels à faire** |
| `vitrine` | création de personnage, humain réglable | 6 scripts | réglages portés ; **écran et import à faire** |
| Ressources | bibliothèque 3D (1,8 Go : créatures, donjon, kits, effets), personnage (59 Mo), 9 723 modèles .glb au total | | **conversion à faire** |

Non programmé même sous Godot (partie 5 des cahiers des charges) : inventaire complet, équipement et armures, fabrication, amélioration et éveil des armes, maîtrise des armes, économie, compagnons, transmogrification, sons et musique.

## 3. Ordre proposé (technique, décidé par Claude)

| Bloc | Contenu | Preuve attendue |
|---|---|---|
| **1. Héros complet** | points de vie, mana, endurance, mort et reprise, coups reçus branchés sur les boss, HUD, verrouillage de cible, lévitation, flèches de l'arc, sauvegarde | tests Unreal + jeu en main |
| **2. Ennemis et combats** | 125 ennemis (IA, apparition par zone, butin), arènes de boss avec leurs mécaniques propres (liste `_non_programme`), IA des dragons | tests + combat en main |
| **3. Monde** | conversion des modèles .glb vers un format Unreal ; terrain et objets des régions construits par le code à partir des données ; chargement par région ; routes et eau ; 20 régions | exploration en main |
| **4. Brumeval v4** | village, PNJ et routines, jour/nuit, interface de dialogue, quête d'introduction, Magic Spin | jouable de bout en bout |
| **5. Systèmes du monde** | factions, traques, dangers de voyage, mines, alphas, armes cachées, reliques, carte du monde | tests + en main |
| **6. Invocations** | emplacements, délai de 60 s, créatures | tests |
| **7. Interface et systèmes du §4** | HUD complet, inventaire, équipement, fabrication, économie… | à cadrer avec le créateur (lore et systèmes) |
| **8. Direction artistique** | dark fantasy réaliste (décision du 02/12), personnage animé importé, effets (Niagara), sons | captures sur le PC du créateur |

Chaque bloc : code, tests hors Unreal quand c'est possible, compilation et tests sur le PC du créateur, puis journal et `CHOIX_A_VALIDER.md`.

## 4. Contraintes à connaître

1. **PC du créateur : portable à 2 cœurs physiques.** La compilation complète prend 3 minutes, ce qui est bon. Mais le monde doit se charger **région par région** et rester léger (réglages bas déjà en place : DirectX 11, Lumen et ombres virtuelles coupés).
2. **Aucun fichier binaire Unreal dans le dépôt** (décision n° 129). Le monde et les personnages sont donc construits par le code à partir des données, et les modèles 3D convertis sont copiés sur le PC sans passer par GitHub.
3. **Modèles .glb** : Unreal 5.0 ne les lit pas directement. Conversion en FBX dans mon espace (méthode déjà utilisée pour le personnage, n° 131), puis copie sur le PC.
4. **Dossier du projet sans accent** : le vrai projet est maintenant `C:\Users\moham\Downloads\VelorneUE` (n° 144). L'ancien dossier `vélrone` n'est plus utilisé pour compiler.
5. **Rien n'est validé en jeu** tant que le créateur ne l'a pas joué : « testé par les tests » et « validé par le créateur » restent distincts.

## 5. Décisions qui resteront au créateur

- Tout ce qui touche au lore et aux systèmes nouveaux du §4 (inventaire, économie, fabrication, compagnons…).
- Plateformes (PC seul ou aussi consoles / iPhone), personnage MakeHuman ou MetaHuman (hors UE 5.0.3 : MetaHuman demande UE 5.1 ou plus).
- Toute suppression de l'ancien projet Godot.
