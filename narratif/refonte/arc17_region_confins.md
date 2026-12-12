# Région inédite de l'arc 17 — « Les Confins du Premier Souffle » (`confins`) `[PROPOSITION — création autorisée 12/12]`

## Pourquoi une nouvelle région
La carte est une grille pleine : 21 cellules de 96×72 cases (3 colonnes × 7 lignes), toutes occupées. Les régions existantes sont déjà des lieux d'arcs précédents ; l'arc final a besoin d'un lieu **qui n'a jamais été visité** et qui répond à « le premier souffle ». Les Terres Corrompues et le Temple Enfoui deviennent la **route d'accès** et le dernier campement ; la nouvelle région en est le **point d'arrivée**.
**Emplacement :** cellule **(192, 504)**, 96×72 cases, directement **au sud du Temple Enfoui** (192,432). Aucun existant déplacé.
**Accès :** un seul, par le Temple Enfoui, ouvert à la fin de `a17_verite` (la fresque des deux puissances révèle une porte). Pas de téléportation libre avant la première visite ; après, retour possible depuis le camp d'entrée.

## Identité visuelle
- Un plateau de **verre noir et de poussière d'or pâle**, fendu par une longue faille lumineuse (« la Fente »).
- Le ciel est **moitié aube, moitié crépuscule**, sans soleil ni lune : une ligne verticale sépare les deux lumières et dérive lentement.
- Silence relatif : vent très fin, résonances ; aucune végétation vivante, mais des **formes végétales de cristal** (écho de la Forêt de Cristal).
- Palette : noir profond, or pâle, blanc cendré, une seule touche de bleu froid dans les reflets.
- Règle de lisibilité : la lumière d'or et l'ombre noire **ne sont jamais présentées comme bien et mal** (nature d'Aether/Nyx À ARBITRER).

## Mécanique propre : l'alternance des deux lumières
Cycle serveur d'environ 8 minutes (déterministe) : **Lumière** (or) → **Passage** (30 s, crépuscule) → **Ombre** (noir) → **Passage**.
- Lumière : le terrain « se fixe » (ponts solides, portes d'or ouvertes) ; les ennemis d'ombre sont affaiblis mais les gardiens d'Aether sont renforcés.
- Ombre : le terrain « se transforme » (passages qui se déplacent, portes d'ombre ouvertes) ; l'inverse pour les ennemis.
- Le joueur n'est favorisé par aucun des deux : **les deux lumières sont des outils**.
- Implémentation : un paramètre global de matériaux + un état d'alternance lu par les portes et les ennemis ; pas de simulation. Multijoueur : même horloge pour tous.

## Géographie (quatre zones + une cachée)
| Zone | Coordonnées (centre) | Description | Fonction |
|---|---|---|---|
| **Le Seuil des Cendres blanches** | (240,512) | plaine de cendre claire, débris de sceaux anciens (anneaux de métal fendus), camp d'entrée | arrivée, point de repos, retour rapide |
| **La Mer des Reflets** | (214,538) | grands miroirs d'eau peu profonde ; chaque reflet montre un lieu des arcs précédents (Brumeval, désert, forêt…), sans parole | exploration ; combats contre des **reflets** d'ennemis connus |
| **L'Escalier des Sceaux** | (262,545) | spire de verre noir de quatre paliers ; chaque palier est un sceau | **donjon principal** |
| **Le Foyer** | (240,566) | cratère d'or pâle au bord de la Fente ; lieu du dernier combat et du choix | arène finale |
| *La Salle des Absents* (secrète) | (206,560) | chambre souterraine accessible par l'Oracle enfoui (voir `boss_nyrathos_oracle.md`) | donjon facultatif |

## Lieux d'intérêt (exploration)
1. **Les anneaux brisés** (240,520) : cinq anneaux de métal fendus ; chacun correspond à un cercle brisé vu au long de la saga (forêt, désert, volcan…), sans prouver une origine commune.
2. **Le rivage des Souvenirs** (210,530) : possibilité de revoir en reflet un moment clé (non jouable ; vision courte).
3. **Le Pont qui hésite** (225,550) : pont dont la solidité dépend de la lumière.
4. **La stèle sans nom** (252,555) : écho de la tombe sans nom de Brumeval ; couronne fendue gravée.
5. **L'arbre de verre** (232,540) : seul « arbre » de la région ; cache d'un objet (non chiffré).

## Créatures (aucune fiche nouvelle)
- **Reflets :** ennemis connus (loup corrompu, horreur corrompue, cultiste de Nyx, chevalier déchu, golem de cristal) avec **visuel de reflet** (traits miroir) ; mêmes patterns, jamais plus de 3 simultanés.
- **Gardiens d'Aether** (2 400–3 000 PV) et **golems célestes** : côté Lumière.
- **Ombres du Sans-Nom** (élite 13 500 PV) : côté Ombre ; **une seule** à la fois, jamais en dehors de l'Escalier.
- **Écho de l'Éclipse** (élite 9 500 PV) : garde du premier palier.
- **Aucune bête sauvage** : la région est vide de vie ordinaire (aucune faune ne vit ici).

## Donjon : L'Escalier des Sceaux (4 paliers)
| Palier | Sceau | Mécanique | Ennemis | Récompense |
|---|---|---|---|---|
| 1 — Obéissance | « les rangs » | rester en formation avec des reflets | 3 reflets de chevaliers déchus + écho de l'Éclipse | clé 1 |
| 2 — Peur | « la nuit » | pièces dans l'Ombre : la lumière est limitée | 2 cultistes de Nyx, horreurs | clé 2 |
| 3 — Ambition | « la montée » | plateformes qui se transforment ; course contre l'alternance | loups corrompus, reflets d'élite | clé 3 |
| 4 — Protection devenue contrôle | « la porte » | escorte d'un PNJ qui bloque les passages | gardiens d'Aether | clé 4 |
- **Énigme musicale (autorisée en donjon) :** la porte du Foyer s'ouvre avec **quatre notes** trouvées sur les quatre paliers (une par palier ; clin d'œil aux notes des sylphes). Les notes se jouent à la porte (instrument de la région). Puzzle simple : l'ordre est suggéré par les quatre clés.
- Durée visée : 20–30 min. Point de repos au milieu.

## Événements dynamiques
- **Le passage des lumières** (toutes les 8 min) : change les règles ; un message court prévient 20 s avant.
- **Retours** : des alliés des arcs précédents apparaissent en reflet pour aider ou parler (selon les choix passés), sans combattre à la place du joueur.
- **Brèche de reflets :** un groupe de 3 reflets surgit à un point aléatoire de la Mer.

## Gameplay et possibilités
- Vol autorisé (appris depuis l'arc 9) sauf dans l'Escalier ; lévitation sur le Pont qui hésite.
- Pas de montures dans les Confins.
- Exploration libre ; points de repos au Seuil et à mi-Escalier.
- **Rejouable :** après la saga, la région reste ouverte ; ennemis mis à l'échelle ; pas de récompense chiffrée nouvelle.

## Multijoueur et performances
- Instance de région légère : une carte de la taille des autres ; pas de foliage ; matériaux simples ; ennemis ≤ 12 actifs ; reflets = même mesh que l'original avec matériau miroir.
- Alternance : un horloge serveur, un paramètre de matériau global ; pas de calcul d'éclairage dynamique par frame.
- Le Foyer est une arène **instanciée par groupe** (pour le boss final).

## Intégration au lore
- Aucune explication définitive : la région montre **les traces** d'une séparation, jamais l'explication (origine absolue du Premier Souffle, nature d'Aether/Nyx, identité du « premier oui », du Sans-Nom : tous **À ARBITRER**).
- Les éléments qui rappellent des arcs précédents (anneaux, couronne fendue, dons) restent **des indices**, pas des preuves d'origine commune.
