# Famille OEIL — Yeux flottants

**Morphologie :** volant (aberration). **Monstres :** 4.

## Modèle de base

Globe de 0,90 m de diamètre qui flotte à 1,6 m du sol, paupières charnues, appendices pendants.

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,9 m |
| Longueur du corps | 0,9 m |
| Largeur épaules / torse | 0,9 m |
| Longueur des membres | 0,6 m |
| Taille de la tête | 0,9 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | globe charnu veiné |
| Yeux | un œil unique, iris de 40 cm, pupille qui se dilate |
| Appendices particuliers | 4 nerfs ou tentacules de 0,6 m sous le globe |

## Squelette (rig)

- **Hiérarchie :** root > globe > pupil (scale) > paupière_sup/inf ; globe > 4 appendices (4 os). 22 os.
- **Zones de déformation :** paupières, iris (dilatation)
- **Parties rigides :** coque cristalline (selon individu)
- **Éléments secondaires :** appendices (chaînes dynamiques)
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Sclérotique humide (clearcoat 1, roughness 0,1), veines en Base Color et léger relief, iris en parallaxe.

- **Alphas :** VEINE_réseau, IRIS_fibres
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 6000 · LOD1 3000 · LOD2 1000 · LOD3 300. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (VEINE_réseau, IRIS_fibres), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

flottement, regard (suivi de cible), clignement, rayon, recul (fermeture), mort (éclate/se ternit).

## Références

Photos macro d'iris humain, céphalopodes pour les appendices.

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Œil errant](eyeball.md) | Forêt de Brumeval | 0,9 m | Veines |
| [Feu follet de brume](feu_brume.md) | Forêt de Brumeval (lanternes) | 0,6 m | Flamme |
| [Œil prismatique](oeil_prisme.md) | Forêt de Cristal | 0,9 m | Coque |
| [Œil du Vide](oeil_vide.md) | Vallée des Ombres | 1 m | Sans iris |
