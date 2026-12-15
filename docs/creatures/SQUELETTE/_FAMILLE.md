# Famille SQUELETTE — Squelettes et noyés

**Morphologie :** humanoïde mort-vivant. **Monstres :** 10.

## Modèle de base

Squelette humain de 1,80 m avec équipement modulaire (casques, carquois, armures, algues). Les noyés gardent des lambeaux de chair gonflée.

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,8 m |
| Longueur du corps | 0,35 m |
| Largeur épaules / torse | 0,48 m |
| Longueur des membres | 0,8 m |
| Taille de la tête | 0,23 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | crâne humain, orbites profondes, sutures visibles |
| Yeux | flammes froides au fond des orbites |
| Mâchoire et dentition | mobile, quelques dents manquantes |
| Cou et colonne | vertèbres cervicales |
| Cage thoracique | cage thoracique complète |
| Abdomen | vide (colonne lombaire visible) |
| Bras et avant-bras | radius et cubitus séparés |
| Mains et doigts | phalanges complètes |
| Bassin | os iliaques |
| Jambes | fémur, tibia, péroné |
| Pieds | métatarses |

## Squelette (rig)

- **Hiérarchie :** Squelette humanoïde UE (les os du maillage suivent exactement les os du rig) + jaw + 4 os d'accessoires. 70 os.
- **Zones de déformation :** aucune peau : os rigides par segment ; lambeaux et tissus déformables
- **Parties rigides :** os, armures
- **Éléments secondaires :** lambeaux, algues, carquois
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Os vieilli : jaune-gris, pores et micro-fissures (alpha), taches de terre/sel/algues selon le biome ; roughness 0,7.

- **Alphas :** OS_pores, OS_fissure, ALGUE_fil, SEL_cristaux
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 16000 · LOD1 8000 · LOD2 3200 · LOD3 800. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (OS_pores, OS_fissure, ALGUE_fil, SEL_cristaux), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

idle (claquement de mâchoire), marche saccadée, tir à l'arc, coup d'épée, garde, recul (os qui s'écartent), mort (s'effondre en tas puis tente de se relever).

## Références

Squelette humain (planches anatomiques), ossuaires, archers médiévaux.

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Capitaine Morne, le noyé](boss_cote.md) | Côte des Épaves (arc 6) | 3,6 m | Ancre enchaînée au bras |
| [Chevalier déchu](chevalier_dechu.md) | Vallée des Ombres | 1,9 m | Blason martelé (effacé) |
| [Garde d'ossements](garde_ossements.md) | Citadelle de Malvorak | 1,82 m | Arbalète |
| [Gardien d'Aether](gardien_aether.md) | Îles flottantes d'Aether | 1,85 m | Ailes d'os |
| [Gardien du temple](gardien_temple.md) | Temple Enfoui | 1,8 m | Os dorés |
| [Gardien du trône d'Aether](gardien_trone.md) | Îles flottantes d'Aether (trône) | 2,52 m | Armure dorée complète |
| [Pirate noyé](pirate_noye.md) | Côte des Épaves | 1,78 m | Algues |
| [Revenant noyé](revenant.md) | Marais de Grisebrume | 1,8 m | Chair gonflée bleuie |
| [Squelette archer](skeleton_archer.md) | Forêt de Brumeval (cimetière, ossuaire) | 1,78 m | Mousse dans les orbites |
| [Archer gelé](squelette_gele.md) | Pics de Givrenuit | 1,78 m | Givre sur tout le corps |
