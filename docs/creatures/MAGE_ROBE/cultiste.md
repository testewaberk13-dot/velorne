# Cultiste de Malvorak

`cultiste` · famille **MAGE_ROBE** (Mages en robe) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Cultiste de Malvorak |
| Famille | MAGE_ROBE — Mages en robe |
| Morphologie | humanoïde (lanceur de sorts) |
| Biome d'origine | Citadelle de Malvorak |
| Rôle | lanceur de sorts à distance ; 520 PV, 54 dégâts |
| Taille | 1,8 m |
| Poids estimé | 70 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Cultiste de Malvorak : robe rouge sang, masque de fer lisse sans visage, cercle brisé brodé sur la poitrine, dague recourbée.

**Ce qui le distingue de sa famille :**

- Masque de fer
- Cercle brisé brodé (symbole récurrent)
- Dague

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | rouge sang #6A1218 |
| Couleur secondaire | noir #141012 |
| Yeux | rouge #FF3A2A |
| Marques, cicatrices, motifs | cercle brisé #C8A050 |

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

Laine rouge, fer brut du masque (roughness 0,6), broderie en fil d'or.

**Base de famille :** Tissus épais (laine, velours) avec usure aux ourlets, broderies en relief (normal) et en métal (metallic 1), peau cireuse (sub-surface faible).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (TISSU_laine, BRODERIE_rune, PEAU_ride, OURLET_effiloché), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | tête baissée, mains jointes |
| Agressif | le masque se lève vers le héros |
| Attaque | incantation, dague brandie |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,8 m |
| Longueur du corps | 0,39 m |
| Largeur épaules / torse | 0,54 m |
| Longueur des membres | 0,78 m |
| Taille de la tête | 0,23 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | — |
| Géométrie | — |
| Accessoires | masque |
| Motifs de texture | cercle |

## 8. Animations

**Partagées avec la famille :** idle (main qui crépite), marche, recul en lévitation, incantation courte, incantation longue, invocation, barrière, recul, mort.

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `**Bestiaire :** chevalier démon 1 000 (élite), garde d'ossements 460, cultiste de Malvorak 520, spectre du dernier roi 760, chevalier déchu 1 700, écho de l'Éclipse 9 500, boss Malvorak.`

## Références à étudier

Moines et prélats (drapés), costumes d'opéra, nécromanciens de la peinture symboliste ; anatomie humaine maigre.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
