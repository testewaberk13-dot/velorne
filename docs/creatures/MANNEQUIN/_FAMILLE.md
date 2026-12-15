# Famille MANNEQUIN — Mannequin d'entraînement

**Morphologie :** objet statique. **Monstres :** 1.

## Modèle de base

Poteau en bois et paille de 1,80 m. Aucun squelette de créature : un seul os racine + un os de buste pour l'oscillation à l'impact.

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,8 m |
| Longueur du corps | 0,4 m |
| Largeur épaules / torse | 0,7 m |
| Longueur des membres | 0 m |
| Taille de la tête | 0,3 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | sac de toile bourré de paille, ficelé |
| Cage thoracique | botte de paille sanglée sur une croix de bois |
| Bras et avant-bras | traverse horizontale |

## Squelette (rig)

- **Hiérarchie :** root > post > torso (oscillation). 3 os.
- **Zones de déformation :** aucune
- **Parties rigides :** tout
- **Éléments secondaires :** paille qui s'échappe (particules)
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Bois de pin brut, toile de jute, paille, cordes. Roughness élevée (0,8), pas de métal.

- **Alphas :** BOIS_grain, TOILE_jute, PAILLE_brin
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 3000 · LOD1 1500 · LOD2 600 · LOD3 200. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (BOIS_grain, TOILE_jute, PAILLE_brin), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

oscillation à l'impact (court, moyen, fort).

## Références

Mannequins d'escrime médiévaux, épouvantails.

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Mannequin d'entraînement](dummy.md) | Village de Brumeval (entraînement) | 1,8 m | Cible rouge peinte sur le torse |
