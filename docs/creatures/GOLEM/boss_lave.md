# Pyrrhos, cœur de magma

`boss_lave` · famille **GOLEM** (Golems et élémentaires) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Pyrrhos, cœur de magma |
| Famille | GOLEM — Golems et élémentaires |
| Morphologie | humanoïde massif construit (rigide) |
| Biome d'origine | Cavernes de Lave |
| Rôle | boss ; 55200 PV, 168 dégâts, élément feu |
| Taille | 4,2 m |
| Poids estimé | 18 t |
| Danger visuel | maximal (boss) |

**Silhouette et posture.** Pyrrhos, cœur de magma : golem de 4,2 m dont la cage thoracique de basalte est ouverte sur un cœur de magma qui bat. Ses bras sont de la lave liquide qui garde la forme d'un bras.

**Ce qui le distingue de sa famille :**

- Cœur de magma qui bat
- Cage de basalte ouverte
- Bras de lave liquide

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | basalte #24201E |
| Couleur secondaire | rouge #A0200A |
| Extrémités | noir #100C0A |
| Yeux | jaune #FFE060 |
| Parties lumineuses | cœur #FF4A10 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | bloc sans cou, fente horizontale pour les yeux |
| Yeux | lueur de cœur, sans globe |
| Mâchoire et dentition | absente ou bloc inférieur mobile |
| Cage thoracique | cœur de magma battant visible |
| Abdomen | étranglement de petits blocs |
| Épaules | énormes rochers |
| Bras et avant-bras | longs, poings-masses |
| Mains et doigts | 3 doigts épais + pouce |
| Bassin | bloc large |
| Jambes | courtes, piliers |
| Pieds | socles plats |

## 4. Matières

Basalte (alpha MAGMA_croûte), cœur émissif animé (pulsation), bras en lave liquide (matériau émissif à déplacement).

**Base de famille :** Pierre/minéral/métal selon l'individu ; fissures sculptées (Crease + Scrape), arêtes usées (masque de courbure), émission dans les fissures pour les élémentaires.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PIERRE_fissure, PIERRE_éclat, MÉTAL_rivet, CRISTAL_facette, MAGMA_croûte), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | pulsation lente du cœur |
| Agressif | le cœur accélère, la cage s'ouvre |
| Attaque | explosion de magma |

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
| Conservé | rig |
| Proportions | ×1,5 |
| Géométrie | cage thoracique ouverte |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (pulsation du cœur), marche lourde (sol qui tremble), frappe double poing, onde de choc, charge, recul (blocs qui se décalent), mort (effondrement en blocs).

**Propres à ce monstre :** Signature : pulsation qui enflamme le sol.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Le cœur s'allume dans le noir |
| Effets visuels | Lave |
| Moment signature | Battement de cœur visible |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- `"name": "Pyrrhos, cœur de magma",`

## Références à étudier

Éboulis et falaises de basalte, statues anciennes, forges et fonte en fusion, géodes de quartz.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
