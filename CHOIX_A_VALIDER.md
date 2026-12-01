# CHOIX À VALIDER — décisions prises par Claude sans consigne explicite

Chaque ligne : choix fait, raison, où le changer. Rien ici n'est validé tant que le créateur ne l'a pas dit.

## Phase 1B — Brumeval fidèle au v4 (branche `godot/p1b-brumeval-v4`)

| # | Tâche | Choix | Raison | Où |
|---|---|---|---|---|
| 1 | B-01 | La zone sûre Godot couvre toute la zone surveillée par le garde [21, 31, 72, 72] (elle contient la zone sûre de jeu3d [26, 48, 72, 72]) | Décision 4 : aucun monstre entre le village et le poste du garde | `BrumevalWorld.in_safe_zone` |
| 2 | B-01 | Les points d'apparition qui tombaient dans cette zone, dans la grotte secrète, sur le plateau au-dessus de la falaise nord ou contre un obstacle sont déplacés vers la case libre la plus proche, en pente douce, au niveau du village. Résultat : un groupe à l'ouest (x ≈ 17-19) et un à l'est, au-delà de la rivière (x ≈ 75-80) | Monstres atteignables par le héros, jamais en zone sûre, jamais dans un lieu secret | `_wild_spot`, `_walkable` ; liste : `PHASE_1B/B-01/positions_ennemis_v4.txt` |
| 3 | B-01 | Hors du rectangle du village pilote (camp gobelin, cimetière, au-delà), Godot montre le terrain et la végétation du village pilote jusqu'au bord (70 m), alors que jeu3d y montre le monde du jeu | Le monde du jeu autour de Brumeval n'existe pas encore dans Godot (Phase P2 et suivantes) | `P2BrumevalV4.build` |
| 4 | B-01 | Plateau au-dessus de la falaise nord : pas accessible pour l'instant | Dans jeu3d, on y accède par le monde du jeu (coins exclus) ; à raccorder avec la phase P2 | — |
| 5 | B-01 | Bord du monde : cercle de 70 m (`blocked` « bord » de jeu3d), placé au pied des montagnes qui montent dès 62 m | Même règle que jeu3d, avec une raison visible (les montagnes) | `P2BrumevalV4._collisions` |
| 6 | B-01 | Eau : géométrie de jeu3d, matériau Godot simple (bleu, transparent). Le shader d'eau de jeu3d (écume, reflets) n'est pas porté | Portage du shader à faire en P8 (finitions) | `P2BrumevalV4._water` |
| 7 | B-01 | Le repos de l'auberge (PV et Mana restaurés, ajouté en P2-03) est conservé, sur l'auberge « Le Chêne Tranquille » | Fonction validée avec la Phase 2 | `_door_zone` |
| 8 | B-01 | Les décors fonctionnels de la couche 2D (cercle des Arcanes, sanctuaire, autel, coffre, minerais, cachettes, pierres d'histoire) gardent leur ancienne apparence provisoire ; seuls ceux à moins de 66 m du centre sont posés | Même liste que `HOOK.keep` de jeu3d ; modèles 3D à faire | `_build_v4` |
| 9 | B-01 | Hauteurs du sol : grille de 0,5 m tirée de `walkH`. Écart ≤ 0,3 m avec jeu3d (falaise, grotte), sauf au ras du tablier du pont, où les garde-corps bloquent | Compromis entre précision et mémoire | `brumeval_v4.json` |
| 10 | B-01 | Le toit de la grotte reste visible quand on y entre (dans jeu3d, il se masque) | Il fait partie du maillage du village ; à séparer en B-02 | — |
| 11 | B-01 | Le terrain, la cascade et la grotte ne sont accessibles qu'après la formation, car ils sont hors de la zone du garde. Même comportement que jeu3d | Fidélité à jeu3d | — |
| 12 | B-02 | Intensités de lumière three.js → Godot : soleil × 0,5, densité du brouillard × 0,35 ; lanternes 2,2 la nuit, feu de forge 1,1 à 2,2 | Les unités des deux moteurs diffèrent ; réglage à l'œil sur les captures | `P2DayNight.SUN_K`, `FOG_K`, `_on_hour` |
| 13 | B-02 | Perron invisible (rampe de collision) devant la chapelle : le seuil y domine le terrain de 0,6 m. Dans le village pilote, cette marche est même refusée par `slopeOk` ; dans jeu3d, le héros suit la hauteur sans contrôle de pente | Rendre la chapelle accessible, comme dans jeu3d | `P2BrumevalV4._door_ramp` |
| 14 | B-02 | La maison abandonnée déborde de la zone du garde (z > 72) : avant la formation, on ne peut pas y entrer. Même comportement que jeu3d (`VILLAGE_BOUNDS`) | Fidélité ; à corriger si ce n'est pas voulu | `village` |
| 15 | B-02 | L'heure de jeu est sauvegardée (`day_h`) ; elle ne fait pas partie de `vel_td_save_v1` | Permettre de reprendre à la même heure | `save_extra` |
| 16 | B-03 | Tous les PNJ de Brumeval (Ancien Théobald, Orvael, Kaelen, Isolde, Garde Aldric compris) prennent leur panneau 8 directions de jeu3d (champ `look`), à la place des silhouettes provisoires de la Phase 2. Le héros reste provisoire | Fidélité visuelle à jeu3d | `P2Npc.setup`, `P2Figure` |
| 17 | B-03 | Borin et Maëlle (PNJ du jeu) suivent la routine des habitants du village pilote, comme dans jeu3d (MERGE) : ils ne restent plus à leur poste fixe | Fidélité à jeu3d | `INTRO_MERGE` |
| 18 | B-03 | Bulles de conversation : en Label3D au-dessus des habitants (jeu3d les dessine dans l'interface 2D) | Équivalent Godot | `P2Npc.say` |
| 19 | B-04 | Positions de départ des animaux : même logique que jeu3d (zones, rayons), mais tirage aléatoire de Godot (graine fixe). Les positions exactes diffèrent donc de celles de jeu3d | Le générateur aléatoire de jeu3d dépend de l'ordre de construction | `P2BruLife._setup_animals` |
| 20 | B-04 | Les cordes des guirlandes de la fête (lignes 1 pixel de three.js) ne sont pas exportées ; les fanions, tables et lanternes le sont | Pas d'équivalent direct en glTF | export |
| 21 | B-04 | Le groupe de monstres de l'ouest touche la ferme et l'enclos. À corriger en B-06 : plus aucun monstre dans le rectangle du village pilote | Pas de monstres dans un village habité | B-06 |
| 22 | B-04 | Objets, chat et portes : le plus proche l'emporte, comme `nearestAction` de jeu3d ; les PNJ restent prioritaires dans leur rayon de 2,6 m s'ils sont plus proches | Fidélité | `BrumevalWorld.interact` |
