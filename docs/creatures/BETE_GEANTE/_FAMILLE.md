# Famille BETE_GEANTE — Bêtes géantes du Nord

**Morphologie :** quadrupède massif (plantigrade) avec variante bipède. **Monstres :** 4.

## Modèle de base

Plantigrade massif type grand ours, 1,60 m au garrot en position quadrupède, capable de se dresser à 3,2 m. Les boss (Kragh, Hrafn) dérivent de cette base avec changements de géométrie importants.

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,6 m |
| Longueur du corps | 2,9 m |
| Largeur épaules / torse | 1,1 m |
| Longueur de la queue | 0,2 m |
| Longueur des membres | 1 m |
| Taille de la tête | 0,55 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | large et bombé, museau court et carré |
| Yeux | petits, enfoncés, très écartés |
| Mâchoire et dentition | puissante, canines de 8 cm |
| Cou et colonne | presque absent, noyé dans la bosse |
| Cage thoracique | tonneau, plus large que haut |
| Abdomen | lourd, suspendu |
| Épaules | bosse musculaire au-dessus des omoplates |
| Bras et avant-bras | avant-bras courts et épais |
| Mains et doigts | pattes larges, 5 doigts |
| Bassin | plus bas que le garrot |
| Cuisses | massives |
| Jambes | courtes |
| Pieds | plantigrades, voûte plantaire nue |
| Griffes | longues (12 cm), recourbées, non rétractiles |
| Queue | moignon caché dans la fourrure |

## Squelette (rig)

- **Hiérarchie :** root > pelvis > spine_01..04 > chest > neck_01..02 > head > jaw ; clavicle > upperarm > forearm > hand > 5 doigts (2 os) ; thigh > calf > foot > 5 orteils ; tail_01..02 ; os de bosse d'épaule (hump) pour la masse graisseuse. 48 os.
- **Zones de déformation :** bosse des épaules, plis du cou, ventre (masse qui balance), aisselles
- **Parties rigides :** griffes, dents, plaques de glace
- **Éléments secondaires :** graisse du ventre et des flancs (os de jiggle), fourrure longue des pattes
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Fourrure longue et dense par cartes de poils ; givre accroché aux pointes par masque de courbure (vertex color) ; peau nue gris-noir sur museau et paumes.

- **Alphas :** FUR_long_A/B, GIVRE_cristaux, PEAU_plantaire
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 26000 · LOD1 13000 · LOD2 5000 · LOD3 1200. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (FUR_long_A/B, GIVRE_cristaux, PEAU_plantaire), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

idle, marche quadrupède, course (amble), dressé, coup de patte, double frappe dressé, charge, rugissement, recul, mort.

## Références

Ursus maritimus et Ursus arctos (anatomie, démarche plantigrade), loup arctique pour Kragh, guerriers vikings et capes de fourrure pour Hrafn.

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Hrafn, roi des pillards du fjord](boss_fjord.md) | Fjord des Baleines | 3,4 m | Tête d'ours portée en casque |
| [Kragh l'Alpha blanc](boss_neige.md) | Pics de Givrenuit (arc 3) | 2,4 m | Médaille au cou (source : « médaille de Kragh ») |
| [Gardien de Glaçâme](gardien_givre.md) | Sanctuaire de Glaçâme (première lumière, arc 15) | 2,6 m | Ramure de glace géante |
| [Ours des glaces](ours_glace.md) | Fjord des Baleines, Pics de Givrenuit | 1,6 m | Plaques de glace sur les épaules et le dos |
