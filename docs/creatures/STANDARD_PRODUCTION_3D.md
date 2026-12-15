# Standard de production 3D des créatures de Vélorne

Version du 15/12/2026. **Statut : proposé, appliqué au premier loup (voir `LOUP_TEST/BILAN.md`).** Moteur cible : Unreal Engine 5.0.3. Outil : Blender 5.3 (le même pipeline fonctionne en 4.2 LTS).

## 1. Ce que chaque technique apporte au projet

| Technique | Rôle | Limite | Usage dans Vélorne |
|---|---|---|---|
| Sculpture numérique | volumes organiques que la modélisation polygonale ne donne pas | maillage trop dense pour le jeu | haut-poly de chaque créature importante |
| Anatomie | crédibilité des volumes et des déformations | demande des références par espèce | tableau d'anatomie de chaque fiche |
| Formes primaires / secondaires / tertiaires | ordre de travail : on ne détaille pas une forme fausse | aucune | étapes 2 à 4 ci-dessous |
| Remaillage voxel | topologie uniforme pour sculpter sans étirement | détruit les UV et la topologie | après le blockout, à 1 cm puis 5 mm |
| Multirésolution | détails fins sur plusieurs niveaux, retour aux grandes formes possible | lourd au-delà de 6 niveaux | détails tertiaires, cuisson du déplacement |
| Topologie dynamique | ajoute de la densité seulement là où on sculpte (cornes, griffes) | topologie triangulée et sale | appendices, jamais pour le modèle final |
| Hard surface | arêtes nettes pour armures, carapaces, plaques | sculpture organique inadaptée | armures, golems, carapaces (modélisation + biseaux) |
| Retopologie (manuelle, QuadriFlow) | modèle léger en quads qui se déforme bien | QuadriFlow ne place pas les boucles d'articulation tout seul | boucles autour des yeux, de la gueule, des épaules, coudes, genoux |
| Dépliage UV | place des textures | coutures visibles si mal placées | coutures sous le ventre, à l'intérieur des pattes |
| Cuisson haut-poly → bas-poly | garde les détails sur le modèle léger | artefacts si la cage est mal réglée | normal, AO, courbure, hauteur |
| Textures PBR | matières crédibles sous toute lumière | cohérence de l'éclairage obligatoire | Base Color, Normal, ORM (AO/Roughness/Metallic), Emissive |
| Rig et poids | déformation pendant l'animation | les poids automatiques ratent épaules et aisselles | squelette par famille, retouche des poids aux articulations |
| Animation | poids, inertie, lisibilité des attaques | longue à faire à la main | cycles partagés par famille + animations signature |
| LOD | performances à distance | les silhouettes doivent survivre à la réduction | 4 niveaux par créature |

## 2. Méthode obligatoire (créature importante)

1. **Blockout** — silhouette, proportions, articulations, posture. Contrôle face / profil / trois quarts. Une créature doit être reconnaissable sans texture.
2. **Formes primaires** — cage thoracique, bassin, colonne, épaules, hanches, masses musculaires, crâne, mâchoire. Remaillage voxel.
3. **Formes secondaires** — muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, dents, cornes, crêtes.
4. **Détails tertiaires** — alphas (bibliothèque `alphas/`), cicatrices, pores, rugosités, imperfections, **orientés selon la forme**, jamais un motif répété partout.
5. **Haut-poly** — 2 à 8 millions de faces, sauvegardé dans son propre fichier `.blend`.
6. **Modèle de jeu** — retopologie au budget de la famille, UV, triangulation à l'export.
7. **Cuisson** — normal (tangente MikkTSpace, comme Unreal), AO, courbure ; cage réglée par extrusion.
8. **Textures** — 2048 px (ordinaire) ou 4096 px (boss), ORM groupé.
9. **Rig** — squelette de la famille, 4 influences maximum par sommet.
10. **Animations** — cycles de la famille, puis animations propres.
11. **LOD** — LOD0 à LOD3 aux budgets de la fiche de famille.
12. **Export FBX** et **vues de contrôle** (face, profil, dos, trois quarts, tête, pattes, textures, filaire).

## 3. Réglages d'export FBX vers Unreal 5.0.3

