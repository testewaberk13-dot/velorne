# Vélorne sous Unreal Engine 5 — mode d'emploi pour le créateur

Version d'Unreal visée : **5.0** (celle installée sur le ThinkPad X270). Réglages légers : DirectX 11, sans Lumen ni ombres virtuelles.

## Ce qu'il y a dans ce projet
- Les **règles du jeu en C++** (`Source/Velorne/Core`) : dégâts, réactions élémentaires, brûlure et états, coups reçus (garde, parade, esquive), Magic Spin. Elles donnent **exactement** les mêmes résultats que la version Godot (6 215 vérifications automatiques).
- **Toutes les données** du jeu (`Content/Data`) : 402 compétences, 39 familles, 125 ennemis, 96 PNJ, 156 objets, quêtes, 17 arcs narratifs… (978 fiches, vérifiées champ par champ).
- Le **moteur narratif** : les 17 arcs, 134 quêtes et 129 dialogues, mêmes résultats que Godot sur toute la saga.
- Les **magies** : les 10 sorts de Feu (traduction exacte du jeu) et les compétences des 38 autres familles, avec mana, recharges et ultime.
- Les **7 styles d'armes** : rythme, allonge, angle, combos, coup lourd, ruée du katana, synergie Épée + Feu, garde et parade.
- Le **vrai personnage** (corps humain réglable, 8 coiffures, 6 mouvements de capture réelle), à importer une fois (voir plus bas). Sans lui, une silhouette provisoire est affichée.
- Des **mannequins d'entraînement** dont les statistiques viennent des fiches d'ennemis.

## À installer une seule fois
1. **Visual Studio Community 2022** (gratuit), avec la charge de travail **« Développement de jeux en C++ »**.
2. Unreal Engine 5.0 (déjà installé chez toi).

## Lancer
1. Dézippe le dossier `Velorne`.
2. Double-clique sur `Outils\compiler_et_tester.bat` : il compile le projet puis lance les tests. Sur ton portable, la première compilation peut prendre longtemps.
   Si Unreal n'est pas dans `C:\Program Files\Epic Games\UE_5.0`, glisse le dossier d'Unreal sur ce fichier, ou lance-le avec le chemin en paramètre.
3. Double-clique sur `Velorne.uproject` pour ouvrir l'éditeur.
4. Dans l'éditeur : **Paramètres → Échelonnabilité du moteur → Faible**, puis **Jouer**.

## Importer le vrai personnage (une seule fois)
Les fichiers du personnage (`Ressources/Personnage/*.fbx`, environ 47 Mo) sont fournis à part (ou installés directement par Claude).
Double-clique ensuite sur `Outils\importer_personnage.bat` : il crée le personnage, ses coiffures, ses mouvements et ses matériaux dans le projet.

## Commandes
| Action | Clavier / souris | Manette PS5 |
|---|---|---|
| Bouger | ZQSD, WASD ou flèches | stick gauche |
| Caméra | souris | stick droit |
| Courir | Maj | L3 |
| Sauter | Espace | Croix |
| Viser | clic droit | L2 |
| Frapper | clic gauche | R2 |
| Coup lourd | E | Triangle |
| Changer d'arme (7 styles) | Tab | croix droite |
| Sorts de Feu F1 à F10 | touches 1 à 0 | — |
| Sort choisi | F | R1 (choix : croix haut / bas) |
| Magic Spin d'essai | P | Options |

## En cas de problème
Envoie-moi les fichiers `Outils\compilation.log` et `Outils\tests.log`. Si la carte de départ ne s'ouvre pas, crée un niveau « Basique » (Fichier → Nouveau niveau) puis clique sur Jouer.
