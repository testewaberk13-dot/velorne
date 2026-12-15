# Momie archère

`momie_archere` · famille **MOMIE** (Momies) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Momie archère |
| Famille | MOMIE — Momies |
| Morphologie | humanoïde mort-vivant |
| Biome d'origine | Désert d'Arkhan |
| Rôle | tireur à distance ; 120 PV, 18 dégâts |
| Taille | 1,75 m |
| Poids estimé | 30 kg |
| Danger visuel | faible |

**Silhouette et posture.** Momie archère du désert, 1,75 m : bandelettes jaunies, arc composite en corne, carquois de cuir craquelé. Elle tire en restant immobile.

**Ce qui le distingue de sa famille :**

- Arc composite
- Carquois
- Lin

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | lin #C8B890 |
| Couleur secondaire | brun #6A4A2A |
| Yeux | or #FFC040 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | peau collée à l'os, orbites creuses |
| Yeux | points de lumière au fond des orbites |
| Mâchoire et dentition | décrochée, dents jaunies |
| Cou et colonne | tendons visibles |
| Cage thoracique | côtes saillantes sous les bandes |
| Abdomen | creux |
| Bras et avant-bras | os et tendons |
| Mains et doigts | doigts longs, ongles noirs |
| Jambes | maigres |
| Pieds | bandés |

## 4. Matières

Lin jauni (alpha LIN_bande), chair parcheminée, arc en corne et bois laqué.

**Base de famille :** Lin jauni et taché (roughness 0,9), chair parcheminée brune, résine noire brillante par endroits.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (LIN_bande, PEAU_parchemin, RÉSINE_coulure), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile, poussière qui tombe |
| Agressif | tête qui se tourne lentement |
| Attaque | tir, bandelettes qui claquent |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,75 m |
| Longueur du corps | 0,34 m |
| Largeur épaules / torse | 0,47 m |
| Longueur des membres | 0,78 m |
| Taille de la tête | 0,23 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | — |
| Géométrie | — |
| Accessoires | arc |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (tremblement), marche traînante, tir à l'arc, coup, recul (poussière), mort (s'effondre en tas).

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `**Bestiaire :** pillard 130 PV, guerrier des sables 190, serpent des sables 90, chacal 150, djinn 620 (lame de sable), momie archère 120, momie ancienne 700 ; boss Zahrak.`
- `**Bestiaire :** scorpion des mirages 640, momie ancienne 700, momie archère 120, djinn 620, boss Azhar.`

## Références à étudier

Momies égyptiennes (musées), corps desséchés naturels, archers anciens (posture de tir).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
