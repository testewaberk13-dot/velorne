# Chauve-souris de lave

`chauve_lave` · famille **CHAUVE_SOURIS** (Chauves-souris) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Chauve-souris de lave |
| Famille | CHAUVE_SOURIS — Chauves-souris |
| Morphologie | volant (chiroptère) |
| Biome d'origine | Cavernes de Lave |
| Rôle | volant harceleur ; 2800 PV, 136 dégâts, élément feu |
| Taille | 0,5 m |
| Poids estimé | 6 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Chauve-souris lourde des Cavernes de Lave : croûte de basalte soudée sur le dos et les épaules, membrane épaisse veinée de magma. Vol bas et lent.

**Ce qui le distingue de sa famille :**

- Croûte de basalte sur le dos et les épaules
- Veines de magma dans les ailes
- Vol plus lent et plus bas que les autres chauves-souris

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | basalte #2E2A28 |
| Couleur secondaire | rouge sombre #6A1E14 |
| Zones ventrales | gris roche #55504C |
| Extrémités | noir #141110 |
| Yeux | jaune magma #FFC23A |
| Griffes | noir #100C0A |
| Parties lumineuses | magma #FF5A12 |
| Marques, cicatrices, motifs | veines de magma #FF7A1E |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | court, museau retroussé (feuille nasale) |
| Yeux | petits, noirs et brillants |
| Mâchoire et dentition | petite gueule, canines en aiguilles |
| Cou et colonne | très court |
| Cage thoracique | bombé, sternum en carène pour les muscles du vol |
| Abdomen | petit |
| Épaules | plaques de basalte soudées |
| Bras et avant-bras | humérus court, avant-bras long |
| Mains et doigts | 4 doigts allongés tenant la membrane, pouce libre griffu |
| Bassin | étroit |
| Jambes | grêles, tournées vers l'arrière |
| Pieds | 5 griffes crochues |
| Queue | courte, prise dans la membrane |
| Ailes | membrane épaisse veinée de magma |

## 4. Matières

Croûte de basalte (alpha MAGMA_croûte, roughness 0,85) ; magma émissif dans les fentes et les veines alaires (intensité 8, couleur #FF5A12) ; membrane opaque.

**Base de famille :** Corps en fourrure rase (cartes courtes) ; membrane : peau fine, transmission 0,25, veines peintes en Base Color et normal léger.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (MEMBRANE_veines, FUR_ras), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile comme une pierre |
| Agressif | croûte qui craque, lueur plus vive |
| Attaque | gueule de magma ouverte |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,5 m |
| Longueur du corps | 0,5 m |
| Largeur épaules / torse | 0,28 m |
| Envergure | 1,56 m |
| Longueur de la queue | 0,11 m |
| Longueur des membres | 0,22 m |
| Taille de la tête | 0,13 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | +10 % de taille, ailes −10 % |
| Géométrie | croûte ajoutée |
| Accessoires | — |
| Motifs de texture | veines |

## 8. Animations

**Partagées avec la famille :** vol stationnaire, vol plané, piqué, morsure en vol, repli suspendu, recul, chute-mort.

**Propres à ce monstre :** Vol battu plus lent (cycle spécifique).

## Sources dans les textes du jeu

- Aucune mention visuelle : apparence entièrement proposée.

## Références à étudier

Pteropus (roussette) pour l'aile, Desmodus pour la face, photos rasantes de membranes alaires.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
