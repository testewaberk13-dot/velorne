# Gelée verte

`slime` · famille **SLIME** (Gelées) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Gelée verte |
| Famille | SLIME — Gelées |
| Morphologie | masse amorphe |
| Biome d'origine | Forêt de Brumeval |
| Rôle | sauteur ; 26 PV, 7 dégâts |
| Taille | 0,8 m |
| Poids estimé | 60 kg |
| Danger visuel | faible |

**Silhouette et posture.** Gelée verte de Brumeval, 1 m de diamètre : masse translucide où flottent des feuilles et des brindilles avalées.

**Ce qui le distingue de sa famille :**

- Feuilles et brindilles visibles à l'intérieur
- Bulles
- Noyau plus dense

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | vert #5AC05A |
| Couleur secondaire | vert sombre #2A6A2A |
| Marques, cicatrices, motifs | feuilles #6A8A3A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Abdomen | masse unique, noyau plus dense au centre |
| Appendices particuliers | pseudopodes temporaires lors des attaques |

## 4. Matières

Gélatine (transmission 0,6, IOR 1,35), feuilles incluses en meshs à l'intérieur.

**Base de famille :** Volume translucide (transmission 0,6, IOR 1,35), absorption colorée, noyau opaque, objets inclus sous la surface.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (BULLE_amas, SURFACE_ride), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | respire mollement |
| Agressif | s'étire vers le haut |
| Attaque | se jette |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,8 m |
| Longueur du corps | 1 m |
| Largeur épaules / torse | 1 m |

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

**Partagées avec la famille :** idle (respiration molle), saut (squash/stretch), écrasement, pseudopode, division, recul, mort (étalement).

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `8. **Ennemis :** gelée verte, chauve-souris, frelon, feu follet de brume (feu_brume). Raison : la brume leur donne un territoire autour des lanternes.`
- ` Gelée verte / corrompue  26 / 90  7 / 11  Bond / fragments `

## Références à étudier

Gélatine, méduses, mucus de limace (photos macro).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
