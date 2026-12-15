# Guerrier des sables

`guerrier_sable` · famille **HOMME_LEZARD** (Hommes-lézards et salamandres) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Guerrier des sables |
| Famille | HOMME_LEZARD — Hommes-lézards et salamandres |
| Morphologie | humanoïde reptilien (bipède digitigrade avec queue) |
| Biome d'origine | Désert d'Arkhan |
| Rôle | combattant au corps à corps ; 190 PV, 22 dégâts |
| Taille | 2 m |
| Poids estimé | 110 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Guerrier des sables, 2 m : reptilien du désert à épines coniques comme un moloch, armure de plaques de bronze, lance. Motifs en losanges sur toute la peau.

**Ce qui le distingue de sa famille :**

- Épines de moloch
- Armure de bronze
- Motifs en losanges

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | sable rouge #C07A4A |
| Couleur secondaire | ocre #D8A060 |
| Zones ventrales | crème #EAD8B0 |
| Extrémités | brun rouge #6A3A22 |
| Yeux | or #E8B030 |
| Griffes | noir #201810 |
| Cornes | épines #A0603A |
| Marques, cicatrices, motifs | motifs en losanges #8A4A2A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | épines coniques (moloch) |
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

Écailles granuleuses (alpha), bronze terni avec vert-de-gris dans les creux, épines en kératine.

**Base de famille :** Écailles dorsales en relief (alpha) passant à des écailles ventrales larges et lisses ; brillance variable (0,3 sur les écailles neuves, 0,6 sur les usées).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ÉCAILLE_lézard_dos, ÉCAILLE_ventre, PEAU_plis_cou), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile au soleil |
| Agressif | épines dressées |
| Attaque | cri |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2 m |
| Longueur du corps | 1,64 m |
| Largeur épaules / torse | 0,62 m |
| Longueur de la queue | 1,33 m |
| Longueur des membres | 0,97 m |
| Taille de la tête | 0,33 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | +3 % |
| Géométrie | épines |
| Accessoires | armure, lance |
| Motifs de texture | motifs |

## 8. Animations

**Partagées avec la famille :** idle (langue), marche, course penchée, coup de lance (thrust), double estoc, esquive arrière, gonflement du fanon (menace), recul, mort.

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `- *Acte II — Les outres dispersées :* trois outres, trois dunes : (1) piège de sable mouvant (esquiver), (2) nid de 3 serpents des sables (émergence mordante, télégraphiée), (3) gardée par 1 guerrier des sables. Exploration en cercle autour de (132,30).`
- `- a2_bete (bête des dunes rouges, guerrier des sables provisoire, choix plaques/corps) ; q063 (dettes de Bérick, 3 pillards, choix 500 or / médaillon / paix) — **niveau corrigé 12 → 10** (tranche de l'arc 2 : 6–10) [VALIDÉ 12/12].`
- `- *Acte II — La filature :* des traces mènent à un camp déserté ; embuscade de 2 pillards + 1 guerrier des sables « payés pour fermer la bouche » (ils ne savent rien d'important).`
- `**Bestiaire :** pillard 130 PV, guerrier des sables 190, serpent des sables 90, chacal 150, djinn 620 (lame de sable), momie archère 120, momie ancienne 700 ; boss Zahrak.`

## Références à étudier

Varan, iguane vert, dragon d'eau chinois, basilic ; salamandre tachetée pour les salamandres (corps et motifs).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
