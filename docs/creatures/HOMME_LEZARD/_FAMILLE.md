# Famille HOMME_LEZARD — Hommes-lézards et salamandres

**Morphologie :** humanoïde reptilien (bipède digitigrade avec queue). **Monstres :** 9.

## Modèle de base

Reptilien bipède de 1,95 m, queue de 1,3 m comme contrepoids, cou long. Base pour guerriers, chasseurs, salamandres (corps plus allongé, posture basse) et deux boss.

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,95 m |
| Longueur du corps | 1,6 m |
| Largeur épaules / torse | 0,6 m |
| Longueur de la queue | 1,3 m |
| Longueur des membres | 0,95 m |
| Taille de la tête | 0,32 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | allongé, plat, plaques osseuses au-dessus des yeux |
| Yeux | latéraux, pupille fendue, paupière nictitante |
| Mâchoire et dentition | longue, dents coniques nombreuses, langue bifide |
| Cou et colonne | long, plis de peau |
| Cage thoracique | étroit et profond |
| Abdomen | écailles ventrales larges et lisses |
| Épaules | tombantes |
| Bras et avant-bras | fins et nerveux |
| Mains et doigts | 4 doigts griffus |
| Bassin | haut |
| Cuisses | puissantes |
| Jambes | digitigrades, jarret haut |
| Pieds | 3 orteils + ergot |
| Griffes | courbes, foncées |
| Queue | épaisse à la base, effilée |

## Squelette (rig)

- **Hiérarchie :** Squelette humanoïde UE + jambes digitigrades (os de métatarse supplémentaire) + tail_01..08 + jaw + crête (2). 78 os.
- **Zones de déformation :** cou, base de la queue, gorge (fanon gonflable), épaules
- **Parties rigides :** crête, griffes, armes
- **Éléments secondaires :** queue (dynamique), fanon (morph), lanières
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Écailles dorsales en relief (alpha) passant à des écailles ventrales larges et lisses ; brillance variable (0,3 sur les écailles neuves, 0,6 sur les usées).

- **Alphas :** ÉCAILLE_lézard_dos, ÉCAILLE_ventre, PEAU_plis_cou
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 22000 · LOD1 11000 · LOD2 4500 · LOD3 1100. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (ÉCAILLE_lézard_dos, ÉCAILLE_ventre, PEAU_plis_cou), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

idle (langue), marche, course penchée, coup de lance (thrust), double estoc, esquive arrière, gonflement du fanon (menace), recul, mort.

## Références

Varan, iguane vert, dragon d'eau chinois, basilic ; salamandre tachetée pour les salamandres (corps et motifs).

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Ssyrath, reine-serpent](boss_jungle.md) | Jungle Sangvert (arc 10) | 3,8 m | Capuchon de cobra avec un motif d'œil |
| [Sultan Zahrak, roi des sables](boss_sultan.md) | Désert d'Arkhan (arc 2) | 3,6 m | Turban et cape pourpre |
| [Gardien du Sable Rouge](gardien_sable.md) | Épreuve du Sable Rouge (arc 15) | 3,1 m | Carapace de grès |
| [Guerrier des sables](guerrier_sable.md) | Désert d'Arkhan | 2 m | Épines de moloch |
| [Chasseur des marais](lezard_marais.md) | Marais de Grisebrume | 1,9 m | Harpon court (source) |
| [Chasseur lézard sauvage](lezard_sauvage.md) | Jungle Sangvert | 1,85 m | Crête colorée érectile |
| [Homme-lézard](lizard_spearman.md) | Forêt de Brumeval | 1,95 m | Bouclier en carapace de tortue |
| [Salamandre](salamandre.md) | Cratère de Cendrefeu | 1,4 m | Taches incandescentes |
| [Salamandre géante](salamandre_geante.md) | Cavernes de Lave | 1,9 m | Crête de flammes de la tête à la queue |
