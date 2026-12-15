# Azhar, djinn des mirages

`boss_oasis` · famille **DJINN** (Djinns) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Azhar, djinn des mirages |
| Famille | DJINN — Djinns |
| Morphologie | humanoïde éthéré (hybride) |
| Biome d'origine | Oasis des Mirages (arc 11) |
| Rôle | boss ; 20125 PV, 100 dégâts, élément feu |
| Taille | 4,2 m |
| Poids estimé | — |
| Danger visuel | maximal (boss) |

**Silhouette et posture.** Djinn de 4,2 m, quatre bras, coiffé d'une couronne de mirages ; sa queue est une colonne d'eau trouble. Porte une lampe.

**Ce qui le distingue de sa famille :**

- Quatre bras
- Lampe d'Azhar (source)
- Queue d'eau trouble : « fait boire l'eau de ses mirages »

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | peau bleu nuit #23304E |
| Couleur secondaire | or #D8A84A |
| Zones ventrales | bleu clair #4E6A9A |
| Extrémités | indigo #1A2038 |
| Yeux | or blanc #FFF0B0 |
| Griffes | ongles dorés #E0B050 |
| Parties lumineuses | mirage turquoise #7FE8E0 |
| Marques, cicatrices, motifs | bijoux or et rubis #C02838 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | couronne de lumière qui ondule comme un mirage |
| Yeux | sans pupille, entièrement lumineux |
| Mâchoire et dentition | fine, sourire figé |
| Cou et colonne | long et mince |
| Cage thoracique | svelte, côtes visibles sous la peau |
| Abdomen | se dissout en fumée à partir du nombril |
| Épaules | étroites |
| Bras et avant-bras | quatre bras (deux qui tiennent la lampe et des coupes, deux de combat) |
| Mains et doigts | doigts allongés, ongles dorés |
| Appendices particuliers | queue en colonne d'eau trouble |

## 4. Matières

Peau satinée bleue, bijoux métalliques, eau trouble (transmission + réfraction), couronne en émissif avec distorsion.

**Base de famille :** Peau satinée (roughness 0,35) avec émission dans des lignes gravées ; bas du corps : maillage dégradé en opacité vers une fumée gérée par Niagara.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (RUNE_gravée, FUMÉE_volute), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | sourire bienveillant, yeux mi-clos |
| Agressif | sourire qui s'élargit trop |
| Attaque | visage qui se dédouble (mirage) |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 4,2 m |
| Longueur du corps | 1,4 m |
| Largeur épaules / torse | 1,6 m |
| Longueur de la queue | 2,4 m |
| Longueur des membres | 1,7 m |
| Taille de la tête | 0,56 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig + 2 bras |
| Proportions | ×2 |
| Géométrie | bras supplémentaires, couronne, queue d'eau |
| Accessoires | lampe, coupes, bijoux |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** flottement, déplacement glissé, incantation, lancer de lame de sable, dispersion (téléportation), recul, mort (s'éparpille en sable).

**Propres à ce monstre :** Signature : dédoublement en mirages, offrande de la coupe.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Sort de la lampe dans un jaillissement d'eau |
| Effets visuels | Distorsion de chaleur, mirages qui doublent l'arène |
| Moment signature | Copies de lui-même dont une seule est réelle |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* Source : « Azhar (djinn qui fait boire l'eau de ses mirages), lampe d'Azhar ».
- `1. **Courbe de PV des boss non monotone :** Zahrak 3 200 (arc 2), Kragh 7 600 (3), Grisebrume **5 200** (4, plus faible que l'arc 3), Ignaroth 10 500 (5), Morne 10 350 (6), puis Nérissa **37 950** (7, saut ×3,7), Bralok 13 225 (8), Lumenor 16 675 (9), Ssyrath 18 975 (10), Azhar 20 125 (11), Gorvak 2`
- `**Existant [ÉTABLI] :** canaux d'Ilyane, dunes de Kharim, jarres cachées, registre des tours d'eau réécrit, caravansérail, mirage d'un disparu (ne pas confirmer l'apparition), monstre des dunes, carte à cercle brisé, boss Azhar (20 125 PV, djinn qui fait boire l'eau de ses mirages), lampe d'Azhar (a`
- `La parole attribuée à Azhar est replacée dans son contexte. Elle demeure un témoignage à interpréter et ne prouve pas une intention morale constante de Nyx ou d’Aether. La nature ontologique des deux forces — personnes, consciences, divinités, principes ou autre réalité — reste À ARBITRER.`
- `**Existant [ÉTABLI] :** clans du silence, de la mémoire et de la révélation ; créature du passage ancien (trois issues) ; mémoires d'Aether et de Nyx (lampe d'Azhar) ; Couronne d'Aube ; Gardiens et Veilleurs ; lieu de mémoire ; Tharz'ul (obligatoire).`

## Références à étudier

Miniatures persanes (silhouettes), danseurs (port de bras), simulations de fumée Blender (Mantaflow) pour la queue.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
