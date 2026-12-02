# Arc 1 — Les jours de Brumeval

| Champ | Valeur |
|---|---|
| Statut | **Construit (socle N1)** dans Godot ; textes `bible` et `jeu3d` ; ajouts `claude` à relire |
| Région | Forêt de Sylvemousse, village de Brumeval |
| Niveaux | 1 à 10 environ (Q001 niv. 2 → Q064 niv. 9) |
| Entrée | Fin du tutoriel du village (`intro_done`) |
| Sortie | Quête A1-FIN « La route d'Arkhan » → drapeau `arc01_termine` → arc 2 |
| Données Godot | `quetes/arc01.json` (15 quêtes), `dialogues/arc01.json` (10 scènes, 17 jeux de répliques), `evenements/arc01.json` (2 cinématiques) |

## 1. Fonction dans la saga `bible`

- Brumeval n'est pas un tutoriel : c'est le lieu qui donne au joueur une raison de continuer.
- Le mystère n'a de force que parce qu'il menace des gens concrets.
- À la fin, le joueur n'est pas un sauveur mythique : c'est quelqu'un qui a tenu plusieurs promesses.
- La victoire n'efface ni les deuils ni les questions.

## 2. Chronologie

**Avant l'arrivée du joueur `jeu3d`**
1. Il y a environ mille ans, Vélorne est un seul royaume sous la Couronne d'Aube.
2. L'Éclipse des Cent Nuits brise la Couronne. Les tenants de la stèle de Brumeval « tiennent » cent nuits.
3. Le dernier roi, Aldaran, meurt en défendant Brumeval. Un souffle de Nyx reste sous le cimetière (« Le roi est tombé ici. Le souffle est resté. »).
4. Grakhul et ses orcs arrivent du nord ; le premier sceau noir traverse la forêt. Le souffle se réveille et la brume monte du vieux cimetière.
5. **An 201** : le mariage de Torven et Liora est reporté « à cause de la brume » (registre d'Édran, Q057).
6. **An 214** : le joueur arrive. Les lanternes s'éteignent, la source s'altère, les gobelins pillent la maison d'Édran.

**Pendant l'arc :** les huit chapitres ci-dessous.

**Après le départ du joueur :**
- Brumeval est plus vivant mais pas guéri : les pierres du cercle restent froides.
- Le Chêne des serments retrouve sa fonction.
- Néria part voir la mer (arc 6).
- Kaël chasse avec le joueur.
- Orlan commence la carte de Vélorne.

## 3. Distribution

**Fil de l'arc**
- Ancien Théobald, Édran, Liora, Torven, Néria, Selyne, Bérick, Orlan.

**Services et maîtres**
- Borin (forge), Maëlle (boutique), Maëlys l'artisane (lanternes), Isolde et Orvael (magie), Thalor (runes), Séraphine (reliques), Eldrin (alchimie).
- Maîtres d'armes : Kaelen, Maître Ren, Sylwen, Gardien Bram, Vesh l'Ombre, Tarik des marais, Morvane le faucheur.

**Habitants du village :** Gwenna, Hugues, Frère Anselme.

**Autres personnages**
- Rowan (primes), Griv (gobelin repenti), Eryndor (témoin des premiers âges), Miri (petite-fille de Liora), Althéa, Eolan.
- **Après Q008 :** Kaël, puis Maître Odran (seulement à la fin de la trame du Sceau noir).

**Adversaires :** gobelins, squelettes du cimetière, le souffle du cercle de la brume, Grakhul, chef de guerre orc.

## 4. Les huit chapitres

| Ch. | Titre `bible` | Contenu jouable | Scènes et quêtes (données) | État dans Godot |
|---|---|---|---|---|
| 1 | Une place au village | Tutoriel (Kaelen, Orvael, rituel de magie), puis accueil d'Aldric et de Théobald | Tutoriel P2IntroQuest ; **scène A** `a1_scene_a` (Aldric, une fois le tutoriel fini) | ✅ joué |
| 2 | Les petites promesses | Le registre d'Édran ; Théobald répartit l'aide ; la forge | **Q001** ; **scène B** `a1_scene_b` (Théobald) ; **scène C** `a1_scene_c` (Borin) | ✅ joué (Q001 par P2Narr) |
| 3 | Les lumières qui s'éteignent | Les trois lanternes, la poussière grise, la traînée | **Q002** (Maëlys l'artisane) | ✅ joué par P2Narr ; l'étape Thalor de la Bible reste à ajouter |
| 4 | La souche noire | Le témoignage de Torven ; le cercle brisé à la cendre | **Q003** | ✅ joué par P2Narr |
| 4 bis | La source amère | Liora et les herbes | **scène D** `a1_scene_d` → lance **Q004** | ✅ joué (scène + P2Narr) |
| 5 | Les morts ont des noms | Tombe sans nom, stèle, ossuaire | **Q006** (Néria) ; **Q005** (coffre de Bérick, `jeu3d`), **Q007** (page d'Orlan, `jeu3d`) | ✅ joué par P2Narr |
| 6 | Grakhul et le camp brûlé | Le coffre de Bérick, les restes du camp, le bouclier et la fiole | Q005 ; lieu `p_coffre`, restes du camp | ⚠️ partiel : le combat de Grakhul n'est pas encore une étape de quête dans Godot |
| 7 | Le souffle au cercle | Selyne, la manifestation, l'apaisement temporaire | **Q008** ; réplique de Théobald après Q008 `a1_theobald_apres` | ✅ joué par P2Narr |
| 8 | Les jours qui reviennent | Le matin après ; mariage ; médaillon ; le père de Néria ; Kaël ; Orlan ; départ | **cinématique** `a1_ev_matin` (scène E) ; **Q057** + cinématique `a1_ev_mariage` (scène F) ; **Q058** avec la scène G ; **Q061** avec la scène H ; **Q064** (Kaël) ; **Q059** (carte d'Orlan, longue) ; **Q060** (chronique d'Édran, longue) ; **A1-FIN** avec la scène de clôture | ✅ joué par le nouveau moteur |

## 5. Quêtes de l'arc

| Quête | Donneur | Déblocage | Moteur | Étapes | Récompense |
|---|---|---|---|---|---|
| Q001 Le registre d'Édran | Édran | tutoriel fini et quête principale acceptée | P2Narr | 3 pages (étang, Chêne, borne), retour | `jeu3d` |
| Q002 Les lanternes éteintes | Maëlys l'artisane | Q001 | P2Narr | 3 lanternes, combat, retour | `jeu3d` |
| Q003 Ce que Torven a vu | Torven | Q001 | P2Narr | souche, combat, retour | `jeu3d` |
| Q004 La source amère | Liora (scène D) | Q001 | P2Narr | source, combat, 3 herbes, retour | `jeu3d` |
| Q005 Le coffre de Bérick | Bérick | Q001 | P2Narr | coffre au camp gobelin, choix | `jeu3d` |
| Q006 Les noms du cimetière | Néria | Q003 | P2Narr | tombe, stèle, ossuaire, retour | `jeu3d` |
| Q007 La page manquante d'Orlan | Orlan | Q001 | P2Narr | Puits d'Aube, retour | `jeu3d` |
| Q008 Le souffle du roi | Selyne | Q002, Q004, Q006 | P2Narr | cercle, combat, retour | `jeu3d` |
| Q057 Les rubans du chêne | Liora | Q003, Q004, Q008 | **saga** | Torven, Édran, Chêne (+ cinématique F) | `jeu3d` (via `grant`) |
| Q058 Le médaillon de Bérick | Bérick | Q005, Q006 | **saga** | **Néria (scène G)**, tombe, choix « tombe / Bérick » | `jeu3d` |
| Q061 La dernière garde du fossoyeur | Néria (scène H) | Q058 | **saga** | stèle, cercle (apparition), Néria | `jeu3d` ; Néria part pour Port-Épave |
| Q064 Kaël le chasseur | Kaël | Q008 | **saga** | 3 loups, retour | `jeu3d` ; compagnon |
| Q059 La carte d'Orlan | Orlan | Q007 | **saga** | 30 lieux découverts, retour | `jeu3d` (longue, traverse la saga) |
| Q060 Les voix de Vélorne | Édran | Q001 | **saga** | Nadir, Mère Odile, Orélia, Kaïra, retour | `jeu3d` (traverse les arcs 2 à 5) |
| A1-FIN La route d'Arkhan | Théobald | Q008 | **saga** | borne de l'est (scène de clôture) | `arc01_termine` |

**Adaptations faites selon la règle « le nouveau prime, l'ancien est préservé s'il ne contredit pas » :**
- **Q058 :** la scène G de la Bible devient la première étape. Néria compare de mémoire (« pas exactement, la fente est au même endroit »), puis la tombe confirme (« s'emboîte exactement »). La phrase de Bérick dans le jeu (« Ma mère gardait quelque chose, et je n'ai jamais su quoi ») et celle de la Bible (« Je ne savais pas à qui ») disent la même ignorance : les deux sont gardées.
- **Q061 :** la scène H de la Bible sert de dialogue d'offre. La Bible demande de ne pas confirmer l'identité de la silhouette au-delà de la source ; la source fait parler la silhouette, et ce texte est gardé tel quel.
- **A1-FIN :** quête créée à partir de la sortie de l'arc 1 de la Bible (1.17 et scène de clôture). Orlan apparaît en dialogue à la borne, mais pas encore en personnage déplacé jusqu'à elle (mise en scène physique à faire).

## 6. États narratifs (affichage conditionné)

| État | Source de vérité | Effet |
|---|---|---|
| `intro_done` | Tutoriel P2IntroQuest | Scènes A, B et C possibles |
| `narr_done:q00X` | P2Narr (Q001 à Q008) et saga (Q057 et suivantes) | Répliques, offres, présence de Kaël |
| `a1_accueilli`, `a1_situation_connue` | Scènes A et B | Répliques « avant Q008 » d'Aldric et de Théobald |
| `a1_matin_apres` | Cinématique E | — |
| `a1_mariage_vu` | Cinématique F | — |
| `indice_couronne_medaillon` | Scène G | Indice du journal |
| choix `medaillon` = `tombe` / `berick` | Q058 | Conséquences futures (arc 17 : le médaillon de Bérick) |
| choix `promesse_neria` | Scène H | Néria rappellera la promesse (arc 6) |
| `arc01_termine` | A1-FIN | Arc courant = 2 |

## 7. Conséquences portées vers la suite

- **Néria** quitte Brumeval (Q061). Elle devient « Néria voyageuse » à la Côte (arc 6), où la Bible la fait soupçonner.
- **Le médaillon :** laissé dans la tombe ou porté par Bérick. L'arc 17 de la Bible reprend « le médaillon de Bérick » ; la scène devra s'adapter au choix.
- **Kaël :** compagnon de chasse (`compagnon_kael`).
- **Q059 et Q060** restent ouvertes et suivent le joueur : la carte d'Orlan (30 lieux), puis les témoignages de Nadir, Mère Odile, Orélia et Kaïra. Ces témoignages confirment le motif du don.
- **Mystères qui restent :**
  - qui a donné du courage à Grakhul ;
  - le sens de la couronne fendue et du cercle brisé ;
  - la borne d'Arkhan grattée.

## 8. Transition vers l'arc 2 `bible`

- Aube sur la borne de la route de l'est. « Arkhan » est toujours gratté.
- Orlan déplie une carte imparfaite. Théobald ne dit pas « sauve le monde ».
- L'arc 2 s'ouvre sur la route d'Arkhan. Édran confie un paquet de copies, pas l'original du registre (unité 2.03).

## 9. Reste à faire sur l'arc 1

1. Migrer Q001 à Q008 de P2Narr vers le nouveau moteur. Les données sont déjà décrites dans `quetes/arc01.json`, mais pas encore jouées par la saga.
2. Ajouter l'étape Thalor à Q002 (consultation des runes, Bible).
3. Faire du combat de Grakhul une étape de la trame : il existe comme boss du jeu, mais n'est pas relié aux quêtes dans Godot.
4. Mise en scène physique : déplacer Orlan à la borne et réunir les habitants au Chêne pour le mariage. Aujourd'hui, ce sont des dialogues avec fondu.
5. Relecture par le créateur des répliques marquées `claude`.
