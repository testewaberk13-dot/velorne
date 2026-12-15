# Moustique géant

`moustique` · famille **INSECTE_VOLANT** (Insectes volants géants) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Moustique géant |
| Famille | INSECTE_VOLANT — Insectes volants géants |
| Morphologie | volant (insecte) |
| Biome d'origine | Marais de Grisebrume |
| Rôle | volant en piqué ; 110 PV, 20 dégâts, élément poison |
| Taille | 0,7 m |
| Poids estimé | 1 kg |
| Danger visuel | faible |

**Silhouette et posture.** Moustique géant du marais : corps fin, pattes immenses rayées noir et blanc, trompe de 40 cm, abdomen gorgé de sang qui pend.

**Ce qui le distingue de sa famille :**

- Trompe de 40 cm
- Pattes rayées très longues
- Abdomen gorgé de sang

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | gris #6A6A60 |
| Couleur secondaire | blanc #E8E8E0 |
| Yeux | rouge #A02020 |
| Parties lumineuses | abdomen gorgé #8A1A1A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | trompe de 40 cm |
| Yeux | à facettes, 40 % de la tête |
| Mâchoire et dentition | mandibules en pince |
| Cage thoracique | bombé, velu |
| Abdomen | rayé, segmenté, dard rétractable |
| Jambes | 6 pattes fines à 4 segments |
| Ailes | membrane transparente nervurée |

## 4. Matières

Chitine fine et mate, pattes rayées, abdomen translucide rouge (transmission 0,3).

**Base de famille :** Chitine brillante (roughness 0,25), poils fins en cartes sur le thorax, ailes en verre fin irisé (film mince).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (CHITINE_lisse, FACETTE_œil, AILE_nervures), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | vol vibrant |
| Agressif | trompe pointée |
| Attaque | piqûre |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,7 m |
| Longueur du corps | 1,26 m |
| Largeur épaules / torse | 0,42 m |
| Envergure | 1,68 m |
| Longueur des membres | 0,63 m |
| Taille de la tête | 0,25 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | — |
| Géométrie | 2 ailes |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** vol stationnaire, vol d'approche, piqué (swooper), dard, repli, recul, chute-mort.

**Propres à ce monstre :** Spécifique : piqûre.

## Sources dans les textes du jeu

- `**Bestiaire :** chasseur des marais 300 (lancer de harpon court), ombre du marais 210, revenant noyé 180 (archer), moustique géant 110, sirène des brumes 280, gelée corrompue 90 (arc 1), boss Grisebrume.`
- `**Bestiaire :** serpent de Sangvert 520, panthère d'ombre 640, moustique géant 110, boss Ssyrath.`

## Références à étudier

Frelon asiatique, guêpe, moustique tigre (photos macro).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
