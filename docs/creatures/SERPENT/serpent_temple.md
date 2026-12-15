# Serpent du temple

`serpent_temple` · famille **SERPENT** (Serpents) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Serpent du temple |
| Famille | SERPENT — Serpents |
| Morphologie | rampant (ophidien) |
| Biome d'origine | Temple Enfoui |
| Rôle | frappe en bond ; 3000 PV, 140 dégâts, élément poison |
| Taille | 1,6 m |
| Poids estimé | 60 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Serpent du temple, 6 m : écailles noires brillantes cerclées d'anneaux d'or, collerette de cobra, gardien sacré du Temple Enfoui.

**Ce qui le distingue de sa famille :**

- Anneaux d'or
- Collerette
- Yeux d'or

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | noir #141414 |
| Couleur secondaire | or #D8A830 |
| Yeux | or #FFD040 |
| Marques, cicatrices, motifs | anneaux d'or #D8A830 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | tête triangulaire (vipéridés) ou ovale (couleuvres) |
| Yeux | pupille fendue, écaille supra-oculaire |
| Mâchoire et dentition | crochets repliables |
| Cou et colonne | étranglement net derrière la tête |
| Abdomen | écailles ventrales transversales larges |
| Queue | effilée |

## 4. Matières

Écailles noires (roughness 0,15), anneaux d'or en mesh, collerette membraneuse.

**Base de famille :** Écailles dorsales en losange (alpha) avec carène centrale, ventrales lisses et brillantes ; motif de robe en Base Color.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ÉCAILLE_serpent_carénée, ÉCAILLE_ventrale), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | lové sur l'autel |
| Agressif | collerette déployée |
| Attaque | frappe |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,6 m |
| Longueur du corps | 6 m |
| Largeur épaules / torse | 0,32 m |
| Longueur de la queue | 1,2 m |
| Taille de la tête | 0,35 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | — |
| Géométrie | collerette |
| Accessoires | anneaux |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle lové, reptation, dressé, frappe (lunger), constriction, sifflement, recul, mort.

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `**Établi :** boss existant du Temple Enfoui ; le « panneau des deux puissances » en est un écho (arc 9). Ennemis du temple existants : prêtre enfoui, serpent du temple, gardien du temple.`

## Références à étudier

Vipère du Gabon (motifs), cobra royal (collerette), anaconda (masse), serpent marin (Hydrophis) pour la queue aplatie.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
