# Ssyrath, reine-serpent

`boss_jungle` · famille **HOMME_LEZARD** (Hommes-lézards et salamandres) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Ssyrath, reine-serpent |
| Famille | HOMME_LEZARD — Hommes-lézards et salamandres |
| Morphologie | humanoïde reptilien (bipède digitigrade avec queue) |
| Biome d'origine | Jungle Sangvert (arc 10) |
| Rôle | boss ; 18975 PV, 94 dégâts, élément poison |
| Taille | 3,8 m |
| Poids estimé | 900 kg |
| Danger visuel | maximal (boss) |

**Silhouette et posture.** Ssyrath, reine-serpent : buste de femme-lézard de 3,8 m sur un corps de serpent de 7 m, capuchon de cobra derrière la tête, couronne d'or sertie de jade.

**Ce qui le distingue de sa famille :**

- Capuchon de cobra avec un motif d'œil
- Corps de serpent de 7 m
- Couronne d'or et de jade

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | vert émeraude #1E6A3A |
| Couleur secondaire | or #D8A030 |
| Zones ventrales | jaune pâle #E8E0A0 |
| Extrémités | vert foncé #0E3A1E |
| Yeux | or #FFD040 |
| Griffes | noir #121010 |
| Parties lumineuses | venin #9AF040 |
| Marques, cicatrices, motifs | motif d'œil sur le capuchon #2A2A1A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | capuchon de cobra |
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
| Jambes | queue de serpent de 7 m à la place des jambes |
| Pieds | 3 orteils + ergot |
| Griffes | courbes, foncées |
| Queue | épaisse à la base, effilée |

## 4. Matières

Écailles brillantes (roughness 0,2), capuchon membraneux (transmission 0,2), or et jade.

**Base de famille :** Écailles dorsales en relief (alpha) passant à des écailles ventrales larges et lisses ; brillance variable (0,3 sur les écailles neuves, 0,6 sur les usées).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ÉCAILLE_lézard_dos, ÉCAILLE_ventre, PEAU_plis_cou), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | ondule lentement, langue |
| Agressif | capuchon déployé, sifflement |
| Attaque | morsure en avant |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 3,8 m |
| Longueur du corps | 8,5 m |
| Largeur épaules / torse | 1,17 m |
| Longueur de la queue | 7 m |
| Longueur des membres | 1,85 m |
| Taille de la tête | 0,62 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig + queue de serpent |
| Proportions | ×2 |
| Géométrie | bas du corps remplacé |
| Accessoires | couronne |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (langue), marche, course penchée, coup de lance (thrust), double estoc, esquive arrière, gonflement du fanon (menace), recul, mort.

**Propres à ce monstre :** Signature : venin en éventail, constriction.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Descend en spirale d'un arbre géant |
| Effets visuels | Brume verte, panthères |
| Moment signature | Capuchon déployé avant le venin |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- `1. **Courbe de PV des boss non monotone :** Zahrak 3 200 (arc 2), Kragh 7 600 (3), Grisebrume **5 200** (4, plus faible que l'arc 3), Ignaroth 10 500 (5), Morne 10 350 (6), puis Nérissa **37 950** (7, saut ×3,7), Bralok 13 225 (8), Lumenor 16 675 (9), Ssyrath 18 975 (10), Azhar 20 125 (11), Gorvak 2`
- `**Existant [ÉTABLI] :** sentiers fermés par Vaëlys, cueilleurs disparus, patrouilles de Rhogar (herboriste dans le jeu, mène les patrouilles dans la bible), plantes de Thalwen, pièges illégaux, ruines (« passage » et « veille »), prédateur territorial, boss Ssyrath (18 975 PV), panthère q033/q035/q0`
- `- **Boss du jeu intégré :** Ssyrath ; panthères et clochette (Q033 à Q036, Q040 « Le lien ») jeu3d. La Bible (écouter la jungle) et Q036 (rendre leur calme aux panthères sans combat) se rejoignent.`
- `- *III — Ssyrath (boss, 18 975 PV [ÉTABLI]) :* 3 phases : (1) morsure/queue ; (2) elle appelle des serpents ; (3) elle s'enroule sur une colonne ; **mécanique** : couper les lianes pour l'abattre.`

## Références à étudier

Varan, iguane vert, dragon d'eau chinois, basilic ; salamandre tachetée pour les salamandres (corps et motifs).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
