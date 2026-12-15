# Garde d'ossements

`garde_ossements` · famille **SQUELETTE** (Squelettes et noyés) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Garde d'ossements |
| Famille | SQUELETTE — Squelettes et noyés |
| Morphologie | humanoïde mort-vivant |
| Biome d'origine | Citadelle de Malvorak |
| Rôle | tireur à distance ; 460 PV, 50 dégâts |
| Taille | 1,82 m |
| Poids estimé | 35 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Garde d'ossements de la Citadelle, 1,82 m : cotte rouillée, heaume à nasal, tabard rouge en lambeaux, arbalète.

**Ce qui le distingue de sa famille :**

- Arbalète
- Tabard rouge de la Citadelle
- Heaume à nasal

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | os blanchi #E0D8C8 |
| Couleur secondaire | rouge sombre #5A1A18 |
| Extrémités | fer rouillé #6A4A3A |
| Yeux | rouge #FF4A3A |
| Marques, cicatrices, motifs | insigne de la Citadelle #C8A050 |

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

Os blanchi, cotte de mailles (normal), tabard rouge en lambeaux.

**Base de famille :** Os vieilli : jaune-gris, pores et micro-fissures (alpha), taches de terre/sel/algues selon le biome ; roughness 0,7.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (OS_pores, OS_fissure, ALGUE_fil, SEL_cristaux), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | garde à vous |
| Agressif | recharge |
| Attaque | tir |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,82 m |
| Longueur du corps | 0,35 m |
| Largeur épaules / torse | 0,49 m |
| Longueur des membres | 0,81 m |
| Taille de la tête | 0,23 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | — |
| Géométrie | — |
| Accessoires | arbalète, heaume, cotte |
| Motifs de texture | insigne |

## 8. Animations

**Partagées avec la famille :** idle (claquement de mâchoire), marche saccadée, tir à l'arc, coup d'épée, garde, recul (os qui s'écartent), mort (s'effondre en tas puis tente de se relever).

**Propres à ce monstre :** Spécifique : rechargement d'arbalète.

## Sources dans les textes du jeu

- `- *I-IV — Quatre épreuves, une par écho :* (1) **Obéissance** : combat où le joueur ne doit pas rompre les rangs (il est bloqué s'il sort de la zone) ; (2) **Peur** : salle sombre, ombres, garde d'ossements ; (3) **Ambition** : course contre un duel de chevaliers déchus ; (4) **Protection devenue co`
- `**Bestiaire :** chevalier démon 1 000 (élite), garde d'ossements 460, cultiste de Malvorak 520, spectre du dernier roi 760, chevalier déchu 1 700, écho de l'Éclipse 9 500, boss Malvorak.`

## Références à étudier

Squelette humain (planches anatomiques), ossuaires, archers médiévaux.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
