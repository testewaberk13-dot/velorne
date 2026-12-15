# Gelée toxique

`gelee_toxique` · famille **SLIME** (Gelées) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Gelée toxique |
| Famille | SLIME — Gelées |
| Morphologie | masse amorphe |
| Biome d'origine | Marais de Grisebrume |
| Rôle | sauteur ; 160 PV, 22 dégâts, élément poison |
| Taille | 0,9 m |
| Poids estimé | 70 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Gelée toxique du marais : masse violacée opaque qui fume, bulles vertes qui éclatent à la surface.

**Ce qui le distingue de sa famille :**

- Fumée toxique
- Bulles vertes
- Opaque

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | violet #8A4AA0 |
| Couleur secondaire | vert #6AC040 |
| Parties lumineuses | bulles #C0F060 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Abdomen | masse unique, noyau plus dense au centre |
| Appendices particuliers | pseudopodes temporaires lors des attaques |

## 4. Matières

Gélatine peu translucide (transmission 0,2), bulles émissives vertes.

**Base de famille :** Volume translucide (transmission 0,6, IOR 1,35), absorption colorée, noyau opaque, objets inclus sous la surface.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (BULLE_amas, SURFACE_ride), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | bouillonne |
| Agressif | gonfle |
| Attaque | éclate en jet |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,9 m |
| Longueur du corps | 1,12 m |
| Largeur épaules / torse | 1,12 m |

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

- Aucune mention visuelle : apparence entièrement proposée.

## Références à étudier

Gélatine, méduses, mucus de limace (photos macro).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
