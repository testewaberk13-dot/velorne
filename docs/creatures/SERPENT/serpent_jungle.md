# Serpent de Sangvert

`serpent_jungle` · famille **SERPENT** (Serpents) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Serpent de Sangvert |
| Famille | SERPENT — Serpents |
| Morphologie | rampant (ophidien) |
| Biome d'origine | Jungle Sangvert |
| Rôle | frappe en bond ; 520 PV, 50 dégâts, élément poison |
| Taille | 1,2 m |
| Poids estimé | 40 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Serpent de Sangvert, 5 m : arboricole, vert vif, très fin, taches blanches le long du dos. Il se laisse tomber des branches sur sa proie.

**Ce qui le distingue de sa famille :**

- Vert vif
- Taches blanches en ligne
- Tombe des branches

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | vert vif #3AA03A |
| Couleur secondaire | jaune #E8E040 |
| Zones ventrales | jaune #F0F0A0 |
| Yeux | jaune #FFE040 |
| Marques, cicatrices, motifs | taches blanches #F0F0E0 |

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

Écailles lisses très brillantes (roughness 0,2), taches en Base Color.

**Base de famille :** Écailles dorsales en losange (alpha) avec carène centrale, ventrales lisses et brillantes ; motif de robe en Base Color.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ÉCAILLE_serpent_carénée, ÉCAILLE_ventrale), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | enroulé sur une branche |
| Agressif | tête en S |
| Attaque | frappe en tombant |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,2 m |
| Longueur du corps | 5 m |
| Largeur épaules / torse | 0,14 m |
| Longueur de la queue | 0,9 m |
| Taille de la tête | 0,26 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | — |
| Géométrie | — |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle lové, reptation, dressé, frappe (lunger), constriction, sifflement, recul, mort.

**Propres à ce monstre :** Spécifique : chute depuis une branche.

## Sources dans les textes du jeu

- `- *IV — Le gardien :* serpent de Sangvert élite (par rôle) ; la veille est un lieu de mémoire sans révélation.`
- `**Bestiaire :** serpent de Sangvert 520, panthère d'ombre 640, moustique géant 110, boss Ssyrath.`

## Références à étudier

Vipère du Gabon (motifs), cobra royal (collerette), anaconda (masse), serpent marin (Hydrophis) pour la queue aplatie.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
