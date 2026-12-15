# Gardien des Astres

`gardien_astral` · famille **MAGE_ROBE** (Mages en robe) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Gardien des Astres |
| Famille | MAGE_ROBE — Mages en robe |
| Morphologie | humanoïde (lanceur de sorts) |
| Biome d'origine | Épreuve des astres (arc 15) |
| Rôle | lanceur de sorts à distance ; 58000 PV, 204 dégâts, élément lumiere |
| Taille | 3 m |
| Poids estimé | — |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Mage céleste de 3 m, robe de nuit étoilée, halo de planètes.

**Ce qui le distingue de sa famille :**

- Halo de planètes
- Robe étoilée
- Vole

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | bleu nuit #0E1430 |
| Couleur secondaire | or #E8C860 |
| Yeux | blanc #FFFFFF |
| Parties lumineuses | étoiles #FFF4C0 |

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

Velours bleu nuit dont les étoiles sont des points émissifs qui défilent lentement, broderies d'or, halo de planètes en sphères émissives qui orbitent.

**Base de famille :** Tissus épais (laine, velours) avec usure aux ourlets, broderies en relief (normal) et en métal (metallic 1), peau cireuse (sub-surface faible).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (TISSU_laine, BRODERIE_rune, PEAU_ride, OURLET_effiloché), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | flotte, yeux fermés, planètes qui tournent lentement |
| Agressif | les planètes accélèrent, les yeux s'ouvrent en lumière blanche |
| Attaque | bras levés : chute astrale |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 3 m |
| Longueur du corps | 0,65 m |
| Largeur épaules / torse | 0,89 m |
| Longueur des membres | 1,3 m |
| Taille de la tête | 0,39 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | ×1,6 |
| Géométrie | — |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (main qui crépite), marche, recul en lévitation, incantation courte, incantation longue, invocation, barrière, recul, mort.

**Propres à ce monstre :** Signature : chute astrale.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Descend du ciel |
| Effets visuels | Étoiles |
| Moment signature | Chute astrale |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* Source : chute astrale ; courants gravitationnels ; vol utilisé.
- `- Gardien des Astres (58 000 PV) ; chute astrale ; mécanique : courants gravitationnels ; vol utilisé.`
- `1. Vaincre : Vaincre le Gardien des Astres — 1 × gardien_astral (apparition gardien_astral)`
- `"texte": "Vaincre le Gardien des Astres",`

## Références à étudier

Moines et prélats (drapés), costumes d'opéra, nécromanciens de la peinture symboliste ; anatomie humaine maigre.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
