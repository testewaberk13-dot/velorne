# Famille GOBELIN_BRIGAND — Gobelins et brigands

**Morphologie :** humanoïde (petit à moyen). **Monstres :** 5.

## Modèle de base

Deux gabarits sur le même squelette humanoïde UE : gobelin (1,15 m, proportions réduites, grosse tête) et brigand humain (1,78 m). Équipement modulaire.

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,78 m |
| Longueur du corps | 0,35 m |
| Largeur épaules / torse | 0,5 m |
| Longueur des membres | 0,78 m |
| Taille de la tête | 0,24 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | gobelin : crâne large, nez crochu, oreilles en pointe longues de 15 cm ; brigand : crâne humain |
| Yeux | gobelin : grands, jaunes ; brigand : humains |
| Mâchoire et dentition | gobelin : dents irrégulières |
| Cou et colonne | normal |
| Cage thoracique | maigre (gobelin) / normal (brigand) |
| Épaules | tombantes |
| Bras et avant-bras | gobelin : longs par rapport au corps |
| Mains et doigts | 4 doigts (gobelin) / 5 (humain) |
| Jambes | arquées (gobelin) |
| Pieds | nus et larges (gobelin) / bottes (humain) |

## Squelette (rig)

- **Hiérarchie :** Squelette humanoïde UE standard (Mannequin) : compatible avec les animations du marché et le retargeting. 65 os + os d'accessoires (cape, sacoches).
- **Zones de déformation :** standard humanoïde ; visage par morph targets (FACS réduit : 12 expressions)
- **Parties rigides :** armes, boucles, plaques
- **Éléments secondaires :** capes, foulards, sacoches (chaînes physiques)
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Cuir usé, tissus rapiécés, métal oxydé. Peau gobelin : vert-gris, rugueuse, verrues et taches par alphas.

- **Alphas :** CUIR_usure, TISSU_maille, PEAU_verrue, MÉTAL_rouille
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 20000 · LOD1 10000 · LOD2 4000 · LOD3 1000. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (CUIR_usure, TISSU_maille, PEAU_verrue, MÉTAL_rouille), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

idle méfiant, marche, course, attaque rapide, combo 2 coups, esquive roulade, fuite (retraite à 30 % PV), recul, mort.

## Références

Anatomie humaine (proportions 7,5 têtes pour le brigand, 4 têtes pour le gobelin), costumes de corsaires du XVIIᵉ, nomades du désert, pillards scandinaves.

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Brigand des routes](brigand.md) | Plaines d'Or | 1,78 m | Foulard rouge des hommes de Bralok (proposition) |
| [Corsaire des sirènes](corsaire.md) | Archipel des Sirènes | 1,78 m | Tricorne |
| [Gobelin](goblin_rogue.md) | Forêt de Brumeval | 1,1 m | Oreilles de 15 cm |
| [Pillard du désert](pillard.md) | Désert d'Arkhan | 1,8 m | Voile indigo |
| [Pillard du fjord](pillard_fjord.md) | Fjord des Baleines | 1,85 m | Bouclier rond peint d'un corbeau (lien avec Hrafn) |
