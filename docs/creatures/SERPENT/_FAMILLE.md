# Famille SERPENT — Serpents

**Morphologie :** rampant (ophidien). **Monstres :** 5.

## Modèle de base

Serpent de 6 m de long, 0,30 m de diamètre au plus large, capable de dresser le tiers avant à 1,6 m.

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,6 m |
| Longueur du corps | 6 m |
| Largeur épaules / torse | 0,3 m |
| Longueur de la queue | 1,2 m |
| Taille de la tête | 0,35 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | tête triangulaire (vipéridés) ou ovale (couleuvres) |
| Yeux | pupille fendue, écaille supra-oculaire |
| Mâchoire et dentition | crochets repliables |
| Cou et colonne | étranglement net derrière la tête |
| Abdomen | écailles ventrales transversales larges |
| Queue | effilée |

## Squelette (rig)

- **Hiérarchie :** root > spine_01..28 > head > jaw (2 os : mâchoires décrochables) > langue (2). 34 os ; animation par ondulation procédurale possible (spline IK).
- **Zones de déformation :** tout le corps (écailles ventrales qui glissent)
- **Parties rigides :** crochets
- **Éléments secondaires :** langue, collerette (selon individu)
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Écailles dorsales en losange (alpha) avec carène centrale, ventrales lisses et brillantes ; motif de robe en Base Color.

- **Alphas :** ÉCAILLE_serpent_carénée, ÉCAILLE_ventrale
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 10000 · LOD1 5000 · LOD2 1800 · LOD3 500. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (ÉCAILLE_serpent_carénée, ÉCAILLE_ventrale), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

idle lové, reptation, dressé, frappe (lunger), constriction, sifflement, recul, mort.

## Références

Vipère du Gabon (motifs), cobra royal (collerette), anaconda (masse), serpent marin (Hydrophis) pour la queue aplatie.

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Serpent de Sangvert](serpent_jungle.md) | Jungle Sangvert | 1,2 m | Vert vif |
| [Serpent des mers](serpent_mer.md) | Fjord des Baleines, Archipel | 1,8 m | Queue aplatie en rame |
| [Serpent des sables](serpent_sable.md) | Désert d'Arkhan | 0,8 m | Cornes supra-oculaires |
| [Serpent du temple](serpent_temple.md) | Temple Enfoui | 1,6 m | Anneaux d'or |
| [Vipère](snake.md) | Forêt de Brumeval | 0,6 m | Zigzag dorsal |
