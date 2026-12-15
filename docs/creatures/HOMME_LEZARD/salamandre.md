# Salamandre

`salamandre` · famille **HOMME_LEZARD** (Hommes-lézards et salamandres) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Salamandre |
| Famille | HOMME_LEZARD — Hommes-lézards et salamandres |
| Morphologie | humanoïde reptilien (bipède digitigrade avec queue) |
| Biome d'origine | Cratère de Cendrefeu |
| Rôle | combattant au corps à corps ; 520 PV, 46 dégâts, élément feu |
| Taille | 1,4 m |
| Poids estimé | 70 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Salamandre de Cendrefeu : reptile long et bas à quatre pattes, qui se redresse pour frapper. Peau humide noire tachée de jaune incandescent qui fume en permanence.

**Ce qui le distingue de sa famille :**

- Taches incandescentes
- Vapeur
- Posture basse

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | noir #1A1614 |
| Couleur secondaire | jaune feu #F0B020 |
| Extrémités | noir #0E0C0A |
| Yeux | orange #FF8A20 |
| Parties lumineuses | taches incandescentes #FFB030 |
| Marques, cicatrices, motifs | taches #E89020 |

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
| Bassin | posture basse quadrupède |
| Cuisses | puissantes |
| Jambes | digitigrades, jarret haut |
| Pieds | 3 orteils + ergot |
| Griffes | courbes, foncées |
| Queue | épaisse, plus longue (1,6 m) |

## 4. Matières

Peau lisse humide (clearcoat 0,6), taches émissives en Base Color + émission, vapeur Niagara.

**Base de famille :** Écailles dorsales en relief (alpha) passant à des écailles ventrales larges et lisses ; brillance variable (0,3 sur les écailles neuves, 0,6 sur les usées).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ÉCAILLE_lézard_dos, ÉCAILLE_ventre, PEAU_plis_cou), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile, taches qui pulsent |
| Agressif | taches plus vives, gueule entrouverte |
| Attaque | souffle chaud, tête en avant |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,4 m |
| Longueur du corps | 2,6 m |
| Largeur épaules / torse | 0,43 m |
| Longueur de la queue | 0,93 m |
| Longueur des membres | 0,68 m |
| Taille de la tête | 0,23 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | −28 % |
| Géométrie | corps allongé |
| Accessoires | — |
| Motifs de texture | taches |

## 8. Animations

**Partagées avec la famille :** idle (langue), marche, course penchée, coup de lance (thrust), double estoc, esquive arrière, gonflement du fanon (menace), recul, mort.

**Propres à ce monstre :** Spécifique : marche quadrupède.

## Sources dans les textes du jeu

- `**Bestiaire :** salamandre 520, chauve-souris ardente 200, mage de cendre 400, élémentaire de braise 760 (élite), orc de la forge 640, salamandre géante 3 600 (haut niveau), boss Ignaroth.`
- `- *II — Les salamandres :* 4 salamandres (jet de braise) sortent de la conduite fendue ; combat dans un espace étroit (utiliser l'esquive latérale).`
- `Donneur : Kaïra, gardienne de la forge · niveau conseillé : 19 · source : Bible A5-01 ; jeu3d « Salamandres »`
- `- *II — La galerie des disparus :* exploration d'une salle commémorative ; salamandres (2) et mage de cendre.`

## Références à étudier

Varan, iguane vert, dragon d'eau chinois, basilic ; salamandre tachetée pour les salamandres (corps et motifs).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
