# Brigand des routes

`brigand` · famille **GOBELIN_BRIGAND** (Gobelins et brigands) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Brigand des routes |
| Famille | GOBELIN_BRIGAND — Gobelins et brigands |
| Morphologie | humanoïde (petit à moyen) |
| Biome d'origine | Plaines d'Or |
| Rôle | combattant au corps à corps ; 380 PV, 36 dégâts |
| Taille | 1,78 m |
| Poids estimé | 75 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Brigand des routes des Plaines d'Or : manteau long poussiéreux, chapeau à large bord, foulard rouge sur le bas du visage, sabre court. Silhouette en triangle (chapeau + manteau évasé).

**Ce qui le distingue de sa famille :**

- Foulard rouge des hommes de Bralok (proposition)
- Chapeau large
- Sabre court

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | brun manteau #5A4636 |
| Couleur secondaire | rouge foulard #8E2A22 |
| Zones ventrales | chemise écrue #D8CCB0 |
| Extrémités | cuir noir #22201E |
| Yeux | brun #4A3426 |
| Marques, cicatrices, motifs | cicatrice au sourcil #A07060 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | humain, barbe de trois jours |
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

Cuir usé aux coudes, laine du manteau poussiéreuse (masque bas), sabre poli seulement sur le tranchant.

**Base de famille :** Cuir usé, tissus rapiécés, métal oxydé. Peau gobelin : vert-gris, rugueuse, verrues et taches par alphas.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (CUIR_usure, TISSU_maille, PEAU_verrue, MÉTAL_rouille), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | regard méfiant sous le bord du chapeau |
| Agressif | foulard tiré, sabre sorti |
| Attaque | cri en fonçant, sabre en revers |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,78 m |
| Longueur du corps | 0,35 m |
| Largeur épaules / torse | 0,5 m |
| Longueur des membres | 0,78 m |
| Taille de la tête | 0,24 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | gabarit humain |
| Proportions | — |
| Géométrie | — |
| Accessoires | sabre, chapeau, foulard |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle méfiant, marche, course, attaque rapide, combo 2 coups, esquive roulade, fuite (retraite à 30 % PV), recul, mort.

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- Aucune mention visuelle : apparence entièrement proposée.

## Références à étudier

Anatomie humaine (proportions 7,5 têtes pour le brigand, 4 têtes pour le gobelin), costumes de corsaires du XVIIᵉ, nomades du désert, pillards scandinaves.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
