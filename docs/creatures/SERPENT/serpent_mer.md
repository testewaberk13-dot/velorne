# Serpent des mers

`serpent_mer` · famille **SERPENT** (Serpents) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Serpent des mers |
| Famille | SERPENT — Serpents |
| Morphologie | rampant (ophidien) |
| Biome d'origine | Fjord des Baleines, Archipel |
| Rôle | frappe en bond ; 1500 PV, 98 dégâts, élément eau |
| Taille | 1,8 m |
| Poids estimé | 300 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Serpent des mers, 8 m : bandes sombres sur fond bleu, queue aplatie en rame, nage en surface du Fjord et de l'Archipel.

**Ce qui le distingue de sa famille :**

- Queue aplatie en rame
- Bandes sombres
- 8 m de long

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | bleu #2A5A7A |
| Couleur secondaire | blanc #E8F0F4 |
| Zones ventrales | blanc #F0F4F8 |
| Yeux | bleu #6AC0FF |
| Marques, cicatrices, motifs | bandes sombres #10283A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | tête triangulaire (vipéridés) ou ovale (couleuvres) |
| Yeux | pupille fendue, écaille supra-oculaire |
| Mâchoire et dentition | crochets repliables |
| Cou et colonne | étranglement net derrière la tête |
| Abdomen | écailles ventrales transversales larges |
| Queue | aplatie |

## 4. Matières

Écailles humides (clearcoat 0,8), ventre clair.

**Base de famille :** Écailles dorsales en losange (alpha) avec carène centrale, ventrales lisses et brillantes ; motif de robe en Base Color.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ÉCAILLE_serpent_carénée, ÉCAILLE_ventrale), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | tête hors de l'eau |
| Agressif | se dresse |
| Attaque | frappe |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,8 m |
| Longueur du corps | 8 m |
| Largeur épaules / torse | 0,4 m |
| Longueur de la queue | 1,35 m |
| Taille de la tête | 0,39 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | +33 % longueur |
| Géométrie | queue aplatie |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle lové, reptation, dressé, frappe (lunger), constriction, sifflement, recul, mort.

**Propres à ce monstre :** Spécifique : nage.

## Sources dans les textes du jeu

- `**Bestiaire :** corsaire 2 100, crabe géant 2 400, sirène 2 000, serpent des mers 1 500, écho de la marée 11 000 (élite), boss Nérissa. *(Ces PV ne correspondent pas au niveau 27–30 : voir conventions, incohérence 1.)*`
- `**Bestiaire :** pirate noyé 300 (archer), crabe des épaves 260, serpent des mers 1 500 (zone d'eau), capitaine Morne.`

## Références à étudier

Vipère du Gabon (motifs), cobra royal (collerette), anaconda (masse), serpent marin (Hydrophis) pour la queue aplatie.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
