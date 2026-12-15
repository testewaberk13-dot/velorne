# Prêtre enfoui

`pretre_enfoui` · famille **MAGE_ROBE** (Mages en robe) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Prêtre enfoui |
| Famille | MAGE_ROBE — Mages en robe |
| Morphologie | humanoïde (lanceur de sorts) |
| Biome d'origine | Temple Enfoui |
| Rôle | lanceur de sorts à distance ; 3400 PV, 150 dégâts, élément ombre |
| Taille | 1,8 m |
| Poids estimé | 40 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Prêtre enfoui du Temple : corps momifié en robe de lin, masque d'or, bougies fixées sur les épaules qui ne s'éteignent jamais.

**Ce qui le distingue de sa famille :**

- Masque d'or
- Bougies
- Lin

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | lin #C8B890 |
| Couleur secondaire | or #C8A040 |
| Yeux | ombre #9A60D0 |
| Parties lumineuses | bougies #FFC060 |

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

Lin jauni, or du masque (metallic 1, roughness 0,3), cire coulée, flammes de bougie émissives.

**Base de famille :** Tissus épais (laine, velours) avec usure aux ourlets, broderies en relief (normal) et en métal (metallic 1), peau cireuse (sub-surface faible).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (TISSU_laine, BRODERIE_rune, PEAU_ride, OURLET_effiloché), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile, bougies qui vacillent |
| Agressif | masque relevé |
| Attaque | incantation, flammes plus hautes |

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
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (main qui crépite), marche, recul en lévitation, incantation courte, incantation longue, invocation, barrière, recul, mort.

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `**Établi :** boss existant du Temple Enfoui ; le « panneau des deux puissances » en est un écho (arc 9). Ennemis du temple existants : prêtre enfoui, serpent du temple, gardien du temple.`

## Références à étudier

Moines et prélats (drapés), costumes d'opéra, nécromanciens de la peinture symboliste ; anatomie humaine maigre.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
