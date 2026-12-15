# Mannequin d'entraînement

`dummy` · famille **MANNEQUIN** (Mannequin d'entraînement) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Mannequin d'entraînement |
| Famille | MANNEQUIN — Mannequin d'entraînement |
| Morphologie | objet statique |
| Biome d'origine | Village de Brumeval (entraînement) |
| Rôle | cible fixe ; 45 PV, 0 dégâts |
| Taille | 1,8 m |
| Poids estimé | 15 kg |
| Danger visuel | faible |

**Silhouette et posture.** Mannequin de paille sur poteau.

**Ce qui le distingue de sa famille :**

- Cible rouge peinte sur le torse
- Paille qui s'échappe à l'impact
- Cordes et nœuds

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | paille #D8C080 |
| Couleur secondaire | jute #A89060 |
| Extrémités | bois #6A4A2A |
| Marques, cicatrices, motifs | cible peinte #A02A1A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | sac de toile bourré de paille, ficelé |
| Cage thoracique | botte de paille sanglée sur une croix de bois |
| Bras et avant-bras | traverse horizontale |

## 4. Matières

Pin brut (alpha BOIS_grain, roughness 0,8), toile de jute (alpha TOILE_jute), paille en cartes, cordes, cible peinte en rouge écaillé.

**Base de famille :** Bois de pin brut, toile de jute, paille, cordes. Roughness élevée (0,8), pas de métal.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (BOIS_grain, TOILE_jute, PAILLE_brin), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,8 m |
| Longueur du corps | 0,4 m |
| Largeur épaules / torse | 0,7 m |
| Taille de la tête | 0,3 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | — |
| Proportions | — |
| Géométrie | — |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** oscillation à l'impact (court, moyen, fort).

**Propres à ce monstre :** Oscillation.

## Sources dans les textes du jeu

- Aucune mention visuelle : apparence entièrement proposée.

## Références à étudier

Mannequins d'escrime médiévaux, épouvantails.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
