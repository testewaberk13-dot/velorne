# Scorpion des mirages

`scorpion_mirage` · famille **SCORPION** (Scorpions) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Scorpion des mirages |
| Famille | SCORPION — Scorpions |
| Morphologie | arachnide (rampant) |
| Biome d'origine | Oasis des Mirages |
| Rôle | frappe en bond ; 640 PV, 60 dégâts, élément poison |
| Taille | 0,8 m |
| Poids estimé | 120 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Scorpion des mirages de l'Oasis, 2,2 m de long : corps à moitié transparent qui ondule comme un mirage, on voit le sable à travers ; seul le dard reste lumineux.

**Ce qui le distingue de sa famille :**

- Corps à moitié transparent
- Distorsion de mirage
- Dard luminescent

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | sable translucide #E8C890 |
| Couleur secondaire | ambre #C88A30 |
| Yeux | noir #121010 |
| Parties lumineuses | dard #E0FF80 |
| Marques, cicatrices, motifs | reflets #FFF0C0 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | prosoma plat, 2 yeux médians + rangées latérales |
| Yeux | petits, noirs brillants |
| Mâchoire et dentition | chélicères en pince |
| Cage thoracique | large et plat |
| Abdomen | 7 segments |
| Bras et avant-bras | 2 pinces (pédipalpes) |
| Jambes | 8 pattes |
| Queue | 5 anneaux + aiguillon bulbeux |

## 4. Matières

Chitine semi-transparente (transmission 0,4) avec distorsion de chaleur, dard émissif vert-jaune.

**Base de famille :** Chitine semi-translucide aux articulations (transmission 0,1), brillante sur les plaques.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (CHITINE_granuleuse, SEGMENT_jointure), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile, invisible |
| Agressif | se révèle |
| Attaque | piqûre |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,8 m |
| Longueur du corps | 2,2 m |
| Largeur épaules / torse | 1,1 m |
| Longueur de la queue | 1,4 m |
| Longueur des membres | 0,8 m |
| Taille de la tête | 0,3 m |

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

**Partagées avec la famille :** idle (queue oscillante), marche, bond (lunger), pince, piqûre, recul, mort.

**Propres à ce monstre :** Partagées + apparition.

## Sources dans les textes du jeu

- `**Bestiaire :** scorpion des mirages 640, momie ancienne 700, momie archère 120, djinn 620, boss Azhar.`

## Références à étudier

Scorpion empereur, Androctonus (désert).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
