# Golem de cristal

`golem_cristal` · famille **GOLEM** (Golems et élémentaires) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Golem de cristal |
| Famille | GOLEM — Golems et élémentaires |
| Morphologie | humanoïde massif construit (rigide) |
| Biome d'origine | Forêt de Cristal |
| Rôle | combattant au corps à corps ; 820 PV, 52 dégâts |
| Taille | 2,8 m |
| Poids estimé | 3 t |
| Danger visuel | moyen |

**Silhouette et posture.** Golem de quartz de la Forêt de Cristal : blocs translucides rose et améthyste, géode ouverte au centre du torse. La lumière le traverse et projette des couleurs au sol.

**Ce qui le distingue de sa famille :**

- Géode au centre
- Réfractions colorées
- Son de verre

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | quartz rose #E8C8D8 |
| Couleur secondaire | violet améthyste #8A5AB8 |
| Extrémités | blanc #F4F0F4 |
| Yeux | blanc #FFFFFF |
| Parties lumineuses | réfraction #E0C8FF |
| Marques, cicatrices, motifs | inclusions #6A4A8A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | bloc sans cou, fente horizontale pour les yeux |
| Yeux | lueur de cœur, sans globe |
| Mâchoire et dentition | absente ou bloc inférieur mobile |
| Cage thoracique | géode ouverte au centre |
| Abdomen | étranglement de petits blocs |
| Épaules | énormes rochers |
| Bras et avant-bras | longs, poings-masses |
| Mains et doigts | 3 doigts épais + pouce |
| Bassin | bloc large |
| Jambes | courtes, piliers |
| Pieds | socles plats |

## 4. Matières

Cristal (transmission 0,7, IOR 1,54, dispersion), inclusions sombres en volume, arêtes polies et faces dépolies (roughness 0,05 / 0,4).

**Base de famille :** Pierre/minéral/métal selon l'individu ; fissures sculptées (Crease + Scrape), arêtes usées (masque de courbure), émission dans les fissures pour les élémentaires.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PIERRE_fissure, PIERRE_éclat, MÉTAL_rivet, CRISTAL_facette, MAGMA_croûte), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile, lumière qui passe à travers |
| Agressif | la géode s'illumine |
| Attaque | éclats de cristal qui jaillissent |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,8 m |
| Longueur du corps | 1,1 m |
| Largeur épaules / torse | 1,6 m |
| Longueur des membres | 1,3 m |
| Taille de la tête | 0,45 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | — |
| Géométrie | blocs facettés |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (pulsation du cœur), marche lourde (sol qui tremble), frappe double poing, onde de choc, charge, recul (blocs qui se décalent), mort (effondrement en blocs).

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- *(source)* Arc 9 : « créature de verre ».
- `- **Reflets :** ennemis connus (loup corrompu, horreur corrompue, cultiste de Nyx, chevalier déchu, golem de cristal) avec **visuel de reflet** (traits miroir) ; mêmes patterns, jamais plus de 3 simultanés.`
- `**Bestiaire :** œil prismatique 520, golem de cristal 820, sylphe de cristal 460, sylphe céleste 2 000, boss Lumenor.`
- `- *IV — La créature de verre :* élite (golem de cristal comme base, rôle élite) dans la dernière salle.`
- `- *II — Le souvenir qui s'abîme :* un golem de cristal s'éveille, en lien avec la vision.`

## Références à étudier

Éboulis et falaises de basalte, statues anciennes, forges et fonte en fusion, géodes de quartz.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
