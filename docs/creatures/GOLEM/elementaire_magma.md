# Élémentaire de magma

`elementaire_magma` · famille **GOLEM** (Golems et élémentaires) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Élémentaire de magma |
| Famille | GOLEM — Golems et élémentaires |
| Morphologie | humanoïde massif construit (rigide) |
| Biome d'origine | Cavernes de Lave |
| Rôle | combattant au corps à corps ; 4000 PV, 150 dégâts, élément feu |
| Taille | 2,6 m |
| Poids estimé | 5 t |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Élémentaire de magma des Cavernes de Lave, 2,6 m : une croûte noire qui se brise sans cesse sur un corps de lave liquide. Il laisse des gouttes de lave à chaque pas.

**Ce qui le distingue de sa famille :**

- Croûte qui se brise
- Gouttes de lave
- Plus lent

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | basalte #2A2624 |
| Couleur secondaire | rouge #C02A0E |
| Extrémités | noir #100C0A |
| Yeux | jaune #FFD040 |
| Parties lumineuses | magma #FF5A10 |
| Marques, cicatrices, motifs | craquelures #FF8A20 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | bloc sans cou, fente horizontale pour les yeux |
| Yeux | lueur de cœur, sans globe |
| Mâchoire et dentition | absente ou bloc inférieur mobile |
| Cage thoracique | lave liquide visible entre les plaques |
| Abdomen | étranglement de petits blocs |
| Épaules | énormes rochers |
| Bras et avant-bras | longs, poings-masses |
| Mains et doigts | 3 doigts épais + pouce |
| Bassin | bloc large |
| Jambes | courtes, piliers |
| Pieds | socles plats |

## 4. Matières

Croûte de basalte (alpha MAGMA_croûte) sur un matériau de lave émissive animée (panning lent) ; la croûte s'ouvre par masque animé.

**Base de famille :** Pierre/minéral/métal selon l'individu ; fissures sculptées (Crease + Scrape), arêtes usées (masque de courbure), émission dans les fissures pour les élémentaires.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PIERRE_fissure, PIERRE_éclat, MÉTAL_rivet, CRISTAL_facette, MAGMA_croûte), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | croûte figée, lueur faible |
| Agressif | craquelures qui s'ouvrent |
| Attaque | jet de lave par le poing |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,6 m |
| Longueur du corps | 1,02 m |
| Largeur épaules / torse | 1,49 m |
| Longueur des membres | 1,21 m |
| Taille de la tête | 0,42 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | +7 % |
| Géométrie | — |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (pulsation du cœur), marche lourde (sol qui tremble), frappe double poing, onde de choc, charge, recul (blocs qui se décalent), mort (effondrement en blocs).

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- Aucune mention visuelle : apparence entièrement proposée.

## Références à étudier

Éboulis et falaises de basalte, statues anciennes, forges et fonte en fusion, géodes de quartz.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
