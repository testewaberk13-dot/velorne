# Sultan Zahrak, roi des sables

`boss_sultan` · famille **HOMME_LEZARD** (Hommes-lézards et salamandres) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Sultan Zahrak, roi des sables |
| Famille | HOMME_LEZARD — Hommes-lézards et salamandres |
| Morphologie | humanoïde reptilien (bipède digitigrade avec queue) |
| Biome d'origine | Désert d'Arkhan (arc 2) |
| Rôle | boss ; 3200 PV, 40 dégâts, élément feu |
| Taille | 3,6 m |
| Poids estimé | 500 kg |
| Danger visuel | maximal (boss) |

**Silhouette et posture.** Sultan Zahrak, roi des sables : homme-lézard de 3,6 m en turban et cape pourpre, deux cimeterres ; une plaque gravée « Contre la peur » pend à son cou.

**Ce qui le distingue de sa famille :**

- Turban et cape pourpre
- Deux cimeterres
- Plaque « Contre la peur » (source)

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | écailles or brun #9A6A30 |
| Couleur secondaire | pourpre #5A1A4A |
| Zones ventrales | crème #E8D8B0 |
| Extrémités | brun #4A2A18 |
| Yeux | rouge #FF5030 |
| Griffes | noir #141010 |
| Marques, cicatrices, motifs | sceau #6A3A8A |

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

Écailles or-brun (roughness 0,45), soie pourpre (anisotropie), turban brodé d'or, cimeterres en acier damassé, plaque de bronze gravée « Contre la peur » au cou.

**Base de famille :** Écailles dorsales en relief (alpha) passant à des écailles ventrales larges et lisses ; brillance variable (0,3 sur les écailles neuves, 0,6 sur les usées).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ÉCAILLE_lézard_dos, ÉCAILLE_ventre, PEAU_plis_cou), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | hautain sur son trône |
| Agressif | fanon gonflé, cimeterres croisés |
| Attaque | ruée dans le sable |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 3,6 m |
| Longueur du corps | 2,95 m |
| Largeur épaules / torse | 1,11 m |
| Longueur de la queue | 2,4 m |
| Longueur des membres | 1,75 m |
| Taille de la tête | 0,59 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | ×1,85 |
| Géométrie | — |
| Accessoires | cimeterres, turban |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (langue), marche, course penchée, coup de lance (thrust), double estoc, esquive arrière, gonflement du fanon (menace), recul, mort.

**Propres à ce monstre :** Signature : ruée de peur (phase 2).

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Sur un trône de sable |
| Effets visuels | Tempête de sable |
| Moment signature | Ruée dans le sable |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* Source : « Contre la peur », « On le lui a offert » ; phase 2 réduit la visibilité.
- `1. **Courbe de PV des boss non monotone :** Zahrak 3 200 (arc 2), Kragh 7 600 (3), Grisebrume **5 200** (4, plus faible que l'arc 3), Ignaroth 10 500 (5), Morne 10 350 (6), puis Nérissa **37 950** (7, saut ×3,7), Bralok 13 225 (8), Lumenor 16 675 (9), Ssyrath 18 975 (10), Azhar 20 125 (11), Gorvak 2`
- `**Existant [ÉTABLI] :** caravane de Nadir, eau comptée de Zaïra, borne renversée à plaque au cercle brisé, puits, salle des jarres, bête des dunes rouges (facultative), convois de matériel de fouille, chambre enfouie, adversaire masqué non identifié (bible 2.55), réserves communes, boss Sultan Zahra`
- `- *Acte IV — Zahrak (boss, 3 200 PV [ÉTABLI])* : combat en 2 phases [PROPOSITION] : phase 1 contrôle de zone (sable, lames) ; phase 2 « peur » (réduit la visibilité, pattern de ruée). Fenêtres de contre après chaque ruée. Pas de révélation, seulement « Contre la peur » et « On le lui a offert » (rej`
- `- **Raccord claude :** la blessure de Nadir (2.59) survient en couvrant un civil pendant l'assaut du palais. Les indices de Zahrak (« Contre la peur », « On le lui a offert ») rejoignent la plaque de la borne sans prouver une même main.`

## Références à étudier

Varan, iguane vert, dragon d'eau chinois, basilic ; salamandre tachetée pour les salamandres (corps et motifs).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
