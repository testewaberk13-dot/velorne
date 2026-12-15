# Famille INSECTE_VOLANT — Insectes volants géants

**Morphologie :** volant (insecte). **Monstres :** 3.

## Modèle de base

Hyménoptère/diptère de 0,90 m de long, 1,20 m d'envergure. Trois segments, 6 pattes, 4 ailes (2 pour le moustique).

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,5 m |
| Longueur du corps | 0,9 m |
| Largeur épaules / torse | 0,3 m |
| Envergure | 1,2 m |
| Longueur des membres | 0,45 m |
| Taille de la tête | 0,18 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | tête ronde, gros yeux composés |
| Yeux | à facettes, 40 % de la tête |
| Mâchoire et dentition | mandibules en pince |
| Cage thoracique | bombé, velu |
| Abdomen | rayé, segmenté, dard rétractable |
| Jambes | 6 pattes fines à 4 segments |
| Ailes | membrane transparente nervurée |

## Squelette (rig)

- **Hiérarchie :** root > thorax > head > mandibules l/r + antennes (3 os chacune) ; thorax > abdomen_01..03 > dard ; thorax > 6 pattes (4 os) ; thorax > 4 ailes (1 os). 44 os.
- **Zones de déformation :** aucune (exosquelette), sauf la jonction abdomen-thorax
- **Parties rigides :** tout
- **Éléments secondaires :** vibration des ailes (shader + flou de mouvement), antennes
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Chitine brillante (roughness 0,25), poils fins en cartes sur le thorax, ailes en verre fin irisé (film mince).

- **Alphas :** CHITINE_lisse, FACETTE_œil, AILE_nervures
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 9000 · LOD1 4500 · LOD2 1600 · LOD3 500. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (CHITINE_lisse, FACETTE_œil, AILE_nervures), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

vol stationnaire, vol d'approche, piqué (swooper), dard, repli, recul, chute-mort.

## Références

Frelon asiatique, guêpe, moustique tigre (photos macro).

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Frelon géant](bee.md) | Forêt de Brumeval | 0,5 m | Rayures jaune et brun noir |
| [Frelon doré](frelon_dore.md) | Plaines d'Or | 0,5 m | Reflets d'or métalliques |
| [Moustique géant](moustique.md) | Marais de Grisebrume | 0,7 m | Trompe de 40 cm |
