# Famille CHAUVE_SOURIS — Chauves-souris

**Morphologie :** volant (chiroptère). **Monstres :** 5.

## Modèle de base

Chiroptère de 1,40 m d'envergure, corps de 0,45 m. Ailes à membrane tendue entre 4 doigts allongés.

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,45 m |
| Longueur du corps | 0,45 m |
| Largeur épaules / torse | 0,25 m |
| Envergure | 1,4 m |
| Longueur de la queue | 0,1 m |
| Longueur des membres | 0,2 m |
| Taille de la tête | 0,12 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | court, museau retroussé (feuille nasale) |
| Yeux | petits, noirs et brillants |
| Mâchoire et dentition | petite gueule, canines en aiguilles |
| Cou et colonne | très court |
| Cage thoracique | bombé, sternum en carène pour les muscles du vol |
| Abdomen | petit |
| Épaules | larges, muscles pectoraux énormes |
| Bras et avant-bras | humérus court, avant-bras long |
| Mains et doigts | 4 doigts allongés tenant la membrane, pouce libre griffu |
| Bassin | étroit |
| Jambes | grêles, tournées vers l'arrière |
| Pieds | 5 griffes crochues |
| Queue | courte, prise dans la membrane |
| Ailes | membrane fine, nervurée, translucide à contre-jour |

## Squelette (rig)

- **Hiérarchie :** root > pelvis > spine_01..02 > chest > neck > head > jaw ; head > ear_l/r ; clavicle > upperarm > forearm > pouce + doigts 2..5 (3 os chacun) ; thigh > calf > foot (pattes retournées) ; uropatagium (2 os). 46 os.
- **Zones de déformation :** membrane alaire (poids partagés entre doigts voisins), épaules
- **Parties rigides :** pouce griffu, dents
- **Éléments secondaires :** vibration de membrane (morph ou shader de vent), oreilles
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Corps en fourrure rase (cartes courtes) ; membrane : peau fine, transmission 0,25, veines peintes en Base Color et normal léger.

- **Alphas :** MEMBRANE_veines, FUR_ras
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 7000 · LOD1 3500 · LOD2 1200 · LOD3 400. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (MEMBRANE_veines, FUR_ras), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

vol stationnaire, vol plané, piqué, morsure en vol, repli suspendu, recul, chute-mort.

## Références

Pteropus (roussette) pour l'aile, Desmodus pour la face, photos rasantes de membranes alaires.

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Chauve-souris](bat.md) | Forêt de Brumeval (grottes, ossuaire) | 0,45 m | Membrane percée de trous |
| [Braise vivante](braise_vive.md) | Cratère de Cendrefeu et Cavernes de Lave (proposition) | 0,35 m | Aucune chair, seulement braise et flammes |
| [Chauve-souris ardente](chauve_ardente.md) | Cratère de Cendrefeu | 0,45 m | Bord des ailes en flammes |
| [Chauve-souris de lave](chauve_lave.md) | Cavernes de Lave | 0,5 m | Croûte de basalte sur le dos et les épaules |
| [Chauve-souris de mithral](chauve_mithral.md) | Mines de Mithral | 0,45 m | Nervures de mithral qui brillent dans le noir des mines |
