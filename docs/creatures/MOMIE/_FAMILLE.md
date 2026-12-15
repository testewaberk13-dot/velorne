# Famille MOMIE — Momies

**Morphologie :** humanoïde mort-vivant. **Monstres :** 2.

## Modèle de base

Humanoïde décharné de 1,80 m enveloppé de bandelettes. Bandelettes en mesh séparé (morceaux pendants animés).

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,8 m |
| Longueur du corps | 0,35 m |
| Largeur épaules / torse | 0,48 m |
| Longueur des membres | 0,8 m |
| Taille de la tête | 0,24 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | peau collée à l'os, orbites creuses |
| Yeux | points de lumière au fond des orbites |
| Mâchoire et dentition | décrochée, dents jaunies |
| Cou et colonne | tendons visibles |
| Cage thoracique | côtes saillantes sous les bandes |
| Abdomen | creux |
| Bras et avant-bras | os et tendons |
| Mains et doigts | doigts longs, ongles noirs |
| Jambes | maigres |
| Pieds | bandés |

## Squelette (rig)

- **Hiérarchie :** Squelette humanoïde UE + 6 os de bandelettes pendantes. 71 os.
- **Zones de déformation :** standard, chairs desséchées (peu de volume)
- **Parties rigides :** bijoux, masque
- **Éléments secondaires :** bandelettes (chaînes), poussière (Niagara)
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Lin jauni et taché (roughness 0,9), chair parcheminée brune, résine noire brillante par endroits.

- **Alphas :** LIN_bande, PEAU_parchemin, RÉSINE_coulure
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 18000 · LOD1 9000 · LOD2 3600 · LOD3 900. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (LIN_bande, PEAU_parchemin, RÉSINE_coulure), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

idle (tremblement), marche traînante, tir à l'arc, coup, recul (poussière), mort (s'effondre en tas).

## Références

Momies égyptiennes (musées), corps desséchés naturels, archers anciens (posture de tir).

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Momie ancienne](momie_ancienne.md) | Oasis des Mirages, Désert | 1,95 m | Coiffe |
| [Momie archère](momie_archere.md) | Désert d'Arkhan | 1,75 m | Arc composite |
