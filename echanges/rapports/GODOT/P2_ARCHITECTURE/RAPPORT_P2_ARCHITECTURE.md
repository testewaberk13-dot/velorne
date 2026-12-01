# P2 — Architecture du monde : rapport

Branche : `godot/p2-architecture`, créée depuis `godot/p1b-brumeval-v4` (B-06, `47f63c7`). Rien n'a été fusionné dans `main`. `jeu3d.html`, `js3d/*` et `assets/demo/v4/*` n'ont pas été modifiés (lecture seule).

## État

| Élément | Statut | Preuve |
|---|---|---|
| Données des régions lues dans jeu3d.html en cours d'exécution | programmé, testé | `tools/export_jeu3d/export_regions.mjs` → `godot/data/monde/regions.json` |
| RegionManager : régions, sous-zones, zones sûres, boss, destinations, passages, météo | programmé, testé | `godot/scripts/monde/region_manager.gd`, `test_p2a_regions.gd` |
| Graphe des routes (plus court chemin, porte de la Citadelle) | programmé, testé | `RegionManager.route` |
| Région de la forêt entière jouable (le cercle de 70 m est retiré) | programmé, testé | `P2BrumevalV4.REGION_RECT` ; export du monde étendu |
| Passages vers le désert et le marais : seuil + message | programmé, testé, vu en rendu réel | captures `p2a_passage_*` |
| Bannières de zone et de zone sûre (textes de jeu3d) | programmé, testé, vu en rendu réel | `p2a_banniere_cimetiere.png`, `p2a_sortie_zone_sure.png` |
| Carte du monde de base (touche M) | programmé, testé, vu en rendu réel | `p2a_carte_du_monde.png` |
| Météo par région | **PROPOSITION**, programmé, testé | CHOIX 32 |
| Validé par le créateur | non | — |

## Tests

Suite GUT complète réellement exécutée : **276/276** (29 150 assertions, 376 s). Sortie : `sortie_gut_complete.txt`.
- 10 nouveaux tests dans `test_p2a_regions.gd`.
- Les 266 tests existants passent. Trois ont été adaptés, parce qu'ils touchaient un élément remplacé :
  1. `test_b01 test_village_pilote_charge` : le seuil des décors passe de 30 000 à 25 000. Les décors sont désormais limités à la région de la forêt (27 364 instances).
  2. `test_b01 test_pnj_aux_postes_et_zone_sure_vide` : il échouait sur Bérick du désert, posé au bord du monde. Le code a été corrigé : ce personnage attend sa région (CHOIX 34). Le test lui-même n'a pas été modifié.
  3. `test_p2_05 test_garde_bloque_la_sortie_sans_formation` : la route du sud mène maintenant au seuil du passage vers le Marais. Le test vérifie que le héros dépasse le poste du garde (z > 72,5 au lieu de 73) et qu'il reçoit le message du passage.

Rendu réel (OpenGL sous Xvfb, machine sans GPU, llvmpipe ; ce n'est pas une mesure sur téléphone) : `captures/` et `captures/sortie.txt`.

## Écarts relevés entre le dossier et le code

- Le dossier parle de « 25 zones ». Le code de jeu3d a 26 entrées de zones : 21 grandes régions et 5 sous-zones, dont 2 rectangles pour le village.
- Le dossier parle de « 3 boss ». Le code en a 21 : Grakhul plus un boss par région.
- jeu3d n'a pas de météo : celle de Godot est une PROPOSITION.

## Choix à valider

CHOIX 30 à 35 dans `CHOIX_A_VALIDER.md`.

## Suite

P3 (routes) : chemins entre les destinations de voyage, d'après le graphe `RegionManager.routes`.
