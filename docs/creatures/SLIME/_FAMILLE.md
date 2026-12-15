# Famille SLIME — Gelées

**Morphologie :** masse amorphe. **Monstres :** 3.

## Modèle de base

Masse gélatineuse de 1,00 m de diamètre, 0,80 m de haut, déformée par des os de volume ; objets avalés visibles à l'intérieur.

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,8 m |
| Longueur du corps | 1 m |
| Largeur épaules / torse | 1 m |
| Longueur des membres | 0 m |
| Taille de la tête | 0 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Abdomen | masse unique, noyau plus dense au centre |
| Appendices particuliers | pseudopodes temporaires lors des attaques |

## Squelette (rig)

- **Hiérarchie :** root > core > 8 os de volume en couronne + top. 11 os. Squash and stretch par échelle des os.
- **Zones de déformation :** tout (volume souple)
- **Parties rigides :** objets inclus
- **Éléments secondaires :** gouttes (Niagara)
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Volume translucide (transmission 0,6, IOR 1,35), absorption colorée, noyau opaque, objets inclus sous la surface.

- **Alphas :** BULLE_amas, SURFACE_ride
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 4000 · LOD1 2000 · LOD2 800 · LOD3 300. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (BULLE_amas, SURFACE_ride), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

idle (respiration molle), saut (squash/stretch), écrasement, pseudopode, division, recul, mort (étalement).

## Références

Gélatine, méduses, mucus de limace (photos macro).

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Gelée corrompue](gelee_brume.md) | Forêt de Brumeval (source) | 0,8 m | Eau grise trouble |
| [Gelée toxique](gelee_toxique.md) | Marais de Grisebrume | 0,9 m | Fumée toxique |
| [Gelée verte](slime.md) | Forêt de Brumeval | 0,8 m | Feuilles et brindilles visibles à l'intérieur |
