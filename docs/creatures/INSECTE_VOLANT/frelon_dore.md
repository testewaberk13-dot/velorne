# Frelon doré

`frelon_dore` · famille **INSECTE_VOLANT** (Insectes volants géants) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Frelon doré |
| Famille | INSECTE_VOLANT — Insectes volants géants |
| Morphologie | volant (insecte) |
| Biome d'origine | Plaines d'Or |
| Rôle | volant en piqué ; 300 PV, 34 dégâts, élément poison |
| Taille | 0,5 m |
| Poids estimé | 2 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Frelon des Plaines d'Or à la chitine dorée métallique : reflets d'or au soleil, vol plus rapide que le frelon géant.

**Ce qui le distingue de sa famille :**

- Reflets d'or métalliques
- Vol rapide
- Ailes irisées

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | or #D8A830 |
| Couleur secondaire | brun #5A3A14 |
| Yeux | noir #141010 |
| Parties lumineuses | reflets #FFE080 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | tête ronde, gros yeux composés |
| Yeux | à facettes, 40 % de la tête |
| Mâchoire et dentition | mandibules en pince |
| Cage thoracique | bombé, velu |
| Abdomen | rayé, segmenté, dard rétractable |
| Jambes | 6 pattes fines à 4 segments |
| Ailes | membrane transparente nervurée |

## 4. Matières

Chitine à metallic 0,5 et roughness 0,2, poils dorés, ailes irisées.

**Base de famille :** Chitine brillante (roughness 0,25), poils fins en cartes sur le thorax, ailes en verre fin irisé (film mince).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (CHITINE_lisse, FACETTE_œil, AILE_nervures), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | vol stationnaire brillant |
| Agressif | mandibules ouvertes |
| Attaque | piqué en ligne droite |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,5 m |
| Longueur du corps | 0,9 m |
| Largeur épaules / torse | 0,3 m |
| Envergure | 1,2 m |
| Longueur des membres | 0,45 m |
| Taille de la tête | 0,18 m |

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

**Partagées avec la famille :** vol stationnaire, vol d'approche, piqué (swooper), dard, repli, recul, chute-mort.

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- Aucune mention visuelle : apparence entièrement proposée.

## Références à étudier

Frelon asiatique, guêpe, moustique tigre (photos macro).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
