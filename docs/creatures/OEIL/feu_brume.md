# Feu follet de brume

`feu_brume` · famille **OEIL** (Yeux flottants) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Feu follet de brume |
| Famille | OEIL — Yeux flottants |
| Morphologie | volant (aberration) |
| Biome d'origine | Forêt de Brumeval (lanternes) |
| Rôle | tireur flottant ; 70 PV, 9 dégâts |
| Taille | 0,6 m |
| Poids estimé | — |
| Danger visuel | faible |

**Silhouette et posture.** Feu follet de brume : flamme bleue de 0,6 m avec un œil au centre, qui flotte autour des lanternes de Brumeval.

**Ce qui le distingue de sa famille :**

- Flamme
- Œil
- Lanternes

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | bleu #6AA0E0 |
| Couleur secondaire | blanc #E8F4FF |
| Yeux | blanc #FFFFFF |
| Parties lumineuses | flamme #8AC0FF |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | globe charnu veiné |
| Yeux | un œil unique, iris de 40 cm, pupille qui se dilate |
| Appendices particuliers | 4 nerfs ou tentacules de 0,6 m sous le globe |

## 4. Matières

Émissif bleu pâle, flamme en flipbook, œil en sphère légèrement solide.

**Base de famille :** Sclérotique humide (clearcoat 1, roughness 0,1), veines en Base Color et léger relief, iris en parallaxe.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (VEINE_réseau, IRIS_fibres), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | vacille près d'une lanterne |
| Agressif | flamme qui grandit |
| Attaque | l'œil se plisse, projection |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,6 m |
| Longueur du corps | 0,6 m |
| Largeur épaules / torse | 0,6 m |
| Longueur des membres | 0,4 m |
| Taille de la tête | 0,6 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | −33 % |
| Géométrie | globe remplacé |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** flottement, regard (suivi de cible), clignement, rayon, recul (fermeture), mort (éclate/se ternit).

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- *(source)* Arc 1 : territoire autour des lanternes.
- `8. **Ennemis :** gelée verte, chauve-souris, frelon, feu follet de brume (feu_brume). Raison : la brume leur donne un territoire autour des lanternes.`
- ` Feu follet de brume  70  9  Éclat de brume `

## Références à étudier

Photos macro d'iris humain, céphalopodes pour les appendices.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
