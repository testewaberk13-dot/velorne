# Salamandre géante

`salamandre_geante` · famille **HOMME_LEZARD** (Hommes-lézards et salamandres) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Salamandre géante |
| Famille | HOMME_LEZARD — Hommes-lézards et salamandres |
| Morphologie | humanoïde reptilien (bipède digitigrade avec queue) |
| Biome d'origine | Cavernes de Lave |
| Rôle | combattant au corps à corps ; 3600 PV, 142 dégâts, élément feu |
| Taille | 1,9 m |
| Poids estimé | 600 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Salamandre géante des Cavernes de Lave, 5 m de long : même anatomie que la salamandre, mais une crête de flammes court de la tête au bout de la queue. Laisse une traînée de lave.

**Ce qui le distingue de sa famille :**

- Crête de flammes de la tête à la queue
- Traînée de lave derrière elle
- 5 m de long

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | noir #141210 |
| Couleur secondaire | rouge #C0300E |
| Extrémités | noir #0C0A08 |
| Yeux | jaune #FFE050 |
| Parties lumineuses | crête #FF7A1A |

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
| Appendices particuliers | crête de flammes |

## 4. Matières

Peau humide noire et rouge, crête en flammes Niagara, traînée en decal de lave qui refroidit.

**Base de famille :** Écailles dorsales en relief (alpha) passant à des écailles ventrales larges et lisses ; brillance variable (0,3 sur les écailles neuves, 0,6 sur les usées).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ÉCAILLE_lézard_dos, ÉCAILLE_ventre, PEAU_plis_cou), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | couchée, crête basse |
| Agressif | crête qui s'embrase |
| Attaque | souffle de feu en éventail |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,9 m |
| Longueur du corps | 5 m |
| Largeur épaules / torse | 0,58 m |
| Longueur de la queue | 1,27 m |
| Longueur des membres | 0,93 m |
| Taille de la tête | 0,31 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | ×1,35 |
| Géométrie | crête |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (langue), marche, course penchée, coup de lance (thrust), double estoc, esquive arrière, gonflement du fanon (menace), recul, mort.

**Propres à ce monstre :** Spécifique : souffle.

## Sources dans les textes du jeu

- `**Bestiaire :** salamandre 520, chauve-souris ardente 200, mage de cendre 400, élémentaire de braise 760 (élite), orc de la forge 640, salamandre géante 3 600 (haut niveau), boss Ignaroth.`

## Références à étudier

Varan, iguane vert, dragon d'eau chinois, basilic ; salamandre tachetée pour les salamandres (corps et motifs).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
