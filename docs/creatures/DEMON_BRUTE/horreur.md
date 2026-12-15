# Horreur corrompue

`horreur` · famille **DEMON_BRUTE** (Démons brutes) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Horreur corrompue |
| Famille | DEMON_BRUTE — Démons brutes |
| Morphologie | humanoïde massif |
| Biome d'origine | Terres Corrompues, Confins |
| Rôle | combattant au corps à corps ; 3400 PV, 132 dégâts |
| Taille | 2,5 m |
| Poids estimé | 420 kg |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Horreur corrompue de 2,5 m : brute sans cou, un troisième bras atrophié qui sort de l'épaule droite, et une gueule verticale qui fend le torse.

**Ce qui le distingue de sa famille :**

- Troisième bras
- Gueule verticale dans le torse
- Pas de cou

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | chair grise #6A5E5A |
| Couleur secondaire | violet sombre #3A2448 |
| Zones ventrales | rose pâle #A88890 |
| Extrémités | noir #141016 |
| Yeux | violet #B266FF |
| Griffes | noir #0E0C0E |
| Parties lumineuses | fente lumineuse #C080FF |
| Marques, cicatrices, motifs | veines noires #1A1020 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | tête sans cou, enfoncée |
| Yeux | petits, profondément enfoncés, lueur interne |
| Mâchoire et dentition | prognathe, crocs inférieurs qui dépassent |
| Cou et colonne | court, noyé dans les trapèzes |
| Cage thoracique | cage ouverte au milieu (fente verticale avec dents) |
| Abdomen | dur, muscles visibles |
| Épaules | trapèzes monumentaux, dos voûté |
| Bras et avant-bras | troisième bras atrophié mais griffu sur l'épaule droite |
| Mains et doigts | 4 doigts griffus, paume épaisse |
| Bassin | étroit par rapport au torse |
| Cuisses | épaisses |
| Jambes | courtes, arquées |
| Pieds | digitigrades, 3 orteils griffus |
| Griffes | épaisses, noircies |
| Cornes | 2 cornes vrillées vers l'arrière |

## 4. Matières

Chair humide grise (clearcoat 0,3, sub-surface rosé), excroissances d'obsidienne (roughness 0,1), émission violette dans la fente du torse.

**Base de famille :** Peau épaisse et craquelée (rugosité 0,75), plaques kératinisées sur les avant-bras et les épaules, sous-surface rouge sombre dans les fissures.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PEAU_démon_craquelée, CORNE_annelée, CICATRICE_brûlure, PLAQUE_kératine), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | respiration de la gueule du torse |
| Agressif | toutes les bouches s'ouvrent |
| Attaque | torse fendu grand ouvert |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,5 m |
| Longueur du corps | 0,94 m |
| Largeur épaules / torse | 1,25 m |
| Longueur des membres | 1,25 m |
| Taille de la tête | 0,4 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig + os du 3ᵉ bras |
| Proportions | +5 % |
| Géométrie | bras supplémentaire, torse fendu |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle voûté, marche lourde, course (appui des mains au sol), frappe en marteau, balayage, saisie, rugissement, recul, mort (à genoux puis face contre terre).

**Propres à ce monstre :** Spécifique : saisie avec le torse (morsure du torse).

## Sources dans les textes du jeu

- `- **Reflets :** ennemis connus (loup corrompu, horreur corrompue, cultiste de Nyx, chevalier déchu, golem de cristal) avec **visuel de reflet** (traits miroir) ; mêmes patterns, jamais plus de 3 simultanés.`

## Références à étudier

Anatomie du gorille (proportions de bras), bodybuilders (trapèzes), cornes de mouflon et de koudou.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
