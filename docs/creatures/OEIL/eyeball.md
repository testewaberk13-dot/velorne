# Œil errant

`eyeball` · famille **OEIL** (Yeux flottants) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Œil errant |
| Famille | OEIL — Yeux flottants |
| Morphologie | volant (aberration) |
| Biome d'origine | Forêt de Brumeval |
| Rôle | tireur flottant ; 28 PV, 8 dégâts |
| Taille | 0,9 m |
| Poids estimé | 20 kg |
| Danger visuel | faible |

**Silhouette et posture.** Œil errant de 0,9 m qui flotte à hauteur d'homme, iris brun, paupières charnues, quatre nerfs pendants sous le globe.

**Ce qui le distingue de sa famille :**

- Veines
- Iris brun
- Appendices

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | blanc #E8E0D8 |
| Couleur secondaire | rose #C88080 |
| Yeux | brun #6A4A2A |
| Marques, cicatrices, motifs | veines #A02020 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | globe charnu veiné |
| Yeux | un œil unique, iris de 40 cm, pupille qui se dilate |
| Appendices particuliers | 4 nerfs ou tentacules de 0,6 m sous le globe |

## 4. Matières

Sclérotique humide (clearcoat 1, roughness 0,1), veines en relief léger, iris en parallaxe.

**Base de famille :** Sclérotique humide (clearcoat 1, roughness 0,1), veines en Base Color et léger relief, iris en parallaxe.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (VEINE_réseau, IRIS_fibres), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | regard qui erre |
| Agressif | pupille qui se rétracte |
| Attaque | paupières grandes ouvertes, rayon |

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
| Conservé | tout |
| Proportions | — |
| Géométrie | — |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** flottement, regard (suivi de cible), clignement, rayon, recul (fermeture), mort (éclate/se ternit).

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- ` Homme-lézard, Vipère, Œil errant  54 / 22 / 28  12 / 8 / 8  arc / morsure / trait `

## Références à étudier

Photos macro d'iris humain, céphalopodes pour les appendices.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
