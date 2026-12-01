# RAPPORT B-05 — Arc « Débuts à Brumeval » (Q001 à Q008) et liste des missions du code

Branche `godot/p1b-brumeval-v4`. Non validé par le créateur.

## Liste des missions du code
`LISTE_DES_MISSIONS_DU_CODE.md` donne les **74 identifiants** de jeu3d :
- `q001` à `q072` : **42 missions narratives** à étapes et **30 quêtes secondaires** d'une seule étape (`SIDEQ`) ;
- `d01` et `d02` : 2 missions narratives supplémentaires.

Les missions narratives sont donc **44**, ce qui correspond au chiffre du dossier. Le tableau précise pour chacune : arc, catégorie (principale de l'arc, narrative, secondaire), nombre et types d'étapes, fichier.

## Généré
- `tools/export_jeu3d/export_aventure.mjs` lit `js/aventure_data.js`, `js/aventure_data2.js` et `js/aventure.js` :
  - arc a1 : 8 missions, 51 lieux, 8 personnages, phrases contextuelles, texte de fin d'arc ;
  - les conditions (`req`, `when`, `after.when`) sont gardées en texte et traduites en expressions Godot au chargement.
- `tools/export_jeu3d/export_brumeval_monde.mjs` exécute **jeu3d.html** sans écran et exporte **le monde du jeu autour du village pilote** :
  - 16 blocs de 32 m ;
  - sol à couleurs de sommets ;
  - 38 194 décors kit3d (320 maillages) ;
  - hauteurs `groundH` et collisions `rectBlocked` sur une grille de 0,5 m ;
  - **masque des cases atteignables** à pied depuis le départ du héros.
- L'export du village pilote reproduit maintenant la découpe de jeu3d : terrain, eau et végétation du village pilote seulement dans son rectangle.

## Intégré
- **Monde autour du village** (choix n° 23) : le camp gobelin, le cimetière et la forêt deviennent accessibles, avec le sol, les arbres et les collisions de jeu3d. Les montagnes « inventées » du terrain du village pilote ne sont plus montrées hors de son rectangle.
- **Moteur de missions** `P2Narr`, traduit de `js/aventure.js` :
  - lieux placés comme `nearFreeReach`, puis sur la case atteignable la plus proche, avec découverte à l'approche ;
  - étapes : `read` (examiner, touche G), `visit` (s'approcher), `talk`, `kill` (ennemis de mission qui apparaissent à moins de 14 m : feux follets, homme sans visage, gelées, écho de brume), `item` (herbes médicinales à cueillir, remises à Liora), `choice` (coffre de Bérick : 3 choix, récompenses différentes) ;
  - récompenses de jeu3d (or, XP, objets, relations, réputation, drapeaux) et indices ;
  - journal des missions (J), mission suivie ;
  - appel d'Édran (Q001) et signe de Selyne (Q008) ;
  - présence conditionnelle (Bérick part après Q005) ;
  - texte de fin d'arc.
- **Personnages** :
  - Bérick, Néria, Orlan et Selyne placés comme dans jeu3d ;
  - Édran, Torven et Liora (habitants du village pilote) reçoivent leur rôle dans l'arc, avec « Et la vie au village ? » en plus ;
  - Maëlys l'artisane (donneuse de Q002) est ajoutée à son poste du v4.
- **Correctifs** :
  - la maison abandonnée reste accessible (n° 24 : écart de jeu3d signalé) ;
  - les monstres sont maintenant au cimetière et au camp gobelin (n° 26), plus jamais dans le village pilote.

## Testé
- `tests/test_b05_arc_debuts.gd`, 5 tests :
  - données et liste des 72 identifiants (42 + 30) ;
  - tous les lieux de l'arc placés et atteignables ;
  - traduction des conditions ;
  - appel d'Édran ;
  - **arc complet, de Q001 à Q008** : lieux examinés, ennemis de mission vaincus, herbes cueillies, choix « rendu » chez Bérick (récompense 150 + 120 or), départ de Bérick, puits d'Aube, cercle de la brume, **fin d'arc**.
- **263 tests sur 263** : `sortie_gut_complete.txt`.
- **Tests adaptés** (signalés) :
  - `test_b01` : 5 153 instances (végétation du village pilote, désormais découpée comme dans jeu3d) ; décors du monde en plus ; points de contrôle limités au rectangle du village pilote ;
  - `test_b03` : au moins 13 PNJ ;
  - `test_p2_04` : vérifie les 7 PNJ de l'introduction ;
  - `test_p2_06` : patrouille vérifiée sur l'ensemble des monstres.
- Captures en rendu réel :
  - monde autour du village (vue d'ensemble, vue du dessus, camp gobelin, cimetière, route du sud) ;
  - appel d'Édran, étang de Sylwen, page du registre, tombe sans nom, journal.

## Reste à valider
L'arc en jeu, et les choix n° 23 à 29. Le n° 24 signale un écart dans jeu3d lui-même.
