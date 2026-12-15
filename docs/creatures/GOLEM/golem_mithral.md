# Golem de mithral

`golem_mithral` · famille **GOLEM** (Golems et élémentaires) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Golem de mithral |
| Famille | GOLEM — Golems et élémentaires |
| Morphologie | humanoïde massif construit (rigide) |
| Biome d'origine | Mines de Mithral |
| Rôle | combattant au corps à corps ; 4200 PV, 146 dégâts |
| Taille | 2,6 m |
| Poids estimé | 2 t |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Golem des Mines de Mithral, plus fin et plus rapide que le golem de fer : plaques bleutées polies, gravures naines qui s'allument en bleu, poings anguleux.

**Ce qui le distingue de sa famille :**

- Runes naines
- Plaques bleutées
- Silhouette plus fine

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | mithral #C8D2DE |
| Couleur secondaire | bleu #5A7AA8 |
| Extrémités | argent sombre #7A8494 |
| Yeux | bleu clair #A8E0FF |
| Parties lumineuses | runes bleues #7AD0FF |
| Marques, cicatrices, motifs | gravures #E8EEF4 |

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
| Bras et avant-bras | bras plus fins, poings anguleux |
| Mains et doigts | 3 doigts épais + pouce |
| Bassin | bloc large |
| Jambes | courtes, piliers |
| Pieds | socles plats |

## 4. Matières

Mithral très poli (metallic 1, roughness 0,2, teinte bleutée), runes en émission bleue (#7AD0FF) qui suivent un parcours de gravure.

**Base de famille :** Pierre/minéral/métal selon l'individu ; fissures sculptées (Crease + Scrape), arêtes usées (masque de courbure), émission dans les fissures pour les élémentaires.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PIERRE_fissure, PIERRE_éclat, MÉTAL_rivet, CRISTAL_facette, MAGMA_croûte), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | runes faibles, immobile |
| Agressif | runes vives qui parcourent le corps |
| Attaque | éclat bleu au moment de l'impact |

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
| Proportions | −7 % |
| Géométrie | blocs plus fins |
| Accessoires | — |
| Motifs de texture | runes |

## 8. Animations

**Partagées avec la famille :** idle (pulsation du cœur), marche lourde (sol qui tremble), frappe double poing, onde de choc, charge, recul (blocs qui se décalent), mort (effondrement en blocs).

**Propres à ce monstre :** Partagées, plus rapides.

## Sources dans les textes du jeu

- Aucune mention visuelle : apparence entièrement proposée.

## Références à étudier

Éboulis et falaises de basalte, statues anciennes, forges et fonte en fusion, géodes de quartz.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
