# Famille DEMON_BRUTE — Démons brutes

**Morphologie :** humanoïde massif. **Monstres :** 5.

## Modèle de base

Humanoïde bossu de 2,40 m, bras longs jusqu'aux genoux, cornes. Base partagée par le Démon des ronces, l'Horreur, le Chevalier démon, le Forgeron des sceaux et Nyrathos (forme très modifiée).

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,4 m |
| Longueur du corps | 0,9 m |
| Largeur épaules / torse | 1,2 m |
| Longueur de la queue | 0 m |
| Longueur des membres | 1,2 m |
| Taille de la tête | 0,38 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | bas et large, front fuyant, arcades proéminentes |
| Yeux | petits, profondément enfoncés, lueur interne |
| Mâchoire et dentition | prognathe, crocs inférieurs qui dépassent |
| Cou et colonne | court, noyé dans les trapèzes |
| Cage thoracique | large, sternum bombé |
| Abdomen | dur, muscles visibles |
| Épaules | trapèzes monumentaux, dos voûté |
| Bras et avant-bras | longs, avant-bras plus gros que le bras |
| Mains et doigts | 4 doigts griffus, paume épaisse |
| Bassin | étroit par rapport au torse |
| Cuisses | épaisses |
| Jambes | courtes, arquées |
| Pieds | digitigrades, 3 orteils griffus |
| Griffes | épaisses, noircies |
| Cornes | 2 cornes vrillées vers l'arrière |

## Squelette (rig)

- **Hiérarchie :** Squelette humanoïde compatible UE (pelvis, spine_01..05, neck_01..02, head, clavicle, upperarm, lowerarm, hand, 5 doigts) + os de cornes (rigides) + jaw. Bras allongés de 15 %. 68 os.
- **Zones de déformation :** épaules (énormes trapèzes), coudes, ventre, mâchoire
- **Parties rigides :** cornes, griffes, plaques
- **Éléments secondaires :** ronces, chaînes, capes selon individu (chaînes physiques)
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Peau épaisse et craquelée (rugosité 0,75), plaques kératinisées sur les avant-bras et les épaules, sous-surface rouge sombre dans les fissures.

- **Alphas :** PEAU_démon_craquelée, CORNE_annelée, CICATRICE_brûlure, PLAQUE_kératine
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 30000 · LOD1 15000 · LOD2 6000 · LOD3 1500. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (PEAU_démon_craquelée, CORNE_annelée, CICATRICE_brûlure, PLAQUE_kératine), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

idle voûté, marche lourde, course (appui des mains au sol), frappe en marteau, balayage, saisie, rugissement, recul, mort (à genoux puis face contre terre).

## Références

Anatomie du gorille (proportions de bras), bodybuilders (trapèzes), cornes de mouflon et de koudou.

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Nyrathos, rejeton de Nyx](boss_corrompues.md) | Confins du Premier Souffle (le Foyer) | 4,8 m | Sceaux noirs fissurés partout sur le corps |
| [Chevalier démon](chevalier_demon.md) | Citadelle de Malvorak | 2,4 m | Cornes qui percent le heaume |
| [Démon des ronces](demon_brute.md) | Forêt de Brumeval | 2,3 m | Ronces qui sortent de la peau |
| [Forgeron des sceaux](forgeron_sceaux.md) | Confins du Premier Souffle (forge des sceaux, proposition) | 3 m | Bras-marteau |
| [Horreur corrompue](horreur.md) | Terres Corrompues, Confins | 2,5 m | Troisième bras |
