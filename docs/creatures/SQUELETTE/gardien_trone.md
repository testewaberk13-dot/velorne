# Gardien du trône d'Aether

`gardien_trone` · famille **SQUELETTE** (Squelettes et noyés) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Gardien du trône d'Aether |
| Famille | SQUELETTE — Squelettes et noyés |
| Morphologie | humanoïde mort-vivant |
| Biome d'origine | Îles flottantes d'Aether (trône) |
| Rôle | tireur à distance ; 15000 PV, 132 dégâts |
| Taille | 2,52 m |
| Poids estimé | 60 kg |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Gardien du trône d'Aether, 2,5 m : garde royal squelette en armure dorée, couronne d'os, grand arc-lance.

**Ce qui le distingue de sa famille :**

- Armure dorée complète
- Couronne d'os
- Grand arc-lance

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | os #E8E0D0 |
| Couleur secondaire | or #D8B050 |
| Yeux | or #FFE8A0 |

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

Or poli (metallic 1, roughness 0,25), os marbre, lumière émissive dans les orbites.

**Base de famille :** Os vieilli : jaune-gris, pores et micro-fissures (alpha), taches de terre/sel/algues selon le biome ; roughness 0,7.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (OS_pores, OS_fissure, ALGUE_fil, SEL_cristaux), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | garde devant le trône |
| Agressif | se met en garde |
| Attaque | tir puissant |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,52 m |
| Longueur du corps | 0,49 m |
| Largeur épaules / torse | 0,67 m |
| Longueur des membres | 1,12 m |
| Taille de la tête | 0,32 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | ×1,4 |
| Géométrie | — |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (claquement de mâchoire), marche saccadée, tir à l'arc, coup d'épée, garde, recul (os qui s'écartent), mort (s'effondre en tas puis tente de se relever).

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `**Bestiaire :** harpie des tempêtes 1 100, gardien du silence 26 000 (élite), gardien du trône d'Aether 15 000, golem céleste 3 000, boss Tharz'ul (175 000), Séraphel (41 400 PV).`

## Références à étudier

Squelette humain (planches anatomiques), ossuaires, archers médiévaux.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
