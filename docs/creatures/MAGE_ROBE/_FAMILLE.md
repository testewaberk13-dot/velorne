# Famille MAGE_ROBE — Mages en robe

**Morphologie :** humanoïde (lanceur de sorts). **Monstres :** 9.

## Modèle de base

Humanoïde de 1,85 m en robe longue. La robe est un mesh séparé avec os de tissu, ce qui permet de changer la silhouette (capuche, cape, col) sans changer le corps.

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,85 m |
| Longueur du corps | 0,4 m |
| Largeur épaules / torse | 0,55 m |
| Longueur des membres | 0,8 m |
| Taille de la tête | 0,24 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | humain, émacié chez les morts-vivants |
| Yeux | lueur selon l'école de magie |
| Mâchoire et dentition | humaine |
| Cou et colonne | mince |
| Cage thoracique | masqué par la robe |
| Épaules | étroites |
| Bras et avant-bras | minces |
| Mains et doigts | longues, doigts osseux |
| Pieds | cachés par la robe |

## Squelette (rig)

- **Hiérarchie :** Squelette humanoïde UE + os de robe (8 : 4 pans avant/arrière) + capuche (2) + bâton/catalyseur (1). 78 os.
- **Zones de déformation :** standard humanoïde ; visage par morph targets
- **Parties rigides :** masques, bijoux, catalyseurs
- **Éléments secondaires :** robe (simulation de tissu Chaos Cloth), manches, voiles
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Tissus épais (laine, velours) avec usure aux ourlets, broderies en relief (normal) et en métal (metallic 1), peau cireuse (sub-surface faible).

- **Alphas :** TISSU_laine, BRODERIE_rune, PEAU_ride, OURLET_effiloché
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 20000 · LOD1 10000 · LOD2 4000 · LOD3 1000. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (TISSU_laine, BRODERIE_rune, PEAU_ride, OURLET_effiloché), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

idle (main qui crépite), marche, recul en lévitation, incantation courte, incantation longue, invocation, barrière, recul, mort.

## Références

Moines et prélats (drapés), costumes d'opéra, nécromanciens de la peinture symboliste ; anatomie humaine maigre.

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Mère Grisebrume, reine du marais](boss_marais.md) | Marais de Grisebrume (arc 4) | 3,6 m | Chaudron du remède (source : « remède de Grisebrume ») |
| [Cultiste de Malvorak](cultiste.md) | Citadelle de Malvorak | 1,8 m | Masque de fer |
| [Cultiste de Nyx](cultiste_nyx.md) | Terres Corrompues, Confins | 1,8 m | Voile étoilé |
| [Nécromancien](dark_mage.md) | Forêt de Brumeval | 1,85 m | Bâton à crâne |
| [Écho de la marée](echo_maree.md) | Archipel des Sirènes (revisite q024) | 2,4 m | Corps d'eau |
| [Gardien des Astres](gardien_astral.md) | Épreuve des astres (arc 15) | 3 m | Halo de planètes |
| [Mage de cendre](mage_cendre.md) | Cratère de Cendrefeu | 1,82 m | Robe brûlée |
| [Mage du givre](mage_givre.md) | Pics de Givrenuit | 1,85 m | Barbe gelée |
| [Prêtre enfoui](pretre_enfoui.md) | Temple Enfoui | 1,8 m | Masque d'or |
