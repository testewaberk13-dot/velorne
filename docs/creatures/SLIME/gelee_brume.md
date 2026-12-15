# Gelée corrompue

`gelee_brume` · famille **SLIME** (Gelées) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Gelée corrompue |
| Famille | SLIME — Gelées |
| Morphologie | masse amorphe |
| Biome d'origine | Forêt de Brumeval (source) |
| Rôle | sauteur ; 90 PV, 11 dégâts |
| Taille | 0,8 m |
| Poids estimé | 60 kg |
| Danger visuel | faible |

**Silhouette et posture.** Gelée corrompue qui sort de la source de Brumeval : eau grise trouble, veines violettes, elle laisse une trace grise.

**Ce qui le distingue de sa famille :**

- Eau grise trouble
- Veines violettes
- Trace grise au sol

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | gris #8A8A88 |
| Couleur secondaire | violet #4A3A5A |
| Parties lumineuses | veines #B070FF |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Abdomen | masse unique, noyau plus dense au centre |
| Appendices particuliers | pseudopodes temporaires lors des attaques |

## 4. Matières

Gélatine trouble grise, veines émissives violettes.

**Base de famille :** Volume translucide (transmission 0,6, IOR 1,35), absorption colorée, noyau opaque, objets inclus sous la surface.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (BULLE_amas, SURFACE_ride), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | affleure à la surface |
| Agressif | sort de l'eau |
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

- *(source)* Arc 1 : « une gelée corrompue (90 PV) sort de l'eau ».
- `**Bestiaire :** chasseur des marais 300 (lancer de harpon court), ombre du marais 210, revenant noyé 180 (archer), moustique géant 110, sirène des brumes 280, gelée corrompue 90 (arc 1), boss Grisebrume.`
- `8. **Ennemis :** gelée corrompue, vipères, frelons, démon des ronces (optionnel). Raison : la brume renforce les créatures près de la source.`
- `- *I — La source* : inspecter la source ; l'eau est grise ; une gelée corrompue (90 PV) sort de l'eau.`

## Références à étudier

Gélatine, méduses, mucus de limace (photos macro).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
