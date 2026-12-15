# Pillard du fjord

`pillard_fjord` · famille **GOBELIN_BRIGAND** (Gobelins et brigands) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Pillard du fjord |
| Famille | GOBELIN_BRIGAND — Gobelins et brigands |
| Morphologie | humanoïde (petit à moyen) |
| Biome d'origine | Fjord des Baleines |
| Rôle | combattant au corps à corps ; 1600 PV, 96 dégâts |
| Taille | 1,85 m |
| Poids estimé | 90 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Pillard du Fjord des Baleines : casque rond, cape de fourrure, bouclier rond peint d'un corbeau, barbe tressée. Plus massif que les autres brigands.

**Ce qui le distingue de sa famille :**

- Bouclier rond peint d'un corbeau (lien avec Hrafn)
- Barbe tressée
- Peinture bleue

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | fourrure grise #7A7672 |
| Couleur secondaire | rouge délavé #7A2A22 |
| Zones ventrales | peau rosée #C8A090 |
| Extrémités | fer #5A5E64 |
| Yeux | bleu gris #6A8098 |
| Marques, cicatrices, motifs | peinture bleue sur les yeux #2A4A8A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | barbe tressée |
| Yeux | gobelin : grands, jaunes ; brigand : humains |
| Mâchoire et dentition | gobelin : dents irrégulières |
| Cou et colonne | normal |
| Cage thoracique | maigre (gobelin) / normal (brigand) |
| Épaules | cape de fourrure |
| Bras et avant-bras | gobelin : longs par rapport au corps |
| Mains et doigts | 4 doigts (gobelin) / 5 (humain) |
| Jambes | arquées (gobelin) |
| Pieds | nus et larges (gobelin) / bottes (humain) |

## 4. Matières

Fourrure en cartes, laine épaisse, fer martelé, bois peint écaillé (alpha d'écaillage).

**Base de famille :** Cuir usé, tissus rapiécés, métal oxydé. Peau gobelin : vert-gris, rugueuse, verrues et taches par alphas.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (CUIR_usure, TISSU_maille, PEAU_verrue, MÉTAL_rouille), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | mâchoire serrée derrière la barbe |
| Agressif | frappe sa hache sur le bouclier |
| Attaque | cri de guerre, tresses qui volent |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,85 m |
| Longueur du corps | 0,36 m |
| Largeur épaules / torse | 0,52 m |
| Longueur des membres | 0,81 m |
| Taille de la tête | 0,25 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | gabarit humain +4 % |
| Proportions | — |
| Géométrie | — |
| Accessoires | bouclier, hache |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle méfiant, marche, course, attaque rapide, combo 2 coups, esquive roulade, fuite (retraite à 30 % PV), recul, mort.

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- Aucune mention visuelle : apparence entièrement proposée.

## Références à étudier

Anatomie humaine (proportions 7,5 têtes pour le brigand, 4 têtes pour le gobelin), costumes de corsaires du XVIIᵉ, nomades du désert, pillards scandinaves.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
