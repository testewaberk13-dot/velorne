# Monde des Dragons — région de l'arc 16 (N4)

**Statut :** région construite dans Godot. Les lieux viennent de la Bible (arc 16). La disposition, les noms de lieux et les décors sont une **PROPOSITION** de Claude. La création de la région a été demandée par le créateur le 02/12/2026.

## Accès
- **Aller :** un portail sur le seuil de Hurlevents (12, 294). Il est fermé tant que l'arc 15 n'est pas terminé.
- **Retour :** un portail près de l'arrivée, côté dragons.
- **Position :** la région est hors de la grille des 21 régions de jeu3d (x de −320 à −200, z de 250 à 340, soit 120 × 90 m). Elle n'apparaît pas sur la carte du monde : c'est un autre monde, au-delà du seuil.
- **Refuge :** l'arrivée est une zone sûre, « Seuil du Monde des Dragons ».

## Lieux (Bible arc 16)
| Lieu | Position | Bible | Ce qu'on y fait |
|---|---|---|---|
| Seuil (arrivée) | (−208, 295) | 16.01 | premier regard ; Ysgarath accueille |
| Plateau du Gardien | (−224, 292) | 16.06-16.10 | lois du territoire, droit de passage |
| Pierres marquées | (−236, 281) | 16.06, 16.41-16.45 | interdites au toucher ; comparaison des représentations de la Couronne |
| Nids du clan du silence | (−286, 267) | 16.11-16.15 | défense des couvées (harpies), archives gardées dans une grotte |
| Salle des chants | (−252, 263) | 16.16-16.20 | clan de mémoire, stèles gravées |
| Aire de la révélation | (−254, 326) | 16.21-16.25 | plateau à piliers, débat sur la diffusion des preuves |
| Passage ancien | (−309, 298) | 16.26-16.30 | gorge, créature ancienne (détourner, apaiser ou combattre) |
| Lieu de mémoire | (−298, 329) | 16.56-16.60 | amphithéâtre, fresque des deux puissances (comme au Temple Enfoui) |
| Lac des brumes | (−266, 298) | PROPOSITION | décor |

## Habitants
- **Cinq dragons avec qui l'on parle :**
  - Ysgarath, l'Ancien des cimes ;
  - le Gardien du territoire ;
  - un dragon du silence ;
  - un dragon archiviste ;
  - un dragon de la révélation.
- **Six dragons perchés et trois dragons en vol :** de simples décors, qui montrent les routes aériennes et les nids (Bible 16.03).
- **Monstres :** des harpies des tempêtes sur l'aire et près des nids. Deux coffres.

## Quêtes de l'arc 16, maintenant jouées sur place
- **`a16_seuil` :** franchir le seuil, retrouver Ysgarath, puis apprendre les lois auprès du Gardien.
- **`dr_tharzul` :** Ysgarath confie son dernier frère, puis on revient vers lui. Il remercie pour ses trois frères.
- **`a16_clans` :** défendre les nids, puis écouter les trois clans, chacun à son endroit.
- **`a16_creature` :** observer la créature au passage ancien, puis choisir.
- **`a16_memoires` :** archives sur Aether et Nyx, la Couronne près des pierres marquées, témoignages des porteurs de sceaux.
- **`a16_lieu` :** débat sur l'aire, puis lieu de mémoire.

Ces quêtes peuvent être données par Maître Odran ou par Ysgarath. Aucun mystère n'est résolu.

## Technique
- **Données :** `godot/data/regions/dragons/region.json`, générées par `tools/monde/generer_region_dragons.py` (déterministe). Le script vérifie que chaque lieu est atteignable depuis le seuil.
- **Moteur :** `RegionNode` gère les régions « procédurales », sans export de jeu3d. Le sol est maillé à partir du relief et teinté par zones ; les décors viennent de `DragonDecor`.
- **Dragons :** `DragonModel` est une silhouette de dragon en primitives, avec des ailes qui battent. Elle sert aussi aux trois frères légendaires pendant leurs combats.
- **Déclaration et accès :** la région est déclarée dans `godot/data/monde/regions_godot.json`, et les portails dans `saga.json` (`portails`).

## Limites
- **Aspect :** les décors et les dragons sont des formes simples, pas de vrais modèles 3D. Le rendu reste assez gris ; il faudra un passage de direction artistique.
- **Musique :** la musique « dragons » n'existe pas encore.
- **Tests :** rien n'a été joué en main. Les tests sont automatiques, et les captures ont été faites en rendu réel sous Xvfb (environ 2 images/s), voir `echanges/rapports/NARRATIF/captures_n4/`.