- Unités : 1 unité Blender = 1 m ; « Apply Scalings : FBX All » → 1 m = 100 cm Unreal.
- Axes : avant −Y dans Blender, « Forward : −Z, Up : Y » ; la créature regarde vers +X dans Unreal.
- Squelette : un seul os racine `root` à l'origine ; « Add Leaf Bones » désactivé ; armature nommée `Armature` (Blender l'exporte comme racine : la garder ou l'appeler `root`).
- Maillage : triangulé avant export (modificateur Triangulate, « Beauty »), lissage par faces, tangentes exportées.
- Animations : une action par fichier FBX ou toutes les actions avec « NLA strips », 30 images/s.
- Matériaux : ordre fixe (0 corps, 1 yeux, 2 poils…).
- Import Unreal : Skeletal Mesh, « Import Normals and Tangents », skeleton partagé par famille.

## 4. Nommage

`SK_<famille>_<id>` (maillage), `SKEL_<famille>` (squelette partagé), `A_<id>_<anim>` (animation), `T_<id>_BC / _N / _ORM / _E` (textures), `MI_<id>_<variante>` (instances de matériau), fichiers `.blend` : `<id>_HP.blend` (haut-poly), `<id>_GAME.blend` (jeu).

## 5. Automatisé ou artistique

| Automatisable (Blender Python) | Demande l'œil d'un sculpteur |
|---|---|
| scènes de travail, collections, nommage | formes secondaires fines (muscles sous la peau, plis du visage) |
| blockout à partir des mesures des fiches | expressions du visage |
| remaillage voxel, QuadriFlow, LOD (décimation) | placement exact des boucles d'articulation |
| UV automatiques (Smart UV Project) | UV optimisées à la main |
| cuisson normal / AO / courbure | retouches de cuisson |
| matériaux procéduraux PBR, variantes | peinture de texture « à la main » |
| rig à partir d'un gabarit, poids automatiques | correction des poids aux épaules et hanches |
| cycles d'animation procéduraux (marche, course) | animations signature avec poids et intention |
| export FBX, contrôle des dimensions et des noms, rapports | jugement final de la qualité |

**Ce que Claude a vérifié lui-même (15/12, Blender 5.3 sans fenêtre) :** remaillage voxel, QuadriFlow, multirésolution, modificateur de déplacement, cuisson de normal map, poids automatiques, images clés, export FBX, rendu Cycles. **Ce qui ne fonctionne pas sans fenêtre :** les brosses de sculpture de Blender (Draw, Clay Strips…). Claude utilise donc des brosses écrites en code (tirer, gonfler, pincer, lisser, tamponner un alpha) et le déplacement par alphas. Le résultat atteint un bon niveau stylisé, pas celui d'un sculpteur professionnel qui travaille à la tablette. Pour les boss, une passe de sculpture manuelle par un artiste reste la meilleure méthode.

## 6. Adaptation au Lenovo (8 Go de RAM, Intel HD 520)

- Un seul haut-poly ouvert à la fois ; travailler les détails sur un niveau de multirésolution bas et monter seulement pour vérifier.
- Haut-poly limité à 2 millions de faces sur ce PC (au-delà, découper la créature en morceaux : tête, corps, pattes).
- Sculpture, retopologie et cuisson dans des fichiers séparés ; sauvegarde à chaque étape (`_v01`, `_v02`).
- Cuisson et rendus finaux : moteur Cycles sur processeur, de nuit, ou dans l'espace de travail de Claude.
- Textures de travail en 1024 px, finales en 2048 / 4096.
- Pas de simulation lourde (fumée, eau) sur ce PC : Claude les calcule et livre des séquences d'images.
- Dans Unreal : afficher les créatures en LOD1 dans l'éditeur, désactiver Lumen sur l'Intel HD 520.

## 7. Bibliothèque d'alphas (`alphas/`)

22 alphas 512 × 512, en niveaux de gris, bord fondu, utilisables comme texture de brosse ou de déplacement : `ECAILLE_lezard_dos`, `ECAILLE_dragon_L`, `ECAILLE_dragon_S`, `ECAILLE_serpent_carenee`, `ECAILLE_poisson`, `FUR_meche_A`, `FUR_ras`, `PEAU_pores`, `PEAU_demon_craquelee`, `PEAU_plis`, `PIERRE_fissure`, `PIERRE_eclat`, `MAGMA_croute`, `CORNE_annelee`, `ECORCE`, `CHITINE_tubercules`, `OS_pores`, `CICATRICE_griffure`, `CRISTAL_facette`, `PLAQUE_ventrale`, `RUNE_gravee`, `MEMBRANE_veines`. Générés par script (reproductibles). Les fiches citent aussi des alphas à créer plus tard (par exemple `GIVRE_cristaux`, `LIN_bande`, `TISSU_laine`) : ils sont listés dans les fiches de famille.
