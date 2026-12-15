# Mage du givre

`mage_givre` · famille **MAGE_ROBE** (Mages en robe) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Mage du givre |
| Famille | MAGE_ROBE — Mages en robe |
| Morphologie | humanoïde (lanceur de sorts) |
| Biome d'origine | Pics de Givrenuit |
| Rôle | lanceur de sorts à distance ; 300 PV, 36 dégâts |
| Taille | 1,85 m |
| Poids estimé | 70 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Mage du givre des Pics de Givrenuit : manteau de fourrure blanche, barbe gelée, bâton de glace qui fume de froid.

**Ce qui le distingue de sa famille :**

- Barbe gelée
- Bâton de glace
- Manteau

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | blanc #E8ECF0 |
| Couleur secondaire | bleu #3A6AA8 |
| Yeux | bleu #8AD0FF |
| Parties lumineuses | bâton #A8E0FF |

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

Fourrure en cartes, glace du bâton (transmission 0,6), givre sur la barbe (vertex color).

**Base de famille :** Tissus épais (laine, velours) avec usure aux ourlets, broderies en relief (normal) et en métal (metallic 1), peau cireuse (sub-surface faible).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (TISSU_laine, BRODERIE_rune, PEAU_ride, OURLET_effiloché), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | souffle visible, yeux mi-clos |
| Agressif | bâton levé, givre qui se forme |
| Attaque | lance un éclat de glace |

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

- `**Bestiaire :** loup des neiges 340, archer gelé 250, mage du givre 300, ogre des glaces 520, harpie 760, ours des glaces 2 200 (élite de zone), écho du givre 2 600 (élite), boss Kragh.`

## Références à étudier

Moines et prélats (drapés), costumes d'opéra, nécromanciens de la peinture symboliste ; anatomie humaine maigre.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
