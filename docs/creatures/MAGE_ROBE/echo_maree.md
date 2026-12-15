# Écho de la marée

`echo_maree` · famille **MAGE_ROBE** (Mages en robe) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Écho de la marée |
| Famille | MAGE_ROBE — Mages en robe |
| Morphologie | humanoïde (lanceur de sorts) |
| Biome d'origine | Archipel des Sirènes (revisite q024) |
| Rôle | lanceur de sorts à distance ; 11000 PV, 116 dégâts, élément eau |
| Taille | 2,4 m |
| Poids estimé | — |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Écho de la marée : silhouette de mage de 2,4 m faite d'eau de mer, robe en vagues qui retombent sans cesse, couronne d'écume.

**Ce qui le distingue de sa famille :**

- Corps d'eau
- Robe en vagues
- Écume

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | eau #2A6A8A |
| Couleur secondaire | écume #E8F4F8 |
| Yeux | blanc #FFFFFF |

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

Eau (transmission 0,8, réfraction), écume en émissif blanc, robe en mesh animé (vertex offset).

**Base de famille :** Tissus épais (laine, velours) avec usure aux ourlets, broderies en relief (normal) et en métal (metallic 1), peau cireuse (sub-surface faible).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (TISSU_laine, BRODERIE_rune, PEAU_ride, OURLET_effiloché), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | ondule doucement |
| Agressif | se gonfle comme une vague |
| Attaque | déferle sur le héros |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,4 m |
| Longueur du corps | 0,52 m |
| Largeur épaules / torse | 0,71 m |
| Longueur des membres | 1,04 m |
| Taille de la tête | 0,31 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | ×1,3 |
| Géométrie | — |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (main qui crépite), marche, recul en lévitation, incantation courte, incantation longue, invocation, barrière, recul, mort.

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- *(source)* Élite de 11 000 PV (revisite de l'Archipel).
- `**Existant [ÉTABLI] :** chant dans le brouillard (conque de Nérissa scellée de cire noire), Vess (méfiante), Neroth (courants, règles de mer), bateau immobilisé, grotte des marées, dispute des filets, créature marine territoriale, manifeste incomplet, boss Nérissa (37 950 PV), Écho de la marée (q024`
- `- *I — La conque (50,400) :* écouter la conque ; **l'écho de la marée n'apparaît pas ici** (il est traité par la revisite q024, après l'arc 12) ; à la place, une brève séquence de 2 sirènes (vague chantée) protège la conque.`
- `- q021 corsaires, q024 écho de la marée : **devient une revisite de l'Archipel, disponible après arc12_termine, niveau 48** (11 000 PV cohérents avec ce niveau) ; hors de la tranche 27–30 de l'arc 7 [VALIDÉ 12/12].`
- `**Bestiaire :** corsaire 2 100, crabe géant 2 400, sirène 2 000, serpent des mers 1 500, écho de la marée 11 000 (élite), boss Nérissa. *(Ces PV ne correspondent pas au niveau 27–30 : voir conventions, incohérence 1.)*`

## Références à étudier

Moines et prélats (drapés), costumes d'opéra, nécromanciens de la peinture symboliste ; anatomie humaine maigre.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
