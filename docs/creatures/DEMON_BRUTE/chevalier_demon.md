# Chevalier démon

`chevalier_demon` · famille **DEMON_BRUTE** (Démons brutes) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Chevalier démon |
| Famille | DEMON_BRUTE — Démons brutes |
| Morphologie | humanoïde massif |
| Biome d'origine | Citadelle de Malvorak |
| Rôle | combattant au corps à corps ; 1000 PV, 66 dégâts |
| Taille | 2,4 m |
| Poids estimé | 500 kg |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Chevalier démon de 2,4 m en armure de plaques noires : posture droite et disciplinée, épée large, cape en lambeaux. Ses cornes traversent le heaume.

**Ce qui le distingue de sa famille :**

- Cornes qui percent le heaume
- Lueur entre les plaques
- Épée large et cape en lambeaux

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | acier noir #22242A |
| Couleur secondaire | rouge sang #6A1218 |
| Zones ventrales | peau rouge sombre #5A2420 |
| Extrémités | noir #0E0E10 |
| Yeux | orange braise #FF7A2A |
| Griffes | acier #3A3E46 |
| Cornes | noir corne #1A1414 |
| Parties lumineuses | braises sous l'armure #FF5A1A |
| Marques, cicatrices, motifs | gravures dorées ternies #8A6E3A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | bas et large, front fuyant, arcades proéminentes |
| Yeux | petits, profondément enfoncés, lueur interne |
| Mâchoire et dentition | prognathe, crocs inférieurs qui dépassent |
| Cou et colonne | court, noyé dans les trapèzes |
| Cage thoracique | large, sternum bombé |
| Abdomen | dur, muscles visibles |
| Épaules | spalières à pointes |
| Bras et avant-bras | longs, avant-bras plus gros que le bras |
| Mains et doigts | gantelets griffus |
| Bassin | étroit par rapport au torse |
| Cuisses | épaisses |
| Jambes | courtes, arquées |
| Pieds | digitigrades, 3 orteils griffus |
| Griffes | épaisses, noircies |
| Cornes | cornes qui traversent le heaume |

## 4. Matières

Plaques d'acier (metallic 1, roughness 0,4 → 0,7 dans les creux), gravures en normal, peau visible aux jointures.

**Base de famille :** Peau épaisse et craquelée (rugosité 0,75), plaques kératinisées sur les avant-bras et les épaules, sous-surface rouge sombre dans les fissures.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PEAU_démon_craquelée, CORNE_annelée, CICATRICE_brûlure, PLAQUE_kératine), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | garde haute, immobile, braises entre les plaques |
| Agressif | visière qui rougeoie, épée levée |
| Attaque | cri étouffé sous le heaume pendant l'estoc |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,4 m |
| Longueur du corps | 0,9 m |
| Largeur épaules / torse | 1,2 m |
| Longueur des membres | 1,2 m |
| Taille de la tête | 0,38 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | posture droite (moins voûté) |
| Géométrie | armure complète par-dessus le corps |
| Accessoires | épée, cape, heaume |
| Motifs de texture | gravures |

## 8. Animations

**Partagées avec la famille :** idle voûté, marche lourde, course (appui des mains au sol), frappe en marteau, balayage, saisie, rugissement, recul, mort (à genoux puis face contre terre).

**Propres à ce monstre :** Spécifique : garde haute, estoc, combo à l'épée.

## Sources dans les textes du jeu

- `**Bestiaire :** chevalier démon 1 000 (élite), garde d'ossements 460, cultiste de Malvorak 520, spectre du dernier roi 760, chevalier déchu 1 700, écho de l'Éclipse 9 500, boss Malvorak.`

## Références à étudier

Anatomie du gorille (proportions de bras), bodybuilders (trapèzes), cornes de mouflon et de koudou.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
