# Revenant noyé

`revenant` · famille **SQUELETTE** (Squelettes et noyés) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Revenant noyé |
| Famille | SQUELETTE — Squelettes et noyés |
| Morphologie | humanoïde mort-vivant |
| Biome d'origine | Marais de Grisebrume |
| Rôle | tireur à distance ; 180 PV, 24 dégâts |
| Taille | 1,8 m |
| Poids estimé | 40 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Revenant noyé du marais : restes de chair bleuie et gonflée sur les os, vase dans les côtes, arc de fortune.

**Ce qui le distingue de sa famille :**

- Chair gonflée bleuie
- Vase dans la cage thoracique
- Arc de fortune

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | chair bleuie #7A8A90 |
| Couleur secondaire | vase #4A4A38 |
| Yeux | blanc #E8F0F0 |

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

Chair gonflée bleuie (sub-surface, clearcoat), os, vase en masque.

**Base de famille :** Os vieilli : jaune-gris, pores et micro-fissures (alpha), taches de terre/sel/algues selon le biome ; roughness 0,7.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (OS_pores, OS_fissure, ALGUE_fil, SEL_cristaux), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile, dégouline |
| Agressif | se redresse |
| Attaque | tir |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,8 m |
| Longueur du corps | 0,35 m |
| Largeur épaules / torse | 0,48 m |
| Longueur des membres | 0,8 m |
| Taille de la tête | 0,23 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | — |
| Géométrie | — |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (claquement de mâchoire), marche saccadée, tir à l'arc, coup d'épée, garde, recul (os qui s'écartent), mort (s'effondre en tas puis tente de se relever).

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `**Bestiaire :** chasseur des marais 300 (lancer de harpon court), ombre du marais 210, revenant noyé 180 (archer), moustique géant 110, sirène des brumes 280, gelée corrompue 90 (arc 1), boss Grisebrume.`

## Références à étudier

Squelette humain (planches anatomiques), ossuaires, archers médiévaux.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
