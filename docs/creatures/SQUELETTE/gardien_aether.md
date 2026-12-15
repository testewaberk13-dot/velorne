# Gardien d'Aether

`gardien_aether` · famille **SQUELETTE** (Squelettes et noyés) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Gardien d'Aether |
| Famille | SQUELETTE — Squelettes et noyés |
| Morphologie | humanoïde mort-vivant |
| Biome d'origine | Îles flottantes d'Aether |
| Rôle | tireur à distance ; 2600 PV, 120 dégâts |
| Taille | 1,85 m |
| Poids estimé | 15 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Gardien d'Aether : squelette aux os blancs comme du marbre, ailes d'os repliées dans le dos (il ne vole pas), arc de lumière.

**Ce qui le distingue de sa famille :**

- Ailes d'os
- Arc de lumière
- Os de marbre

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | os marbre #F0ECE4 |
| Couleur secondaire | or #D8B060 |
| Extrémités | os #C8C0B0 |
| Yeux | or pâle #FFF0B0 |
| Parties lumineuses | arc de lumière #FFF4D0 |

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
| Appendices particuliers | ailes d'os repliées (ne volent pas) |

## 4. Matières

Os poli comme du marbre (roughness 0,3).

**Base de famille :** Os vieilli : jaune-gris, pores et micro-fissures (alpha), taches de terre/sel/algues selon le biome ; roughness 0,7.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (OS_pores, OS_fissure, ALGUE_fil, SEL_cristaux), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | posture droite |
| Agressif | ailes d'os qui s'entrouvrent |
| Attaque | tir de lumière |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,85 m |
| Longueur du corps | 0,36 m |
| Largeur épaules / torse | 0,49 m |
| Longueur des membres | 0,82 m |
| Taille de la tête | 0,24 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | — |
| Géométrie | ailes d'os |
| Accessoires | arc |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (claquement de mâchoire), marche saccadée, tir à l'arc, coup d'épée, garde, recul (os qui s'écartent), mort (s'effondre en tas puis tente de se relever).

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `- a6_seraphel [claude] — Bible 6.40-6.47 ; l'île noire et Séraphel restent conformes à l'indice du jeu (« le dernier gardien d'Aether désigne l'île noire au sud-est »). (unique)`
- `"fonction": "Bible 6.40-6.47 ; l'île noire et Séraphel restent conformes à l'indice du jeu (« le dernier gardien d'Aether désigne l'île noire au sud-est »)."`

## Références à étudier

Squelette humain (planches anatomiques), ossuaires, archers médiévaux.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
