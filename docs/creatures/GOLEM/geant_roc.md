# Géant des rocs

`geant_roc` · famille **GOLEM** (Golems et élémentaires) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Géant des rocs |
| Famille | GOLEM — Golems et élémentaires |
| Morphologie | humanoïde massif construit (rigide) |
| Biome d'origine | Hurlevents |
| Rôle | combattant au corps à corps ; 1800 PV, 92 dégâts |
| Taille | 3,2 m |
| Poids estimé | 6 t |
| Danger visuel | moyen |

**Silhouette et posture.** Géant des rocs des Hurlevents, 3,2 m : roche brute couverte de lichens jaunes, silhouette de falaise érodée par le vent. Des pierres tombent à chaque pas.

**Ce qui le distingue de sa famille :**

- Lichens
- Silhouette de falaise
- Pierres qui tombent

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | granit #7A766E |
| Couleur secondaire | lichen jaune #B8B05A |
| Extrémités | gris sombre #4A4844 |
| Yeux | vert pâle #B0E0A0 |
| Marques, cicatrices, motifs | lichens #8A9A5A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | bloc sans cou, fente horizontale pour les yeux |
| Yeux | lueur de cœur, sans globe |
| Mâchoire et dentition | absente ou bloc inférieur mobile |
| Cage thoracique | bloc principal creusé autour du cœur lumineux |
| Abdomen | étranglement de petits blocs |
| Épaules | rochers moussus |
| Bras et avant-bras | longs, poings-masses |
| Mains et doigts | 3 doigts épais + pouce |
| Bassin | bloc large |
| Jambes | courtes, piliers |
| Pieds | socles plats |

## 4. Matières

Granit érodé (alpha PIERRE_fissure), lichens en alpha et en vertex color sur les faces au vent, mousse dans les creux.

**Base de famille :** Pierre/minéral/métal selon l'individu ; fissures sculptées (Crease + Scrape), arêtes usées (masque de courbure), émission dans les fissures pour les élémentaires.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PIERRE_fissure, PIERRE_éclat, MÉTAL_rivet, CRISTAL_facette, MAGMA_croûte), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile, ressemble à un rocher |
| Agressif | deux fentes s'ouvrent sur une lueur verte pâle |
| Attaque | grondement, poussière qui jaillit |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 3,2 m |
| Longueur du corps | 1,26 m |
| Largeur épaules / torse | 1,83 m |
| Longueur des membres | 1,49 m |
| Taille de la tête | 0,51 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | +14 % |
| Géométrie | blocs bruts |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (pulsation du cœur), marche lourde (sol qui tremble), frappe double poing, onde de choc, charge, recul (blocs qui se décalent), mort (effondrement en blocs).

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `**Bestiaire :** brigand 380, loup des plaines 420, harpie des cols 760, golem de fer 1 400 (élite), ogre des forges 1 100, géant des rocs 1 800, collecteur 6 200, boss Gorvak.`

## Références à étudier

Éboulis et falaises de basalte, statues anciennes, forges et fonte en fusion, géodes de quartz.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
