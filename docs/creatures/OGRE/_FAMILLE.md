# Famille OGRE — Ogres

**Morphologie :** humanoïde massif. **Monstres :** 2.

## Modèle de base

Humanoïde obèse et musclé de 3,00 m, tête petite, ventre énorme, jambes courtes. Base distincte des démons : pas de cornes, proportions graisseuses.

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 3 m |
| Longueur du corps | 1,3 m |
| Largeur épaules / torse | 1,7 m |
| Longueur des membres | 1,3 m |
| Taille de la tête | 0,4 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | petit par rapport au corps, front bas |
| Yeux | petits et rapprochés |
| Mâchoire et dentition | lourde, sous-mâchoire saillante, défenses courtes |
| Cou et colonne | double menton, sans cou visible |
| Cage thoracique | torse large |
| Abdomen | ventre énorme et dur |
| Épaules | arrondies |
| Bras et avant-bras | très épais |
| Mains et doigts | larges, doigts boudinés |
| Cuisses | massives |
| Jambes | courtes |
| Pieds | plats et larges |

## Squelette (rig)

- **Hiérarchie :** Squelette humanoïde UE (proportions modifiées) + os de jiggle (ventre, pectoraux, joues). 70 os.
- **Zones de déformation :** ventre, aisselles, double menton
- **Parties rigides :** armures, armes
- **Éléments secondaires :** graisse (jiggle), pagne
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Peau épaisse, pores dilatés, taches, cicatrices ; matériaux d'équipement selon l'individu.

- **Alphas :** PEAU_pores_larges, CICATRICE, VERGETURE
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 26000 · LOD1 13000 · LOD2 5000 · LOD3 1300. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (PEAU_pores_larges, CICATRICE, VERGETURE), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

idle (souffle), marche lourde, frappe verticale, balayage horizontal, piétinement, recul, mort (chute arrière).

## Références

Lutteurs de sumo, hommes forts, ogres des contes (Gustave Doré).

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Ogre des forges](ogre_fer.md) | Monts de Fer | 3 m | Tablier |
| [Ogre des glaces](ogre_glace.md) | Pics de Givrenuit | 3,1 m | Massue de glace |
