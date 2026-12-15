# Cultiste de Nyx

`cultiste_nyx` · famille **MAGE_ROBE** (Mages en robe) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Cultiste de Nyx |
| Famille | MAGE_ROBE — Mages en robe |
| Morphologie | humanoïde (lanceur de sorts) |
| Biome d'origine | Terres Corrompues, Confins |
| Rôle | lanceur de sorts à distance ; 2400 PV, 126 dégâts, élément ombre |
| Taille | 1,8 m |
| Poids estimé | 65 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Cultiste de Nyx : robe bleu nuit, voile constellé d'étoiles, mains noircies jusqu'aux coudes par la magie de transformation.

**Ce qui le distingue de sa famille :**

- Voile étoilé
- Mains noircies
- Orbe d'ombre

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | bleu nuit #141A38 |
| Couleur secondaire | violet #3A2A5A |
| Extrémités | noir #0A0A10 |
| Yeux | violet #B070FF |
| Parties lumineuses | étoiles #E0D8FF |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | humain, émacié chez les morts-vivants |
| Yeux | lueur selon l'école de magie |
| Mâchoire et dentition | humaine |
| Cou et colonne | mince |
| Cage thoracique | masqué par la robe |
| Épaules | étroites |
| Bras et avant-bras | minces |
| Mains et doigts | noircies jusqu'au coude |
| Pieds | cachés par la robe |

## 4. Matières

Velours bleu nuit, voile en tissu fin avec étoiles émissives, mains en peau noircie (roughness 0,4).

**Base de famille :** Tissus épais (laine, velours) avec usure aux ourlets, broderies en relief (normal) et en métal (metallic 1), peau cireuse (sub-surface faible).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (TISSU_laine, BRODERIE_rune, PEAU_ride, OURLET_effiloché), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | voile immobile |
| Agressif | étoiles du voile qui s'allument |
| Attaque | bras levés, orbe d'ombre |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,8 m |
| Longueur du corps | 0,39 m |
| Largeur épaules / torse | 0,54 m |
| Longueur des membres | 0,78 m |
| Taille de la tête | 0,23 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | — |
| Géométrie | — |
| Accessoires | voile |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (main qui crépite), marche, recul en lévitation, incantation courte, incantation longue, invocation, barrière, recul, mort.

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `- **Reflets :** ennemis connus (loup corrompu, horreur corrompue, cultiste de Nyx, chevalier déchu, golem de cristal) avec **visuel de reflet** (traits miroir) ; mêmes patterns, jamais plus de 3 simultanés.`

## Références à étudier

Moines et prélats (drapés), costumes d'opéra, nécromanciens de la peinture symboliste ; anatomie humaine maigre.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
