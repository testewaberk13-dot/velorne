# Golem de fer

`golem_fer` · famille **GOLEM** (Golems et élémentaires) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Golem de fer |
| Famille | GOLEM — Golems et élémentaires |
| Morphologie | humanoïde massif construit (rigide) |
| Biome d'origine | Monts de Fer |
| Rôle | combattant au corps à corps ; 1400 PV, 78 dégâts |
| Taille | 2,8 m |
| Poids estimé | 4 t |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Golem des Monts de Fer de 2,8 m : plaques de fer rivetées autour d'un foyer visible derrière une grille sur la poitrine. Une cheminée dans le dos crache de la fumée.

**Ce qui le distingue de sa famille :**

- Cheminée qui fume
- Grille de foyer sur la poitrine
- Rivets

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | fer noir #3A3C40 |
| Couleur secondaire | rouille #8A4A2A |
| Extrémités | fer sombre #24262A |
| Yeux | orange foyer #FF8A2A |
| Parties lumineuses | foyer #FF6A1A |
| Marques, cicatrices, motifs | rivets clairs #A8A8A8 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | bloc sans cou, fente horizontale pour les yeux |
| Yeux | lueur de cœur, sans globe |
| Mâchoire et dentition | absente ou bloc inférieur mobile |
| Cage thoracique | foyer visible derrière une grille |
| Abdomen | étranglement de petits blocs |
| Épaules | plaques rivetées |
| Bras et avant-bras | longs, poings-masses |
| Mains et doigts | 3 doigts épais + pouce |
| Bassin | bloc large |
| Jambes | courtes, piliers |
| Pieds | socles plats |

## 4. Matières

Fer martelé (metallic 1, roughness 0,55), rouille aux jointures (masque de cavité), foyer émissif orange derrière une grille (opacité masquée).

**Base de famille :** Pierre/minéral/métal selon l'individu ; fissures sculptées (Crease + Scrape), arêtes usées (masque de courbure), émission dans les fissures pour les élémentaires.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PIERRE_fissure, PIERRE_éclat, MÉTAL_rivet, CRISTAL_facette, MAGMA_croûte), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | grille sombre, cheminée qui fume doucement |
| Agressif | foyer qui s'avive, vapeur aux jointures |
| Attaque | jet de vapeur par la cheminée pendant la frappe |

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
| Géométrie | blocs remplacés par plaques |
| Accessoires | cheminée |
| Motifs de texture | rivets |

## 8. Animations

**Partagées avec la famille :** idle (pulsation du cœur), marche lourde (sol qui tremble), frappe double poing, onde de choc, charge, recul (blocs qui se décalent), mort (effondrement en blocs).

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `**Bestiaire :** brigand 380, loup des plaines 420, harpie des cols 760, golem de fer 1 400 (élite), ogre des forges 1 100, géant des rocs 1 800, collecteur 6 200, boss Gorvak.`

## Références à étudier

Éboulis et falaises de basalte, statues anciennes, forges et fonte en fusion, géodes de quartz.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
