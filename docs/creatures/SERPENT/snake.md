# Vipère

`snake` · famille **SERPENT** (Serpents) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Vipère |
| Famille | SERPENT — Serpents |
| Morphologie | rampant (ophidien) |
| Biome d'origine | Forêt de Brumeval |
| Rôle | frappe en bond ; 22 PV, 8 dégâts, élément poison |
| Taille | 0,6 m |
| Poids estimé | 8 kg |
| Danger visuel | faible |

**Silhouette et posture.** Vipère de Brumeval, 2 m : tête triangulaire, motif dorsal en zigzag noir sur fond brun gris. Elle attend lovée dans les fourrés.

**Ce qui le distingue de sa famille :**

- Zigzag dorsal
- Tête triangulaire
- Petite taille

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | brun gris #6A5E4E |
| Couleur secondaire | noir #1A1610 |
| Zones ventrales | beige #D8C8A8 |
| Yeux | cuivre #C87A3A |
| Marques, cicatrices, motifs | zigzag noir #1A1610 |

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

Écailles carénées (alpha ÉCAILLE_serpent_carénée), ventrales lisses beige.

**Base de famille :** Écailles dorsales en losange (alpha) avec carène centrale, ventrales lisses et brillantes ; motif de robe en Base Color.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ÉCAILLE_serpent_carénée, ÉCAILLE_ventrale), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | lovée |
| Agressif | sifflement |
| Attaque | frappe |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,6 m |
| Longueur du corps | 2 m |
| Largeur épaules / torse | 0,1 m |
| Longueur de la queue | 0,45 m |
| Taille de la tête | 0,13 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | ×0,35 longueur |
| Géométrie | — |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle lové, reptation, dressé, frappe (lunger), constriction, sifflement, recul, mort.

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `Le catalogue associe à la région gelées vertes, frelons géants, gobelins, chauves-souris, squelettes archers, guerriers orcs, hommes-lézards, vipères, loups-garous, yeux errants, nécromancien, démon des ronces et Grakhul. Leur présence doit être répartie selon les zones et la progression. Ne pas pla`
- `- *II — La récolte* : 3 herbes rares dispersées dans trois petits sites (un avec 2 vipères, un avec des frelons, un avec un démon des ronces **élite** 170 PV optionnel : s'il est vaincu, 2ᵉ herbe de meilleure qualité). Choix de risque.`
- `8. 2 hommes-lézards, 2 vipères. Raison : territoire. 9–11. Aucun. 12. Dialogue Orlan [HÉRITÉ]. 13. q007 [HÉRITÉ]. 14. M1. 15. Q059 (hors périmètre). 16. Aucune.`
- `8. **Ennemis :** gelée corrompue, vipères, frelons, démon des ronces (optionnel). Raison : la brume renforce les créatures près de la source.`

## Références à étudier

Vipère du Gabon (motifs), cobra royal (collerette), anaconda (masse), serpent marin (Hydrophis) pour la queue aplatie.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
