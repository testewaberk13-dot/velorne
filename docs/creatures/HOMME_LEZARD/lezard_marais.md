# Chasseur des marais

`lezard_marais` · famille **HOMME_LEZARD** (Hommes-lézards et salamandres) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Chasseur des marais |
| Famille | HOMME_LEZARD — Hommes-lézards et salamandres |
| Morphologie | humanoïde reptilien (bipède digitigrade avec queue) |
| Biome d'origine | Marais de Grisebrume |
| Rôle | combattant au corps à corps ; 300 PV, 28 dégâts, élément poison |
| Taille | 1,9 m |
| Poids estimé | 90 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Chasseur des marais, courbé et couvert de vase, pieds palmés, harpon court et filet de pêche. Il guette à demi immergé.

**Ce qui le distingue de sa famille :**

- Harpon court (source)
- Pieds palmés
- Vase séchée

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | vert vase #4A5238 |
| Couleur secondaire | gris-vert #6A7258 |
| Zones ventrales | jaune sale #B8B080 |
| Extrémités | noir vaseux #1E201A |
| Yeux | jaune-vert #C8D050 |
| Griffes | noir #141410 |
| Marques, cicatrices, motifs | vase séchée #7A7058 |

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
| Pieds | palmés |
| Griffes | courbes, foncées |
| Queue | épaisse à la base, effilée |

## 4. Matières

Écailles vert vase + couche de vase séchée par masque sur le bas du corps (roughness 0,9), filet en cartes alpha.

**Base de famille :** Écailles dorsales en relief (alpha) passant à des écailles ventrales larges et lisses ; brillance variable (0,3 sur les écailles neuves, 0,6 sur les usées).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ÉCAILLE_lézard_dos, ÉCAILLE_ventre, PEAU_plis_cou), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | à demi immergé |
| Agressif | fanon gonflé |
| Attaque | lancer |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,9 m |
| Longueur du corps | 1,56 m |
| Largeur épaules / torse | 0,58 m |
| Longueur de la queue | 1,27 m |
| Longueur des membres | 0,93 m |
| Taille de la tête | 0,31 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | — |
| Géométrie | pieds palmés |
| Accessoires | harpon, filet |
| Motifs de texture | vase |

## 8. Animations

**Partagées avec la famille :** idle (langue), marche, course penchée, coup de lance (thrust), double estoc, esquive arrière, gonflement du fanon (menace), recul, mort.

**Propres à ce monstre :** Spécifique : lancer de harpon.

## Sources dans les textes du jeu

- *(source)* Bestiaire arc 4 : « chasseur des marais (lancer de harpon court) ».
- `**Bestiaire :** chasseur des marais 300 (lancer de harpon court), ombre du marais 210, revenant noyé 180 (archer), moustique géant 110, sirène des brumes 280, gelée corrompue 90 (arc 1), boss Grisebrume.`

## Références à étudier

Varan, iguane vert, dragon d'eau chinois, basilic ; salamandre tachetée pour les salamandres (corps et motifs).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
