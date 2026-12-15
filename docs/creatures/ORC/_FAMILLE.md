# Famille ORC — Orcs et nains maudits

**Morphologie :** humanoïde costaud. **Monstres :** 8.

## Modèle de base

Humanoïde musclé de 2,05 m, posture légèrement penchée en avant, défenses. Sert aux orcs, aux mineurs maudits et à quatre chefs (Grakhul, Bralok, Durgrim, Skald) très différenciés.

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,05 m |
| Longueur du corps | 0,55 m |
| Largeur épaules / torse | 0,85 m |
| Longueur des membres | 0,9 m |
| Taille de la tête | 0,3 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | front bas et large, arcades lourdes |
| Yeux | petits, enfoncés |
| Mâchoire et dentition | large, 2 défenses inférieures de 6 cm |
| Cou et colonne | épais |
| Cage thoracique | large et profond |
| Abdomen | musclé |
| Épaules | larges et hautes |
| Bras et avant-bras | musclés, veines saillantes |
| Mains et doigts | larges, 5 doigts épais |
| Jambes | solides |
| Pieds | larges |

## Squelette (rig)

- **Hiérarchie :** Squelette humanoïde UE (proportions orc : bras +8 %, cou épais) + jaw + 4 os d'équipement. 70 os.
- **Zones de déformation :** épaules, cou, visage (morphs : grognement, rugissement)
- **Parties rigides :** défenses, armures
- **Éléments secondaires :** pagnes, peaux, chaînes
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Peau verte-grise à brune selon l'individu, pores marqués, cicatrices nombreuses ; cuir, fer battu, os.

- **Alphas :** PEAU_orc_pores, CICATRICE_lame, MÉTAL_martelé, CUIR_épais
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 24000 · LOD1 12000 · LOD2 5000 · LOD3 1200. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (PEAU_orc_pores, CICATRICE_lame, MÉTAL_martelé, CUIR_épais), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

idle (grogne), marche, course, frappe lourde, combo 3 coups, cri de guerre, garde au bouclier, recul, mort.

## Références

Anatomie de bodybuilder lourd, sangliers (défenses), costumes tribaux.

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Skald, géant des vents](boss_hurlevents.md) | Hurlevents | 4,1 m | Cheveux qui flottent |
| [Durgrim, roi des mines](boss_mines.md) | Mines de Mithral | 3 m | Barbe de cristal |
| [Grakhul, Chef de guerre orc](boss_orc_chief.md) | Forêt de Brumeval (48, 7), arc 1 | 3,4 m | Bouclier au cercle brisé et fiole vide (source) |
| [Bralok, roi des brigands](boss_plaines.md) | Plaines d'Or (arc 8) | 3,3 m | Couronne de paille cachant une mini-couronne de métal fendue (source) |
| [Le Collecteur](collecteur.md) | Plaines d'Or (péage de fer) | 2,56 m | Coffre de fer enchaîné sur le dos |
| [Mineur maudit](mineur_maudit.md) | Mines de Mithral | 1,55 m | Lanterne de casque |
| [Orc de la forge](orc_forge.md) | Cratère de Cendrefeu | 2,1 m | Tête de marteau encore rougie |
| [Guerrier orc](orc_warrior.md) | Forêt de Brumeval | 2,05 m | Défenses ivoire |
