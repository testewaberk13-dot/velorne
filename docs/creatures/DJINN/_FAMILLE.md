# Famille DJINN — Djinns

**Morphologie :** humanoïde éthéré (hybride). **Monstres :** 2.

## Modèle de base

Torse humanoïde de 2,10 m (hauteur flottante) qui se termine en queue de fumée sous la taille. Pas de jambes.

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,1 m |
| Longueur du corps | 0,7 m |
| Largeur épaules / torse | 0,8 m |
| Longueur des membres | 0,85 m |
| Taille de la tête | 0,28 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | allongé vers l'arrière, crâne lisse |
| Yeux | sans pupille, entièrement lumineux |
| Mâchoire et dentition | fine, sourire figé |
| Cou et colonne | long et mince |
| Cage thoracique | svelte, côtes visibles sous la peau |
| Abdomen | se dissout en fumée à partir du nombril |
| Épaules | étroites |
| Bras et avant-bras | longs et fins |
| Mains et doigts | doigts allongés, ongles dorés |
| Appendices particuliers | queue de fumée de 1,1 m |

## Squelette (rig)

- **Hiérarchie :** Haut du corps humanoïde UE (pelvis, spine, bras, mains, tête) + queue de fumée : 6 os en chaîne (smoke_01..06). 58 os.
- **Zones de déformation :** taille (fondu chair/fumée), épaules, doigts
- **Parties rigides :** bijoux, cornes
- **Éléments secondaires :** queue de fumée (chaîne dynamique + particules Niagara), voiles et rubans
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Peau satinée (roughness 0,35) avec émission dans des lignes gravées ; bas du corps : maillage dégradé en opacité vers une fumée gérée par Niagara.

- **Alphas :** RUNE_gravée, FUMÉE_volute
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 16000 · LOD1 8000 · LOD2 3000 · LOD3 800. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (RUNE_gravée, FUMÉE_volute), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

flottement, déplacement glissé, incantation, lancer de lame de sable, dispersion (téléportation), recul, mort (s'éparpille en sable).

## Références

Miniatures persanes (silhouettes), danseurs (port de bras), simulations de fumée Blender (Mantaflow) pour la queue.

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Azhar, djinn des mirages](boss_oasis.md) | Oasis des Mirages (arc 11) | 4,2 m | Quatre bras |
| [Djinn des sables](djinn.md) | Oasis des Mirages | 2,1 m | Queue de sable |
