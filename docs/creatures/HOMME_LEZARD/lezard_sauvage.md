# Chasseur lézard sauvage

`lezard_sauvage` · famille **HOMME_LEZARD** (Hommes-lézards et salamandres) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Chasseur lézard sauvage |
| Famille | HOMME_LEZARD — Hommes-lézards et salamandres |
| Morphologie | humanoïde reptilien (bipède digitigrade avec queue) |
| Biome d'origine | Jungle Sangvert |
| Rôle | combattant au corps à corps ; 700 PV, 58 dégâts |
| Taille | 1,85 m |
| Poids estimé | 80 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Chasseur lézard sauvage de la jungle, plus fin que la base : il court à quatre pattes et dresse une crête dorsale colorée pour intimider. Javelots en bambou dans le dos.

**Ce qui le distingue de sa famille :**

- Crête colorée érectile
- Course à quatre pattes
- Javelots en bambou

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | vert jungle #3A7A3A |
| Couleur secondaire | turquoise #2A9A8A |
| Zones ventrales | jaune #E0E090 |
| Extrémités | vert foncé #1E3A1E |
| Yeux | orange #F09030 |
| Griffes | noir #141414 |
| Marques, cicatrices, motifs | crête rouge et bleue #C83A2A/#2A5AC8 |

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
| Appendices particuliers | crête dorsale érectile de la tête à la queue |

## 4. Matières

Écailles brillantes humides (clearcoat 0,4), crête membraneuse translucide (transmission 0,3), bambou.

**Base de famille :** Écailles dorsales en relief (alpha) passant à des écailles ventrales larges et lisses ; brillance variable (0,3 sur les écailles neuves, 0,6 sur les usées).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ÉCAILLE_lézard_dos, ÉCAILLE_ventre, PEAU_plis_cou), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | crête couchée |
| Agressif | crête dressée |
| Attaque | cri sifflé |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,85 m |
| Longueur du corps | 1,52 m |
| Largeur épaules / torse | 0,57 m |
| Longueur de la queue | 1,23 m |
| Longueur des membres | 0,9 m |
| Taille de la tête | 0,3 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | −5 % |
| Géométrie | crête ajoutée |
| Accessoires | javelots |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (langue), marche, course penchée, coup de lance (thrust), double estoc, esquive arrière, gonflement du fanon (menace), recul, mort.

**Propres à ce monstre :** Spécifique : course quadrupède.

## Sources dans les textes du jeu

- Aucune mention visuelle : apparence entièrement proposée.

## Références à étudier

Varan, iguane vert, dragon d'eau chinois, basilic ; salamandre tachetée pour les salamandres (corps et motifs).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
