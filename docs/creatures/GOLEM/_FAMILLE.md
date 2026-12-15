# Famille GOLEM — Golems et élémentaires

**Morphologie :** humanoïde massif construit (rigide). **Monstres :** 13.

## Modèle de base

Humanoïde de 2,80 m fait de blocs séparés liés par un cœur d'énergie. Chaque bloc est un mesh rigide sur son os : changer de matériau ET de blocs change le golem.

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,8 m |
| Longueur du corps | 1,1 m |
| Largeur épaules / torse | 1,6 m |
| Longueur des membres | 1,3 m |
| Taille de la tête | 0,45 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | bloc sans cou, fente horizontale pour les yeux |
| Yeux | lueur de cœur, sans globe |
| Mâchoire et dentition | absente ou bloc inférieur mobile |
| Cage thoracique | bloc principal creusé autour du cœur lumineux |
| Abdomen | étranglement de petits blocs |
| Épaules | énormes rochers |
| Bras et avant-bras | longs, poings-masses |
| Mains et doigts | 3 doigts épais + pouce |
| Bassin | bloc large |
| Jambes | courtes, piliers |
| Pieds | socles plats |

## Squelette (rig)

- **Hiérarchie :** Squelette humanoïde UE simplifié (pas de doigts séparés sauf 3 doigts + pouce) + os de blocs flottants (8). 40 os.
- **Zones de déformation :** aucune déformation de peau : blocs rigides ; seules les veines d'énergie s'étirent (shader)
- **Parties rigides :** tout
- **Éléments secondaires :** éclats flottants autour du corps (os animés en boucle), fumée/braise (Niagara)
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Pierre/minéral/métal selon l'individu ; fissures sculptées (Crease + Scrape), arêtes usées (masque de courbure), émission dans les fissures pour les élémentaires.

- **Alphas :** PIERRE_fissure, PIERRE_éclat, MÉTAL_rivet, CRISTAL_facette, MAGMA_croûte
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 22000 · LOD1 11000 · LOD2 4500 · LOD3 1100. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (PIERRE_fissure, PIERRE_éclat, MÉTAL_rivet, CRISTAL_facette, MAGMA_croûte), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

idle (pulsation du cœur), marche lourde (sol qui tremble), frappe double poing, onde de choc, charge, recul (blocs qui se décalent), mort (effondrement en blocs).

## Références

Éboulis et falaises de basalte, statues anciennes, forges et fonte en fusion, géodes de quartz.

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Lumenor, colosse de cristal](boss_cristal.md) | Forêt de Cristal (arc 9) | 4,2 m | Éclat de la Couronne dans la poitrine (source) |
| [Pyrrhos, cœur de magma](boss_lave.md) | Cavernes de Lave | 4,2 m | Cœur de magma qui bat |
| [Gorvak, golem-roi des forges](boss_monts.md) | Monts de Fer (arc 12) | 4,4 m | Sceau-rivet sur le front (source) |
| [Ignaroth, gardien de braise](boss_volcan.md) | Cratère de Cendrefeu (arc 5) | 4 m | Enclume d'Ignaroth (source) |
| [Écho de la fournaise](echo_magma.md) | Cavernes de Lave (proposition) | 2,6 m | À demi transparent |
| [Élémentaire de braise](elementaire.md) | Cratère de Cendrefeu | 2,4 m | Bas du corps en flammes |
| [Élémentaire de magma](elementaire_magma.md) | Cavernes de Lave | 2,6 m | Croûte qui se brise |
| [Gardien du Volcan](gardien_volcan.md) | Épreuve du volcan (arc 15) | 4,6 m | Cratère-tête |
| [Géant des rocs](geant_roc.md) | Hurlevents | 3,2 m | Lichens |
| [Golem céleste](golem_celeste.md) | Îles flottantes d'Aether | 2,9 m | Blocs flottants séparés |
| [Golem de cristal](golem_cristal.md) | Forêt de Cristal | 2,8 m | Géode au centre |
| [Golem de fer](golem_fer.md) | Monts de Fer | 2,8 m | Cheminée qui fume |
| [Golem de mithral](golem_mithral.md) | Mines de Mithral | 2,6 m | Runes naines |
