# Vélorne sous Unreal Engine 5 — mode d'emploi pour le créateur

Version d'Unreal visée : **5.0** (celle installée sur le ThinkPad X270). Réglages légers : DirectX 11, sans Lumen ni ombres virtuelles.

## Ce qu'il y a dans ce projet (étape 1 de la migration)
- Les **règles du jeu en C++** (`Source/Velorne/Core`) : dégâts, réactions élémentaires, brûlure et états, coups reçus (garde, parade, esquive), Magic Spin. Elles donnent **exactement** les mêmes résultats que la version Godot (6 215 vérifications automatiques).
- **Toutes les données** du jeu (`Content/Data`) : 402 compétences, 39 familles, 125 ennemis, 96 PNJ, 156 objets, quêtes, 17 arcs narratifs… (978 fiches, vérifiées champ par champ).
- Un **héros jouable provisoire** (silhouette simple) : déplacement, course, saut, caméra épaule, visée, frappe et sort de Feu sur des mannequins, Magic Spin d'essai.

## À installer une seule fois
1. **Visual Studio Community 2022** (gratuit), avec la charge de travail **« Développement de jeux en C++ »**.
2. Unreal Engine 5.0 (déjà installé chez toi).

## Lancer
1. Dézippe le dossier `Velorne`.
2. Double-clique sur `Outils\compiler_et_tester.bat` : il compile le projet puis lance les tests. Sur ton portable, la première compilation peut prendre longtemps.
   Si Unreal n'est pas dans `C:\Program Files\Epic Games\UE_5.0`, glisse le dossier d'Unreal sur ce fichier, ou lance-le avec le chemin en paramètre.
3. Double-clique sur `Velorne.uproject` pour ouvrir l'éditeur.
4. Dans l'éditeur : **Paramètres → Échelonnabilité du moteur → Faible**, puis **Jouer**.

## Commandes
| Action | Clavier / souris | Manette PS5 |
|---|---|---|
| Bouger | ZQSD, WASD ou flèches | stick gauche |
| Caméra | souris | stick droit |
| Courir | Maj | L3 |
| Sauter | Espace | Croix |
| Viser | clic droit | L2 |
| Frapper | clic gauche | R2 |
| Sort de Feu (brûlure) | F | R1 |
| Magic Spin d'essai | P | Options |

## En cas de problème
Envoie-moi les fichiers `Outils\compilation.log` et `Outils\tests.log`. Si la carte de départ ne s'ouvre pas, crée un niveau « Basique » (Fichier → Nouveau niveau) puis clique sur Jouer.
