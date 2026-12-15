# Squelette archer

`skeleton_archer` · famille **SQUELETTE** (Squelettes et noyés) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Squelette archer |
| Famille | SQUELETTE — Squelettes et noyés |
| Morphologie | humanoïde mort-vivant |
| Biome d'origine | Forêt de Brumeval (cimetière, ossuaire) |
| Rôle | tireur à distance ; 36 PV, 10 dégâts |
| Taille | 1,78 m |
| Poids estimé | 12 kg |
| Danger visuel | faible |

**Silhouette et posture.** Squelette archer du cimetière de Brumeval, 1,78 m : arc court, carquois de cuir pourri, mousse dans les orbites. Il tient une ligne de tir.

**Ce qui le distingue de sa famille :**

- Mousse dans les orbites
- Arc court tenu par des phalanges
- Carquois pourri

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | os gris-jaune #CFC4A8 |
| Couleur secondaire | terre brune #5A4A36 |
| Extrémités | os sombre #8A8070 |
| Yeux | flamme verte pâle #A0F0B0 |
| Marques, cicatrices, motifs | mousse dans les orbites #4A6A3A |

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

Os poreux avec terre dans les creux (masque de cavité).

**Base de famille :** Os vieilli : jaune-gris, pores et micro-fissures (alpha), taches de terre/sel/algues selon le biome ; roughness 0,7.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (OS_pores, OS_fissure, ALGUE_fil, SEL_cristaux), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | mâchoire qui claque |
| Agressif | tête penchée en visée |
| Attaque | mâchoire grande ouverte |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,78 m |
| Longueur du corps | 0,35 m |
| Largeur épaules / torse | 0,47 m |
| Longueur des membres | 0,79 m |
| Taille de la tête | 0,23 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | — |
| Géométrie | — |
| Accessoires | arc, carquois |
| Motifs de texture | mousse |

## 8. Animations

**Partagées avec la famille :** idle (claquement de mâchoire), marche saccadée, tir à l'arc, coup d'épée, garde, recul (os qui s'écartent), mort (s'effondre en tas puis tente de se relever).

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- *(source)* Arc 1 : « un squelette archer tient une ligne de tir ».
- `La forêt contient plusieurs familles de créatures. Le joueur doit apprendre que toutes les rencontres ne se résolvent pas de la même façon. Un frelon géant protège son nid ; un loup-garou peut suivre une piste ; un squelette archer tient une ligne de tir ; un démon des ronces contrôle un espace étro`
- `8. **Ennemis :** squelette archer, nécromancien, chauve-souris. Raison : le cimetière est un lieu de la brume.`
- ` Squelette archer  36  10  Flèche simple `

## Références à étudier

Squelette humain (planches anatomiques), ossuaires, archers médiévaux.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
