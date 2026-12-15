# Œil du Vide

`oeil_vide` · famille **OEIL** (Yeux flottants) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Œil du Vide |
| Famille | OEIL — Yeux flottants |
| Morphologie | volant (aberration) |
| Biome d'origine | Vallée des Ombres |
| Rôle | tireur flottant ; 1200 PV, 88 dégâts |
| Taille | 1 m |
| Poids estimé | — |
| Danger visuel | moyen |

**Silhouette et posture.** Œil du Vide, 1 m : globe noir sans iris, cerné d'un contour violet, entouré de tentacules d'ombre au lieu de nerfs.

**Ce qui le distingue de sa famille :**

- Sans iris
- Tentacules
- Contour violet

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | noir #0A0A0E |
| Couleur secondaire | violet #3A2050 |
| Yeux | vide #000000 |
| Parties lumineuses | contour #B070FF |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | globe charnu veiné |
| Yeux | un œil unique, iris de 40 cm, pupille qui se dilate |
| Appendices particuliers | 4 nerfs ou tentacules de 0,6 m sous le globe |

## 4. Matières

Noir sans reflet, contour émissif violet, tentacules en matériau d'ombre.

**Base de famille :** Sclérotique humide (clearcoat 1, roughness 0,1), veines en Base Color et léger relief, iris en parallaxe.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (VEINE_réseau, IRIS_fibres), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile, aspire la lumière |
| Agressif | contour violet qui s'élargit |
| Attaque | tentacules qui fouettent |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1 m |
| Longueur du corps | 1 m |
| Largeur épaules / torse | 1 m |
| Longueur des membres | 0,67 m |
| Taille de la tête | 1 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | +11 % |
| Géométrie | — |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** flottement, regard (suivi de cible), clignement, rayon, recul (fermeture), mort (éclate/se ternit).

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- Aucune mention visuelle : apparence entièrement proposée.

## Références à étudier

Photos macro d'iris humain, céphalopodes pour les appendices.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
