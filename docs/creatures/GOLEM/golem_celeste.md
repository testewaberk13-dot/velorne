# Golem céleste

`golem_celeste` · famille **GOLEM** (Golems et élémentaires) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Golem céleste |
| Famille | GOLEM — Golems et élémentaires |
| Morphologie | humanoïde massif construit (rigide) |
| Biome d'origine | Îles flottantes d'Aether |
| Rôle | combattant au corps à corps ; 3000 PV, 124 dégâts |
| Taille | 2,9 m |
| Poids estimé | — |
| Danger visuel | moyen |

**Silhouette et posture.** Golem céleste d'Aether : blocs de marbre blanc veinés d'or qui flottent séparés de 10 cm, reliés par des filaments de lumière. Pas de taille : un vide entre le torse et le bassin.

**Ce qui le distingue de sa famille :**

- Blocs flottants séparés
- Filaments de lumière
- Veines d'or

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | marbre blanc #ECEAE4 |
| Couleur secondaire | or #D8B060 |
| Extrémités | gris #A8A49C |
| Yeux | or clair #FFE8A0 |
| Parties lumineuses | filaments #FFF0C0 |
| Marques, cicatrices, motifs | veines d'or #C8A04A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | bloc sans cou, fente horizontale pour les yeux |
| Yeux | lueur de cœur, sans globe |
| Mâchoire et dentition | absente ou bloc inférieur mobile |
| Cage thoracique | bloc principal creusé autour du cœur lumineux |
| Abdomen | pas de taille : vide entre torse et bassin |
| Épaules | énormes rochers |
| Bras et avant-bras | longs, poings-masses |
| Mains et doigts | 3 doigts épais + pouce |
| Bassin | bloc large |
| Jambes | courtes, piliers |
| Pieds | socles plats |

## 4. Matières

Marbre veiné d'or (sub-surface faible), filaments en émissif animé, aucun contact entre les blocs.

**Base de famille :** Pierre/minéral/métal selon l'individu ; fissures sculptées (Crease + Scrape), arêtes usées (masque de courbure), émission dans les fissures pour les élémentaires.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PIERRE_fissure, PIERRE_éclat, MÉTAL_rivet, CRISTAL_facette, MAGMA_croûte), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | calme, blocs presque alignés |
| Agressif | les filaments brillent, les blocs s'écartent |
| Attaque | les blocs s'écartent puis se resserrent violemment |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,9 m |
| Longueur du corps | 1,14 m |
| Largeur épaules / torse | 1,66 m |
| Longueur des membres | 1,35 m |
| Taille de la tête | 0,47 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | — |
| Géométrie | blocs séparés |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (pulsation du cœur), marche lourde (sol qui tremble), frappe double poing, onde de choc, charge, recul (blocs qui se décalent), mort (effondrement en blocs).

**Propres à ce monstre :** Partagées + flottement.

## Sources dans les textes du jeu

- `**Bestiaire :** harpie des tempêtes 1 100, gardien du silence 26 000 (élite), gardien du trône d'Aether 15 000, golem céleste 3 000, boss Tharz'ul (175 000), Séraphel (41 400 PV).`

## Références à étudier

Éboulis et falaises de basalte, statues anciennes, forges et fonte en fusion, géodes de quartz.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
