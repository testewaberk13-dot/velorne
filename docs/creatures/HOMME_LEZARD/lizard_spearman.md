# Homme-lézard

`lizard_spearman` · famille **HOMME_LEZARD** (Hommes-lézards et salamandres) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Homme-lézard |
| Famille | HOMME_LEZARD — Hommes-lézards et salamandres |
| Morphologie | humanoïde reptilien (bipède digitigrade avec queue) |
| Biome d'origine | Forêt de Brumeval |
| Rôle | combattant au corps à corps ; 54 PV, 12 dégâts |
| Taille | 1,95 m |
| Poids estimé | 95 kg |
| Danger visuel | faible |

**Silhouette et posture.** Homme-lézard de base de la forêt de Brumeval, 1,95 m : lance à pointe d'os, bouclier en carapace de tortue, bandes sombres sur le dos. Posture penchée en avant, queue en balancier.

**Ce qui le distingue de sa famille :**

- Bouclier en carapace de tortue
- Lance à pointe d'os
- Bandes sombres sur le dos

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | vert olive #5A6A3A |
| Couleur secondaire | brun #6A5030 |
| Zones ventrales | jaune pâle #D8D0A0 |
| Extrémités | vert sombre #3A4428 |
| Yeux | jaune #E8D040 |
| Griffes | noir #1E1A14 |
| Marques, cicatrices, motifs | bandes sombres #2E3420 |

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
| Épaules | tombantes |
| Bras et avant-bras | fins et nerveux |
| Mains et doigts | 4 doigts griffus |
| Bassin | haut |
| Cuisses | puissantes |
| Jambes | digitigrades, jarret haut |
| Pieds | 3 orteils + ergot |
| Griffes | courbes, foncées |
| Queue | épaisse à la base, effilée |

## 4. Matières

Écailles mates (roughness 0,6), lance en bois et os ligaturé, bouclier en carapace (alpha CHITINE).

**Base de famille :** Écailles dorsales en relief (alpha) passant à des écailles ventrales larges et lisses ; brillance variable (0,3 sur les écailles neuves, 0,6 sur les usées).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ÉCAILLE_lézard_dos, ÉCAILLE_ventre, PEAU_plis_cou), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | langue qui goûte l'air |
| Agressif | fanon gonflé |
| Attaque | gueule ouverte |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,95 m |
| Longueur du corps | 1,6 m |
| Largeur épaules / torse | 0,6 m |
| Longueur de la queue | 1,3 m |
| Longueur des membres | 0,95 m |
| Taille de la tête | 0,32 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | — |
| Géométrie | — |
| Accessoires | lance, bouclier |
| Motifs de texture | bandes |

## 8. Animations

**Partagées avec la famille :** idle (langue), marche, course penchée, coup de lance (thrust), double estoc, esquive arrière, gonflement du fanon (menace), recul, mort.

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- ` Homme-lézard, Vipère, Œil errant  54 / 22 / 28  12 / 8 / 8  arc / morsure / trait `

## Références à étudier

Varan, iguane vert, dragon d'eau chinois, basilic ; salamandre tachetée pour les salamandres (corps et motifs).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
