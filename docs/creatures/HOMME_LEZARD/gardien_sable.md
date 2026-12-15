# Gardien du Sable Rouge

`gardien_sable` · famille **HOMME_LEZARD** (Hommes-lézards et salamandres) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Gardien du Sable Rouge |
| Famille | HOMME_LEZARD — Hommes-lézards et salamandres |
| Morphologie | humanoïde reptilien (bipède digitigrade avec queue) |
| Biome d'origine | Épreuve du Sable Rouge (arc 15) |
| Rôle | combattant au corps à corps ; 46000 PV, 182 dégâts, élément terre |
| Taille | 3,1 m |
| Poids estimé | 1 t |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Gardien reptilien de 3,1 m, carapace de grès rouge, lance de cristal.

**Ce qui le distingue de sa famille :**

- Carapace de grès
- Lance de cristal rouge
- Glyphes

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | grès rouge #A0482A |
| Couleur secondaire | or #D8A040 |
| Zones ventrales | crème #E8D0A8 |
| Extrémités | brun #5A2A18 |
| Yeux | rouge clair #FF7050 |
| Griffes | noir #1A1210 |
| Parties lumineuses | lumière du Sable Rouge #FF8A5A |
| Marques, cicatrices, motifs | glyphes #E8A060 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | allongé, plat, plaques osseuses au-dessus des yeux |
| Yeux | latéraux, pupille fendue, paupière nictitante |
| Mâchoire et dentition | longue, dents coniques nombreuses, langue bifide |
| Cou et colonne | long, plis de peau |
| Cage thoracique | étroit et profond |
| Abdomen | écailles ventrales larges et lisses |
| Épaules | carapace de grès |
| Bras et avant-bras | fins et nerveux |
| Mains et doigts | 4 doigts griffus |
| Bassin | haut |
| Cuisses | puissantes |
| Jambes | digitigrades, jarret haut |
| Pieds | 3 orteils + ergot |
| Griffes | courbes, foncées |
| Queue | épaisse à la base, effilée |

## 4. Matières

Grès rouge stratifié sculpté (alpha PIERRE_fissure, couches horizontales), cristal rouge de la lance (transmission 0,5), glyphes émissifs qui s'allument par ligne.

**Base de famille :** Écailles dorsales en relief (alpha) passant à des écailles ventrales larges et lisses ; brillance variable (0,3 sur les écailles neuves, 0,6 sur les usées).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ÉCAILLE_lézard_dos, ÉCAILLE_ventre, PEAU_plis_cou), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | statue immobile, sable qui s'écoule des joints |
| Agressif | les glyphes s'allument un à un |
| Attaque | estoc de la lance de cristal |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 3,1 m |
| Longueur du corps | 2,54 m |
| Largeur épaules / torse | 0,95 m |
| Longueur de la queue | 2,07 m |
| Longueur des membres | 1,51 m |
| Taille de la tête | 0,51 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | ×1,6 |
| Géométrie | carapace |
| Accessoires | lance |
| Motifs de texture | glyphes |

## 8. Animations

**Partagées avec la famille :** idle (langue), marche, course penchée, coup de lance (thrust), double estoc, esquive arrière, gonflement du fanon (menace), recul, mort.

**Propres à ce monstre :** Signature : tempête de sable rouge.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Statue qui se fend |
| Effets visuels | Sable rouge |
| Moment signature | Lance plantée qui appelle la tempête |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- `1. Vaincre : Vaincre le Gardien du Sable Rouge — 1 × gardien_sable (apparition gardien_sable)`
- `"texte": "Vaincre le Gardien du Sable Rouge",`

## Références à étudier

Varan, iguane vert, dragon d'eau chinois, basilic ; salamandre tachetée pour les salamandres (corps et motifs).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
