# Chevalier déchu

`chevalier_dechu` · famille **SQUELETTE** (Squelettes et noyés) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Chevalier déchu |
| Famille | SQUELETTE — Squelettes et noyés |
| Morphologie | humanoïde mort-vivant |
| Biome d'origine | Vallée des Ombres |
| Rôle | tireur à distance ; 1700 PV, 96 dégâts |
| Taille | 1,9 m |
| Poids estimé | 45 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Chevalier déchu de la Vallée des Ombres, 1,9 m : armure de plaques fendue, cape noire, arc long. Son blason a été martelé.

**Ce qui le distingue de sa famille :**

- Blason martelé (effacé)
- Arc long
- Cape noire

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | os gris #B8B0A0 |
| Couleur secondaire | noir #141416 |
| Extrémités | acier #4A4E56 |
| Yeux | violet #A070E0 |
| Marques, cicatrices, motifs | blason martelé #6A6A6A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | crâne humain, orbites profondes, sutures visibles |
| Yeux | flammes froides au fond des orbites |
| Mâchoire et dentition | mobile, quelques dents manquantes |
| Cou et colonne | vertèbres cervicales |
| Cage thoracique | cage thoracique complète |
| Abdomen | vide (colonne lombaire visible) |
| Bras et avant-bras | radius et cubitus séparés |
| Mains et doigts | phalanges complètes |
| Bassin | os iliaques |
| Jambes | fémur, tibia, péroné |
| Pieds | métatarses |

## 4. Matières

Plaques d'acier ternies et fendues (metallic 1, roughness 0,65), os gris, cape noire en lambeaux, blason martelé (normal map de coups).

**Base de famille :** Os vieilli : jaune-gris, pores et micro-fissures (alpha), taches de terre/sel/algues selon le biome ; roughness 0,7.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (OS_pores, OS_fissure, ALGUE_fil, SEL_cristaux), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile, arc baissé |
| Agressif | se tourne, corde tendue |
| Attaque | tir à bout portant |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,9 m |
| Longueur du corps | 0,37 m |
| Largeur épaules / torse | 0,51 m |
| Longueur des membres | 0,84 m |
| Taille de la tête | 0,24 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | +5 % |
| Géométrie | — |
| Accessoires | arc long, plaques |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (claquement de mâchoire), marche saccadée, tir à l'arc, coup d'épée, garde, recul (os qui s'écartent), mort (s'effondre en tas puis tente de se relever).

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `- **Reflets :** ennemis connus (loup corrompu, horreur corrompue, cultiste de Nyx, chevalier déchu, golem de cristal) avec **visuel de reflet** (traits miroir) ; mêmes patterns, jamais plus de 3 simultanés.`
- `**Bestiaire :** chevalier démon 1 000 (élite), garde d'ossements 460, cultiste de Malvorak 520, spectre du dernier roi 760, chevalier déchu 1 700, écho de l'Éclipse 9 500, boss Malvorak.`
- `- **Archers :** aucune fiche « archer » dans les camps humains/gobelins ; on emploie archer de la fiche s'il existe (chevalier déchu, pirate noyé, squelette gelé, momie…).`
- `**Bestiaire :** ombre errante 1 400, chevalier déchu 1 700, loup des hurlevents 1 300, boss Vaelor (31 050 PV), Skald (27 600 PV).`

## Références à étudier

Squelette humain (planches anatomiques), ossuaires, archers médiévaux.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
