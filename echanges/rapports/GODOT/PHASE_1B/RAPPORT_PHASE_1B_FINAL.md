# RAPPORT FINAL — Phase 1B : Brumeval fidèle au v4, jouable de bout en bout dans Godot

Branche `godot/p1b-brumeval-v4`, issue de `1da1028` (Phase 2 validée). **Rien n'est fusionné dans main.**
Statut : conçu, généré, intégré, testé (GUT + pilotes en rendu réel). **À valider par le créateur.**

## Commits
| Tâche | Commit | Tests au total |
|---|---|---|
| B-01 Terrain et bâtiments v4 | `1ad17ef` | 233 |
| B-02 Intérieurs, jour/nuit, portes | `3a2d069` | 241 |
| B-03 PNJ et 8 habitants à routines | `4e507ff` | 248 |
| B-04 Animaux et 7 secrets | `e55c5f7` | 258 |
| B-05 Arc Q001-Q008, monde autour, 74 missions | `5c86900` | 263 |
| B-06 Sauvegarde, apparitions, zone sûre | ce commit | **266/266** |

## Méthode
Pour ne rien recopier à la main, **le code de jeu3d est exécuté tel quel** dans Chrome sans écran (village pilote v4, puis jeu3d.html), et ce qu'il construit est exporté vers Godot : géométrie, collisions, hauteurs, sprites, données de missions. Quatre outils dans `tools/export_jeu3d/` (`export_brumeval_v4.mjs`, `export_brumeval_v4_vie.mjs`, `export_brumeval_monde.mjs`, `export_aventure.mjs`). Les comportements (routines, animaux, secrets, missions) sont traduits fonction par fonction en GDScript, textes repris mot pour mot. jeu3d, `js3d/*` et `assets/demo/v4/*` ne sont pas modifiés.

## Ce qu'on peut faire dans Brumeval
- **Le village** : se promener dans le vrai Brumeval v4 (relief, rivière, pont en arc, cascade, grotte, 12 bâtiments) et entrer dans les 6 intérieurs.
- **Le temps** : vivre le cycle jour/nuit (portes fermées, lanternes).
- **Les habitants et les animaux** : parler aux 8 habitants qui vivent leur journée, croiser les 25 animaux.
- **Les secrets** : trouver les 7 secrets ; voir la maison des Vey se réparer et la fête s'installer.
- **L'introduction et la Phase 2** : faire la quête d'introduction (Théobald, Magic Spin d'Orvael, Kaelen).
- **Les missions** : jouer l'arc complet « Débuts à Brumeval », de Q001 à Q008, dans le monde du jeu autour du village (camp gobelin, cimetière, forêt).
- **La sauvegarde** : sauvegarder et tout retrouver.

## Points à valider ou arbitrer
- `CHOIX_A_VALIDER.md`, n° 1 à 29.
- **Écart dans jeu3d signalé (n° 24)** : l'entrée de la maison abandonnée y est bloquée par la collision du monde du jeu, ce qui rend le secret « Famille Vey » impossible. Elle est accessible dans Godot.
- **Pentes (n° 25)** : jeu3d n'en limite pas ; Godot bloque les falaises. Lieux et monstres sont donc placés sur des cases atteignables.

## Limites
- Héros encore provisoire (capsule).
- Eau en matériau simple (shaders de jeu3d non portés).
- Objets des lieux de mission provisoires.
- Limite de zone à 70 m, en attendant le monde complet (phase P2).
- Pas de mesure sur appareil réel.
