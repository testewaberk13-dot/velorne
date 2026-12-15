# Lumenor, colosse de cristal

`boss_cristal` · famille **GOLEM** (Golems et élémentaires) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Lumenor, colosse de cristal |
| Famille | GOLEM — Golems et élémentaires |
| Morphologie | humanoïde massif construit (rigide) |
| Biome d'origine | Forêt de Cristal (arc 9) |
| Rôle | boss ; 16675 PV, 88 dégâts, élément lumiere |
| Taille | 4,2 m |
| Poids estimé | 12 t |
| Danger visuel | maximal (boss) |

**Silhouette et posture.** Lumenor, colosse de cristal : golem de 4,2 m fait de prismes géants ; l'éclat de la Couronne est enchâssé dans sa poitrine et colore toute sa lumière. Silhouette de cathédrale de verre.

**Ce qui le distingue de sa famille :**

- Éclat de la Couronne dans la poitrine (source)
- Flèches de cristal sur les épaules
- Projette des arcs-en-ciel sur le sol

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | cristal blanc #F0F0F8 |
| Couleur secondaire | améthyste #9A6AD8 |
| Zones ventrales | rose #E8C8D8 |
| Extrémités | violet sombre #4A2A7A |
| Yeux | or #FFE8A0 |
| Parties lumineuses | éclat de Couronne #FFD8A0 |
| Marques, cicatrices, motifs | arcs-en-ciel projetés #FFFFFF |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | bloc sans cou, fente horizontale pour les yeux |
| Yeux | lueur de cœur, sans globe |
| Mâchoire et dentition | absente ou bloc inférieur mobile |
| Cage thoracique | éclat de la Couronne (doré) enchâssé dans une géode |
| Abdomen | étranglement de petits blocs |
| Épaules | flèches de cristal de 2 m comme des clochers |
| Bras et avant-bras | longs, poings-masses |
| Mains et doigts | doigts en prismes |
| Bassin | bloc large |
| Jambes | courtes, piliers |
| Pieds | socles plats |

## 4. Matières

Cristal (dispersion forte), éclat doré émissif, inclusions.

**Base de famille :** Pierre/minéral/métal selon l'individu ; fissures sculptées (Crease + Scrape), arêtes usées (masque de courbure), émission dans les fissures pour les élémentaires.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PIERRE_fissure, PIERRE_éclat, MÉTAL_rivet, CRISTAL_facette, MAGMA_croûte), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile, réfractions lentes |
| Agressif | prismes qui tournent |
| Attaque | rayon prismatique |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 4,2 m |
| Longueur du corps | 1,65 m |
| Largeur épaules / torse | 2,4 m |
| Longueur des membres | 1,95 m |
| Taille de la tête | 0,68 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig golem |
| Proportions | ×1,5 |
| Géométrie | flèches, géode, prismes |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (pulsation du cœur), marche lourde (sol qui tremble), frappe double poing, onde de choc, charge, recul (blocs qui se décalent), mort (effondrement en blocs).

**Propres à ce monstre :** Signature : rayon prismatique, prismes qui s'assemblent.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Des prismes épars s'assemblent en colosse |
| Effets visuels | Arcs-en-ciel, notes cristallines |
| Moment signature | Rayon décomposé en couleurs |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* L'éclat de la Couronne apparaît dans les fragments-souvenirs de Miriel (arc 9).
- `1. **Courbe de PV des boss non monotone :** Zahrak 3 200 (arc 2), Kragh 7 600 (3), Grisebrume **5 200** (4, plus faible que l'arc 3), Ignaroth 10 500 (5), Morne 10 350 (6), puis Nérissa **37 950** (7, saut ×3,7), Bralok 13 225 (8), Lumenor 16 675 (9), Ssyrath 18 975 (10), Azhar 20 125 (11), Gorvak 2`
- `**Existant [ÉTABLI] :** balises d'Aelion, fragments-souvenirs de Miriel (l'éclat de la Couronne), résonance d'Elyndra, récolteurs clandestins, épreuve des prismes (quatre notes des sylphes, bible), créature de verre, panneau des deux puissances (écho du Temple Enfoui), boss Lumenor (16 675 PV), Q041`
- ` Couronne fendue  Tombe sans nom, médaillon de Bérick (1) ; Bralok (8) ; Lumenor (9) ; fragment du tournoi (12) ; inventaire de la Citadelle (13) ; sanctuaire (16)  Arc 17 : une mémoire, pas un sceptre ; la fonction technique reste ouverte `
- `- *III — Lumenor (boss, 16 675 PV [ÉTABLI]) :* colosse né de la Couronne brisée ; 3 phases : (1) poings cristallins ; (2) éclats lancés en cercle ; (3) la couronne se fissure ; **mécanique** : renvoyer ses rayons avec un reflet.`

## Références à étudier

Éboulis et falaises de basalte, statues anciennes, forges et fonte en fusion, géodes de quartz.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
