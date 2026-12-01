# RAPPORT FINAL — Phase 2 : Brumeval jouable

Branche `godot/phase2-brumeval` (non fusionnée dans main, en attente de validation). Durée : 16 h 31 → 17 h 30 environ, sous la limite de 3 h.
Statut : **programmé et testé** ici. **Non validé** : le créateur doit jouer la scène.

## Commits
| Mission | Commit | Tests |
|---|---|---|
| P2-01 Fusion de la Phase 1 dans main | `129fb76` (fusion), `c9166f6` (rapport) | 195/195 |
| P2-02 Terrain | `9fc609b` | 6 |
| P2-03 Village | `f27db6f` | 4 |
| P2-04 PNJ d'introduction | `45ba8b7` | 6 |
| P2-05 Quête d'introduction | `1259a38` | 4 |
| P2-06 Ennemis autour du village | `a50d090` | 5 |
| P2-07 Sauvegarde et reprise | `b0a7628` | 5 |
| P2-08 Validation | ce commit | 225/225 au total |

## Ce qu'on peut faire dans Brumeval
Partir de la place, parler à l'Ancien Théobald, aller au Cercle des Arcanes, recevoir sa magie innée par le Magic Spin d'Orvael, s'initier à l'épée avec Kaelen (3 mannequins), toucher la récompense de test, quitter le village (le garde laisse passer), combattre les monstres de jeu3d autour du village, se reposer à l'auberge, sauvegarder, relancer, choisir Continuer.

## Preuves
- 225 tests GUT sur 225 (`sortie_gut_complete.txt`).
- Pilote final en rendu OpenGL réel (Xvfb) : **15 vérifications sur 15**, 0 erreur Godot hors audio et V-Sync de la machine de test (`sortie_pilote_final.txt`, 7 captures dans `captures/`).
- Rapports et captures de chaque mission : `echanges/rapports/GODOT/P2-01` à `P2-07`.

## Points à arbitrer par le créateur
1. **Thobald / Théobald** : la directive écrit « Thobald », jeu3d dit « Ancien Théobald ». J'ai gardé le nom de jeu3d.
2. **Deux limites du village dans jeu3d** : `VILLAGE_BOUNDS` (valeur vivante [21, 31, 72, 72], utilisée par le garde) et la zone sûre [26, 48, 72, 72]. Des monstres apparaissent entre les deux, donc avant la sortie autorisée, comme dans jeu3d.
3. **PROPOSITIONS ajoutées** : ruisseau et pont, Auberge du Brouillard, nom de héros « Voyageur », répliques de Borin et Maëlle (leurs ateliers ne sont pas encore faits).
4. **Magie innée hors Feu** : le Spin peut donner n'importe quelle famille (pilotes : Poison, Lumière, Sceau de Possession, Arsenal du Roi déchu). Seuls les sorts de Feu sont traduits en 3D, donc ils restent équipés. Le jeu l'indique par un message.
5. Valeurs de test (pas d'équilibrage) : récompense +100 XP / +50 or, réapparition 20 s, profils d'IA par type de monstre.
6. Le compteur de garantie du Spin est enregistré dans la partie, pas encore au niveau du compte comme dans jeu3d.

## Limites honnêtes
- Modèles 3D provisoires (capsules), animations simples, icônes en texte : la direction artistique n'est pas le but de cette phase.
- Performances non mesurées sur un vrai appareil ; 24 monstres et 7 PNJ en même temps.
- Les longs trajets du pilote sont faits par téléportation ; la marche, les dialogues, les choix et les attaques passent par de vrais événements d'entrée.

## Demande
Merci au créateur de lancer `godot/scenes/phase2/brumeval.tscn` (F6), de jouer la quête d'introduction et de **valider ou corriger la Phase 2**. La fusion dans main n'aura lieu qu'après cette validation.
