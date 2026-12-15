# Famille BETE_LOUP — Loups et grands prédateurs

**Morphologie :** quadrupède digitigrade. **Monstres :** 7.

## Modèle de base

Canidé de grande taille, 0,90 m au garrot. Sert aussi de base au chacal (réduit), à la panthère (refonte du crâne et des membres, mêmes os) et au loup-garou (posture bipède, même squelette avec os de bassin réorienté).

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,9 m |
| Longueur du corps | 1,7 m |
| Largeur épaules / torse | 0,42 m |
| Longueur de la queue | 0,5 m |
| Longueur des membres | 0,62 m |
| Taille de la tête | 0,3 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | crâne en coin, stop marqué à 30° entre front et museau, crête sagittale sensible au toucher sous la fourrure |
| Yeux | en amande, implantés de face à 35°, arcades saillantes qui ombrent l'œil |
| Mâchoire et dentition | longue, 42 dents, carnassières visibles quand les babines se retroussent |
| Cou et colonne | épais, court, fourrure plus longue qui forme une collerette |
| Cage thoracique | cage profonde et étroite (en carène), plus haute que large |
| Abdomen | ventre levretté, remonte vers le bassin |
| Épaules | omoplates hautes, visibles au pas |
| Bras et avant-bras | avant-bras droits, carpe fin |
| Mains et doigts | 4 doigts porteurs + ergot |
| Bassin | incliné à 25° |
| Cuisses | musculeuses, angle du grasset marqué |
| Jambes | jarret long et sec |
| Pieds | digitigrades, coussinets noirs ovales |
| Griffes | non rétractiles, émoussées |
| Queue | touffue, portée basse au repos, horizontale en chasse |

## Squelette (rig)

- **Hiérarchie :** root > pelvis > spine_01..03 > chest > neck_01..02 > head > jaw ; chest > clavicle_l/r > upperarm > forearm > hand(carpe) > fingers(1 os) ; pelvis > thigh > calf > foot(tarse) > toes ; pelvis > tail_01..05 ; head > ear_l/r (1 os chacun). 34 os.
- **Zones de déformation :** épaules (omoplate qui glisse sous la peau), cou, base de la queue, flancs (respiration), lèvres
- **Parties rigides :** crocs, griffes, truffe
- **Éléments secondaires :** oreilles (ressort), queue (chaîne dynamique), fanon du cou en fourrure (morph ou os de jiggle)
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Fourrure : coque sculptée par mèches (Clay Strips + Crease) sur le haut-poly, puis cartes de poils (hair cards) en 3 couches sur le modèle de jeu : sous-poil court, garde longue, mèches de contour. Peau nue aux coussinets, truffe et babines (roughness 0,55, sub-surface léger).

- **Alphas :** FUR_mèche_A/B/C (mèches orientées), PEAU_coussinet, CICATRICE_griffure
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 18000 · LOD1 9000 · LOD2 3500 · LOD3 900. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (FUR_mèche_A/B/C (mèches orientées), PEAU_coussinet, CICATRICE_griffure), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

idle, idle_alerte, marche, trot, course (galop rotatif), saut, morsure, morsure_saut, recul_coup, esquive_latérale, hurlement, mort (bascule sur le flanc).

## Références

Canis lupus (planches d'anatomie squelettique et musculaire), chacal doré, panthère (Panthera pardus) pour la variante féline, études de locomotion canine (cycle du galop rotatif).

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Chacal des dunes](chacal.md) | Désert d'Arkhan | 0,62 m | Oreilles démesurées |
| [Loup corrompu](loup_corrompu.md) | Terres Corrompues, Confins du Premier Souffle | 0,95 m | Asymétrie des épaules visible de loin |
| [Loup des plaines](loup_dore.md) | Plaines d'Or | 0,92 m | Selle noire très nette sur le dos, unique dans la famille |
| [Loup des neiges](loup_neiges.md) | Pics de Givrenuit | 0,88 m | Collerette massive qui double le volume du cou |
| [Loup des hurlevents](loup_vent.md) | Hurlevents | 0,9 m | Crinière dorsale toujours soulevée par le vent |
| [Panthère d'ombre](panthere.md) | Jungle Sangvert | 0,72 m | Rosettes cachées qui n'apparaissent qu'en lumière rasante |
| [Loup-garou](wolf_brute.md) | Forêt de Brumeval | 2,2 m | Seule bête bipède de la famille |
