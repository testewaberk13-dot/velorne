# Mère Grisebrume, reine du marais

`boss_marais` · famille **MAGE_ROBE** (Mages en robe) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Mère Grisebrume, reine du marais |
| Famille | MAGE_ROBE — Mages en robe |
| Morphologie | humanoïde (lanceur de sorts) |
| Biome d'origine | Marais de Grisebrume (arc 4) |
| Rôle | boss ; 5200 PV, 52 dégâts, élément poison |
| Taille | 3,6 m |
| Poids estimé | — |
| Danger visuel | maximal (boss) |

**Silhouette et posture.** Mère Grisebrume, reine du marais : vieille femme immense (3,6 m), courbée, faite de brume et de racines, un chaudron fumant attaché sur le dos. Elle ressemble à une guérisseuse avant d'être un boss.

**Ce qui le distingue de sa famille :**

- Chaudron du remède (source : « remède de Grisebrume »)
- Racines à la place des mains
- Cire noire sur le chaudron

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | gris brume #8A8C88 |
| Couleur secondaire | vert vase #4A5A38 |
| Zones ventrales | tissu brun #6A5A48 |
| Extrémités | racine sombre #3A2E22 |
| Yeux | jaune pâle #E8E070 |
| Parties lumineuses | brume #C8D0C0 |
| Marques, cicatrices, motifs | cire noire #121212 |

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
| Bras et avant-bras | bras de racines |
| Mains et doigts | mains de racines aux doigts très longs |
| Jambes | racines qui plongent dans la vase |
| Pieds | cachés par la robe |

## 4. Matières

Tissus usés, racines (alpha BOIS_grain), brume en particules, cire noire brillante sur le chaudron.

**Base de famille :** Tissus épais (laine, velours) avec usure aux ourlets, broderies en relief (normal) et en métal (metallic 1), peau cireuse (sub-surface faible).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (TISSU_laine, BRODERIE_rune, PEAU_ride, OURLET_effiloché), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | sourire de guérisseuse |
| Agressif | le sourire se fige, yeux jaunes |
| Attaque | bouche ouverte, brume |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 3,6 m |
| Longueur du corps | 0,78 m |
| Largeur épaules / torse | 1,07 m |
| Longueur des membres | 1,56 m |
| Taille de la tête | 0,47 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | gabarit mage |
| Proportions | ×1,95 |
| Géométrie | racines, chaudron |
| Accessoires | chaudron |
| Motifs de texture | cire |

## 8. Animations

**Partagées avec la famille :** idle (main qui crépite), marche, recul en lévitation, incantation courte, incantation longue, invocation, barrière, recul, mort.

**Propres à ce monstre :** Signature : brume qui cache l'arène, chaudron renversé.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Sort de la brume au-dessus de la vase |
| Effets visuels | Brume, gelées toxiques, ombres du marais |
| Moment signature | Renverse le chaudron |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* Source : « remède de Grisebrume », cire noire.
- `1. **Courbe de PV des boss non monotone :** Zahrak 3 200 (arc 2), Kragh 7 600 (3), Grisebrume **5 200** (4, plus faible que l'arc 3), Ignaroth 10 500 (5), Morne 10 350 (6), puis Nérissa **37 950** (7, saut ×3,7), Bralok 13 225 (8), Lumenor 16 675 (9), Ssyrath 18 975 (10), Azhar 20 125 (11), Gorvak 2`
- `**Existant [ÉTABLI] :** Orélia (veilleuse), cloche de Tavik, Sœur Brume, col fermé par Yrsa, cordes gelées, cairns déplacés et faux signal (signaux sabotés contre paiement), registre des passages (destination Grisebrume), Brise-crête (facultatif), écho sous la glace, boss Kragh l'Alpha blanc (7 600 `
- `**Existant [ÉTABLI] :** contamination de l'eau, carnet de Brin, témoin silencieux, barque à cire noire, pieux sous l'eau, Veilleur des vasières (facultatif), registre des remèdes, passeur Gobo (passage secret), digue attaquée, confession de Mère Odile (remède incomplet caché), cire noire, boss Mère `
- ` Le don (sceau offert)  Fiole de Grakhul (1) ; « Contre la peur » (2) ; médaille de Kragh (3) ; remède de Grisebrume (4) ; enclume d'Ignaroth (5) ; « premier à dire oui » (13) ; nom promis de Vaelor (14) ; chronique d'Édran Q060  Arc 17 : un intermédiaire ancien ; son identité reste ouverte `

## Références à étudier

Moines et prélats (drapés), costumes d'opéra, nécromanciens de la peinture symboliste ; anatomie humaine maigre.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
