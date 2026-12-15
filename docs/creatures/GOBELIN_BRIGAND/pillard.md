# Pillard du désert

`pillard` · famille **GOBELIN_BRIGAND** (Gobelins et brigands) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Pillard du désert |
| Famille | GOBELIN_BRIGAND — Gobelins et brigands |
| Morphologie | humanoïde (petit à moyen) |
| Biome d'origine | Désert d'Arkhan |
| Rôle | combattant au corps à corps ; 130 PV, 17 dégâts |
| Taille | 1,8 m |
| Poids estimé | 70 kg |
| Danger visuel | faible |

**Silhouette et posture.** Pillard du Désert d'Arkhan : robe ample indigo, turban et voile qui ne laissent voir que les yeux cerclés de khôl, cimeterre. Silhouette fine qui flotte dans le vent.

**Ce qui le distingue de sa famille :**

- Voile indigo
- Cimeterre
- Khôl autour des yeux

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | sable #C8A87A |
| Couleur secondaire | bleu indigo #2A3A6A |
| Zones ventrales | blanc cassé #E8DFCC |
| Extrémités | brun #5A4028 |
| Yeux | noir #1A1410 |
| Marques, cicatrices, motifs | khôl autour des yeux #121212 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | visage caché sauf les yeux |
| Yeux | gobelin : grands, jaunes ; brigand : humains |
| Mâchoire et dentition | gobelin : dents irrégulières |
| Cou et colonne | normal |
| Cage thoracique | maigre (gobelin) / normal (brigand) |
| Épaules | tombantes |
| Bras et avant-bras | gobelin : longs par rapport au corps |
| Mains et doigts | 4 doigts (gobelin) / 5 (humain) |
| Jambes | arquées (gobelin) |
| Pieds | nus et larges (gobelin) / bottes (humain) |

## 4. Matières

Tissus légers (transmission faible à contre-jour), poussière de sable dans les plis, cuir clair, acier du cimeterre poli.

**Base de famille :** Cuir usé, tissus rapiécés, métal oxydé. Peau gobelin : vert-gris, rugueuse, verrues et taches par alphas.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (CUIR_usure, TISSU_maille, PEAU_verrue, MÉTAL_rouille), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | yeux plissés contre le soleil |
| Agressif | voile tiré, cimeterre levé |
| Attaque | cri aigu pendant la ruée |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,8 m |
| Longueur du corps | 0,35 m |
| Largeur épaules / torse | 0,51 m |
| Longueur des membres | 0,79 m |
| Taille de la tête | 0,24 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | gabarit humain |
| Proportions | — |
| Géométrie | — |
| Accessoires | cimeterre, voile |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle méfiant, marche, course, attaque rapide, combo 2 coups, esquive roulade, fuite (retraite à 30 % PV), recul, mort.

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- Aucune mention visuelle : apparence entièrement proposée.

## Références à étudier

Anatomie humaine (proportions 7,5 têtes pour le brigand, 4 têtes pour le gobelin), costumes de corsaires du XVIIᵉ, nomades du désert, pillards scandinaves.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
