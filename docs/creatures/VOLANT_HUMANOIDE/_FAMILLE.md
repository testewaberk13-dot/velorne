# Famille VOLANT_HUMANOIDE — Humanoïdes ailés

**Morphologie :** volant (humanoïde ailé). **Monstres :** 4.

## Modèle de base

Humanoïde léger de 1,70 m avec ailes. Deux variantes d'aile sur le même squelette : ailes à plumes (harpies) et ailes de lumière/cristal (sylphes). Jambes d'oiseau pour les harpies.

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,7 m |
| Longueur du corps | 0,4 m |
| Largeur épaules / torse | 0,5 m |
| Envergure | 3,6 m |
| Longueur des membres | 0,75 m |
| Taille de la tête | 0,22 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | visage humain aux traits durs (harpies) ou lisse et androgyne (sylphes) |
| Yeux | d'oiseau, iris jaune (harpies) / lumineux (sylphes) |
| Mâchoire et dentition | fine |
| Cou et colonne | long |
| Cage thoracique | sternum en carène |
| Épaules | muscles du vol très développés |
| Bras et avant-bras | fins |
| Mains et doigts | harpie : doigts terminés par des griffes ; sylphe : longs doigts fins |
| Cuisses | emplumées (harpie) |
| Jambes | pattes d'oiseau écailleuses (harpie) |
| Pieds | serres à 4 doigts (harpie) |
| Ailes | envergure 3,6 m |

## Squelette (rig)

- **Hiérarchie :** Squelette humanoïde UE + 2 ailes (épaule, humérus, radius, main, 3 rangs de plumes primaires = 12 os par aile) + jambes d'oiseau (tarsométatarse) pour les harpies. 100 os.
- **Zones de déformation :** épaules (double ceinture bras/ailes), cou
- **Parties rigides :** serres, cristaux
- **Éléments secondaires :** plumes de contour, cheveux, voiles
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Plumes en cartes alpha (3 rangs + duvet), peau tannée ; sylphes : peau lisse lumineuse et ailes translucides.

- **Alphas :** PLUME_primaire, PLUME_duvet, ÉCAILLE_patte_oiseau, CRISTAL_facette
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 22000 · LOD1 11000 · LOD2 4500 · LOD3 1100. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (PLUME_primaire, PLUME_duvet, ÉCAILLE_patte_oiseau, CRISTAL_facette), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

vol stationnaire, vol battu, piqué, serres (saisie), cri, plané, recul, chute-mort.

## Références

Aigle royal, gypaète barbu, grand duc (ailes et serres) ; danseurs pour le haut du corps.

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Harpie des cols](harpie.md) | Monts de Fer (cols) | 1,7 m | Ailes de rapace brunes |
| [Harpie des tempêtes](harpie_tempete.md) | Hurlevents, Monde des Dragons | 1,8 m | Plumes grises d'orage |
| [Sylphe céleste](sylphe_celeste.md) | Îles flottantes d'Aether | 1,7 m | Ailes de lumière en voiles |
| [Sylphe de cristal](sylphe_cristal.md) | Forêt de Cristal | 1,7 m | Ailes de cristal en lames |
