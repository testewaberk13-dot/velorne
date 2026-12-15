# Famille SCORPION — Scorpions

**Morphologie :** arachnide (rampant). **Monstres :** 1.

## Modèle de base

Scorpion de 2,20 m de long (queue dépliée), 0,80 m de haut, queue en arc au-dessus du corps.

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,8 m |
| Longueur du corps | 2,2 m |
| Largeur épaules / torse | 1,1 m |
| Longueur de la queue | 1,4 m |
| Longueur des membres | 0,8 m |
| Taille de la tête | 0,3 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | prosoma plat, 2 yeux médians + rangées latérales |
| Yeux | petits, noirs brillants |
| Mâchoire et dentition | chélicères en pince |
| Cage thoracique | large et plat |
| Abdomen | 7 segments |
| Bras et avant-bras | 2 pinces (pédipalpes) |
| Jambes | 8 pattes |
| Queue | 5 anneaux + aiguillon bulbeux |

## Squelette (rig)

- **Hiérarchie :** root > prosoma > chélicères ; prosoma > 2 pédipalpes (pinces, 4 os) ; 8 pattes (4 os) ; mésosoma (3) > métasoma tail_01..05 > telson. 52 os.
- **Zones de déformation :** aucune (rigide)
- **Parties rigides :** tout
- **Éléments secondaires :** aucun
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Chitine semi-translucide aux articulations (transmission 0,1), brillante sur les plaques.

- **Alphas :** CHITINE_granuleuse, SEGMENT_jointure
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 12000 · LOD1 6000 · LOD2 2200 · LOD3 600. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (CHITINE_granuleuse, SEGMENT_jointure), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

idle (queue oscillante), marche, bond (lunger), pince, piqûre, recul, mort.

## Références

Scorpion empereur, Androctonus (désert).

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Scorpion des mirages](scorpion_mirage.md) | Oasis des Mirages | 0,8 m | Corps à moitié transparent |
