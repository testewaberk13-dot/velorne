# Nécromancien

`dark_mage` · famille **MAGE_ROBE** (Mages en robe) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Nécromancien |
| Famille | MAGE_ROBE — Mages en robe |
| Morphologie | humanoïde (lanceur de sorts) |
| Biome d'origine | Forêt de Brumeval |
| Rôle | lanceur de sorts à distance ; 48 PV, 13 dégâts |
| Taille | 1,85 m |
| Poids estimé | 60 kg |
| Danger visuel | faible |

**Silhouette et posture.** Nécromancien de Brumeval, 1,85 m, maigre : robe noire, capuche profonde, bâton orné d'un crâne. Seule sa main gauche sort de la manche, osseuse.

**Ce qui le distingue de sa famille :**

- Bâton à crâne
- Capuche profonde
- Runes

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | noir #141216 |
| Couleur secondaire | violet #3A2448 |
| Zones ventrales | peau cireuse #C8C0B0 |
| Extrémités | noir #0C0A0C |
| Yeux | vert spectral #7AF0A0 |
| Parties lumineuses | orbe #7AF0A0 |
| Marques, cicatrices, motifs | runes #6A4A8A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | humain, émacié chez les morts-vivants |
| Yeux | lueur selon l'école de magie |
| Mâchoire et dentition | humaine |
| Cou et colonne | mince |
| Cage thoracique | masqué par la robe |
| Épaules | étroites |
| Bras et avant-bras | minces |
| Mains et doigts | longues, doigts osseux |
| Pieds | cachés par la robe |

## 4. Matières

Laine noire usée aux ourlets, os poli du bâton, peau cireuse (sub-surface faible), runes violettes brodées.

**Base de famille :** Tissus épais (laine, velours) avec usure aux ourlets, broderies en relief (normal) et en métal (metallic 1), peau cireuse (sub-surface faible).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (TISSU_laine, BRODERIE_rune, PEAU_ride, OURLET_effiloché), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | murmure sous la capuche |
| Agressif | yeux verts qui s'allument |
| Attaque | bouche ouverte, cri d'invocation |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,85 m |
| Longueur du corps | 0,4 m |
| Largeur épaules / torse | 0,55 m |
| Longueur des membres | 0,8 m |
| Taille de la tête | 0,24 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | — |
| Géométrie | — |
| Accessoires | bâton |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (main qui crépite), marche, recul en lévitation, incantation courte, incantation longue, invocation, barrière, recul, mort.

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- *(source)* Arc 1 : le nécromancien est le « mini-pic ».
- `Le catalogue associe à la région gelées vertes, frelons géants, gobelins, chauves-souris, squelettes archers, guerriers orcs, hommes-lézards, vipères, loups-garous, yeux errants, nécromancien, démon des ronces et Grakhul. Leur présence doit être répartie selon les zones et la progression. Ne pas pla`
- `- *II — La stèle* : stèle de l'Éclipse, inscriptions sur les Cent Nuits ; apparition d'un nécromancien (48 PV) qui relève les squelettes (priorité : le tuer d'abord). [ÉTABLI] sur la stèle.`
- `11. Pas de boss ; le nécromancien est le « mini-pic ». 12. Dialogue Néria [HÉRITÉ]. 13. q006 [HÉRITÉ]. 14. M3. 15. M8, Q058. 16. Aucune.`
- `8. **Ennemis :** squelette archer, nécromancien, chauve-souris. Raison : le cimetière est un lieu de la brume.`

## Références à étudier

Moines et prélats (drapés), costumes d'opéra, nécromanciens de la peinture symboliste ; anatomie humaine maigre.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
