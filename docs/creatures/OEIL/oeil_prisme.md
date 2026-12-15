# Œil prismatique

`oeil_prisme` · famille **OEIL** (Yeux flottants) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Œil prismatique |
| Famille | OEIL — Yeux flottants |
| Morphologie | volant (aberration) |
| Biome d'origine | Forêt de Cristal |
| Rôle | tireur flottant ; 520 PV, 46 dégâts |
| Taille | 0,9 m |
| Poids estimé | 40 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Œil prismatique de la Forêt de Cristal : un œil enfermé dans une coque de cristal facetté qui décompose la lumière en arcs colorés.

**Ce qui le distingue de sa famille :**

- Coque
- Prisme
- Rayon

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | cristal #F0E8FF |
| Couleur secondaire | violet #9A6AD8 |
| Yeux | arc-en-ciel #FFFFFF |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | globe charnu veiné |
| Yeux | un œil unique, iris de 40 cm, pupille qui se dilate |
| Appendices particuliers | 4 nerfs ou tentacules de 0,6 m sous le globe |

## 4. Matières

Coque en cristal (dispersion), œil humide à l'intérieur, réfraction des couleurs.

**Base de famille :** Sclérotique humide (clearcoat 1, roughness 0,1), veines en Base Color et léger relief, iris en parallaxe.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (VEINE_réseau, IRIS_fibres), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | regard fixe à travers les facettes |
| Agressif | facettes qui s'illuminent |
| Attaque | rayon prismatique |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,9 m |
| Longueur du corps | 0,9 m |
| Largeur épaules / torse | 0,9 m |
| Longueur des membres | 0,6 m |
| Taille de la tête | 0,9 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | — |
| Géométrie | coque |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** flottement, regard (suivi de cible), clignement, rayon, recul (fermeture), mort (éclate/se ternit).

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `**Bestiaire :** œil prismatique 520, golem de cristal 820, sylphe de cristal 460, sylphe céleste 2 000, boss Lumenor.`

## Références à étudier

Photos macro d'iris humain, céphalopodes pour les appendices.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
