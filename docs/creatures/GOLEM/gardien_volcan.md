# Gardien du Volcan

`gardien_volcan` · famille **GOLEM** (Golems et élémentaires) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Gardien du Volcan |
| Famille | GOLEM — Golems et élémentaires |
| Morphologie | humanoïde massif construit (rigide) |
| Biome d'origine | Épreuve du volcan (arc 15) |
| Rôle | combattant au corps à corps ; 54000 PV, 196 dégâts, élément feu |
| Taille | 4,6 m |
| Poids estimé | 20 t |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Golem-volcan de 4,6 m : un cratère fumant à la place de la tête.

**Ce qui le distingue de sa famille :**

- Cratère-tête
- Piliers de lave
- Pluie de cendres

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | basalte #2E2A28 |
| Couleur secondaire | rouge #A02A10 |
| Extrémités | noir #121010 |
| Yeux | jaune #FFD050 |
| Parties lumineuses | lave #FF6A10 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | cratère fumant |
| Yeux | lueur de cœur, sans globe |
| Mâchoire et dentition | absente ou bloc inférieur mobile |
| Cage thoracique | bloc principal creusé autour du cœur lumineux |
| Abdomen | étranglement de petits blocs |
| Épaules | énormes rochers |
| Bras et avant-bras | piliers de basalte |
| Mains et doigts | 3 doigts épais + pouce |
| Bassin | bloc large |
| Jambes | courtes, piliers |
| Pieds | socles plats |

## 4. Matières

Basalte rugueux (alpha PIERRE_fissure, roughness 0,9), lave émissive dans les fissures et le cratère (intensité 10), cendres en particules qui retombent sur les épaules.

**Base de famille :** Pierre/minéral/métal selon l'individu ; fissures sculptées (Crease + Scrape), arêtes usées (masque de courbure), émission dans les fissures pour les élémentaires.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PIERRE_fissure, PIERRE_éclat, MÉTAL_rivet, CRISTAL_facette, MAGMA_croûte), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | le cratère fume lentement |
| Agressif | grondement, lave qui monte au bord du cratère |
| Attaque | éruption : jet de lave vers le ciel |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 4,6 m |
| Longueur du corps | 1,81 m |
| Largeur épaules / torse | 2,63 m |
| Longueur des membres | 2,14 m |
| Taille de la tête | 0,74 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | ×1,65 |
| Géométrie | tête remplacée |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (pulsation du cœur), marche lourde (sol qui tremble), frappe double poing, onde de choc, charge, recul (blocs qui se décalent), mort (effondrement en blocs).

**Propres à ce monstre :** Signature : piliers de lave.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Sort du sol |
| Effets visuels | Cendres, piliers |
| Moment signature | Éruption de la tête |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- `1. Vaincre : Vaincre le Gardien du Volcan — 1 × gardien_volcan (apparition gardien_volcan)`
- `- Gardien du Volcan (54 000 PV) ; piliers de lave ; mécanique : alterner abris refroidis.`
- `"texte": "Vaincre le Gardien du Volcan",`

## Références à étudier

Éboulis et falaises de basalte, statues anciennes, forges et fonte en fusion, géodes de quartz.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
