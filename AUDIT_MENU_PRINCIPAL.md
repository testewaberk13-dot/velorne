# Audit du menu principal de Vélorne (15/12)

**Statut : audit fait, rien modifié dans le jeu pour l'instant.**

## Ce qui existe vraiment
- Aucun widget UMG ni Blueprint dans le projet : toute l'interface est dessinée en C++ par `AVelorneHUD` (Canvas). Il n'y a donc ni `WBP_*` ni animation UMG à réutiliser ou à remplacer.
- Le « menu » est l'écran `EScreen::Menu` du HUD (`ScreenMenu`). Il s'ouvre à chaque lancement (`PendingScreen = 4`) et avec la touche du menu en jeu.
- La carte de démarrage est `Template_Default` (carte vide d'Unreal) : le monde est construit à l'exécution par le sous-système `VelorneMonde` (régions, océan, ciel). Il n'existe aucun niveau `.umap` du jeu.
- Sauvegarde : une seule sauvegarde (`SaveGame` / `LoadGame`, F5 / F9), auto-sauvegarde toutes les 15 s et à la fermeture. `NewGame` (F8) remet à zéro et ouvre la création du personnage.
- Quitter : commande console `quit`, sans confirmation.
- Onglets du haut : Personnage, Inventaire, Magies, Quêtes, Carte, Social, Système (écrans `EScreen` correspondants).

## Correspondance avec les 9 options demandées
| Option | Branchement existant | Remarque |
|---|---|---|
| Jouer | ferme l'écran (`OpenScreen`) | « Reprendre » si la partie est commencée |
| Continuer | `LoadGame()` | une seule sauvegarde : identique à Charger |
| Charger une sauvegarde | `LoadGame()` | pas de choix de fichier tant qu'il n'y a qu'un emplacement |
| Nouvelle partie | `NewGame()` | **confirmation à ajouter** (écrase la partie) |
| Personnage | `EScreen::Sheet` | écran existant réutilisé |
| Inventaire | `EScreen::Inventory` | écran existant réutilisé |
| Commandes | `EScreen::Settings`, onglet 3 | déjà branché |
| Paramètres | `EScreen::Settings` | déjà branché |
| Quitter le jeu | `quit` | **confirmation à ajouter** |
| (gardés) Sauvegarder, Je suis coincé | `SaveGame()`, `ReturnToStart()` | restent accessibles, en bas du panneau |

## Contradictions avec la mission
1. UMG, Blueprints, `LVL_MainMenu_World` en `.umap` : impossible à créer d'ici (fichiers binaires de l'éditeur). Alternative proposée : tout en C++, dans l'esprit du projet.
2. « Décor 3D monumental » : le monde du jeu n'a pas encore de grande cité ni de cascades modélisées. Une caméra cinématique dans le vrai monde est faisable ; la cité de la maquette demande des modèles 3D (pack à télécharger).
3. Le menu actuel est un écran de pause, pas un écran titre : il faut un mode « écran titre » au lancement, sans toucher aux autres écrans.

## Proposition
1. Écran titre dessiné par le HUD : logo, panneau translucide à gauche, 9 boutons avec survol doré, confirmations, apparition en fondu.
2. Caméra cinématique lente dans le monde vivant, sur un point de vue choisi.
3. Mouvement : brume qui dérive, oiseaux, particules, rais de lumière, tout en Canvas ; qualité réglable.
4. Cité et cascades : à ajouter plus tard avec des assets (Fab), ou en reprenant ceux du monde existant.
