# Famille CRABE — Crabes

**Morphologie :** crustacé décapode (rampant). **Monstres :** 2.

## Modèle de base

Crabe de 1,10 m de large (carapace), 0,70 m de haut sur pattes. Carapace modulaire : on change la plaque dorsale et les pinces.

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,7 m |
| Longueur du corps | 0,9 m |
| Largeur épaules / torse | 1,1 m |
| Longueur des membres | 0,8 m |
| Taille de la tête | 0,2 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | céphalothorax fusionné, front dentelé |
| Yeux | sur pédoncules mobiles, noir brillant |
| Mâchoire et dentition | maxillipèdes qui remuent en continu |
| Cage thoracique | carapace ovale large |
| Abdomen | replié sous le corps |
| Bras et avant-bras | deux pinces asymétriques (broyeuse et coupeuse) |
| Jambes | 8 pattes marcheuses articulées en 4 segments |
| Carapaces | plaques à bords dentelés, tubercules en relief |

## Squelette (rig)

- **Hiérarchie :** root > body > eyestalk_l/r ; body > 4 pattes par côté (coxa, fémur, tibia, dactyle) ; body > pince_l/r (bras, avant-bras, pouce mobile). 42 os.
- **Zones de déformation :** aucune (créature rigide, poids à 100 % par segment)
- **Parties rigides :** tout
- **Éléments secondaires :** pédoncules oculaires (ressort), algues/barbes (chaîne)
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Chitine : roughness 0,35 sur le dessus usé, 0,6 dans les creux ; vernis humide (clearcoat 0,4). Bernacles et algues en alphas.

- **Alphas :** CHITINE_tubercules, BERNACLE_amas, ALGUE_fil
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 9000 · LOD1 4500 · LOD2 1600 · LOD3 500. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (CHITINE_tubercules, BERNACLE_amas, ALGUE_fil), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

idle (pinces qui claquent), marche latérale, saut (hopper), pince double, garde (pinces devant), recul, mort (sur le dos).

## Références

Crabe tourteau (Cancer pagurus), crabe royal, crabe-araignée japonais pour les longueurs de pattes.

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Crabe des épaves](crabe_epave.md) | Côte des Épaves | 0,6 m | Planche de coque sur le dos |
| [Crabe géant](crabe_geant.md) | Archipel des Sirènes | 1,2 m | Récif vivant sur le dos |
