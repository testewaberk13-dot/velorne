# Élémentaire de braise

`elementaire` · famille **GOLEM** (Golems et élémentaires) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Élémentaire de braise |
| Famille | GOLEM — Golems et élémentaires |
| Morphologie | humanoïde massif construit (rigide) |
| Biome d'origine | Cratère de Cendrefeu |
| Rôle | combattant au corps à corps ; 760 PV, 58 dégâts, élément feu |
| Taille | 2,4 m |
| Poids estimé | — |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Élémentaire de braise de Cendrefeu, 2,4 m : torse de charbon fendu, bras de flammes qui changent de forme, pas de jambes mais une colonne de feu.

**Ce qui le distingue de sa famille :**

- Bas du corps en flammes
- Bras qui changent de forme
- Chaleur visible

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | charbon #2A2018 |
| Couleur secondaire | orange #E86A1A |
| Extrémités | noir #120E0A |
| Yeux | jaune #FFE070 |
| Parties lumineuses | flammes #FF8A2A |
| Marques, cicatrices, motifs | fissures #FFB040 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | bloc sans cou, fente horizontale pour les yeux |
| Yeux | lueur de cœur, sans globe |
| Mâchoire et dentition | absente ou bloc inférieur mobile |
| Cage thoracique | bloc principal creusé autour du cœur lumineux |
| Abdomen | étranglement de petits blocs |
| Épaules | énormes rochers |
| Bras et avant-bras | longs, poings-masses |
| Mains et doigts | 3 doigts épais + pouce |
| Bassin | bloc large |
| Jambes | colonne de flammes |
| Pieds | socles plats |

## 4. Matières

Charbon émissif (bruit animé), bras en flammes Niagara accrochées aux os, colonne de feu en flipbook.

**Base de famille :** Pierre/minéral/métal selon l'individu ; fissures sculptées (Crease + Scrape), arêtes usées (masque de courbure), émission dans les fissures pour les élémentaires.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PIERRE_fissure, PIERRE_éclat, MÉTAL_rivet, CRISTAL_facette, MAGMA_croûte), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | brûle lentement, braises qui tombent |
| Agressif | flambe, la chaleur déforme l'air |
| Attaque | explosion de flammes devant lui |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,4 m |
| Longueur du corps | 0,94 m |
| Largeur épaules / torse | 1,37 m |
| Longueur des membres | 1,11 m |
| Taille de la tête | 0,39 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | — |
| Géométrie | jambes remplacées |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (pulsation du cœur), marche lourde (sol qui tremble), frappe double poing, onde de choc, charge, recul (blocs qui se décalent), mort (effondrement en blocs).

**Propres à ce monstre :** Partagées + flottement.

## Sources dans les textes du jeu

- `- *III — Le Fendeur de basalte [ÉTABLI, forme provisoire] :* **élite** : élémentaire de braise (760 PV, anneau de braises) renforcé par le rôle ; arène : sol volcanique avec dalles qui se refroidissent.`
- `**Bestiaire :** salamandre 520, chauve-souris ardente 200, mage de cendre 400, élémentaire de braise 760 (élite), orc de la forge 640, salamandre géante 3 600 (haut niveau), boss Ignaroth.`

## Références à étudier

Éboulis et falaises de basalte, statues anciennes, forges et fonte en fusion, géodes de quartz.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
