# RAPPORT B-03 — PNJ aux postes du v4 et 8 habitants avec routines horaires

Branche `godot/p1b-brumeval-v4`. Non validé par le créateur.

## Généré
`tools/export_jeu3d/export_brumeval_v4_vie.mjs` produit `godot/data/brumeval_v4/vie/` :
- **13 planches de sprites** 8 directions, recomposées par `build8` de jeu3d : 9 pour les habitants, 4 pour Orvael, Isolde et Kaelen ;
- **la grille de déplacement** des habitants (`GRID` de life.js : 307 × 307 cases de 0,3 m, `blocked` et pentes) ;
- **les définitions des 8 habitants et de la ronde de Hugues**, lues directement dans `js3d/brumevalLife.js` (`NPC_DEFS`, `PATROL`, `MERGE`), sans recopie à la main.

## Intégré
- `P2Figure` : personnage en panneau 8 directions (`Sprite8`) :
  - animations de marche, de travail (frappe pour Hugues et Kaelen) et de cueillette ;
  - direction calculée par rapport à la caméra (`sectorOf`).
- `P2Villagers` : routines horaires (`updateNpcs` de life.js) :
  - créneaux du jour ;
  - chemins A* sur la grille de jeu3d, lissés comme `findPath` ;
  - ronde de Hugues, promenade et cueillette ;
  - sommeil (l'habitant disparaît chez lui ; on ne peut plus lui parler) ;
  - l'habitant laisse passer le joueur ;
  - conversations entre habitants, avec les bulles de `CHAT` (story.js).
- **Habitants réunis (MERGE de jeu3d)** :
  - Borin et Maëlle du jeu **sont** Borin et Maëlys du village pilote : ils suivent leur routine ;
  - Édran, Torven et Liora portent leur nom du jeu ;
  - Hugues, Gwenna et Frère Anselme sont propres au village pilote.
  - Total : 13 PNJ (7 de l'introduction et 6 habitants).
- **Dialogues** : `talk()` de story.js traduit mot pour mot (`P2BruTalk`), selon l'heure, l'activité, les secrets trouvés, les objets et la réparation de la maison des Vey. Les répliques s'affichent une à une (« Suite », puis « Fermer »). Les PNJ réunis gardent leur rôle du jeu, avec le choix « « Et la vie au village ? » ». `markHints` révèle les indices des secrets.
- **PNJ du jeu** : postes du v4 (`POSTS`) ; Orvael et Kaelen sur la case libre la plus proche de leur place du jeu (`placeEntity`).

## Testé
- `tests/test_b03_habitants.gd`, 7 tests :
  - 8 habitants, fusion avec les PNJ du jeu, 13 panneaux 8 directions ;
  - routine : Borin part à la forge à 6 h 30 et arrive à son enclume, par un chemin sur la grille de jeu3d ;
  - Gwenna dort (invisible, on ne lui parle pas), puis se lève à 6 h 30 ;
  - répliques exactes de story.js (Hugues la nuit, Gwenna) et indice du renard ;
  - Borin : rôle du jeu, puis « Et la vie au village ? » ;
  - conversation entre deux habitants, avec bulle ;
  - secteurs des 8 directions.
- **248 tests sur 248** : `sortie_gut_complete.txt`.
- **Tests adaptés** (les habitants bougent désormais près des PNJ et des portes) :
  - `test_p2_04` : vérifie les 7 PNJ de l'introduction parmi les 13 ; test de distance avec les autres PNJ endormis ;
  - `test_b02` (textes des portes) : habitants endormis pendant le test.
- Captures en rendu réel : place à 8 h, Borin à la forge, choix « Et la vie au village ? », ronde de Hugues, soir à la fontaine. Journal du pilote à 19 h 12 : Maëlle, Hugues et Frère Anselme sont en conversation à la fontaine, Gwenna au comptoir, Torven au coin du feu… conformément aux routines de jeu3d.

## Reste à valider
L'apparence (panneaux de jeu3d pour tous les PNJ, choix n° 16) et la fusion Borin / Maëlle (n° 17).
