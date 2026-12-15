# Famille SPECTRE — Spectres et ombres

**Morphologie :** humanoïde éthéré. **Monstres :** 14.

## Modèle de base

Deux gabarits sur squelette humanoïde : chevalier spectral en armure (1,95 m) et ombre drapée sans jambes (1,85 m, flottante). Le modèle est rendu translucide par un matériau fantôme ; pas de modèle dédié pour les ombres simples.

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,95 m |
| Longueur du corps | 0,45 m |
| Largeur épaules / torse | 0,7 m |
| Longueur des membres | 0,85 m |
| Taille de la tête | 0,26 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | visage absent ou réduit à une forme sous le casque/la capuche |
| Yeux | deux lueurs sans globe |
| Mâchoire et dentition | absente ou spectrale |
| Cage thoracique | armure vide ou silhouette drapée |
| Jambes | chevalier : présentes ; ombre : se dissolvent en voile à mi-cuisse |

## Squelette (rig)

- **Hiérarchie :** Squelette humanoïde UE + os de voile (8) + os de couronne/armure. 80 os.
- **Zones de déformation :** standard ; bas du voile en dégradé d'opacité
- **Parties rigides :** armure, couronne, armes
- **Éléments secondaires :** voiles et lambeaux (Chaos Cloth faible gravité), traînée (Niagara)
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Matériau fantôme : Fresnel émissif, opacité 0,35–0,7, bruit défilant ; métal d'armure terni (metallic 1, roughness 0,6) à 60 % d'opacité.

- **Alphas :** ARMURE_gravée, TISSU_lambeau, FUMÉE_volute
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 20000 · LOD1 10000 · LOD2 4000 · LOD3 1000. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (ARMURE_gravée, TISSU_lambeau, FUMÉE_volute), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

flottement, déplacement glissé, frappe d'épée lente, incantation, disparition/réapparition, recul (vacillement), mort (dissipation).

## Références

Armures gothiques (XVᵉ), gisants médiévaux, photographies à longue exposition (traînées).

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Séraphel, gardien des îles d'Aether](boss_aether.md) | Îles flottantes d'Aether | 4 m | Six ailes de cristal lumineux |
| [Malvorak, Seigneur démon](boss_malvorak.md) | Citadelle de Malvorak (arc 13) | 5 m | Couronne percée par les cornes |
| [Vaelor le Déchu](boss_ombres.md) | Vallée des Ombres (arc 14) | 3,9 m | Son nom gratté sur chaque pièce |
| [L'Oracle enfoui](boss_temple.md) | Temple Enfoui | 4 m | Six mains qui tiennent des yeux |
| [Écho de la Brume](echo_brume.md) | Forêt de Brumeval (cercle de la brume) | 2 m | Contours qui s'effilochent |
| [Écho du givre](echo_givre.md) | Pics de Givrenuit (« l'écho sous la glace ») | 2 m | Glaçons pendants aux bras |
| [Écho de l'Éclipse](echo_ombre.md) | Citadelle de Malvorak (dernière garde) | 2,1 m | Anneau de lumière autour de la silhouette |
| [Gardien des Âmes](gardien_ames.md) | Épreuve des âmes (arc 15) | 3,1 m | Lanterne-cage d'âmes |
| [Gardien du Silence](gardien_silence.md) | Îles flottantes d'Aether | 2,83 m | Pas de bouche |
| [Spectre du dernier roi](king_specter.md) | Citadelle de Malvorak | 1,98 m | Couronne de fer, seule partie solide |
| [Ombre errante](ombre_errante.md) | Vallée des Ombres, Confins | 1,85 m | Plate de profil |
| [Ombre du marais](ombre_marais.md) | Marais de Grisebrume | 1,85 m | Ruisselle |
| [Ombre du Sans-Nom](ombre_sans_nom.md) | Crypte du dernier bastion | 2,4 m | Cavité à la place du visage |
| [L'homme sans visage](sans_visage.md) | Forêt de Brumeval (souche noire) | 1,8 m | Visage sans traits |
