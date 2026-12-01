# RAPPORT B-04 — Animaux et 7 secrets de Brumeval

Branche `godot/p1b-brumeval-v4`. Non validé par le créateur.

## Généré
- Export de la **vie** complété : l'art des 8 espèces, dessiné par le code de jeu3d (`buildArt`), est récupéré en créant un `Critter` de chaque espèce dans Chrome (`vie/animal_*.png`, avec la taille et le nombre d'images).
- Export du **village** complété : les éléments qui changent avec l'histoire sont séparés dans `brumeval_v4_evolution.glb`, avec leur visibilité de départ : décor de fête, toit neuf et échafaudage de la maison des Vey, planches, ancien toit, bibliothèque coulissante, yeux de la statue.
- **Correction** : en B-01, ces éléments masqués de jeu3d étaient fusionnés dans le village et donc toujours visibles (les fanions de la fête apparaissaient sur la place). C'est réparé.

## Intégré (`P2Critter`, `P2BruLife`)
- **25 animaux** (`setupAnimals` de jeu3d), avec leur comportement (`updateCritters`) :
  - 6 poules : picorent, fuient le héros, « Cot ! » ;
  - 5 moutons : broutent dans l'enclos, « Bêê… » ;
  - 1 cheval à l'écurie ;
  - 3 canards : nagent en rond sur le bassin ;
  - 7 oiseaux : sautillent, s'envolent à l'approche ;
  - Mousse, le chat : au soleil près de l'auberge le jour, rôde la nuit, suit le héros une fois caressé ;
  - Pataud, le chien : suit Hugues, « Waf ! » ;
  - le renard blanc : la nuit seulement, guide le héros de point en point jusqu'à la souche.
- **15 objets à examiner** (rayon et intérieur requis comme dans jeu3d), textes de story.js : initiales du chêne, puits, panneau, note d'Édran, bibliothèque, coffre, gravures et coffre de la grotte, statue, souche, 4 indices de la maison abandonnée, latte de plancher. Invite « [G] <action> ».
- **7 secrets** (`discover`) :

  | Secret | Comment on le trouve |
  |---|---|
  | Initiales du vieux chêne | examiner l'écorce |
  | Mousse | caresser le chat |
  | Crevasse derrière la cascade | coffre de la grotte, fragment de carte |
  | Alcôve d'Édran | énigme des 3 livres (Traité de l'Aube, Chroniques du Zénith, Contes du Crépuscule) ; la bibliothèque coulisse, le coffre donne le registre |
  | Grenouille de l'aube | statue examinée entre 5 h et 7 h 12 ; clé de l'aube, yeux verts |
  | Renard blanc | le suivre la nuit, puis fouiller la souche ; pendentif |
  | Famille Vey | 4 indices, puis la latte avec la clé de l'aube ; lettre pour Torven |

- **Évolution du village** (`checkEvolution`) :
  - Torven lit la lettre et commence la réparation (échafaudage, routine modifiée) ; la maison est réparée un jour de jeu plus tard (toit neuf, planches retirées) ;
  - fête après 4 secrets (décor le soir, habitants réunis sur la place, bulles de fête) ;
  - compteur de jours.
- **Journal** (touche J) : secrets par niveau (✔ trouvé, … indice, ??? inconnu), objets, maison, village.

## Testé
- `tests/test_b04_animaux_secrets.gd`, 10 tests :
  - 25 animaux par espèce ; renard absent le jour ; moutons dans l'enclos ;
  - les oiseaux s'envolent ;
  - visibilités de départ ;
  - chat ; initiales et grotte ;
  - énigme de la bibliothèque (mauvais ordre puis bon ordre, coulissement, registre) ;
  - statue le jour, puis à l'aube ;
  - renard la nuit, puis souche ;
  - maison des Vey, puis réparation sur un jour ;
  - fête après 4 secrets et journal.
- **258 tests sur 258** : `sortie_gut_complete.txt`.
- Captures en rendu réel : enclos, poulailler, canards et statue, Mousse, bibliothèque ouverte, fête sur la place, renard blanc la nuit.

## Reste à valider
Le comportement des animaux en jeu, et les choix n° 19 à 22. Le groupe de monstres trop proche de la ferme sera corrigé en B-06.
